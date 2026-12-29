<#
.SYNOPSIS
    Launch Realmz 1.2.2 under the modified Systemless oracle for runtime tracing
    and behavioral verification against rebuilt binaries.

.DESCRIPTION
    Phase 5 oracle wrapper. Point -SystemlessExe at your headless/oracle build
    of Systemless (or set $env:SYSTEMLESS_ORACLE_EXE). Defaults to inspecting
    F:\NewCenturions\TheNewCenturions for available oracle binaries.
#>
[CmdletBinding()]
param(
    [string]$SystemlessExe = $env:SYSTEMLESS_ORACLE_EXE,
    [string]$AppDir = "",
    [string]$TraceOut = "",
    [string[]]$ExtraArgs = @()
)

$ErrorActionPreference = "Stop"
if (-not $AppDir) { $AppDir = Join-Path $PSScriptRoot "..\Ref\Realmz 1.2.2" }
if (-not $TraceOut) { $TraceOut = Join-Path $PSScriptRoot "..\build\oracle_trace.jsonl" }
$AppDir = (Resolve-Path $AppDir).Path

if (-not $SystemlessExe) {
    $candidates = @(
        "F:\NewCenturions\TheNewCenturions\centurions-tools.exe",
        "F:\NewCenturions\TheNewCenturions\The New Centurions.exe"
    )
    foreach ($c in $candidates) {
        if (Test-Path $c) {
            Write-Host "Found packaged Systemless binary at: $c"
            Write-Host "Note: Pass -SystemlessExe <path-to-systemless-headless.exe> (or set `$env:SYSTEMLESS_ORACLE_EXE) to run Realmz 1.2.2 under your modified Systemless oracle."
            exit 0
        }
    }
    throw "Systemless oracle binary not configured. Set `$env:SYSTEMLESS_ORACLE_EXE or pass -SystemlessExe."
}

if (-not (Test-Path $SystemlessExe)) {
    throw "Systemless executable not found: $SystemlessExe"
}

New-Item -ItemType Directory -Path (Split-Path -Parent $TraceOut) -Force | Out-Null
Write-Host "Running Systemless oracle: $SystemlessExe"
Write-Host "  Target app dir : $AppDir"
Write-Host "  Trace output   : $TraceOut"
& $SystemlessExe $AppDir @ExtraArgs
exit $LASTEXITCODE
