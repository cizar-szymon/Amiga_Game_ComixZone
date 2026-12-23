/* Comix Zone (USA) – adresy w kodzie i RAM-ie gry (22.12.2026, docs/PORTING.md). Bez bajtów ROM-u: miejsca łatek
   sprawdzane sumą FNV-1a. Wszystkie łatki leżą powyżej $1000 (strona-cień bez zmian). */
#ifndef CZ_GAME_H
#define CZ_GAME_H
#define CZ_ROM_SIZE      0x200000u
#define CZ_RESET_PC      0x1E3B1Au     /* reset; wektory 2-10 też tu prowadzą */
/* łatki: adres, długość sprawdzanych bajtów, suma FNV-1a (tools/cz_patch_sums.py) */
#define CZ_P_A7ZERO      0x1E3C1Au     /* suba.l a7,a7 → nop (stos zostaje w Fast RAM-ie) */
#define CZ_P_A7TOP       0x1E3C4Au     /* lea $FFF8.w,a7 ; movea.l a7,a1 (6 B) → jsr cz_hal_sp */
#define CZ_P_STACK1      0x002186u     /* tworzenie zadania: lea (a0,d0.w),a3 ; move.l #$2258,-(a3) (10 B) → jsr cz_hal_stk */
#define CZ_P_STACK2      0x0021DCu     /* drugie tworzenie zadania, to samo */
#define CZ_P_VBSTACK     0x00232Au     /* lea $FFFF0100.l,a7 (stos VBlanku) → Fast RAM */
#define CZ_P_VBSTACK2    0x002336u     /* lea $FFFF0180.l,a7 (VBlank zagnieżdżony) → Fast RAM */
#define CZ_P_MAINLOOP    0x1E3D2Au     /* pętla główna (14 B) → jsr cz_hal_main ; jsr $2230.w ; bra */
#define CZ_P_WAITVB      0x0025FEu     /* czekanie na koniec VBlanku (6 B) → jsr cz_hal_ingame (raz na klatkę rozgrywki) */
#define CZ_P_RAMCODE     0x1CBD58u     /* po wgraniu kodu pod $826E: move.l #$FFFF01B4,$826A.w (8 B) → jsr cz_hal_ramcode ; nop */
/* TRAP #1: słowo po instrukcji = odległość od tej tablicy skryptów animacji ($1CE58A) */
#define CZ_TRAP1_BASE    0x138E0Eu
#define CZ_BG_TILES      0x1CCBEAu     /* zadanie tła: rozpakowanie kafelków ($8306 sztuk) */
#define CZ_BG_ANIM       0x1CD166u     /* zadanie tła: klatki animacji (lista $BDBC) */
/* RAM gry (offsety od $FF0000) */
#define CZ_LOOPCNT       0x8006u       /* obroty pętli głównej */
#define CZ_Q_BG          0x8050u       /* kolejka zadań tła */
#define CZ_TILES_LEFT    0x8306u       /* kafelki do rozpakowania (zadanie tła $1CCBEA) */
#define CZ_ANIM_HEAD     0xBDBCu       /* lista klatek animacji do rozpakowania (zadanie tła $1CD166) */
#define CZ_ANIM_NEXT     0xBDBEu
#define CZ_ANIM_BUF      0xBE7Eu
#define CZ_DMA_FREE      0x01B2u       /* wolne miejsce w budżecie DMA klatki; < $800 = czekanie na VBlank */
#define CZ_EPISODE       0xBFD0u       /* epizod 0-5 (testy) */
#define CZ_PAUSE         0xBFD6u
#define CZ_ENDFLAG       0xBFD7u
#define CZ_EPISODES      6
#endif
