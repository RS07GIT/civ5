<#
.SYNOPSIS
    One-command build for the entire Civ5TurboNet project:
      1. Runs Rust unit & integration tests (civ5-protocol, civ5-relay, civ5-cli)
      2. Builds 32-bit x86 `version.dll` proxy + PDB (`i686-pc-windows-msvc`)
      3. Builds 64-bit `civ5-relay.exe` and `civ5-cli.exe` (`x86_64-pc-windows-gnu`)
      4. Builds optimized 32-bit `CvGameCore_Expansion2.dll` + PDB using VC9 (`v90`)
      5. Stages all release artifacts into `dist/`
#>
[CmdletBinding()]
param(
    [switch]$SkipGameCore,
    [switch]$CleanGameCore,
    [switch]$SkipTests
)

$ErrorActionPreference = "Stop"
$RepoRoot = (Resolve-Path "$PSScriptRoot\..").Path
$DistDir  = Join-Path $RepoRoot "dist"
New-Item -ItemType Directory -Force -Path $DistDir | Out-Null

Push-Location $RepoRoot
try {
    if (-not $SkipTests) {
        Write-Host "`n[build-all] Running Rust unit & integration tests..." -ForegroundColor Cyan
        & cargo +stable-x86_64-pc-windows-gnu test --target x86_64-pc-windows-gnu -p civ5-protocol -p civ5-relay -p civ5-cli
        if ($LASTEXITCODE -ne 0) { throw "Cargo tests failed (exit $LASTEXITCODE)" }
    }

    # Ensure VC9 toolchain is present (used for GameCore DLL + dbghelp.lib)
    & powershell -ExecutionPolicy Bypass -File "$RepoRoot\gamecore\scripts\setup-vc9.ps1"

    # Locate MSVC 2022 x86 linker
    $vsBase = "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC"
    $msvcVer = (Get-ChildItem $vsBase -Directory | Sort-Object Name -Descending | Select-Object -First 1).Name
    $vsLink = Join-Path $vsBase "$msvcVer\bin\Hostx64\x86\link.exe"
    $vsLib  = Join-Path $vsBase "$msvcVer\lib\x86"
    $umLib  = Join-Path $RepoRoot ".toolchains\win10sdk\sdk\lib\um\x86"
    $ucrtLib = Join-Path $RepoRoot ".toolchains\win10sdk\sdk\lib\ucrt\x86"
    $vc9SdkLib = Join-Path $RepoRoot ".toolchains\vc9\Microsoft\Visual C++ for Python\9.0\WinSDK\Lib"

    Write-Host "`n[build-all] Building 32-bit x86 msimg32.dll proxy..." -ForegroundColor Cyan
    $env:CARGO_TARGET_I686_PC_WINDOWS_MSVC_LINKER = $vsLink
    $env:LIB = "$vsLib;$umLib;$ucrtLib;$vc9SdkLib"
    & cargo +stable-x86_64-pc-windows-gnu build --release --target i686-pc-windows-msvc -p civ5-proxy
    if ($LASTEXITCODE -ne 0) { throw "civ5-proxy build failed (exit $LASTEXITCODE)" }

    Write-Host "`n[build-all] Building 64-bit civ5-relay.exe and civ5-cli.exe..." -ForegroundColor Cyan
    & cargo +stable-x86_64-pc-windows-gnu build --release --target x86_64-pc-windows-gnu -p civ5-relay -p civ5-cli
    if ($LASTEXITCODE -ne 0) { throw "civ5-relay / civ5-cli build failed (exit $LASTEXITCODE)" }

    Remove-Item "$DistDir\version.dll","$DistDir\version.pdb" -ErrorAction SilentlyContinue
    Copy-Item "$RepoRoot\target\i686-pc-windows-msvc\release\msimg32.dll" "$DistDir\msimg32.dll" -Force
    if (Test-Path "$RepoRoot\target\i686-pc-windows-msvc\release\msimg32.pdb") {
        Copy-Item "$RepoRoot\target\i686-pc-windows-msvc\release\msimg32.pdb" "$DistDir\msimg32.pdb" -Force
    }
    try {
        Copy-Item "$RepoRoot\target\x86_64-pc-windows-gnu\release\civ5-relay.exe" "$DistDir\civ5-relay.exe" -Force
    } catch {
        Write-Warning "[build-all] Could not overwrite dist\civ5-relay.exe (currently running); fresh binary is at target\x86_64-pc-windows-gnu\release\civ5-relay.exe"
    }
    Copy-Item "$RepoRoot\target\x86_64-pc-windows-gnu\release\civ5-cli.exe" "$DistDir\civ5-cli.exe" -Force
    Copy-Item "$RepoRoot\civ5-turbonet.example.toml" "$DistDir\civ5-turbonet.example.toml" -Force
    $earthMap = Join-Path $RepoRoot "assets\maps\Earth_Giant_2x_TurboNet.Civ5Map"
    if (Test-Path $earthMap) {
        Copy-Item $earthMap "$DistDir\Earth_Giant_2x_TurboNet.Civ5Map" -Force
    }
    $uiSrc = Join-Path $RepoRoot "assets\ui"
    if (Test-Path $uiSrc) {
        $uiDst = Join-Path $DistDir "ui"
        if (Test-Path $uiDst) { Remove-Item -Recurse -Force $uiDst }
        Copy-Item -Recurse -Force $uiSrc $uiDst
    }

    if (-not $SkipGameCore) {
        Write-Host "`n[build-all] Building optimized CvGameCore_Expansion2.dll (VC9)..." -ForegroundColor Cyan
        $gcArgs = @("-ExecutionPolicy", "Bypass", "-File", "$RepoRoot\gamecore\scripts\build-gamecore.ps1")
        if ($CleanGameCore) { $gcArgs += "-Clean" }
        & powershell @gcArgs
        if ($LASTEXITCODE -ne 0) { throw "GameCore build failed (exit $LASTEXITCODE)" }
    }

    Write-Host "`n[build-all] Build complete! Artifacts in dist/:" -ForegroundColor Green
    Get-ChildItem $DistDir | ForEach-Object { "  {0,-32} {1,12:N0} bytes" -f $_.Name, $_.Length }
} finally {
    Pop-Location
}
