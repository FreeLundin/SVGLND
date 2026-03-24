#!/usr/bin/env bash
# bootstrap script for Unix-like shells
# usage: ./scripts/bootstrap.sh

set -euo pipefail

echo "=== SVGLND Workspace Bootstrap ==="

root="$(dirname "${BASH_SOURCE[0]}")/.."
cd "$root"

venv_path="AI/mcp/.venv"

if [[ ! -d "$venv_path" ]]; then
    echo "creating Python virtual environment..."
    python -m venv "$venv_path"
else
    echo "Python virtual environment already exists."
fi

source "$venv_path/bin/activate" || echo "failed to activate venv"

req_file="AI/mcp/requirements.txt"
if [[ -f "$req_file" ]]; then
    echo "installing Python requirements..."
    pip install -r "$req_file"
else
    echo "no Python requirements file found."
fi

uproject="$root/SVGLND.uproject"
if [[ -f "$uproject" ]]; then
    generator="../UE5/Engine/Build/BatchFiles/GenerateProjectFiles.sh"
    if [[ -f "$generator" ]]; then
        echo "generating Unreal project files..."
        "$generator" -project="$uproject" -game -engine
    else
        echo "warning: could not locate GenerateProjectFiles.sh" >&2
    fi
else
    echo "warning: cannot find SVGLND.uproject" >&2
fi

echo
 echo "Bootstrap complete.  Remember to install any git hooks."
