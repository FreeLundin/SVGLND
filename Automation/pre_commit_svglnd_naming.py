"""Pre-commit naming enforcement for legacy project identifiers."""

import re
import subprocess
import sys


BAD = []
pattern = re.compile(r"\b(Adventure[A-Za-z0-9_]*)\b")
EXEMPT_PATHS = {"Automation/pre_commit_svglnd_naming.py"}

diff = subprocess.check_output(
    ["git", "diff", "--cached", "--diff-filter=AMR", "--name-only"],
    text=True,
).splitlines()

for path in diff:
    if path in EXEMPT_PATHS:
        continue

    if not path.endswith((".h", ".cpp", ".py", ".md")):
        continue

    content = subprocess.check_output(
        ["git", "show", f":{path}"],
        text=True,
        errors="ignore",
    )
    for match in pattern.findall(content):
        BAD.append(f"{path}: {match}")

if BAD:
    print("SVGLND naming violation:")
    for violation in BAD:
        print(" -", violation)
    sys.exit(1)

print("SVGLND naming check passed")