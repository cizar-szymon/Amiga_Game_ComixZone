# Comix Zone na Amigę 68060 – dziennik portu

Sposób C (kod 68000 z Mega Drive wykonywany natywnie pod mmu.library). Wspólny kod z Earthworm Jim 0.02.
Założony 22.12.2026.

## Stan prac

| Krok | Stan |
|---|---|
| 0.1 Repo, wspólny kod, budowa PC (`cz_pc`, `cz_sdl`) | ✅ |
| 0.2 Gra na PC: logo → intro → tytuł → opcje → epizod 1; wszystkie 6 epizodów (strony 0 i 6) | ✅ po 3400 klatek, bez przejścia całej gry |
| 0.3 Renderer szybki = wzorcowy | ✅ 0 różnic, 12 przebiegów × 3400 klatek |
| 0.4 RAM gry z MAME (klatki 200, 700, 1100) | ✅ 25 / 7 / 22 bajty różne, liczniki klatek zgodne |
| 0.5 Pad 6-przyciskowy w `md/` | ✅ gra pokazuje „6 BUTTON” |
| 0.6 Stosy gry poza RAM-em gry (próba na PC) | ✅ 816 par zrzutów, 0 różnic |
| 0.7 Decyzje użytkownika | ✅ 22.12.2026 |
| 2.1 Symulacja HBlanku (`md/cz_raster.inc`) = model linii | ✅ 12 przebiegów, wyniki niżej |
| 2.2 Pełne przejście gry, oba zakończenia | ⏳ |
| 3.1 Gra na WinUAE: loga → tytuł → intro → 6 epizodów, Esc, F10 | ✅ 6 × 3300 tyknięć, 0 obcych pułapek, 0 nieznanych HBlanków |
| 3.2 Okno startowe (klawiatura USB / pad CD32, 11 akcji) | ✅ WinUAE, 308 × 436 pikseli; pad niesprawdzony na sprzęcie |
| 3.3 Dźwięk (nagrania GEMS + Paula) | ✅ WinUAE; ⏳ odsłuch, pętle o niskiej korelacji |
| 3.4 Amiga 1 (A1200 + Warp 1260) | ✅ epizody 1 i 3 (woda), okno startowe, F10, Esc, pamięć; ⏳ pad CD32, start z ikony |
| 3.5 Amiga 2 | ⏳ (sieć) |
| 4 Wydajność | ⏳ |
| 5 Wydanie | 0.07 (beta) |

## Decyzje

Zatwierdzone przez użytkownika 22.12.2026:

- **D1** nazwa `ComixZone`, ROM USA, ekran 60 Hz.
- **D2** dźwięk drogą A: nagrania + Paula.
- **D3** **tylko pad CD32 (7 przycisków) i klawiatura USB; gra zawsze widzi pad 6-przyciskowy.** Tryb 3-przyciskowy
  (automatyczny blok) wykluczony: bez opcji w oknie startowym, `md_pad_set6(0, 1, …)` na stałe.
  | Akcja | MD | Pad CD32 | Klawiatura |
  |---|---|---|---|
  | cios / podnoszenie | A | czerwony | Z |
  | skok | B | niebieski | X |
  | blok (CUSTOM) | C | zielony | C |
  | przedmiot 1 / 2 / 3 | X / Y / Z | żółty / L / R | A / S / D |
  | pauza | Start | Play | P |
- **D4** po polsku tylko okno startowe. **D5** licencja GPL 2. **D6** nagrania tylko w pełnej paczce na RP4.
- **D7** kafelek WARP HUB: obrazek użytkownika `private/Kafelek.jpeg` (648 × 405, proporcja 1,6, bez przycinania; 22.12.2026). W katalogu: `IMAGE-SOURCE ComixZone/private/Kafelek.jpeg`.
- **D8** repo `cizar-szymon/Amiga_Game_ComixZone`.

## ROM

2 MB, `GM MK-1569 -00`, CRC32 `17DA0354`, SHA-1 `e8747eefdf61172be9da8787ba5be447ec73180f`, suma w nagłówku `$384E` = obliczona.
Porównanie z No-Intro: do zrobienia przez użytkownika. Kontrola regionu `$1E3CA8` (`$A10001` z bajtem `$1F0`) – USA przechodzi.
Liczenia sumy ROM-u nie widać w kodzie startu; nie potwierdzone łatką.

## Ustalenia z ROM-u

**Start:** `$1E3B1A` → `$1E3C4A lea $FFF8.w,a7` (SSP z wektora = 0 nie ma znaczenia) → pętla główna `$1E3D2A`: kolejka `$8050`,
`addq #1,$8006`, bez czekania na klatkę (wolny czas procesora). Na Amidze: sen do VBlanku w tej pętli.

**Zadania (współprogramy):** zadanie = blok ze sterty (`$266C`): `+0/+4` lista, `+8` typ, `+$A` licznik klatek, `+$C` wejście,
`+$10` zapisany A7, `+$14` stos bazowy skryptu; stos na końcu bloku, domyślnie 64 B. Tworzenie `$2174` / `$21CA`
(szczyt stosu liczony w `$2186` / `$21DC`), oddanie sterowania `$2276` (d0 = ile klatek), przegląd kolejki `$2230` (A7 wołającego w USP).

**VBlank `$230C`:** `$8000` licznik, stos `$FFFF0100`, zagnieżdżony `$FFFF0180`; kolejka `$8038` (przerwanie), potem zadania `$8044`
już z możliwym następnym VBlankiem (`$8019` = trwa, `$8018` = blokada).

**Stosy na Amidze:** Exec odkłada ramki na stosie zadania, więc stosy gry muszą leżeć w Fast RAM-ie. Slot wg adresu bloku:
`(a0 & $FFFF) >> 7` – blok ma co najmniej `$8C` B, więc sloty się nie pokrywają i nie trzeba ich zwalniać. Próba na PC
(`US_CZSTK=1`, `tools/cz_stack_test.py`): obraz identyczny, zadanie najwyżej 140 B, VBlank 102 B, pętla główna 38 B.
Miejsca łatek: `$2186`, `$21DC`, `$232A`, `$2336`, `$1E3C4A`. Wielkość slotu na Amidze zależy od ramek Exec i HAL-u – zmierzyć.

**HBlank:** kod w RAM-ie `$FFFF0000` (na początku `rte`), wgrywany przez `$23AA`: handler `$25B8` porównuje licznik HV z linią
wpisu i woła procedury `jsr (a1)`. Widziane procedury:

| Adres | Co robi | Linie |
|---|---|---|
| `$246C` | czeka na linię / kończy listę (nie rozebrana w całości) | 1–256 |
| `$1E4C88` | zmiana palety (CRAM), odpytuje licznik HV | 1–214 |
| `$1D1BE2` | R11 = `$03` (przewijanie co linię) i VSRAM 0 = `$C006` (woda) | 129–173 |
| `$1D1C06` | R11 = `$00` | 188–212 |
| `$1E44FE` | paleta 2 (15 kolorów z ROM-u `$6F25E`), ekran między epizodami | `$84` − 16 × epizod |

Osobne handlery: logo STI `$1E584A` (VSRAM planu B co linię, wskaźnik `$FF0010`) i `$23FE` (flaga `$801A`).

**Symulacja na Amidze: `md/cz_raster.inc`** – wszystkie handlery i procedury wprost w C, bez interpretera. Migawka po zadaniach
VBlanku (`$237C`), ze stanem listy z `$2360`; na Amidze prawdziwych HBlanków nie ma, więc lista jest nietknięta.
Porównanie z modelem linii (`tools/cz_hint_test.py`, ok. 10 s, tolerancja 1 linii, 12 przebiegów po ok. 3200 klatek):
nieznanych procedur 0; klatki z różnicą palety 0–37, w dwóch przebiegach 73 i 103; VSRAM 4–42, w jednym 124; HS 0–38.
Pominięte są linie narysowane, zanim logika gry się skończyła (średnio do linii 46–118, w ponad połowie klatek):
Mega Drive pokazuje tam jeszcze starą paletę, port pokaże od razu nową.
Zmiana palety: 3 kolory na koniec każdej z 5 linii. Model linii PC pokazuje ją o 1 linię później niż symulacja; nie sprawdzone z MAME.

Poza tym kod z RAM-u wykonuje się pod `$FFFF826E`, `$8282`, `$82C2` (tablica skoków) – po zapisie `CacheClearU`.

**Paleta w klatce:** najwięcej 28 kolorów różni się między liniami (epizod 3, strona 6), zwykle 13–16. Ekran Amigi ma jedną paletę
256 kolorów: zmienione kolory dostaną osobne pióra. Cień / podświetlenie jest tylko na tytule (110 klatek), więc piór wystarczy.

**Tryby VDP:** H40, V28, bez okna; H32 1 klatka; przewijanie co linię w logo i w wodzie; co 2 kolumny 539 klatek w epizodzie 6
(strona 0); cień 110 klatek (tytuł). W trybie liniowym (`US_CHECK_LINES`)
szybką drogą idzie 6792 z 6794 renderów, także w epizodzie 6; w trybie całoklatkowym (`slowpath`) wzorcowo 121 klatek z 3400, w epizodzie 6 – 660.
Na Amidze używać trybu liniowego.

**Kod wykonany (12 727 instrukcji):** bez MOVEP, TAS, STOP; 86 miejsc `trap #1` (`$1CE58A`: słowo za rozkazem = animacja,
`$138E0E` + słowo → `$30(a0)`); `trap #0` = `rte`; dużo `move sr,-(a7)` … `rte`. Dostępów poza ROM i sprzęt: 0.

**Dźwięk:** GEMS, jak Earthworm Jim: bufor `$1B40` w RAM-ie Z80, wskaźnik `$0036`, `FF 10 nn` start, `FF 12 nn` stop,
`FF 0B` adresy banków; `$1B20/$1B21` – uzgodnienie przy odczycie pada. Muzyka w intro: `$22`, `$00`, `$17`, `$20`, `$09`.
Lista muzyka / efekty z tablicy w ROM-ie: do zrobienia. W opcjach jest JUKEBOX z 20 utworami.

**Pad:** czytnik `$1CB890`, wynik `$C18A` / `$C18E` (wysoki bajt: Mode 8, X 4, Y 2, Z 1). Gra rozpoznaje typ po bicie 7 portu
(ostatnio zapisana wartość): wspólny kod zwracał zawsze 1 i dawał „3 BUTTON”. **Poprawka wspólnego `md/md.c`.**

| | pad 3-przyciskowy | pad 6-przyciskowy |
|---|---|---|
| A / B | akcja (cios, podnoszenie) / skok | to samo |
| C | wybór przedmiotu | CUSTOM (domyślnie blok) |
| X / Y / Z | – | użycie przedmiotu 1 / 2 / 3 |
| blok | automatyczny | ręczny |

**Rozgrywka:** pętla `$1E474C`–`$1E47D8`, `$BFD7` ≠ 0 kończy, `$BFD6` = pauza; kandydat na „trwa rozgrywka”, do sprawdzenia.
**Wybór epizodu do testów:** `$BFD0` = epizod 0–5, `$BFCF` = strona (przed startem gry). Kod z jukeboksu ustawia `$BFD0` sam.

## Narzędzia tej gry

- `tools/cz_levels.py [klatki] [strony]` – wszystkie epizody równolegle: tryby VDP, paleta, renderer, stosy, pokrycie (ok. 50 s).
- `tools/cz_stack_test.py [klatki]` – próba stosów poza RAM-em gry (ok. 50 s; wymaga wcześniej `cz_levels.py`).
- PC: `US_PAD6=1` (skrypt: `x y z mode`), `US_CZRAST=1`, `US_CZSTK=1`. `build.ps1` buduje przyrostowo, `-Clean` wszystko.

## Ryzyka na Amidze

- VBlank gry może wejść sam w siebie i przełącza stosy zadań.
- Czas renderu linia po linii w każdej klatce (paleta zmienia się w środku klatki przez całą rozgrywkę) – niezmierzony.

## Wersja na Amigę (22.12.2026, WinUAE)

**Łatki kodu gry** (`game/cz_game.h`, sprawdzane sumą FNV-1a z `game/cz_sums.h`, bez bajtów ROM-u): stos główny i stosy
zadań w Fast RAM-ie (512 × 8 KB + 2 × 16 KB na VBlank), pętla główna `$1E3D2A` (sen, gdy brak zadań tła `$1CCBEA` / `$1CD166`),
znacznik rozgrywki `$25FE`, `CacheClearU` po wgraniu kodu do RAM-u `$1CBD58`.

**Wyjątki:** TRAP #0 = nic, TRAP #1 (`$1CE58A`) w C (`priv_trap.c`). `move a7,usp` / `move usp,a7` brały nieistniejący
`regs[15]` – błąd wspólnego kodu, w starszych portach niewidoczny.

**HBlank:** symulacja w C (`md/cz_raster.inc`). Palety zmieniane w trakcie klatki idą na dodatkowe pióra ekranu
(69–127, 197–254; najwięcej naraz 15, brakujących 0).
- *Przerwanie z linii 224:* zadanie VBlanku logo STI / tytułu (`$1E586A`) obniża maskę przerwań, więc czekający HBlank bierze
  pierwszy wpis tablicy przed linią 0. Bez tego tablica była o linię przesunięta i pod odsłanianym tytułem był szary pas
  zamiast czerni. Na Amidze `md_hint_last_line = 2` (tylko ten handler); na PC 0, bo migawka jest już po tym przerwaniu.
  Wzorzec: MAME, klatki 816–880 (`tools/mame_lua/snap_frames.lua`). „Frędzle” pod rysującą ręką są też w MAME.

**Pomiar WinUAE (nie jest miarą prędkości prawdziwej Amigi), 3300 tyknięć, `tools/cz_wuae_levels.sh`:**

| STAGE | Epizod na ekranie | Render ms/klatkę | Pominięte klatki | Dostarczone VBlanki |
|---|---|---|---|---|
| 2 | 1, strona 2 | 7,3 | 80 | 3185 |
| 3 | 2 | 11,9 | 359 | 3165 |
| 4 | 2, świątynia | 10,2 | 316 | 3129 |
| 5 | 3 | 7,0 | 85 | 3185 |
| 6 | 3, stocznia (woda) | 16,5 | 628 | 3024 |

Najcięższa jest woda w epizodzie 3 – od niej zaczęta optymalizacja (niżej: „Woda w epizodzie 3”).

**Bajty ROM-u:** kompilator złożył emulację TRAP #1 w te same 25 B co oryginał; zapisy przestawione, `find_rom_bytes.py` = 0
na obu programach i w gicie.

## Dźwięk (22.12.2026)

- Tablica sekwencji GEMS `$62A6`, 219 numerów (`$00–$DA`); muzyka to `$00–$22`. Gra wysyła tylko `10 nn` (start) i `12 nn` (stop);
  `12 FF` zatrzymuje wszystko (sprawdzone na dźwięku z PC: `tools/cz_stopall.sh`). Komendy w epizodach: `tools/cz_sndcmds.py`.
- Nagrania: `tools/cz_gemsrec.py` (2200 s, 8 procesów) → `tools/snd_convert_cz.py` → 197 nagrań, 221 475 KB, 22 numery to cisza.
  Pierwsza seria była zła (wszystkie pliki takie same): `FF 16` psuje ten sterownik, teraz stop to `12 FF`.
- Pętli nie znaleziono (całe 240 s w kółko): `$09 $0B $10 $21 $2E`. Korelacja pętli poniżej 0,7: `$01 $02 $03 $0C $12 $14 $18 $20 $41` –
  do odsłuchu.
- WinUAE, epizod 1, 3300 tyknięć: 122 dźwięki, 0 brakujących, 0 przerw Pauli, 0 nieznanych komend, mikser 275 us na tyknięcie.

## Pierwszy test na prawdziwej Amidze (Amiga 1, 22.12.2026, wersja 0.01)

`WorkSD:Games/ComixZone-test`, vsync 59,9 Hz, Paula, po 3300 tyknięć:

| Scena | Render ms/klatkę | Blit ms | Pominięte klatki | Wolne CPU w epizodzie | Przerwy Pauli |
|---|---|---|---|---|---|
| STAGE=1, epizod 1 | 6,4 | 1,6 | 128 | 15–27 % | 0 |
| STAGE=6, epizod 3 (woda) | 8,2 | 1,6 | 715 | 0–12 % | 0 |

- Średnie obejmują loga i intro. W samej wodzie jest za wolno: pierwsza do optymalizacji (linie planów B + A 6,8 ms, plan B 4,0 ms).
- Obcych pułapek 0, nieznanych HBlanków 0. `Avail FLUSH` przed i po: różnica 0 B.
- Nie sprawdzone: pad CD32, start podwójnym kliknięciem ikony, epizod 2, dalsze strony, oba zakończenia.

## Woda w epizodzie 3: przyspieszenie i poprawki (22.12.2026, wersja 0.02)

STAGE=6, Amiga 1 (A1200 + Warp 1260), ten sam skrypt, 2280 tyknięć (start gry do ok. 38 s):

| Zmiana | Równe kolumny, render | Falujące kolumny, render | Pominięte klatki |
|---|---|---|---|
| przed (`NOR11UNI NOCOLSF`): ok. 82 linie na klatkę rysował renderer wzorcowy | nie mierzone osobno | nie mierzone osobno | 423 |
| R11 bit 2 ujednolicony na czas renderu (`md_render_r11uni`), kolumny w jednym przebiegu (`md_render_colsfused`) | 17,1–17,7 ms | 21,7–21,9 ms | 347–354 |
| gotowe złożenie A + B dla linii i kolumn o wspólnym przewinięciu (`md_render_ccpart`) | 13,6 ms | 20,6 ms | 284 |
| paski falujących kolumn w pamięci (`md_render_colstrip`) | 13,5 ms | 17,3 ms | 257 (0.02: 263) |
| paski kopiowane pionowo i pamięć linii wody (`colrun`, `sdcache`) | 11,3 ms | 12,3 ms | 168 |
| linie bez zmian oznaczone już przy zapisie (`linesame`) | **10,7 ms** | **10,1 ms** | **137** |

- Cały przebieg 3300 tyknięć (z „Game over”): 610 → 433 pominięte klatki. Wolny CPU w samej wodzie nadal tylko 7–21 %.
- Pominięte klatki obejmują start i wczytywanie; wolny CPU w ostatnich sekundach wody: 21 i 7 %.
- Pasek: kolumna planu 16 px dla stałej różnicy przewinięć A − B (zmienia się w 0–1 kolumnie na klatkę); 2,0 mln kolumn na 2586
  złożeń bloków 8 linii. Komórkę A lub B po przerysowaniu unieważniają `ac_render_cell` / `bc_render_cell`.
- Kontrola: `tools/cz_water.py` – 6 epizodów × 3300 klatek, 0 różnych pikseli wobec renderera wzorcowego.
- Wyłączniki: `NOR11UNI`, `NOCOLSF`, `NOCCPART`, `NOCOLSTRIP` (PC: `US_…`); pomiar w dzienniku: `[woda]`.

**Lista HBlanku po „Game over”.** Na konsoli `$FF000A` stoi po klatce na końcu listy, a R10 zostaje `$FF`. Symulacja zostawiała
początek, więc po zwolnieniu listy przez grę szła przez zwolnioną pamięć (HBlank nieznane 204–221 klatek). `cz_frame_end` zapisuje
koniec listy i R10. Po poprawce 0 na Amidze 1 i w WinUAE.

**Poziome kreski na wysokości wody (zgłoszenie użytkownika).** Gra planuje przełączenie na wodę w linii 144 i od niej liczy tablicę
fal, a `$1D1BE2` działa od linii 146. Gdy bohater wisi na linie, plan A nad wodą jest przesunięty w dół i w dwóch liniach spod kamieni
i łańcucha wychodził pasek wody. `md_cz_water_lines` daje tym liniom stan wody (`NOWATERFIX` / `US_NOWATERFIX` wyłącza).
To świadoma różnica wobec modelu PC. Czy kreska jest na prawdziwej konsoli – nie sprawdzone: MAME w tej scenie zapętla się
w przerwaniach HBlank (`tools/mame_lua/cz_level.lua`, licznik VBlanku stoi na `$069B`), epizod 1 działa.

**Bez „LOADING xx%”** (decyzja użytkownika 22.12.2026): napis zaczynał się od 99 % i zaraz znikał; zostaje czarny ekran gry.

## Test całej gry (22.12.2026)

Miejsce gry = strona `$FFBFD0` (0–5) i kadr `$FFBFCF` (0–10); wyższe numery kadru dają ten sam obraz co ostatni prawidłowy.

**PC** (`tools/cz_panels.py`, 66 miejsc po 2300 klatek, bohater chodzi, bije i skacze, życie uzupełniane):
- renderer szybki wobec wzorcowego: 0 różnych pikseli we wszystkich 66;
- symulacja HBlanku: 0 nieznanych przerwań we wszystkich 66. Stan linii różni się od modelu linii w pojedynczych klatkach:
  gra kończy logikę już w trakcie obrazu (przejścia, zmiany palety), a w 5/0 działa poprawka szwu wody.
- Oba zakończenia (`tools/cz_endings.py`, `$FFBFD7` = 3 i 4 wpisane w walce 5/10): scenki i napisy końcowe, 0 różnych pikseli,
  0 nieznanych przerwań. Samego warunku zakończenia (uratowanie Alissy) test nie sprawdza.
- Śmierć bohatera (`tools/cz_death.py`, 4 warianty): 0 nieznanych przerwań.

**Amiga 1** (A1200 + Warp 1260, `tools/cz_tour.sh`, opcja `TOUR=420`: jedno uruchomienie, 66 miejsc po 7 s, ok. 11 minut):
- wszystkie 66 miejsc wczytane i rozegrane, dwa przebiegi; pułapki systemu 0, nieznane HBlanki 0, brak próbki 0, przerwy Pauli 0;
- `Avail FLUSH` przed i po: Chip i Fast równe co do bajta;
- zrzuty co 200 tyknięć obejrzane: obraz poprawny we wszystkich epizodach;
- „mignięcia” (klatka bez efektów w trakcie obrazu między dwiema z nimi): 2 na 22 462 klatki, oba przy 3/7. Różnica z PC w 3/9
  (raz na ok. 60 klatek brak palety wody) na Amidze nie występuje – to skutek późnego VBlanku w modelu PC.
- Skok do kadru: `$FFBFD7` = 1 (koniec próby), potem `$FFBF1E` (strona) i `$FFBF24` (kadr) wpisywane w czasie wczytywania;
  życie `$FFBF04` / `$FFBF18`, próby `$FFBF06`.

| Miejsca | Pominięte obrazy na 420 |
|---|---|
| 59 miejsc | 0–11 |
| 5/0, 5/4 (woda, pokład) | 16 |
| 2/0 (śnieg) | 35 |
| 2/1, 2/3, 2/4 (śnieg), 4/9 | 73–82 |

**Śnieg – przyczyna** (ślad klatka po klatce, `[tr]`, `TOURFROM=`): co 6. klatkę gra zmienia wzory kafelków śniegu i 851 komórek planu A
rysuje się od nowa: render 28–33 ms zamiast 6–10 ms, następny obraz przepada (ok. 50 obrazów/s zamiast 60). Do zrobienia: tańsze
przerysowanie komórek o wspólnym wzorze (rozkodowany kafelek raz, złożenie A + B od razu wierszami) albo zapamiętane fazy śniegu.
4/9 nie rozłożone na czynniki.

**Nie sprawdzone:** przejście gry od początku do końca bez skoków, warunek wyboru zakończenia, walki z bossami do końca, pad CD32,
start podwójnym kliknięciem, Amiga 2, ustawienia domyślne wobec MAME, muzyka na słuch.

**0.03** (22.12.2026): szybsza woda; wgrane pod ikonę na Amidze 1 (0.02 obok jako `ComixZone-0.02`, `ComixZoneNative-0.02`).

## Śnieg, wrak i glicz przy rozwijaniu tytułu (22.12.2026, wersja 0.04)

**Glicz w intrze** (zgłoszenie użytkownika: „jak rozwija się ekran gry, to widać glicz”). Zapis każdej klatki na Amidze 1
(`tools/cz_intro.sh`, porównanie z PC `tools/cz_intro.py`): w tyknięciach 901–903 jedna klatka miała ok. 38 tys. złych pikseli.
- Przyczyna: przy rozwijaniu HBlank gry bierze przewinięcie pionowe każdej linii z tablicy (wskaźnik `$FF0010`). Gdy gra liczy klatkę
  dłużej, port rysuje klatkę zapasową w tym samym VBlanku – druga symulacja zaczynała od końca tablicy i czytała dane spoza niej.
- Poprawka (`md/cz_raster.inc`): druga symulacja w tym samym VBlanku cofa wskaźnik na początek tablicy. Log: `[vsram]`.
- Przy okazji: paleta idzie do karty razem ze swoją klatką (`pal_load` / `pal_flush`), a nie jedno odświeżenie wcześniej;
  `PALNOW` = dawne zachowanie.
- Po poprawce żadnej zniekształconej klatki. Pierwsza klatka rozwijania (tyknięcia 845–850) nie ma identycznej na PC (657 pikseli):
  to wcześniejsza faza tego samego ruchu, której PC nie pokazuje. Użytkownik: „teraz jest OK”.

**Śnieg** (2/0, 2/1, 2/3, 2/4; co 6. klatkę 851 komórek planu A od nowa):
1. rozkodowane komórki pamiętane według wpisu (`s_acm`, 128 pozycji, `NOACMEMO`);
2. składanie A + B po 4 piksele (`NOCCFAST`);
3. zapis komórki do pamięci planu A odłożony, dopóki klatki idą w całości ze złożonych planów (`NOACLAZY`).

**Wrak** (4/9; ok. 97 linii na klatkę ma własną paletę): pióra linii wpisywane od razu przy składaniu planów, tablica 256 bajtów na linię
(`md_render_linelut`, `NOLINELUT`), pętla w asemblerze 68060 (`ll_map`). Ta sama pętla w C była wolniejsza od starej drogi (71 pominiętych).

| Amiga 1, 300 klatek | 0.03 | 0.04 |
|---|---|---|
| 2/1: pominięte obrazy | 52–55 | 4 |
| 2/1: klatka ze śniegiem od nowa | 28–33 ms | 20–22 ms |
| 4/9: pominięte obrazy | 62 | 21 |

4/9 dalej gubi co kilkanaście klatek obraz: render 15–17 ms przy budżecie 16,7 ms. Zostały linie planów (ok. 4–5 ms) i sprite'y (ok. 3,8 ms).

**Sprawdzenie 0.04:**
- PC: 66 kadrów i woda w 6 epizodach – 0 różnych pikseli; symulacja HBlanku w 66 kadrach i śmierć bohatera – 0 nieznanych przerwań.
- Amiga 1, 66 kadrów po 7 s z `RCHECK=211` (co 211. klatka porównana ze wzorcem, także z paletami linii): 157 klatek, 0 różnic;
  pułapki 0, mignięcia 0, brak próbki 0, przerwy Pauli 0, `Avail FLUSH` przed i po równe co do bajta.
- Pominięte obrazy na 420 w tym przebiegu (kontrola obrazu sama dokłada kilka): 62 miejsca do 19, 2/3 21, 2/4 20, 4/9 27, 5/0 23.
- Bajty ROM-u: 0 w obu programach i w repo. Na Amidze 1 pod ikoną 0.04, 0.03 obok (`ComixZone-0.03`, `ComixZoneNative-0.03`).

## Wrak 4/9 – dalsze przyspieszenie (22.12.2026, wersja 0.05)

Rozkład klatki (`[tourx]`, `tools/cz_kadr.sh`): 98 linii ma własną paletę, 185 linii idzie ze złożonych planów, tablice piór są takie same jak
w poprzedniej klatce w ok. 81 % klatek (przy dłuższym pobycie 97 %), po sprite'ach poprawiane było 339 pól po 32 piksele.
1. **Tablice piór z poprzedniej klatki**, gdy palety i linie się nie zmieniły (`cz_line_luts`).
2. **Złożone plany już po podmianie piór** (`s_cl`, `cl_line`, `NOLLCACHE`): przy przewijaniu w poziomie wiersz planu trafia na tę samą linię,
   więc przemalowują się tylko kolumny wchodzące na ekran. Wiersz z nową tablicą idzie raz starą drogą.
3. **Sprite'y palet, których tablice nie zmieniają, nie wymagają poprawiania** (`md_render_linelut_pal`): 339 → 0 pól na klatkę.

| Amiga 1, kadr 4/9 | 0.03 | 0.04 | 0.05 |
|---|---|---|---|
| pominięte obrazy na 300 (od wczytania) | 62 | 21 | 10 |
| pominięte obrazy na 2000 | – | – | 11 |
| render klatki (ślad 72 klatek) | 17–19 ms | 14,6 ms | 12,4 ms |

Zostało (średnio na klatkę): linie planów 4,5 ms (ogranicza je pamięć), sprite'y 2,4 ms, HBlank ze stanem linii 0,9 ms, wstęp 0,4 ms.
Test na PC: `tools/cz_opt.py`, wariant `US_LLTEST=2` (trzy tablice co 9 linii, układ zmieniany co 40 klatek).

**Sprawdzenie 0.05:**
- PC: 66 kadrów, woda w 6 epizodach i oba zakończenia – 0 różnych pikseli; śmierć bohatera i zakończenia – 0 nieznanych HBlanków.
- Amiga 1, 66 kadrów z `RCHECK=97`: 324 klatki porównane ze wzorcem (199 z paletami linii), 0 różnic; pułapki, mignięcia, braki próbek
  i przerwy Pauli 0; `Avail FLUSH` równe co do bajta. Pominięcia w tym przebiegu są zawyżone (jedno porównanie zajmuje kilka klatek).
- Śnieg 2/4 bez kontroli obrazu: 16 pominiętych na 300 (0.05); 0.05 przyspiesza wrak, śniegu nie zmienia.
- Bajty ROM-u: 0. Pod ikoną na Amidze 1: 0.05, obok 0.04 (`ComixZone-0.04`, `ComixZoneNative-0.04`).

## Śnieg – zapamiętane fazy (22.12.2026, wersja 0.06)

Na PC policzone: wzory płatków chodzą w kółko, **12 faz** co 6 klatek (2/0, 2/1, 2/3, 2/4). Zamiast składać ok. 800 komórek przy każdej zmianie:
1. **Bufor złożonych planów na fazę** (`cc_phase`, do 12 buforów, przydzielane dopiero przy pierwszej fazie; `NOCCPHASE`). Komórka ma klucz: numer treści
   kafelka A (te same piksele = ten sam numer, `aci_get`) i licznik przerysowań komórki B. Zgodny klucz = nic nie trzeba składać.
2. **Następna faza na zapas** (`cc_ahead`, `NOCCPRE`): kolumny, które weszły na ekran, dorysowywane po 8 wierszy komórek w klatkach bez zmiany wzorów.

Próby nieudane po drodze (Amiga 1, 2/4, pominięte na 300): wybór fazy po próbce komórek 22; po podmienionych kafelkach 26. Przyczyna:
tablica treści (512 miejsc) była pełna i nowy wpis wypierał zawsze to samo miejsce, więc dwa wzory dostawały w kółko nowe numery.
Teraz 1024 miejsca i wypieranie najdawniej używanego: na PC 13 nowych faz zamiast 64.

| Amiga 1, kadr 2/4 | 0.03 | 0.04 | 0.05 | 0.06 |
|---|---|---|---|---|
| pominięte obrazy | 73–82 na 420 | 20 na 420 (z kontrolą obrazu) | 16 na 300 | 12 na 300, **11 na 900** |
| klatka ze zmianą wzorów | – | – | 20–25 ms | **15,4 ms** (średnia z 900, z początkiem) |

Pominięcia zostały na początku kadru, zanim powstanie 12 faz (ok. 1,2 s); w ostatnich 72 klatkach śladu 0. Koszt: do ok. 3 MB Fast RAM.

**Sprawdzenie 0.06:**
- PC: 66 kadrów, woda i oba zakończenia – 0 różnych pikseli; HBlank w 66 kadrach, śmierć bohatera i zakończenia – 0 nieznanych.
- Amiga 1, 66 kadrów z `RCHECK=97`: 327 klatek porównanych ze wzorcem (194 z paletami linii), 0 różnic; pułapki, mignięcia, braki próbek
  i przerwy Pauli 0; `Avail FLUSH` równe co do bajta. Bajty ROM-u: 0 (2 programy, 289 plików w gicie).
- Inne kadry w 0.06 (Amiga 1, 300 tyknięć, jeden przebieg): 2/1 – 5 pominiętych (0.04: 4), klatka ze zmianą wzorów średnio 17,6 ms (0.04: 20–22);
  4/9 – 12 (0.05: 10). Na początku kadru bez zysku, różnice 1–2 obrazów to rozrzut pomiaru.
- W pełnym przebiegu z `RCHECK=97` najwięcej pominięć na 420: 5/0 28, 2/3 26, 4/9 24, 2/1 21, 3/6 21 (zawyżone przez kontrolę obrazu).
- Pod ikoną na Amidze 1: 0.06 (oba programy porównane bajt w bajt), 0.05 obok (`ComixZone-0.05`, `ComixZoneNative-0.05`).
- Gra użytkownika na 0.06 (Amiga 1, z okna startowego, ok. 80 s): pad CD32 rozpoznany (`$10020000`, Start = Play zadziałał 9 razy), pułapki,
  nieznane HBlanki, mignięcia, braki próbek i przerwy Pauli 0. Dłuższe granie: testerzy (decyzja użytkownika 22.12.2026).

## Paczka dla testerów (22.12.2026, wersja 0.07)

- `sh tools/make_release.sh` → `releases/amiga/ComixZone-0.07.zip` (publiczny układ, bez ROM-u i nagrań, 345 KB) i `private/ComixZone-0.07-full.zip`
  (ROM, 197 nagrań z `index.txt`, `doc/Testers.txt` z listą dla testerów; 167 MB, tylko PC i RP4). Tekst paczki: `docs/release/amiga/`.
- 0.07 = 0.06 z poprawionym tekstem okienka o pamięci: z dźwiękiem ok. 64 MB (efekty 32 MB, dwa utwory do 10 MB, śnieg 3 MB).
- `make_zip.py`: bit E mają `ComixZone`, `ComixZoneNative`, `WarpReport` (lista nazw była jeszcze z Earthworm Jim).
- 22 pliki `.snd` spoza indeksu (3 MB) nie wchodzą do paczki.
- Test na Amidze 1: publiczny ZIP rozpakowany `UnZip` w `RAM:`, bity E na programach, pliki po skopiowaniu zgodne bajt w bajt, start z okna
  startowego (przełącznik `ComixZoneAutoPlay`), Esc; pułapki, braki próbek i przerwy Pauli 0, pamięć po wyjściu nie mniejsza niż przed. Gra z dźwiękiem
  zajmuje w intrze ok. 48 MB Fast. Pełny ZIP na Amidze nie sprawdzony (AmiAgent go nie przeniesie) – instalacja przez WARP HUB po wysłaniu na RP4.
- Opis i kafelek na RP4: `private/rp4/comixzone.txt`, `.png` (układ gry prywatnej, bez `REPO`). Pod ikoną na Amidze 1: 0.07, 0.06 obok.
- **RP4 (22.12.2026, przez koordynatora, na prośbę użytkownika):** pełna paczka 0.07 w prywatnym źródle WARP HUB (klucz `comixzone`, bez kodu dostępu tylko
  do tej gry); serwer zgłoszeń przyjmuje przedrostek `ComixZone-`. Instalacja przez WARP HUB 0.32 na Amidze 1 do `WorkSD:Games/ComixZone`: 224 pliki,
  nazwy i rozmiary jak w ZIP-ie, treść 33 plików porównana bajt w bajt, bity E dobre; gra startuje z ROM-em i dźwiękiem, pamięć po wyjściu równa.
  Nie sprawdzone: wysłanie zgłoszenia F10 na serwer.
- F10 na Amidze 1 (0.07 z RP4): gra staje, `user/bug001` z trzema plikami, okno WarpReport na Workbenchu z listą plików; po zamknięciu okna gra
  wraca, pułapki 0. Te same pliki wysłane trybem `SEND` WarpReporta: serwer przyjął zgłoszenie nr 70 (testowe). Przycisk „Send” myszą nie sprawdzony.
- **Testerzy (23.12.2026):** dłuższe granie w 0.07 robią testerzy, błędy zgłaszają przez F10.
- **GitHub (decyzja użytkownika 23.12.2026):** publiczne wydanie 0.07, bez ROM-u i nagrań: `README.md`, `tools/push_public.sh`
  (jeden commit z drzewem bez plików z `tools/public_exclude.txt`; historia mastera zostaje na PC).
