# Comix Zone na Amigę 68060 (kod 68000 z Mega Drive, sposób C)

@C:/Workprojects/AmigaGAMES/PORTING_PLAN.md
@C:/Workprojects/AmigaGAMES/AmiAgent/AMIAGENT.md

Projekt założony 22.12.2026 przez koordynatora WARP HUB. **Dziewiąty port z Mega Drive** (po Urban Strike,
RoboCop vs Terminator, Contra Hard Corps, Ranger X, Streets of Rage 2, BattleTech, Gunstar Heroes
i Earthworm Jim). **Kopiuj działający kod i zmieniaj tylko to, co zależy od gry.**

**Zanim zaczniesz, przeczytaj w całości:**
1. `C:\Workprojects\AmigaGAMES\MegaDrive_PORTING.md`:
   - sprzęt Mega Drive, sposób C pod mmu.library, renderer VDP, dźwięk, F10, wydanie;
   - rozdział 0 „Szybki start”, rozdział 7 (lista kontrolna);
   - rozdziały 9–14 (poprzednie porty), w tym **13.3 (lista kontrolna)** i **14.1 (błędy wspólnego kodu)**,
     **14.5 (wydanie bez bajtów ROM-u)**.
2. `C:\Workprojects\AmigaGAMES\MegaDrive_POPRAWKI.md` – pakiet poprawek (A: dziennik i pułapki, B: okno startowe
   i obrazek pada, C: pad CD32). **W kodzie z Earthworm Jim 0.02 wszystko to już jest** – nie zgub tego przy
   przeróbkach.
3. `C:\Workprojects\AmigaGAMES\MegaDrive_REPORT.md` – zgłoszenia błędów (F10 → pauza → pliki `bugNNN` → program
   `WarpReport` → powrót do gry). Kod: `C:\Workprojects\AmigaGAMES\MegaDrive_common\WarpReport\`; gra ma jego kopię
   w swojej szufladzie.
4. `C:\Workprojects\AmigaGAMES\CD32_PAD.md` – pad CD32 (rozpoznanie, ponowne ustawianie portu, filtr zakłóceń).
5. Dzienniki poprzednich portów:
   - `C:\Workprojects\AmigaGAMES\Earthworm Jim\docs\PORTING.md` – **najnowszy port (ósmy, wydanie 0.02,
     21.12.2026)**, ma wszystkie poprawki wspólnego kodu, pad CD32, klawiaturę USB, przycisk „Pad CD32...”
     i **ROM o dowolnym rozmiarze** (`g_us_rom_size`); **stąd kopiuj `md/`, `port/` i narzędzia**;
   - `C:\Workprojects\AmigaGAMES\Battletech\docs\PORTING.md` – **dźwięk przez skrzynkę w RAM-ie Z80**, nagrania
     + Paula (Comix Zone też ma sterownik na Z80, patrz niżej);
   - `C:\Workprojects\AmigaGAMES\Gunstar Heroes\docs\PORTING.md` – kod w RAM-ie i samomodyfikacja (14.2), nagrania
     z działającej gry (14.3), wydajność (14.4);
   - `C:\Workprojects\AmigaGAMES\Streets of Rage 2\docs\PORTING.md` – bijatyka Segi (sprite'y, tryby VDP 12.1).

Ogólne zasady, sprzęt, maszyny testowe, procedury i wydanie opisuje `PORTING_PLAN.md`. Gdy ten plik mówi coś
innego niż plan, obowiązuje ten plik. Różnicę zapisz w `docs/PORTING.md`, w sekcji „Decyzje”.

### Nazwa wydania (propozycja koordynatora – potwierdzić u użytkownika i zapisać jako D1)

- **`ComixZone`**: szuflada i ZIP `ComixZone`, programy `ComixZone` (okno startowe) i `ComixZoneNative` (gra),
  teksty `ComixZone_release*.txt`.
- Limit 30 znaków z `.info`: `ComixZone_release_en.txt.info` ma 29 – mieści się, wszystkie teksty mogą mieć ikony.
- **Klucz WARP HUB:** `comixzone`; w katalogu `NAME` „Comix Zone”, `TAGS warp,cpu060` (gra wymaga 68060).
- **Zgłoszenia:** przedrostek wersji `ComixZone-<v>`. Dopisuje go do `Amiga_GameSerwer/protocol.py` koordynator,
  tylko na słowo użytkownika.
- **Repo (propozycja):** `cizar-szymon/Amiga_Game_ComixZone` (zakłada użytkownik).
- **Agent:** nazwa w blokadach `lock.py` to `comixzone`.

---

## Cel

- **Comix Zone (Sega Technical Institute, 1995)** z Mega Drive na Amigę z kartą Warp: **68060**, RTG Warpa, kod gry
  68000 wykonywany **natywnie** (sposób C).
- **ROM USA (NTSC, 60 Hz):** obraz Warpa (HDMI) ma 60 Hz, VBlank gry z odświeżania ekranu przez vsync – jak
  w Contrze, Ranger X, SoR2, BattleTech, Gunstar Heroes i Earthworm Jim.
- **Jeden gracz** (gra nie ma trybu dla dwóch – potwierdzić).
- **Cel wydajności:** pełne tempo, każda klatka. Gra ma duże, ręcznie rysowane sprite'y, kadry komiksu na ekranie,
  przejścia między kadrami, efekty „rysowania” wrogów przez Mortusa i darcia papieru – **mierz, nie zakładaj**.

---

## ROM (odczytany 22.12.2026 przez koordynatora)

| Pole | Wartość |
|---|---|
| Plik | `private/ROM/Comix Zone (USA).md` (oryginał – zostaw); do pracy kopia `private/rom/comixzone.md` |
| Rozmiar | 2 097 152 B (**2 MB**), ROM `$000000–$1FFFFF`, RAM `$FF0000–$FFFFFF`, **bez SRAM** (pole SRAM = spacje) |
| Nagłówek | `SEGA GENESIS`, `(C)SEGA 1995.JUN`, nazwa `COMIX ZONE` (tylko zagraniczna), numer `GM MK-1569 -00` |
| Region | `4` (nowy zapis szesnastkowy: bit 2 = USA) – NTSC |
| I/O | **`J6`** – pad 3-przyciskowy **i 6-przyciskowy** |
| Suma w nagłówku | `$384E`, zgodna z obliczoną; czy gra ją liczy przy starcie – **sprawdzić** (punkt 6 fazy 0) |
| CRC32 | `17DA0354` |
| MD5 | `7078e8018ded17f3ce4c70cc8bf74afc` |
| SHA-1 | `e8747eefdf61172be9da8787ba5be447ec73180f` |

Do zrobienia: porównać z DAT-em No-Intro (wymaga logowania – zrobi to użytkownik) i zapisać w `docs/PORTING.md`.

**ROM jest prywatny:** tylko w `private/` (w `.gitignore`); nigdy w gicie, w `releases/` ani na publicznym GitHubie.
Pełna paczka z ROM-em (i nagraniami dźwięków) idzie tylko na prywatny serwer RP4 (WARP HUB z kłódką), na prośbę
użytkownika.

### Pierwsze obserwacje (przegląd bajtów 22.12.2026 – potwierdź je na PC)

**ROM 2 MB** – jak w BattleTech; kod z Earthworm Jim bierze rozmiar z pliku (`g_us_rom_size`), więc tu nic nie trzeba
przerabiać. Sprawdzić tylko, że martwy obszar MMU zaczyna się od `$200000`.

**Wektory**
- **SSP = `$00000000`** – stos startuje „od zera”, pierwszy zapis trafia pod `$FFFFFC` (zawinięcie 24-bitowe na
  szczyt RAM-u). Na Amidze nie ma zawinięcia 24-bitowego: sprawdzić, czy kod resetu sam ustawia A7 (zwykle tak),
  a jeśli nie – podstawić stos gry na szczyt RAM-u gry (`MegaDrive_PORTING.md` 4.4).
- **PC (reset) = `$1E3B1A`** – kod startu na końcu ROM-u; zaczyna się standardowo (`tst.l $A10008`, `tst.w $A1000C`,
  TMSS „SEGA”). Rejestry `$A10008–$A1000D` jak w poprawce 13.1 #3.
- **Wyjątki 2–10** (bus error … Line A) → **`$1E3B1A` = reset gry** – błąd portu objawi się jako restart gry od logo,
  nie Guru. Na PC i na Amidze łapać wejście na `$1E3B1A` z adresem źródła (poza pierwszym startem).
- **Line F, przerwania nieprzypisane, poziomy 1–3, 5, 7 = `$00000000`** – skok pod 0 (śmieci). Łapać.
- **HBlank (poziom 4) = `$FFFF0000`** – **obsługa przerwania HBlank w RAM-ie** (gra wpisuje tam kod albo skok
  w trakcie działania). Gra prawdopodobnie robi efekty rastrowe (zmiana rejestrów / palety w trakcie klatki).
  Wzór: Gunstar Heroes (handler w RAM-ie `$FFEE00`) – kod w RAM-ie, `CacheClearU()`, renderer linia po linii.
- **VBlank (poziom 6) = `$230C`**.
- **TRAP #0 = `$2606`**, **TRAP #1 = `$1CE58A`**, TRAP #2–15 = `$2606` – gra używa TRAP-ów (sprawdzić do czego:
  wywołania systemu gry? przełączenie trybu?). TRAP na Amidze przechodzi przez `bus_err_asm.s` / `priv_trap.c` –
  sprawdzić, że wektory gry dostają je poprawnie.
- Pod `$30` napis „DON'T LOOK AT THIS!” – zwykły żart programistów, nie dane.

**Surowe trafienia** (`rom_scan.py`, liczby na całej binarce – w danych też trafi):

| Rejestr / instrukcja | Trafienia |
|---|---|
| VDP dane / sterowanie | 51 (+4 lustro) / 19 |
| **licznik HV `$C00008`** | **4** – możliwe czekanie na linię (efekty w trakcie klatki); poprzednie porty miały 0 |
| PSG `$C00011` | 0 |
| RAM Z80 | 4 (zakres 224) |
| YM2612 `$A04000` | **0** – dźwięk robi **sterownik na Z80** (68k nie pisze do YM) – droga BattleTech / Earthworm Jim |
| rejestr wersji `$A10001` | 1 (sprawdzenie regionu?) |
| pad 1 / pad 2 | 2 / **0** |
| żądanie magistrali Z80 / reset Z80 | 11 / 4 |
| `MOVE #imm,SR` | 17 (surowe) |
| `STOP` | 5 (surowe) |
| `RTE` | 72 (surowe) |
| `MOVE USP` | 40 (surowe) |
| `TAS` | 1584 (surowe – raczej dane) |

---

## Jak pracować – w skrócie

1. **Faza 0** według `MegaDrive_PORTING.md`, rozdziały 7 i 9–14, i listy niżej.
   - Narzędzia **skopiować z `Earthworm Jim\tools\`**: `rom_header.py` (z `PYTHONIOENCODING=utf-8`), `rom_scan.py`,
     `scan_full.py`, `scan_absw.py`, `find_rom_bytes.py`, `compare_ram.py`, `mame_lua/`, `make_uae.py`, `autopad/`,
     `pcmap.py`, `pcbins.py`, `make_icon.py`, `make_zip.py`, `make_doc_icon.py`, `make_pad_picture.py`,
     `make_release.sh`, `push_public.sh`, `public_exclude.txt`, `amiga_remote.py`, `amiga/` (m.in. `taskpeek.c`)
     i `analysis/` (`disasm_start.py`, `find_refs.py`, `find_callers.py`, `scan_cov.py`, `find_state_byte.py`,
     `scan_sp_writes.py`, `scan_060_unimpl.py`, `scan_page0_refs.py`). Konwersja nagrań: wzór `snd_convert_bt.py` /
     `snd_convert_ewj.py`. Skryptów `ewj_*`, `gh_*`, `sor2_*`, `bt_*` nie kopiować w ciemno – to wzory.
   - **Mapę kodu robić z pokrycia wersji PC (`US_PCCOV`)**, nie z Ghidry (headless Ghidra zawiesiła się przy RoboCopie).
2. **Faza 2 (PC):** skopiować `Earthworm Jim\md\` i `Earthworm Jim\port\pc\` (Musashi + SDL2).
   - Konsola NTSC: rejestr wersji `$A0`, 60 Hz. **Pad 6-przyciskowy** (punkt 7 fazy 0) – jeśli warstwa I/O w `md/`
     go nie ma, dopisać protokół TH (kolejne odczyty z przełączaniem TH dają X / Y / Z / Mode).
   - Wzorzec obrazu i RAM-u: **MAME** (`tools/mame_lua/`, `compare_ram.py`) i renderer wzorcowy `md/vdp_ref.c`
     (`US_CHECK_RENDER`, `US_CHECK_LINES`, 0 różnic). Na PC nowe bufory wypełniane wzorem `$5A` (13.1 #6).
3. **Faza 3 (Amiga):** skopiować `Earthworm Jim\port\amiga\` (`native/`, `launcher/`, `version.h`, `build.sh`)
   i dopasować punkty zależne od gry (tabela niżej). **Usunąć wszystko, co dotyczy Earthworm Jim:**
   `game/ewj_game.h`, łatki EWJ w `main_native.c` (`$24C9C8`/`$24C9DC`, ROM 3 MB jako stała, tryb autora),
   tykacz GEMS (`snd_gems_poll`), opcje `US_EWJ*` na PC, przełączniki `ENV:EarthwormJim*`. **Zostawić** wszystkie
   poprawki wspólne (A, C z `MegaDrive_POPRAWKI.md`, filtr pada, okno startowe z „Pad CD32...”, klawiatura USB).
   **Najpierw WinUAE**, potem prawdziwe Amigi (13.3: błędy zależne od układu pamięci).
4. **Faza 4–5:** optymalizacja według pomiarów na prawdziwej Amidze (`STATS=FULL`, `[pcsample]` + `tools/pcmap.py`),
   wydanie jak Earthworm Jim 0.02 (`make_release.sh`, `make_zip.py` z bitem E, `push_public.sh` z
   `public_exclude.txt`, teksty PL/EN/DE, ikona z kadru, szuflada WARP, obrazki pada PL/EN 600×450 w `doc/`,
   WARP HUB i RP4, kopia `WarpReport` w szufladzie gry). **`find_rom_bytes.py` na programach Amigi uruchamiać
   wcześnie** (14.5): kod do zmiany kopiować z ROM-u gracza przy starcie, bajty ROM-u sprawdzać sumą FNV-1a,
   nie wzorcem.

Każdy krok kończyć sprawdzeniem i wpisem w `docs/PORTING.md`.

**Testy (decyzja użytkownika 11.12.2026):** pierwsze, podstawowe testy na Amidze robisz **zawsze sam** (start z ikony
i z okna startowego, intro, menu, kilka epizodów, dźwięk, sterowanie, F10, pamięć po wyjściu, pomiary). Długie granie
robią testerzy, którzy znają grę z konsoli – oni zgłaszają błędy (F10 → WarpReport). Nie oddawaj testerom wersji,
która nie przeszła Twoich testów podstawowych.

Na Amigach: blokady `lock.py` z nazwą `comixzone`; przed startem `titles` / `Status` (nie zatrzymywać programu
użytkownika); po testach `Avail FLUSH` przed i po, różnica 0. Główna maszyna testów: **Amiga 2**
(`C:/amiga-dev/amiagent-2.cfg`), katalog testowy `WorkSD:Games/ComixZone-test`. Amiga 1 (A1200 + Warp 1260) też
sprawdzić przed wydaniem – inny układ pamięci (13.3); PC jest naraz w jednej sieci, o przełączenie prosić
koordynatora.

Komunikaty głosowe dla użytkownika (koniec zadania, potrzebna decyzja):
`& C:\Workprojects\AmigaGAMES\UFO\tools\say.ps1 "tekst"` (narzędzie PowerShell).

Commity lokalne. Push, WARP HUB i RP4 tylko na prośbę użytkownika (przez koordynatora).

---

## Faza 0 – rzeczy do ustalenia w tej grze

1. **Repo.** Katalog ma na razie tylko `CLAUDE.md` i `private/ROM/`.
   - Skopiować `.gitignore` i `.gitattributes` z Earthworm Jim (`private/`, `/*.md` poza `CLAUDE.md` i `README.md`,
     `releases/** -text`) – **ROM ma rozszerzenie `.md`**, pilnować, żeby reguły nie wpuściły go do gita.
   - ROM skopiować do `private/rom/comixzone.md` (krótka nazwa bez spacji), oryginał zostawić.
   - `git init`, gałąź `master`, pierwszy commit **bez ROM-u**; przed commitem `git status` i
     `find_rom_bytes.py private/rom/comixzone.md --git`.
2. **PC:** ROM w Musashi jako konsola NTSC. Zrzuty co 100 klatek: logo Segi → intro (komiks) → tytuł → menu opcji →
   epizod 1. Region przechodzi (rejestr wersji USA). **Start A7 = 0** – sprawdzić, co robi kod resetu.
3. **Czekanie na klatkę:** znaleźć pętlę czekania na flagę VBlanku (próbkowanie PC na PC); łatka `jsr` do HAL
   (sen do VBlanku), bez niej gra zjada 100 % CPU. Sprawdzić wszystkie miejsca czekania (menu, intro, epizody,
   pauza, ekran mapy / inwentarza). Próbkowanie PC (`[pcsample]`) na Amidze potwierdzi miejsca.
4. **HBlank w RAM-ie i licznik HV** – najważniejsze nowości tej gry:
   - co gra wpisuje pod `$FFFF0000` (kod czy `jmp`), kiedy włącza HBlank (R0 bit 4, R10 – licznik linii), co robi
     w HBlanku (paleta? przewijanie? rejestry VDP?);
   - 4 odczyty licznika HV `$C00008` – czekanie na linię czy losowanie?
   - na PC model linii (`md.line_mode`, Contra) + renderer linia po linii z `US_CHECK_LINES` (0 różnic z MAME);
     na Amidze przerwania HBlank symuluje `md/hint_sim.c` (licznik R10, jak w Gunstar Heroes); kod w RAM-ie
     z `CacheClearU()` po zapisie (Gunstar 14.2).
5. **Tryby VDP** (`US_VDPSTATS=1` w długim przebiegu, wszystkie epizody, intro, zakończenie): H40/H32, V28/V30,
   przewijanie co linię / 8 linii / 2 kolumny, okno (ramki kadrów i panel stanu?), **cień / podświetlenie**,
   rozmiar planów, **liczba sprite'ów na linię**, zmiany rejestrów i palety w trakcie klatki. Brakujące rzeczy
   dopisać w `md/vdp_render.c` z kontrolą `US_CHECK_RENDER` / `US_CHECK_LINES` i MAME. Tryby, które idą drogą
   wzorcową, są na Amidze bardzo wolne (12.1) – sprawdzić `STATS=FULL`.
6. **Skan wykonanego kodu:** suma kontrolna ROM-u przy starcie (łatki ROM-u wymagają jej wyłączenia), zapisy stałej
   do A7 (`scan_sp_writes.py`), instrukcje uprzywilejowane (`MOVE #imm,SR`, `MOVE USP`, `STOP`, `RTE`), **TRAP-y
   gry** (`$2606`, `$1CE58A`), `TAS`, `MOVEP`, **kod wykonywany z RAM-u** (HBlank `$FF0000` i inne), samomodyfikacja,
   adresy zapisane w słowach na stosie (4.4), pętle opóźniające, instrukcje, których 060 nie ma (`scan_060_unimpl.py`).
7. **Pady – pad 6-przyciskowy (`J6`):**
   - jak gra rozpoznaje pad 6-przyciskowy i co dają X / Y / Z / Mode (w Comix Zone przedmioty z inwentarza?
     domyślnie A / B / C: przedmiot, cios, skok – **sprawdzić zrzutami na PC**);
   - menu opcji gry (zmiana układu przycisków, trudność);
   - **przypisanie na Amigę:** joystick 1/2 przyciski, pad CD32 (7 przycisków: czerwony, niebieski, zielony, żółty,
     L, R, Play) i klawiatura według standardu (strzałki, Z, X, P pauza, Esc) plus klawisze dla dodatkowych akcji;
   - okno startowe z akcjami tej gry i klawiszem / przyciskiem obok (jeden gracz; wzór Earthworm Jim 0.02).
8. **Dźwięk:** sterownik na Z80 (68k nie pisze do YM2612). Ustalić, jaki (Sega z 1995 – możliwy SMPS Z80 albo
   własny STI; muzyka Howarda Drossina), jak 68k zleca utwór / efekt (skrzynka w RAM-ie Z80? adres), tablicę utworów
   (muzyka a efekty), próbki PCM (głosy, okrzyki). Droga A: tykacz czyta i zeruje skrzynkę, nagrania + Paula (jak
   BattleTech / Earthworm Jim). Częstotliwość nagrań = NTSC 53 267 Hz (13.1 #5). Czy gra kopiuje sterownik do Z80
   od nowa w trakcie gry (13.1 #7). **Nagrania robić w działającej grze** (Gunstar 14.3), tempo porównać z filmem
   z konsoli; model linii na PC przenosi nadwyżkę cykli.
9. **Rozpoznanie „trwa rozgrywka”** (Esc, F10, nakładki, pauza): zmienne RAM (`find_state_byte.py`) albo miejsce
   czekania na klatkę; sprawdzić na wszystkich epizodach, w intro, na ekranie inwentarza i w zakończeniu.
10. **Ustawienia domyślne po włączeniu** (trudność, życia, opcje) porównać z MAME przed pierwszym wydaniem (13.3).
11. **Gra ma dwa zakończenia** (zależne od uratowania Alissy) – sprawdzić oba (wybór epizodu / zmienna RAM do testów).
12. **Decyzje użytkownika** (zapisać w `docs/PORTING.md`):
    - D1: nazwa wydania (propozycja `ComixZone` wyżej), ROM USA na ekranie 60 Hz;
    - dźwięk: droga A (nagrania + Paula, jak wszystkie poprzednie porty) czy B (emulacja);
    - sterowanie: przypisanie przycisków 6-przyciskowego pada do pada CD32 i klawiatury;
    - polskie okno startowe (jak EWJ: po polsku tylko okno startowe według języka Workbencha);
    - licencja (poprzednie porty: GPL 2);
    - czy nagrania dźwięków są w paczce publicznej (poprzednie porty: nie, tylko w pełnej paczce na RP4);
    - kafelek WARP HUB (224×140) – skąd obrazek (`private/kafelek.*` od użytkownika?).

**Wyjście z fazy 0:** decyzje zaakceptowane, lista kroków w `docs/PORTING.md`.

---

## Punkty zależne od gry w `port/amiga/native` (do znalezienia na nowo)

| Co | Earthworm Jim (wzór) | Comix Zone |
|---|---|---|
| wektor resetu, stos startowy | `$216`, SSP `$FFFBD8` | `$1E3B1A`, **SSP `$00000000`** |
| obsługa wyjątków gry | wektory 2–9 śmieci, `$24C9E8` pętla kolorów | wektory 2–10 → reset `$1E3B1A`; Line F i przerwania 1–3, 5, 7 → `$0` – łapać |
| suma kontrolna ROM-u | nie liczy | ustalić (punkt 6) |
| sprawdzenie regionu | `$31E` | ustalić (`$A10001`, 1 odwołanie) |
| czekanie na klatkę | `$24C9C8`, pętla `$24C9DC` | ustalić (punkt 3) |
| HBlank | `RTE` | **handler w RAM-ie `$FFFF0000`** (punkt 4) |
| licznik HV | 0 odczytów | **4 odwołania** (punkt 4) |
| TRAP-y | – | `$2606`, `$1CE58A` (punkt 6) |
| kod w RAM-ie | brak | co najmniej HBlank (punkt 6) |
| rozmiar ROM-u | 3 MB | **2 MB** (bez zmian we wspólnym kodzie) |
| pad | 3 przyciski, gracz 1 | **6 przycisków (`J6`)**, gracz 1 |
| rozpoznanie „trwa rozgrywka” | `$24596A` / `$245DCA`, `$FFA6CC` | punkt 9 |
| zapisy RAM gry w `main_native.c` | `ewj_*` | **usunąć wszystkie z wzoru** (`grep 0x00FF`, `gram_base[`, `ewj_`) |
| dźwięk | GEMS (bufor `$1B40` w RAM-ie Z80) | sterownik Z80 – punkt 8 |
| teksty (okno, F10, Esc, `$VER`, nazwy plików, WarpReport `GAME=` / `VERSION=`) | `EarthwormJim`, `EarthwormJimNative` | `ComixZone`, `ComixZoneNative` |
| przełączniki testowe | `ENV:EarthwormJimAutoPlay` | `ENV:ComixZoneAutoPlay` |
| WinUAE | `EarthwormJim_A1200_OS32_net.uae` | `tools/make_uae.py` → `C:\amiga-dev\winuae\ComixZone_A1200_OS32_net.uae` |

---

## Pułapki z poprzednich portów (nie powtarzaj ich)

- **Dziennik tylko spoza zadania gry** (14.1 #1, poprawka A1): `fprintf` / DOS `Write` z zadania gry albo z wyjątku
  VBlank = przypadkowe requestery i resety Amigi. W kodzie z EWJ już poprawione (`nlog` przez bufor) – nie dopisywać
  własnych `printf` w ścieżce gry.
- **`bus_err_asm.s`: skoki do starego `tc_TrapCode`** przez `.Lus_trap_old`, nie `1f` (14.1 #2, A2) – poprawione;
  przy dopisywaniu etykiet `1:` pilnować.
- **Pad CD32** (C1–C4): okno startowe nie robi `SJA_Reinitialize` po starcie gry; gra ustawia typ portu ponownie
  (najwyżej raz na 50 tyknięć) i oddaje port przy wyjściu; filtr złych odczytów. W kodzie z EWJ jest – nie zgubić.
- **Zrzuty ekranu:** `shot` AmiAgenta na ekranie gry (8 bit) pokazuje błędne kolory – obraz przez `clutshot`
  (`C:\Workprojects\AmigaGAMES\Diablo\tools\amiga\bin\clutshot` → `RAM:clutshot.ppm`), przy vsync zrzut klatki
  w chwili wysłania (`DUMPEVERY`).
- **Dziennik gry w `RAM:` jest zablokowany, dopóki gra działa** – stan na żywo przez puls `HEARTBEAT=` albo `taskpeek`.
- **Start i pauza:** Start w grze to pauza; do pomiarów `AUTOSTART` + `AUTOPAD` bez Startów.
- **Amiga i system:** nie wychodzić `longjmp` z wyjątku zadania Exec; pauza nie może wstrzymywać sygnału VBlank;
  kolory 17–19 na pióra 64–66, nakładki w stałych piórach 67/68.
- **Kod w RAM-ie:** po zapisie kodu przez grę `CacheClearU()`, inaczej 68060 wykona stare bajty; kod, który zmienia
  sam siebie, przepisać (Gunstar 14.2). Tu dotyczy to co najmniej handlera HBlank.
- **Łatki ROM-u:** gdy gra liczy sumę ROM-u, każda zmiana bajtów wymaga jej wyłączenia (punkt 6).
- **Bez bajtów ROM-u w programie i w repo** (14.5) – `find_rom_bytes.py` na binarkach, `make_release.sh` odmawia.
- **Edycja kodu:** przez Edit albo skrypty `.py` zapisane do pliku (heredoc psuje `\n`).
- **Testy skryptem:** gra testowa w jednej kopii naraz; po teście zamknąć grę i usunąć przełączniki `ENV:` (`UnSetEnv`).
  Na PC skrypt wejścia z pliku podaje się przez `US_SCRIPT_FILE=`.
- **Muzyka a efekty:** listę numerów muzyki brać z tablicy w ROM-ie, nie z nagrań; ciągłe dźwięki i ich wyłączanie
  sprawdzić jak w Ranger X 0.03.
- **Okno startowe i obrazki pada najwyżej 640×480** (PORTING_PLAN, faza 5, decyzja 16.12.2026); przycisk
  „Pad CD32...” otwiera obrazek w MultiView (`doc/ComixZone_pad_<pl|en>.iff`).
- **Klawiatura tylko przez USB** – w oknie startowym kolumna „Klawiatura USB” / „USB keyboard” i linia `T_NOTE3`,
  w opisach dla graczy, README i `REQ` w WARP HUB.
- **Wymagania:** gra wymaga **68060** – w opisach bez Warp 1240 (ma 68040); w katalogu WARP HUB `TAGS warp,cpu060`.
- **RP4:** `make_private.sh` bierze najnowszy pełny ZIP **każdej** gry – pełny ZIP w `private/` budować tylko na
  prośbę; opis prywatny na RP4 jest kopią publicznego (mówi „ROM nie dołączony”) – poprawić przez
  `private_games.py pull` / `push` (Gunstar 14.5).

---

## Układ katalogów (jak Earthworm Jim)

```
ComixZone\
  CLAUDE.md, README.md, COPYING, .gitignore, .gitattributes (releases/** -text)
  docs/PORTING.md, docs/release/amiga/, docs/pad/   stan, decyzje, pomiary; teksty PL/EN/DE; obrazek pada
  md/                                     kopia z Earthworm Jim (warstwa Mega Drive)
  game/                                   wiedza o kodzie gry (bez bajtów ROM): adresy, łatki (cz_game.h)
  port/pc/, port/amiga/native/, port/amiga/launcher/, port/amiga/version.h
  tools/                                  narzędzia z Earthworm Jim
  private/                                ROM/ (oryginał), rom/, analysis/, sounds/, pełne ZIP-y – nigdy w gicie
  releases/amiga/                         wydanie (faza 5)
```

Nazwa katalogu jest bez spacji – ścieżki pod Amigę (wolumin WinUAE) mogą być takie same jak na PC.

---

## Ryzyka (mierz, nie zgaduj)

- **HBlank w RAM-ie i licznik HV** – pierwsza gra z efektami w trakcie klatki od Gunstar Heroes; renderer linia
  po linii musi dawać 0 różnic, a na Amidze nie może iść drogą wzorcową (~140 ms na klatkę, 12.1).
- **Stos startowy `$00000000`** – zawinięcie 24-bitowe, którego Amiga nie ma.
- **Wyjątki gry restartują grę** (wektory 2–10 = reset) – błąd portu wygląda jak „gra sama wraca do logo”; łapać.
- **Pad 6-przyciskowy** – nowa rzecz w warstwie I/O `md/`; poprzednie porty miały 3 przyciski.
- **Duże sprite'y i kadry komiksu** – liczba sprite'ów na linię, DMA w VBlanku, koszt VDP przez błędy magistrali.
- **Prawo:** żadnych bajtów ROM-u w repo publicznym ani w wydaniu (`find_rom_bytes.py --git`, `make_release.sh`,
  `push_public.sh` z `public_exclude.txt`).
