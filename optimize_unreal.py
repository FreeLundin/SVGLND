#!/usr/bin/env python3
"""
ONE-CLICK UNREAL STARTUP OPTIMIZATION SUITE (SAFE MODE)
Usage:
  python optimize_unreal.py
  python optimize_unreal.py --dry-run
  python optimize_unreal.py --skip-ddc

What this script does:
- Creates a timestamped restore point before making changes
- Applies targeted INI key updates (does not overwrite whole files)
- Disables only verified editor-only plugins in .uproject
- Installs practical VS Code settings/tasks for this project
- Installs a cross-platform pre-commit hook that blocks heavy build artifacts
- Optionally clears local DerivedDataCache
"""

from __future__ import annotations

import argparse
import json
import re
import shutil
import stat
from datetime import datetime
from pathlib import Path
from typing import Dict, List, Optional, Set, Tuple

PROJECT_ROOT = Path(__file__).resolve().parent
_uproject = next(PROJECT_ROOT.glob("*.uproject"), None)
if not _uproject:
    raise RuntimeError("No .uproject file found in this directory.")
UPROJECT: Path = _uproject

CONFIG_DIR = PROJECT_ROOT / "Config"
GAMEPLAY_TAGS_INI = CONFIG_DIR / "DefaultGameplayTags.ini"
VSCODE_DIR = PROJECT_ROOT / ".vscode"
GIT_HOOKS_DIR = PROJECT_ROOT / ".git" / "hooks"
RESTORE_ROOT = PROJECT_ROOT / "Automation" / "restore_points"
LOGS_DIR = PROJECT_ROOT / "Saved" / "Logs"
EDITOR_USER_SETTINGS_INI = PROJECT_ROOT / "Saved" / "Config" / "WindowsEditor" / "EditorPerProjectUserSettings.ini"

# Safety: never disable these explicitly.
PROTECTED_PLUGINS: Set[str] = {
    "AIAssistant",
    "MetaHumanCharacter",
    "MetaHumanCoreTech",
    "Metahuman",
    "MetahumanSDK",
    "DNAReader",
    "MLDeformer",
    "ControlRig",
    "FullBodyIK",
    "CommonUI",
}

# Candidates from your original script. Runtime-containing plugins are auto-skipped.
DISABLE_CANDIDATES: Set[str] = {
    "ModelingToolsEditorMode",
    "MoverExamples",
    "MetasoundExperimental",
    "AlembicHairImporter",
    "CameraCalibrationML",
    "LearningAgents",
    "NeuralRendering",
    "AndroidFileServer",
    "CodeView",
    "CodeEditor",
    "WidgetEditorToolPalette",
    "ActorPalette",
}

# Targeted config updates only (no wholesale overwrite).
ENGINE_UPDATES: Dict[str, Dict[str, str]] = {
    "LiveCoding": {
        "bEnableLiveCoding": "True",
        "bEnableLiveCodingWithEngineChanges": "False",
    },
    "/Script/Engine.RendererSettings": {
        "r.PathTracing": "False",
        "r.GenerateMeshDistanceFields": "False",
    },
    "/Script/WindowsTargetPlatform.WindowsTargetSettings": {
        "DefaultGraphicsRHI": "DefaultGraphicsRHI_DX12",
    },
    "/Script/AndroidFileServerEditor.AndroidFileServerRuntimeSettings": {
        "bEnablePlugin": "False",
    },
    "/Script/EngineSettings.GameMapsSettings": {
        # Keep startup map lightweight while preserving runtime default map.
        "EditorStartupMap": "/Game/Levels/TESTMAP.TESTMAP",
    },
}

GAME_UPDATES: Dict[str, Dict[str, str]] = {
    "/Script/Engine.AssetManagerSettings": {
        "bShouldGuessTypeAndNameInEditor": "False",
    },
}


def create_restore_point(dry_run: bool) -> Optional[Path]:
    ts = datetime.now().strftime("%Y%m%d_%H%M%S")
    backup_dir = RESTORE_ROOT / f"startup_opt_suite_{ts}"
    if dry_run:
        print(f"[dry-run] Would create restore point: {backup_dir}")
        return backup_dir

    backup_dir.mkdir(parents=True, exist_ok=True)
    for rel in [
        Path("SVGLND.uproject"),
        Path("Config/DefaultEngine.ini"),
        Path("Config/DefaultGame.ini"),
    ]:
        src = PROJECT_ROOT / rel
        if src.exists():
            dst = backup_dir / f"{src.name}.bak"
            shutil.copy2(src, dst)
    print(f"[ok] Restore point created: {backup_dir}")
    return backup_dir


def parse_ini_sections(text: str) -> List[Tuple[str, List[str]]]:
    sections: List[Tuple[str, List[str]]] = []
    current_name = ""
    current_lines: List[str] = []

    def flush() -> None:
        nonlocal current_name, current_lines
        if current_name or current_lines:
            sections.append((current_name, current_lines))
        current_name = ""
        current_lines = []

    for line in text.splitlines(keepends=True):
        stripped = line.strip()
        if stripped.startswith("[") and stripped.endswith("]"):
            flush()
            current_name = stripped[1:-1]
            current_lines = [line]
        else:
            current_lines.append(line)

    flush()
    return sections


def apply_ini_updates(file_path: Path, updates: Dict[str, Dict[str, str]], dry_run: bool) -> None:
    if not file_path.exists():
        print(f"[warn] Skipped missing file: {file_path}")
        return

    original = file_path.read_text(encoding="utf-8", errors="ignore")
    sections = parse_ini_sections(original)

    changed = False
    seen_sections: Set[str] = set()

    for idx, (sec_name, sec_lines) in enumerate(sections):
        if not sec_name:
            continue
        if sec_name not in updates:
            continue

        seen_sections.add(sec_name)
        desired = updates[sec_name]

        key_to_line: Dict[str, int] = {}
        for i, line in enumerate(sec_lines[1:], start=1):
            stripped = line.strip()
            if not stripped or stripped.startswith(";"):
                continue
            if stripped.startswith("+") or stripped.startswith("-"):
                continue
            if "=" in stripped:
                key = stripped.split("=", 1)[0].strip()
                key_to_line[key] = i

        for key, value in desired.items():
            new_line = f"{key}={value}\n"
            if key in key_to_line:
                li = key_to_line[key]
                if sec_lines[li] != new_line:
                    sec_lines[li] = new_line
                    changed = True
            else:
                sec_lines.append(new_line)
                changed = True

        sections[idx] = (sec_name, sec_lines)

    # Add missing sections/keys.
    for sec_name, kv in updates.items():
        if sec_name in seen_sections:
            continue
        lines = [f"[{sec_name}]\n"]
        for key, value in kv.items():
            lines.append(f"{key}={value}\n")
        sections.append((sec_name, lines))
        changed = True

    if not changed:
        print(f"[ok] No INI changes needed: {file_path.name}")
        return

    new_text = "".join("".join(lines) for _, lines in sections)
    if dry_run:
        print(f"[dry-run] Would update INI: {file_path}")
        return

    file_path.write_text(new_text, encoding="utf-8")
    print(f"[ok] Updated INI: {file_path.name}")


def sanitize_gameplay_tags_ini(dry_run: bool) -> None:
    if not GAMEPLAY_TAGS_INI.exists():
        print(f"[warn] Skipped missing file: {GAMEPLAY_TAGS_INI}")
        return

    text = GAMEPLAY_TAGS_INI.read_text(encoding="utf-8", errors="ignore")
    lines = text.splitlines()

    bad_line = "+GameplayTagTableList=None"
    clear_line = "!GameplayTagTableList=ClearArray"
    section_header = "[/Script/GameplayTags.GameplayTagsSettings]"

    changed = False
    inserted_clear = False

    # Remove invalid entries and any duplicate clear lines, then add one canonical clear line.
    cleaned_lines: List[str] = []
    for ln in lines:
        stripped = ln.strip()
        if stripped == bad_line or stripped == clear_line:
            changed = True
            continue
        cleaned_lines.append(ln)

    insert_at = None
    for idx, ln in enumerate(cleaned_lines):
        if ln.strip() == section_header:
            insert_at = idx + 1
            break

    if insert_at is not None:
        cleaned_lines.insert(insert_at, clear_line)
        inserted_clear = True
        changed = True
    else:
        # Fallback if section header parsing changes unexpectedly.
        cleaned_lines.insert(0, clear_line)
        inserted_clear = True
        changed = True

    if not changed:
        print("[ok] No GameplayTags cleanup needed")
        return

    new_text = "\n".join(cleaned_lines) + "\n"
    if dry_run:
        actions: List[str] = []
        if bad_line in text:
            actions.append("remove invalid GameplayTagTableList=None")
        if inserted_clear:
            actions.append("add !GameplayTagTableList=ClearArray")
        print(f"[dry-run] Would {', '.join(actions)} in {GAMEPLAY_TAGS_INI.name}")
        return

    GAMEPLAY_TAGS_INI.write_text(new_text, encoding="utf-8")
    print("[ok] Sanitized GameplayTagTableList entries in DefaultGameplayTags.ini")


def sanitize_editor_user_settings(dry_run: bool) -> None:
    if not EDITOR_USER_SETTINGS_INI.exists():
        print(f"[info] Editor user settings not found (skip): {EDITOR_USER_SETTINGS_INI}")
        return

    text = EDITOR_USER_SETTINGS_INI.read_text(encoding="utf-8", errors="ignore")
    lines = text.splitlines()

    changed = False
    cleaned: List[str] = []
    for ln in lines:
        stripped = ln.strip()
        # Remove stale property-tree expansion state that references a removed array index.
        if (
            "GameplayTagTableList[1]" in stripped
            and (stripped.startswith("GameplayTagsSettings=") or stripped.startswith("GameplayTagsList="))
        ):
            changed = True
            continue
        cleaned.append(ln)

    if not changed:
        print("[ok] No editor GameplayTags user-settings cleanup needed")
        return

    new_text = "\n".join(cleaned) + "\n"
    if dry_run:
        print(f"[dry-run] Would remove stale GameplayTags UI state in {EDITOR_USER_SETTINGS_INI.name}")
        return

    EDITOR_USER_SETTINGS_INI.write_text(new_text, encoding="utf-8")
    print("[ok] Removed stale GameplayTags table-index state from editor user settings")


def discover_engine_root() -> Optional[Path]:
    # Prefer sibling UE workspace path used in this workspace.
    preferred = Path(r"C:\Program Files\Epic Games\UE_5.7")
    if preferred.exists():
        return preferred

    # Fallback from uproject EngineAssociation if possible.
    try:
        data = json.loads(UPROJECT.read_text(encoding="utf-8"))
        assoc = str(data.get("EngineAssociation", "")).strip()
        if assoc:
            candidate = Path(r"C:\Program Files\Epic Games") / f"UE_{assoc}"
            if candidate.exists():
                return candidate
    except Exception:
        pass

    return None


def index_engine_plugins(engine_root: Path) -> Dict[str, Path]:
    plugin_map: Dict[str, Path] = {}
    plugins_root = engine_root / "Engine" / "Plugins"
    if not plugins_root.exists():
        return plugin_map
    for uplugin in plugins_root.rglob("*.uplugin"):
        plugin_map[uplugin.stem] = uplugin
    return plugin_map


def is_editor_only_plugin(uplugin_path: Path) -> bool:
    try:
        data = json.loads(uplugin_path.read_text(encoding="utf-8", errors="ignore"))
    except Exception:
        return False

    modules = data.get("Modules", [])
    if not isinstance(modules, list) or not modules:
        return False

    runtime_types = {
        "Runtime",
        "RuntimeNoCommandlet",
        "ClientOnly",
        "ClientOnlyNoCommandlet",
        "ServerOnly",
        "CookedOnly",
    }

    for module in modules:
        mtype = str(module.get("Type", "")).strip()
        if mtype in runtime_types:
            return False

    return True


def optimize_plugins(dry_run: bool) -> None:
    data = json.loads(UPROJECT.read_text(encoding="utf-8", errors="ignore"))
    plugins = data.get("Plugins", [])
    if not isinstance(plugins, list):
        print("[warn] .uproject has no Plugins list; skipping plugin optimization")
        return

    engine_root = discover_engine_root()
    plugin_index: Dict[str, Path] = {}
    if engine_root:
        plugin_index = index_engine_plugins(engine_root)

    disabled: List[str] = []
    skipped_protected: List[str] = []
    skipped_runtime: List[str] = []
    skipped_missing: List[str] = []

    changed = False
    for plugin in plugins:
        name = plugin.get("Name")
        if not isinstance(name, str):
            continue

        if name not in DISABLE_CANDIDATES:
            continue

        if name in PROTECTED_PLUGINS:
            skipped_protected.append(name)
            continue

        descriptor = plugin_index.get(name)
        if descriptor is None:
            skipped_missing.append(name)
            continue

        if not is_editor_only_plugin(descriptor):
            skipped_runtime.append(name)
            continue

        if plugin.get("Enabled") is True:
            plugin["Enabled"] = False
            disabled.append(name)
            changed = True

    if changed:
        if dry_run:
            print("[dry-run] Would disable plugins in .uproject:", sorted(disabled))
        else:
            UPROJECT.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
            print("[ok] Disabled editor-only plugins in .uproject:", sorted(disabled))
    else:
        print("[ok] No plugin state changes needed")

    if skipped_runtime:
        print("[info] Kept runtime/non-editor plugins enabled:", sorted(set(skipped_runtime)))
    if skipped_protected:
        print("[info] Kept protected plugins enabled:", sorted(set(skipped_protected)))
    if skipped_missing:
        print("[info] Candidates not found in engine index (no change):", sorted(set(skipped_missing)))


def install_vscode_files(dry_run: bool) -> None:
    settings_path = VSCODE_DIR / "settings.json"
    tasks_path = VSCODE_DIR / "tasks.json"

    settings_defaults = {
        "C_Cpp.intelliSenseEngine": "Default",
        "C_Cpp.intelliSenseEngineFallback": "Disabled",
        "files.exclude": {
            "**/Intermediate": True,
            "**/Saved": True,
            "**/Binaries": True,
            "**/DerivedDataCache": True,
            "**/.vs": True,
        },
        "search.exclude": {
            "**/DerivedDataCache/**": True,
            "**/Intermediate/**": True,
            "**/Saved/**": True,
            "**/Binaries/**": True,
        },
        "editor.semanticHighlighting.enabled": False,
        "editor.codeLens": False,
        "breadcrumbs.enabled": False,
    }

    build_task = {
        "label": "AdventureEditor Win64 Development Build",
        "type": "shell",
        "command": r"Engine\Build\BatchFiles\Build.bat",
        "args": [
            "AdventureEditor",
            "Win64",
            "Development",
            str(UPROJECT),
            "-waitmutex",
        ],
        "group": "build",
        "options": {"cwd": r"C:\Program Files\Epic Games\UE_5.7"},
        "problemMatcher": "$msCompile",
    }

    if not dry_run:
        VSCODE_DIR.mkdir(parents=True, exist_ok=True)

    # Merge settings with existing file.
    existing_settings = {}
    if settings_path.exists():
        try:
            existing_settings = json.loads(settings_path.read_text(encoding="utf-8"))
        except Exception:
            existing_settings = {}

    merged = dict(existing_settings)
    for k, v in settings_defaults.items():
        if isinstance(v, dict):
            current = merged.get(k, {})
            if not isinstance(current, dict):
                current = {}
            current.update(v)
            merged[k] = current
        else:
            merged[k] = v

    # Merge tasks file and avoid duplicate labels.
    existing_tasks = {"version": "2.0.0", "tasks": []}
    if tasks_path.exists():
        try:
            parsed = json.loads(tasks_path.read_text(encoding="utf-8"))
            if isinstance(parsed, dict):
                existing_tasks = parsed
        except Exception:
            pass

    tasks_list = existing_tasks.get("tasks", [])
    if not isinstance(tasks_list, list):
        tasks_list = []
    labels = {t.get("label") for t in tasks_list if isinstance(t, dict)}
    if build_task["label"] not in labels:
        tasks_list.append(build_task)
    existing_tasks["tasks"] = tasks_list
    existing_tasks["version"] = existing_tasks.get("version", "2.0.0")

    if dry_run:
        print("[dry-run] Would write .vscode/settings.json and merge .vscode/tasks.json")
        return

    settings_path.write_text(json.dumps(merged, indent=2) + "\n", encoding="utf-8")
    tasks_path.write_text(json.dumps(existing_tasks, indent=2) + "\n", encoding="utf-8")
    print("[ok] Installed/updated VS Code settings and tasks")


def install_git_hook(dry_run: bool) -> None:
    hook_path = GIT_HOOKS_DIR / "pre-commit"
    hook = """#!/usr/bin/env sh

echo \"Running Unreal pre-commit artifact check...\"

for path in $(git diff --cached --name-only --diff-filter=ACMR); do
  case \"$path\" in
    *DerivedDataCache*|*Intermediate*|*.vs/*|*Saved/*)
      echo \"ERROR: heavy build/cache artifact staged: $path\"
      exit 1
      ;;
  esac
done

echo \"Pre-commit check passed.\"
exit 0
"""

    if dry_run:
        print(f"[dry-run] Would install git hook: {hook_path}")
        return

    GIT_HOOKS_DIR.mkdir(parents=True, exist_ok=True)
    hook_path.write_text(hook, encoding="utf-8")
    mode = hook_path.stat().st_mode
    hook_path.chmod(mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)
    print("[ok] Installed git pre-commit hook")


def clear_ddc(skip_ddc: bool, dry_run: bool) -> None:
    ddc = PROJECT_ROOT / "DerivedDataCache"
    if skip_ddc:
        print("[info] Skipped DerivedDataCache clear (--skip-ddc)")
        return

    if dry_run:
        print(f"[dry-run] Would clear and recreate: {ddc}")
        return

    if ddc.exists():
        shutil.rmtree(ddc)
    ddc.mkdir(parents=True, exist_ok=True)
    print("[ok] Cleared local DerivedDataCache")
    print("[ok] Shader cache will rebuild automatically on next launch")


def _latest_unreal_log() -> Optional[Path]:
    if not LOGS_DIR.exists():
        return None
    logs = [p for p in LOGS_DIR.glob("SVGLND*.log") if p.is_file()]
    if not logs:
        return None

    # Prefer the file containing the most recent in-log timestamp, not filesystem mtime.
    # Some workflows can touch old logs without representing a new startup session.
    stamp_re = re.compile(r"\[(\d{4}\.\d{2}\.\d{2}-\d{2}\.\d{2}\.\d{2}):")
    startup_markers = (
        "Total Editor Startup Time",
        "(Engine Initialization) Total time",
    )

    def latest_stamp(path: Path) -> datetime:
        text = path.read_text(encoding="utf-8", errors="ignore")
        stamps: List[datetime] = []
        for match in stamp_re.finditer(text):
            raw = match.group(1)
            try:
                stamps.append(datetime.strptime(raw, "%Y.%m.%d-%H.%M.%S"))
            except ValueError:
                continue
        if stamps:
            return max(stamps)
        # Fallback to file timestamp for logs without bracketed lines.
        return datetime.fromtimestamp(path.stat().st_mtime)

    complete_logs: List[Path] = []
    for path in logs:
        text = path.read_text(encoding="utf-8", errors="ignore")
        if any(marker in text for marker in startup_markers):
            complete_logs.append(path)

    candidate_pool = complete_logs if complete_logs else logs
    return max(candidate_pool, key=latest_stamp)


def audit_latest_log() -> None:
    latest = _latest_unreal_log()
    if latest is None:
        print("[warn] No Unreal logs found under Saved/Logs")
        return

    text = latest.read_text(encoding="utf-8", errors="ignore")
    lines = text.splitlines()

    print(f"[ok] Auditing latest log: {latest}")

    editor_match = re.search(r"Total Editor Startup Time, took\s+([0-9.]+)", text)
    engine_match = re.search(r"\(Engine Initialization\) Total time:\s+([0-9.]+)\s+seconds", text)
    if editor_match:
        print(f"[info] Total Editor Startup Time: {editor_match.group(1)}s")
    if engine_match:
        print(f"[info] Engine Initialization Time: {engine_match.group(1)}s")
    if not editor_match and not engine_match:
        print("[warn] Startup timing markers not found in latest log")

    protected_to_check = ["AIAssistant", "MetaHumanCharacter", "MetaHumanCoreTech"]
    for name in protected_to_check:
        marker = f"LogPluginManager: Mounting Engine plugin {name}"
        found = any(marker in line for line in lines)
        if found:
            print(f"[ok] Protected plugin mounted: {name}")
        else:
            print(f"[warn] Protected plugin mount line not found: {name}")

    benign_patterns = [
        re.compile(r"Failed to load 'aqProf\\.dll'", re.IGNORECASE),
        re.compile(r"Failed to load 'VtuneApi\\.dll'", re.IGNORECASE),
        re.compile(r"Failed to load 'VtuneApi32e\\.dll'", re.IGNORECASE),
        re.compile(r"Failed to load 'WinPixGpuCapturer\\.dll'", re.IGNORECASE),
        re.compile(r"Failed to load 'Wintab32\\.dll'", re.IGNORECASE),
        re.compile(r"LogWindows: File '.*\\.dll' does not exist", re.IGNORECASE),
    ]
    actionable_patterns = [
        re.compile(r"LogUObjectGlobals: Warning: Failed to find object", re.IGNORECASE),
        re.compile(r"LogLinker: Warning: Unable to load", re.IGNORECASE),
        re.compile(r"LogPluginManager: Error", re.IGNORECASE),
        re.compile(r"LogModuleManager:.*(Warning|Error)", re.IGNORECASE),
        re.compile(r"Incompatible", re.IGNORECASE),
    ]

    benign_hits: List[str] = []
    actionable_hits: List[str] = []

    for line in lines:
        if any(p.search(line) for p in benign_patterns):
            benign_hits.append(line)
        elif any(p.search(line) for p in actionable_patterns):
            actionable_hits.append(line)

    if benign_hits:
        print(f"[info] Benign environment warnings: {len(benign_hits)}")

    if actionable_hits:
        print(f"[warn] Actionable warning/error candidates: {len(actionable_hits)}")
        for line in actionable_hits[:10]:
            print(f"[warn] {line}")

        if any("Orion_Proto_Retarget" in line for line in actionable_hits):
            print(
                "[info] Orion_Proto_Retarget warning is usually a stale content reference. "
                "Open the referencing asset/map and replace/remove deprecated 'Rig' class references."
            )
    else:
        print("[ok] No actionable warning/error candidates detected")


def main() -> None:
    parser = argparse.ArgumentParser(description="Safe Unreal startup optimization suite")
    parser.add_argument("--dry-run", action="store_true", help="Show actions without writing changes")
    parser.add_argument("--skip-ddc", action="store_true", help="Do not clear DerivedDataCache")
    parser.add_argument("--skip-audit", action="store_true", help="Do not audit latest Unreal log")
    args = parser.parse_args()

    print("================ UNREAL OPTIMIZATION SUITE ================")
    print(f"Project: {UPROJECT.name}")
    print(f"Mode: {'DRY RUN' if args.dry_run else 'APPLY'}")

    create_restore_point(dry_run=args.dry_run)
    apply_ini_updates(CONFIG_DIR / "DefaultEngine.ini", ENGINE_UPDATES, dry_run=args.dry_run)
    apply_ini_updates(CONFIG_DIR / "DefaultGame.ini", GAME_UPDATES, dry_run=args.dry_run)
    sanitize_gameplay_tags_ini(dry_run=args.dry_run)
    sanitize_editor_user_settings(dry_run=args.dry_run)
    optimize_plugins(dry_run=args.dry_run)
    install_vscode_files(dry_run=args.dry_run)
    install_git_hook(dry_run=args.dry_run)
    clear_ddc(skip_ddc=args.skip_ddc, dry_run=args.dry_run)
    if not args.skip_audit:
        if args.dry_run:
            print("[dry-run] Would audit latest Unreal log under Saved/Logs")
        else:
            audit_latest_log()

    print("================ OPTIMIZATION COMPLETE ====================")


if __name__ == "__main__":
    main()
