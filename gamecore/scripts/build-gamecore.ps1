<#
.SYNOPSIS
    Builds the optimized Civ5TurboNet `CvGameCore_Expansion2.dll` + `.pdb` using
    Microsoft VC9 (v90, cl.exe 15.00.30729.01) for 100% ABI compatibility with CivilizationV_DX11.exe.
#>
[CmdletBinding()]
param(
    [string]$SdkSourceDir = "C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization V SDK\CvGameCoreSource",
    [switch]$Clean
)

$ErrorActionPreference = "Stop"
$RepoRoot   = (Resolve-Path "$PSScriptRoot\..\..").Path
$Vc9Base    = Join-Path $RepoRoot ".toolchains\vc9\Microsoft\Visual C++ for Python\9.0"
$ClExe      = Join-Path $Vc9Base "VC\bin\cl.exe"
$LinkExe    = Join-Path $Vc9Base "VC\bin\link.exe"
$WorkDir    = Join-Path $RepoRoot "gamecore\work"
$BuildDir   = Join-Path $RepoRoot "gamecore\build"
$OverlayDir = Join-Path $RepoRoot "gamecore\overlays"
$DistDir    = Join-Path $RepoRoot "dist"

if (-not (Test-Path $ClExe)) {
    & "$PSScriptRoot\setup-vc9.ps1"
}
if (-not (Test-Path $SdkSourceDir)) {
    throw "Civ 5 SDK CvGameCoreSource not found at: $SdkSourceDir"
}

if ($Clean -and (Test-Path $WorkDir))  { Remove-Item -Recurse -Force $WorkDir }
if ($Clean -and (Test-Path $BuildDir)) { Remove-Item -Recurse -Force $BuildDir }

if (-not (Test-Path (Join-Path $WorkDir "CvGameCoreDLL_Expansion2\CvGameCoreDLL.def"))) {
    Write-Host "[gamecore] Staging Firaxis CvGameCoreSource into gamecore/work..." -ForegroundColor Cyan
    New-Item -ItemType Directory -Force -Path $WorkDir | Out-Null
    foreach ($sub in @(
        "CvGameCoreDLL_Expansion2",
        "CvGameCoreDLLUtil",
        "CvGameDatabase",
        "CvLocalization",
        "CvWorldBuilderMap",
        "FirePlace",
        "ThirdPartyLibs"
    )) {
        $src = Join-Path $SdkSourceDir $sub
        $dst = Join-Path $WorkDir $sub
        if (Test-Path $src) {
            Copy-Item -Path $src -Destination $dst -Recurse -Force
        }
    }
}

# Overlay our optimized & instrumented C++ source files
$Exp2Dir = Join-Path $WorkDir "CvGameCoreDLL_Expansion2"
$UtilIncDir = Join-Path $WorkDir "CvGameCoreDLLUtil\include"
$PchNeedsRebuild = $false
$PchPath = Join-Path $BuildDir "CvGameCoreDLLPCH.pch"
$PchTime = if (Test-Path $PchPath) { (Get-Item $PchPath).LastWriteTimeUtc } else { [DateTime]::MinValue }

Write-Host "[gamecore] Applying Civ5TurboNet C++ overlays..." -ForegroundColor Cyan
Get-ChildItem -Path $OverlayDir -File | ForEach-Object {
    $dst = Join-Path $Exp2Dir $_.Name
    Copy-Item -Path $_.FullName -Destination $dst -Force
    Write-Host "  overlay -> $($_.Name)"
    if ($_.Extension -ieq ".h" -and $_.LastWriteTimeUtc -gt $PchTime) {
        $PchNeedsRebuild = $true
    }
}
$UtilOverlayDir = Join-Path $OverlayDir "util"
if (Test-Path $UtilOverlayDir) {
    Get-ChildItem -Path $UtilOverlayDir -File | ForEach-Object {
        $dst = Join-Path $UtilIncDir $_.Name
        Copy-Item -Path $_.FullName -Destination $dst -Force
        Write-Host "  overlay(util) -> $($_.Name)"
        if ($_.Extension -ieq ".h" -and $_.LastWriteTimeUtc -gt $PchTime) {
            $PchNeedsRebuild = $true
        }
    }
}

New-Item -ItemType Directory -Force -Path $BuildDir | Out-Null
New-Item -ItemType Directory -Force -Path $DistDir  | Out-Null

# Configure VC9 environment
$env:PATH    = "$Vc9Base\VC\bin;$Vc9Base\WinSDK\Bin;$env:PATH"
$env:INCLUDE = "$Vc9Base\VC\include;$Vc9Base\WinSDK\Include"
$env:LIB     = "$Vc9Base\VC\lib;$Vc9Base\WinSDK\Lib"

$Includes = @(
    "/I`"$Exp2Dir`"",
    "/I`"$WorkDir\CvWorldBuilderMap\include`"",
    "/I`"$WorkDir\CvGameCoreDLLUtil\include`"",
    "/I`"$WorkDir\CvLocalization\include`"",
    "/I`"$WorkDir\CvGameDatabase\include`"",
    "/I`"$WorkDir\FirePlace\include`"",
    "/I`"$WorkDir\FirePlace\include\FireWorks`"",
    "/I`"$WorkDir\ThirdPartyLibs\Lua51\include`""
)

$Defines = @(
    "/DFXS_IS_DLL",
    "/DWIN32",
    "/DNDEBUG",
    "/D_WINDOWS",
    "/D_USRDLL",
    "/DCVGAMECOREDLL_EXPORTS",
    "/DFINAL_RELEASE",
    "/D_CRT_SECURE_NO_WARNINGS",
    "/DTURBONET_ENABLED"
)

$CommonFlags = @(
    "/nologo",
    "/c",
    "/O2", "/Ob2", "/Oi", "/Ot", "/Oy",
    "/MD",
    "/GS-",
    "/Gy",
    "/fp:strict",
    "/EHsc",
    "/W3",
    "/Z7",
    "/Fp`"$PchPath`""
) + $Includes + $Defines

# 1. Build Precompiled Header (_precompile.cpp)
$precompileObj = Join-Path $BuildDir "_precompile.obj"
if (-not (Test-Path $PchPath) -or $Clean -or $PchNeedsRebuild) {
    Write-Host "[gamecore] Compiling precompiled header (_precompile.cpp)..." -ForegroundColor Cyan
    $pchRsp = Join-Path $BuildDir "pch.rsp"
    $pchLines = $CommonFlags + @("/YcCvGameCoreDLLPCH.h", "/Fo`"$precompileObj`"", "`"$Exp2Dir\_precompile.cpp`"")
    [IO.File]::WriteAllLines($pchRsp, $pchLines)
    & $ClExe "@$pchRsp"
    if ($LASTEXITCODE -ne 0) { throw "PCH compilation failed with exit code $LASTEXITCODE" }
}

# 2. Gather all C++ translation units from .vcxproj + TurboNetBridge.cpp
[xml]$proj = Get-Content (Join-Path $Exp2Dir "CvGameCoreDLL_Expansion2.vs2013.vcxproj")
$cppList = @()
foreach ($node in $proj.Project.ItemGroup.ClCompile) {
    if ($node.Include -and $node.Include -ne "_precompile.cpp") {
        $full = Join-Path $Exp2Dir $node.Include
        if (Test-Path $full) { $cppList += $full }
    }
}
$bridgeCpp = Join-Path $Exp2Dir "TurboNetBridge.cpp"
if ($cppList -notcontains $bridgeCpp) { $cppList += $bridgeCpp }

Write-Host "[gamecore] Compiling $($cppList.Count) translation units with VC9 /MP..." -ForegroundColor Cyan
$sw = [System.Diagnostics.Stopwatch]::StartNew()

# Batch compile into BuildDir (use response file to avoid 32KB command line limit)
# Note: Lua\*.cpp share base names? Check uniqueness; they are all unique (CvLua*.cpp).
$rspFile = Join-Path $BuildDir "compile.rsp"
$rspLines = @()
$rspLines += ($CommonFlags -join " ")
$rspLines += "/MP"
$rspLines += "/YuCvGameCoreDLLPCH.h"
$rspLines += "/Fo`"$BuildDir\\`""
foreach ($f in $cppList) {
    $rspLines += "`"$f`""
}
[IO.File]::WriteAllLines($rspFile, $rspLines)

& $ClExe "@$rspFile"
if ($LASTEXITCODE -ne 0) { throw "C++ compilation failed with exit code $LASTEXITCODE" }
Write-Host "[gamecore] Compiled $($cppList.Count) files in $([Math]::Round($sw.Elapsed.TotalSeconds, 1))s" -ForegroundColor Green

# 3. Compile VC9 SxS CRT manifest resource (#2 = ISOLATIONAWARE / DLL RT_MANIFEST) via rc.exe
#    (Avoids SDK 7.0 mt.exe crash on Windows 11 while ensuring MSVCR90.dll/MSVCP90.dll activate cleanly!)
$RcExe = Join-Path $Vc9Base "WinSDK\Bin\rc.exe"
$sxsManifest = Join-Path $BuildDir "vc9_sxs.manifest"
$sxsRc       = Join-Path $BuildDir "vc9_sxs.rc"
$sxsRes      = Join-Path $BuildDir "vc9_sxs.res"
@"
<?xml version='1.0' encoding='UTF-8' standalone='yes'?>
<assembly xmlns='urn:schemas-microsoft-com:asm.v1' manifestVersion='1.0'>
  <dependency>
    <dependentAssembly>
      <assemblyIdentity type='win32' name='Microsoft.VC90.CRT' version='9.0.21022.8' processorArchitecture='x86' publicKeyToken='1fc8b3b9a1e18e3b' />
    </dependentAssembly>
  </dependency>
</assembly>
"@ | Set-Content -Path $sxsManifest -Encoding ASCII
"2 24 `"$($sxsManifest.Replace('\','\\'))`"" | Set-Content -Path $sxsRc -Encoding ASCII
& $RcExe /nologo /fo $sxsRes $sxsRc
if ($LASTEXITCODE -ne 0) { throw "rc.exe manifest compilation failed with exit code $LASTEXITCODE" }

# 4. Link CvGameCore_Expansion2.dll
Write-Host "[gamecore] Linking dist\CvGameCore_Expansion2.dll..." -ForegroundColor Cyan
$outDll = Join-Path $DistDir "CvGameCore_Expansion2.dll"
$outPdb = Join-Path $DistDir "CvGameCore_Expansion2.pdb"
$linkRsp = Join-Path $BuildDir "link.rsp"

$objs = Get-ChildItem -Path $BuildDir -Filter "*.obj" | ForEach-Object { "`"$($_.FullName)`"" }
$linkLines = @(
    "/NOLOGO",
    "/DLL",
    "/MANIFEST:NO",
    "/SUBSYSTEM:WINDOWS",
    "/MACHINE:X86",
    "/LARGEADDRESSAWARE",
    "/OPT:REF",
    "/OPT:ICF",
    "/DYNAMICBASE:NO",
    "/DEBUG",
    "/DEF:`"$Exp2Dir\CvGameCoreDLL.def`"",
    "/PDB:`"$outPdb`"",
    "/OUT:`"$outDll`"",
    "/LIBPATH:`"$WorkDir\CvWorldBuilderMap\lib`"",
    "/LIBPATH:`"$WorkDir\CvGameCoreDLLUtil\lib`"",
    "/LIBPATH:`"$WorkDir\CvLocalization\lib`"",
    "/LIBPATH:`"$WorkDir\CvGameDatabase\lib`"",
    "/LIBPATH:`"$WorkDir\FirePlace\lib`"",
    "/LIBPATH:`"$WorkDir\ThirdPartyLibs\Lua51\lib`"",
    "CvWorldBuilderMapWin32.lib",
    "CvGameCoreDLLUtilWin32.lib",
    "CvLocalizationWin32.lib",
    "CvGameDatabaseWin32.lib",
    "FireWorksWin32.lib",
    "FLuaWin32.lib",
    "lua51_Win32.lib",
    "winmm.lib",
    "kernel32.lib",
    "user32.lib",
    "gdi32.lib",
    "advapi32.lib",
    "ole32.lib",
    "psapi.lib",
    "dbghelp.lib",
    "`"$sxsRes`""
) + $objs
[IO.File]::WriteAllLines($linkRsp, $linkLines)

& $LinkExe "@$linkRsp"
if ($LASTEXITCODE -ne 0) { throw "Linking failed with exit code $LASTEXITCODE" }

$size = (Get-Item $outDll).Length
Write-Host "[gamecore] SUCCESS: $outDll ($size bytes) + PDB in $([Math]::Round($sw.Elapsed.TotalSeconds, 1))s" -ForegroundColor Green
