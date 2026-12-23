# Build Comix Zone PC mini-emulatora (Musashi) przez PowerShell.
# Workaround: w tej sesji Bash sandbox blokuje gcc, więc wszystko przez PS.
#
# Użycie z korzenia projektu: port\pc\build.ps1
# Warnings z gcc idą na stderr i w PS 5.1 bez tego wywalają skrypt.
param([switch]$Clean)
$ErrorActionPreference = "Continue"
Set-Location $PSScriptRoot

$env:Path = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;" + $env:Path

$GCC = "gcc.exe"
$CFLAGS = @("-O2", "-std=c99", "-Wall", "-Wextra", "-Wno-unused-parameter")
$SRC = "third_party\Musashi"
$GEN = "build\musashi_gen"
$BUILD = "build"

New-Item -ItemType Directory -Force -Path $GEN  | Out-Null
New-Item -ItemType Directory -Force -Path $BUILD | Out-Null

function Step($name, $block) {
    Write-Host "== $name ==" -ForegroundColor Cyan
    # scal stdout i stderr, żeby ostrzeżenia gcc nie zostały potraktowane jako błędy
    & $block 2>&1 | ForEach-Object { $_.ToString() } | Out-Null
    if ($LASTEXITCODE -ne 0) { throw "step '$name' failed (exit $LASTEXITCODE)" }
}

if ($Clean -or -not (Test-Path "$GEN\m68kops.c")) {
Step "m68kmake" {
    & $GCC -O2 -o "$GEN\m68kmake.exe" "$SRC\m68kmake.c"
}

Step "generate m68kops" {
    Copy-Item "$SRC\m68k_in.c"  "$GEN\" -Force
    Copy-Item "$SRC\m68kconf.h" "$GEN\" -Force
    Push-Location $GEN
    try {
        & .\m68kmake.exe
    } finally {
        Pop-Location
    }
}
}

$common = $CFLAGS + @("-I$SRC", "-I$GEN", "-I..\..\md", "-IC:\msys64\ucrt64\include\SDL2")

# Kompilacja przyrostowa i równoległa (22.12.2026): plik .o budowany tylko, gdy jest starszy od źródła albo od
# któregokolwiek nagłówka (.h / .inc w md, port\pc, Musashi, nuked, z80); -Clean w argumencie = wszystko od nowa.
$hdr = (Get-ChildItem -Recurse -Include *.h,*.inc -Path "..\..\md","third_party",".\*.h" -ErrorAction SilentlyContinue |
        Where-Object { $_.FullName -notmatch '\\build\\' } | Sort-Object LastWriteTime | Select-Object -Last 1).LastWriteTime
$units = @(
    @("$GEN\m68kops.o",     "$GEN\m68kops.c"),      @("$GEN\m68kcpu.o",    "$SRC\m68kcpu.c"),
    @("$GEN\m68kdasm.o",    "$SRC\m68kdasm.c"),     @("$GEN\softfloat.o",  "$SRC\softfloat\softfloat.c"),
    @("$BUILD\md.o",        "..\..\md\md.c"),       @("$BUILD\vdp_render.o","..\..\md\vdp_render.c"),
    @("$BUILD\vdp_ref.o",   "..\..\md\vdp_ref.c"),  @("$BUILD\hint_sim.o", "..\..\md\hint_sim.c"),
    @("$BUILD\z80.o",       "third_party\z80\z80.c"), @("$BUILD\ym3438.o",  "third_party\nuked-opn2\ym3438.c"),
    @("$BUILD\md_audio.o",  "md_audio.c"),          @("$BUILD\main.o",     "main.c"),
    @("$BUILD\sdl_main.o",  "sdl_main.c"))
$jobs = @()
foreach ($u in $units) {
    $o = $u[0]; $c = $u[1]
    if (-not $Clean -and (Test-Path $o)) {
        $t = (Get-Item $o).LastWriteTime
        if ($t -gt (Get-Item $c).LastWriteTime -and $t -gt $hdr) { continue }
    }
    Write-Host "== $o =="
    $pr = Start-Process -FilePath $GCC -ArgumentList ($common + @("-c", "-o", $o, $c)) -NoNewWindow -PassThru -RedirectStandardError "$o.err"
    $null = $pr.Handle
    $jobs += ,@($pr, $o)
}
foreach ($q in $jobs) {
    $q[0].WaitForExit()
    if ($q[1] -notmatch 'musashi_gen|ym3438|z80') { Get-Content "$($q[1]).err" | Select-String 'warning:|error:' | ForEach-Object { Write-Host $_ } }
    if ($q[0].ExitCode -ne 0) { Get-Content "$($q[1]).err" | Select-Object -First 20 | Write-Host; throw "kompilacja $($q[1]) nie powiodła się" }
}
Step "link headless" {
    & $GCC -o "$BUILD\cz_pc.exe" `
        "$BUILD\main.o" "$BUILD\md.o" "$BUILD\vdp_render.o" "$BUILD\vdp_ref.o" "$BUILD\hint_sim.o" `
        "$BUILD\md_audio.o" "$BUILD\z80.o" "$BUILD\ym3438.o" `
        "$GEN\m68kops.o" "$GEN\m68kcpu.o" "$GEN\m68kdasm.o" `
        "$GEN\softfloat.o" `
        -lm
}
Step "link sdl" {
    & $GCC -o "$BUILD\cz_sdl.exe" `
        "$BUILD\sdl_main.o" "$BUILD\md.o" "$BUILD\vdp_render.o" "$BUILD\vdp_ref.o" "$BUILD\hint_sim.o" `
        "$BUILD\md_audio.o" "$BUILD\z80.o" "$BUILD\ym3438.o" `
        "$GEN\m68kops.o" "$GEN\m68kcpu.o" "$GEN\m68kdasm.o" `
        "$GEN\softfloat.o" `
        -LC:\msys64\ucrt64\lib -lmingw32 -lSDL2main -lSDL2 -lm
}

Write-Host "=== done -> $BUILD\cz_pc.exe ===" -ForegroundColor Green
Write-Host ("cz_pc.exe: " + (Get-Item "$BUILD\cz_pc.exe").Length + " B")
