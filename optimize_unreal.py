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
import shutil
import stat
from datetime import datetime
from pathlib import Path
from typing import Dict, Iterable, List, Optional, Set, Tuple

PROJECT_ROOT = Path(__file__).resolve().parent
UPROJECT = next(PROJECT_ROOT.glob("*.uproject"), None)
if not UPROJECT:
    raise RuntimeError("No .uproject file found in this directory.")

CONFIG_DIR = PROJECT_ROOT / "Config"
VSCODE_DIR = PROJECT_ROOT / ".vscode"
GIT_HOOKS_DIR = PROJECT_ROOT / ".git" / "hooks"
RESTORE_ROOT = PROJECT_ROOT / "Automation" / "restore_points"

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
    print(f"✔ Restore point created: {backup_dir}")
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
        print(f"⚠ Skipped missing file: {file_path}")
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
        print(f"✔ No INI changes needed: {file_path.name}")
        return

    new_text = "".join("".join(lines) for _, lines in sections)
    if dry_run:
        print(f"[dry-run] Would update INI: {file_path}")
        return

    file_path.write_text(new_text, encoding="utf-8")
    print(f"✔ Updated INI: {file_path.name}")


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
        print("⚠ .uproject has no Plugins list; skipping plugin optimization")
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
            print("✔ Disabled editor-only plugins in .uproject:", sorted(disabled))
    else:
        print("✔ No plugin state changes needed")

    if skipped_runtime:
        print("ℹ Kept runtime/non-editor plugins enabled:", sorted(set(skipped_runtime)))
    if skipped_protected:
        print("ℹ Kept protected plugins enabled:", sorted(set(skipped_protected)))
    if skipped_missing:
        print("ℹ Candidates not found in engine index (no change):", sorted(set(skipped_missing)))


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
    print("✔ Installed/updated VS Code settings and tasks")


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
    print("✔ Installed git pre-commit hook")


def clear_ddc(skip_ddc: bool, dry_run: bool) -> None:
    ddc = PROJECT_ROOT / "DerivedDataCache"
    if skip_ddc:
        print("ℹ Skipped DerivedDataCache clear (--skip-ddc)")
        return

    if dry_run:
        print(f"[dry-run] Would clear and recreate: {ddc}")
        return

    if ddc.exists():
        shutil.rmtree(ddc)
    ddc.mkdir(parents=True, exist_ok=True)
    print("✔ Cleared local DerivedDataCache")
    print("✔ Shader cache will rebuild automatically on next launch")


def main() -> None:
    parser = argparse.ArgumentParser(description="Safe Unreal startup optimization suite")
    parser.add_argument("--dry-run", action="store_true", help="Show actions without writing changes")
    parser.add_argument("--skip-ddc", action="store_true", help="Do not clear DerivedDataCache")
    args = parser.parse_args()

    print("================ UNREAL OPTIMIZATION SUITE ================")
    print(f"Project: {UPROJECT.name}")
    print(f"Mode: {'DRY RUN' if args.dry_run else 'APPLY'}")

    create_restore_point(dry_run=args.dry_run)
    apply_ini_updates(CONFIG_DIR / "DefaultEngine.ini", ENGINE_UPDATES, dry_run=args.dry_run)
    apply_ini_updates(CONFIG_DIR / "DefaultGame.ini", GAME_UPDATES, dry_run=args.dry_run)
    optimize_plugins(dry_run=args.dry_run)
    install_vscode_files(dry_run=args.dry_run)
    install_git_hook(dry_run=args.dry_run)
    clear_ddc(skip_ddc=args.skip_ddc, dry_run=args.dry_run)

    print("================ OPTIMIZATION COMPLETE ====================")


if __name__ == "__main__":
    main()
