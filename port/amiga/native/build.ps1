# Build ComixZoneNative (bebbo gcc w Dockerze, build.sh); -Clean = od zera.
param([switch]$Clean)
$ErrorActionPreference = "Continue"
$ROOT = (Resolve-Path "$PSScriptRoot\..\..\..").Path
$IMG = "amigadev/crosstools:m68k-amigaos-gcc10"
$arg = if ($Clean) { "clean" } else { "" }
& docker run --rm -v "${ROOT}:/w" -w /w $IMG bash /w/port/amiga/native/build.sh $arg 2>&1 | ForEach-Object { "$_" }
if ($LASTEXITCODE -ne 0) { Write-Host "BLAD builda"; exit 1 }
Write-Host ("ComixZoneNative: " + (Get-Item "$ROOT\port\amiga\native\build\ComixZoneNative").Length + " B")
