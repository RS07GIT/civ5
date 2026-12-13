<#
.SYNOPSIS
    Reproducibly downloads, verifies (Microsoft Authenticode), and extracts the
    VC9 (Visual C++ 2008 / v90) compiler + Windows SDK 7.0 into .toolchains\vc9
    completely in user-space (no Administrator privileges required).
#>
[CmdletBinding()]
param(
    [string]$ToolchainRoot = "",
    [switch]$Force
)

$ErrorActionPreference = "Stop"

if (-not $ToolchainRoot) {
    $ToolchainRoot = Join-Path (Resolve-Path "$PSScriptRoot\..\..").Path ".toolchains"
}

$extractDir = Join-Path $ToolchainRoot "vc9"
$vc9Base    = Join-Path $extractDir "Microsoft\Visual C++ for Python\9.0"
$clPath     = Join-Path $vc9Base "VC\bin\cl.exe"

if (-not $Force -and (Test-Path $clPath)) {
    Write-Host "[setup-vc9] VC9 toolchain already present at $vc9Base" -ForegroundColor Green
    return
}

New-Item -ItemType Directory -Force -Path $ToolchainRoot | Out-Null
$msiPath = Join-Path $ToolchainRoot "VCForPython27.msi"
$urls = @(
    "https://github.com/ExaTrack/COM_IExaDemo/releases/download/VCForPython27-publish/VCForPython27.msi",
    "https://web.archive.org/web/20210106040224/https://download.microsoft.com/download/7/9/6/796EF2E4-801B-4FC4-AB28-B59FBF6D907B/VCForPython27.msi"
)

if (-not (Test-Path $msiPath) -or $Force) {
    $downloaded = $false
    foreach ($url in $urls) {
        Write-Host "[setup-vc9] Downloading VCForPython27.msi from $url ..."
        & curl.exe -L --fail --retry 2 --max-time 180 -o $msiPath $url
        if ($LASTEXITCODE -eq 0 -and (Test-Path $msiPath) -and (Get-Item $msiPath).Length -gt 80000000) {
            $downloaded = $true
            break
        }
    }
    if (-not $downloaded) { throw "Failed to download VCForPython27.msi from all mirrors." }
}

Write-Host "[setup-vc9] Verifying Microsoft Authenticode signature..."
$sig = Get-AuthenticodeSignature $msiPath
if ($sig.Status -ne "Valid" -or $sig.SignerCertificate.Subject -notmatch "Microsoft Corporation") {
    throw "Authenticode signature check failed: Status=$($sig.Status), Subject=$($sig.SignerCertificate.Subject)"
}

Write-Host "[setup-vc9] Extracting MSI in user-space via msiexec /a ..."
if (Test-Path $extractDir) { Remove-Item -Recurse -Force $extractDir }
New-Item -ItemType Directory -Force -Path $extractDir | Out-Null
$proc = Start-Process msiexec.exe -ArgumentList "/a `"$msiPath`" /qn TARGETDIR=`"$extractDir`"" -Wait -PassThru
if ($proc.ExitCode -ne 0) { throw "msiexec /a failed with exit code $($proc.ExitCode)" }
if (-not (Test-Path $clPath)) { throw "Extraction succeeded but cl.exe was not found at $clPath" }

Write-Host "[setup-vc9] VC9 toolchain ready at: $vc9Base" -ForegroundColor Green
