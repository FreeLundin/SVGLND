<#
PowerShell bootstrap script for the SVGLND workspace.

Usage: Run this from the workspace root (where the .uproject lives):
    & .\scripts\bootstrap.ps1

What it does:
  * ensures the Python virtual environment in AI/mcp exists
  * installs Python dependencies if requirements.txt is present
  * generates Unreal project files via GenerateProjectFiles.bat
  * reminds you to install pre-commit hooks
#>

param()

Write-Host "=== SVGLND Workspace Bootstrap ===" -ForegroundColor Cyan

$root = Split-Path -Parent $MyInvocation.MyCommand.Definition
Set-Location $root

# Python environment
$venvPath = Join-Path "AI/mcp" ".venv"
if (-Not (Test-Path $venvPath)) {
    Write-Host "Creating Python virtual environment..."
    python -m venv $venvPath
} else {
    Write-Host "Python virtual environment already exists."
}

$activate = Join-Path $venvPath "Scripts/Activate.ps1"
if (Test-Path $activate) {
    Write-Host "Activating virtualenv..."
    & $activate
} else {
    Write-Warning "Could not find activate script at $activate"
}

$reqFile = "AI/mcp/requirements.txt"
if (Test-Path $reqFile) {
    Write-Host "Installing Python requirements..."
    python -m pip install -r $reqFile
} else {
    Write-Host "No Python requirements file found."
}

# Unreal project
$uproject = Join-Path $root "SVGLND.uproject"
if (Test-Path $uproject) {
    $generator = "..\UE5\Engine\Build\BatchFiles\GenerateProjectFiles.bat"
    if (Test-Path $generator) {
        Write-Host "Generating Unreal project files..."
        & $generator -project="$uproject" -game -engine
    } else {
        Write-Warning "Could not locate GenerateProjectFiles.bat; ensure UE5 is available."
    }
} else {
    Write-Warning "Cannot find SVGLND.uproject in workspace root."
}

Write-Host "
Bootstrap complete.  
Run 'git config core.hooksPath .githooks' or similar to install commit hooks if needed." -ForegroundColor Green
