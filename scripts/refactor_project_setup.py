#!/usr/bin/env python3
"""Refactors project setup values and enforces naming conventions in SVGLND."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parent.parent
GAME_INI = ROOT / "Config" / "DefaultGame.ini"
DOC_PATH = ROOT / "Documentation" / "AIIntegrationGuide.md"


def normalize_project_naming():
    """Replace legacy / disallowed project names in text files."""
    if not DOC_PATH.exists():
        raise FileNotFoundError(DOC_PATH)
    content = DOC_PATH.read_text(encoding="utf-8")
    corrected = re.sub(r"\bAdventure\b", "SVGLND", content)
    DOC_PATH.write_text(corrected, encoding="utf-8")
    print(f"Updated project naming in {DOC_PATH}")


def ensure_gameplay_tag():
    """Add required gameplay tag to DefaultGame.ini if missing."""
    if not GAME_INI.exists():
        raise FileNotFoundError(GAME_INI)

    text = GAME_INI.read_text(encoding="utf-8")
    section_match = re.search(r"(?m)^\[GameplayTags\]", text)
    if "Interaction.ActorState.CantKick" in text:
        print("Gameplay tag already present")
        return

    if section_match:
        insert_pos = section_match.end()
        text = text[:insert_pos] + "\n+GameplayTag=\"Interaction.ActorState.CantKick\"\n" + text[insert_pos:]
    else:
        if not text.endswith("\n"):
            text += "\n"
        text += "[GameplayTags]\n+GameplayTag=\"Interaction.ActorState.CantKick\"\n"

    GAME_INI.write_text(text, encoding="utf-8")
    print(f"Updated gameplay tags in {GAME_INI}")


if __name__ == "__main__":
    normalize_project_naming()
    ensure_gameplay_tag()
    print("Done refactor operations.")
