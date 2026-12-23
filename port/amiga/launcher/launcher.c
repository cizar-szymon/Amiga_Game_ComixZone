/* Comix Zone – okno startowe (GadTools), z Comix Zone (22.12.2026).
 *
 * Jeden gracz, klawiatura USB albo pad CD32 (7 przycisków) – joysticka nie ma (decyzja użytkownika 22.12.2026: gra
 * widzi pad 6-przyciskowy, joystick ma za mało przycisków). Obok każdej akcji (kierunki, cios, skok, blok,
 * przedmioty 1-3, Start = pauza) pole z klawiszem / przyciskiem zmieniane przyciskiem „Zmien” i lampka.
 * „Graj” zapisuje ustawienia (PROGDIR:ComixZone.prefs), uruchamia PROGDIR:ComixZoneNative z opcjami i kończy pracę.
 * Język według systemu (locale.library): polski bez znaków diakrytycznych (czcionki Workbencha mają Latin-1),
 * inaczej angielski.
 */
#include <exec/types.h>
#include <exec/memory.h>
#include <intuition/intuition.h>
#include <intuition/gadgetclass.h>
#include <libraries/gadtools.h>
#include <libraries/locale.h>
#include <graphics/text.h>
#include <dos/dos.h>
#include <dos/dostags.h>
#include <dos/var.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/gadtools.h>
#include <proto/graphics.h>
#include <proto/dos.h>
#include <proto/locale.h>
#include <libraries/lowlevel.h>
#include <proto/lowlevel.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct IntuitionBase *IntuitionBase = NULL;
struct GfxBase       *GfxBase = NULL;
struct Library       *GadToolsBase = NULL;
struct LocaleBase    *LocaleBase = NULL;
struct Library       *LowLevelBase = NULL;

#include "../version.h"
/* $VER programu z ikoną = wersja wydania (WARP HUB czyta ją z głównego programu) */
static const char vers[] __attribute__((used)) = "$VER: ComixZone " US_VERSION " (" US_DATE ")";

/* ------------------------------------------------------------------ teksty */
enum { T_TITLE, T_SOUND, T_OUTPUT, T_CONTROL, T_DEVICE, T_PLAYER1, T_PLAYER2, T_CHANGE,
       T_PLAY, T_SAVE, T_QUIT, T_DEFAULT, T_PRESS, T_PRESSPAD, T_NOGAME, T_NOROM,
       T_NOTE1, T_NOTE2, T_NOTE3, T_PORTJOY, T_PORTMOUSE, T_LANG, T_PADPIC, T_NOPIC, T_COUNT };
static const char *txt_pl[T_COUNT] = {
    "Comix Zone " US_VERSION " - ustawienia", "Dzwiek", "Dzwiek:", "Sterowanie", "Urzadzenie",
    "Gracz 1", "Gracz 2", "Zmien", "Graj", "Zapisz", "Wyjdz", "Domyslne",
    "Nacisnij klawisz...", "Nacisnij przycisk...",
    "Nie mozna uruchomic gry (ComixZoneNative).",
    "Brak ROM-u gry.\nWloz zrzut kartridza Comix Zone (USA)\njako rom/comixzone.md (2 MB) - patrz doc/Install.txt.",
    "Start (Play) w grze = pauza.",
    "Esc = koniec gry, F10 = zgloszenie bledu.",
    "Klawiatura: tylko podlaczona przez USB.",
    "port joysticka", "port myszy", "Napisy w grze:", "Pad CD32...",
    "Brak obrazka pada (doc/ComixZone_pad_pl.iff)\nalbo programu SYS:Utilities/MultiView." };
static const char *txt_en[T_COUNT] = {
    "Comix Zone " US_VERSION " - settings", "Sound", "Sound:", "Controls", "Device",
    "Player 1", "Player 2", "Change", "Play", "Save", "Quit", "Default",
    "Press a key...", "Press a button...",
    "Cannot start the game (ComixZoneNative).",
    "The game ROM is missing.\nPut your dump of the Comix Zone (USA) cartridge\nas rom/comixzone.md (2 MB) - see doc/Install.txt.",
    "Start (Play) during the game = pause.",
    "Esc = quit, F10 = bug report.",
    "Keyboard: only one connected through USB.",
    "joystick port", "mouse port", "Game texts:", "CD32 pad...",
    "The pad picture (doc/ComixZone_pad_en.iff)\nor SYS:Utilities/MultiView is missing." };
static const char **T = txt_en;

#define NA 11                                      /* akcje: 0-3 kierunki, 4 cios (A), 5 skok (B), 6 blok (C), 7-9 przedmioty (X, Y, Z), 10 Start */
#define NB 7                                       /* akcje na przyciskach pada (4-10) */
#define NP 1                                       /* jeden gracz */
static const char *act_pl[NA] = { "Gora", "Dol", "Lewo", "Prawo", "Cios", "Skok", "Blok",
                                  "Przedmiot 1", "Przedmiot 2", "Przedmiot 3", "Start / pauza" };
static const char *act_en[NA] = { "Up", "Down", "Left", "Right", "Attack", "Jump", "Block",
                                  "Item 1", "Item 2", "Item 3", "Start / pause" };
static const char **ACT = act_en;

enum { D_KEYB = 0, D_CD32 };
static const char *dev_opt[2] = { "KEYBOARD", "CD32" };
static STRPTR dev1_pl[] = { "Klawiatura USB", "Pad CD32", NULL };
static STRPTR dev1_en[] = { "USB keyboard", "CD32 pad", NULL };
static STRPTR out_lbl[] = { "Paula", "AHI", NULL };
/* przyciski pada CD32 (indeksy w PADBTN): 0 czerwony, 1 niebieski, 2 zielony, 3 żółty, 4 Play, 5 L, 6 R */
static const char *padname_pl[7] = { "Czerwony", "Niebieski", "Zielony", "Zolty", "Play", "L", "R" };
static const char *padname_en[7] = { "Red", "Blue", "Green", "Yellow", "Play", "L", "R" };
static const ULONG padbit[7] = { JPF_BUTTON_RED, JPF_BUTTON_BLUE, JPF_BUTTON_GREEN, JPF_BUTTON_YELLOW,
                                 JPF_BUTTON_PLAY, JPF_BUTTON_REVERSE, JPF_BUTTON_FORWARD };
/* strzałki, Z cios, X skok, C blok, A / S / D przedmioty, P Start = pauza (Return też zawsze działa jako Start) */
static const UBYTE def_keys[NA] = { 0x4C, 0x4D, 0x4F, 0x4E, 0x31, 0x32, 0x33, 0x20, 0x21, 0x22, 0x19 };
static const UBYTE def_pad[NB] = { 0, 1, 2, 3, 5, 6, 4 };   /* cios czerwony, skok niebieski, blok zielony, przedmioty żółty / L / R, Start Play */

/* ---------------------------------------------------------------- ustawienia */
static struct {
    int ahi;
    int dev[NP];                                   /* D_* */
    UBYTE keys[NA];                                /* klawiatura */
    UBYTE pad[NP][NB];                             /* pad CD32: akcje 4-10 */
} P;

#define PREFS_FILE "PROGDIR:ComixZone.prefs"

static void prefs_default(void)
{
    P.ahi = 0; P.dev[0] = D_KEYB;
    memcpy(P.keys, def_keys, NA);
    memcpy(P.pad[0], def_pad, NB);
}
static void prefs_load(void)
{
    FILE *f = fopen(PREFS_FILE, "r");
    char line[160];
    prefs_default();
    if (!f) return;
    while (fgets(line, sizeof line, f)) {
        char *v = strchr(line, '=');
        if (!v) continue;
        *v++ = 0;
        if (!strcmp(line, "SOUND")) P.ahi = !strncmp(v, "AHI", 3);
        else if (!strcmp(line, "CONTROL")) P.dev[0] = !strncmp(v, "CD32", 4) ? D_CD32 : D_KEYB;
        else if (!strcmp(line, "KEYS")) {
            for (int a = 0; a < NA; a++) {
                P.keys[a] = (UBYTE)(strtoul(v, NULL, 16) & 0x7F);
                v = strchr(v, ','); if (!v) break; v++;
            }
        }
        else if (!strcmp(line, "PADBTN")) {
            for (int a = 0; a < NB; a++) {
                int b = atoi(v); if (b >= 0 && b < 7) P.pad[0][a] = (UBYTE)b;
                v = strchr(v, ','); if (!v) break; v++;
            }
        }
    }
    fclose(f);
}
static void keys_text(char *b)                     /* kody klawiszy po przecinku (prefs i KEYS= gry) */
{
    for (int a = 0; a < NA; a++) b += sprintf(b, "%s%02X", a ? "," : "", P.keys[a]);
}
static void prefs_save(void)
{
    FILE *f = fopen(PREFS_FILE, "w");
    char k[64];
    if (!f) return;
    keys_text(k);
    const UBYTE *b = P.pad[0];
    fprintf(f, "SOUND=%s\nCONTROL=%s\nKEYS=%s\nPADBTN=%d,%d,%d,%d,%d,%d,%d\n", P.ahi ? "AHI" : "PAULA",
            dev_opt[P.dev[0]], k, b[0], b[1], b[2], b[3], b[4], b[5], b[6]);
    fclose(f);
}
static int port_of(int p) { (void)p; return 1; }   /* port joysticka */

/* ------------------------------------------------------- nazwy klawiszy */
static const struct { UBYTE code; const char *name; } keynames[] = {
    {0x00,"`"},{0x01,"1"},{0x02,"2"},{0x03,"3"},{0x04,"4"},{0x05,"5"},{0x06,"6"},{0x07,"7"},{0x08,"8"},
    {0x09,"9"},{0x0A,"0"},{0x0B,"-"},{0x0C,"="},{0x0D,"\\"},{0x0F,"Num 0"},
    {0x10,"Q"},{0x11,"W"},{0x12,"E"},{0x13,"R"},{0x14,"T"},{0x15,"Y"},{0x16,"U"},{0x17,"I"},{0x18,"O"},
    {0x19,"P"},{0x1A,"["},{0x1B,"]"},{0x1D,"Num 1"},{0x1E,"Num 2"},{0x1F,"Num 3"},
    {0x20,"A"},{0x21,"S"},{0x22,"D"},{0x23,"F"},{0x24,"G"},{0x25,"H"},{0x26,"J"},{0x27,"K"},{0x28,"L"},
    {0x29,";"},{0x2A,"'"},{0x2D,"Num 4"},{0x2E,"Num 5"},{0x2F,"Num 6"},
    {0x31,"Z"},{0x32,"X"},{0x33,"C"},{0x34,"V"},{0x35,"B"},{0x36,"N"},{0x37,"M"},{0x38,","},{0x39,"."},
    {0x3A,"/"},{0x3C,"Num ."},{0x3D,"Num 7"},{0x3E,"Num 8"},{0x3F,"Num 9"},
    {0x40,"Space"},{0x41,"Backspace"},{0x42,"Tab"},{0x43,"Num Enter"},{0x44,"Return"},{0x46,"Del"},
    {0x4A,"Num -"},{0x4C,"Cursor Up"},{0x4D,"Cursor Down"},{0x4E,"Cursor Right"},{0x4F,"Cursor Left"},
    {0x50,"F1"},{0x51,"F2"},{0x52,"F3"},{0x53,"F4"},{0x54,"F5"},{0x55,"F6"},{0x56,"F7"},{0x57,"F8"},
    {0x58,"F9"},{0x5A,"Num ("},{0x5B,"Num )"},{0x5C,"Num /"},{0x5D,"Num *"},{0x5E,"Num +"},
    {0x60,"Left Shift"},{0x61,"Right Shift"},{0x62,"Caps Lock"},{0x63,"Ctrl"},
    {0x64,"Left Alt"},{0x65,"Right Alt"},{0x66,"Left Amiga"},{0x67,"Right Amiga"},
};
static const char *keyname(UBYTE c, char *buf)
{
    c &= 0x7F;
    for (unsigned i = 0; i < sizeof keynames / sizeof keynames[0]; i++)
        if (keynames[i].code == c) return keynames[i].name;
    sprintf(buf, "$%02X", c);
    return buf;
}
static int key_reserved(UBYTE c) { c &= 0x7F; return c == 0x45 || c == 0x59 || c == 0x5F; }   /* Esc, F10, Help */

/* ------------------------------------------------------------------ okno */
enum { G_OUT = 1, G_DEV0 = 2, G_PLAY = 10, G_SAVE, G_QUIT, G_DEFAULT, G_PADPIC, G_CHG = 100 };
static struct Screen *scr;
static APTR vi;
static struct Gadget *glist, *g_dev[2], *g_fld[2][NA], *g_chg[2][NA];
static struct Window *win;
static int wait_p = -1, wait_a = -1, wait_pad = 0;   /* pole czekające na klawisz / przycisk */
static ULONG pad_prev = 0;
static char fbuf[2][NA][24];
static WORD row_y[NA], col_x[2], sec_y[3], sec_h[3], win_w, fh;
#define FW 128
#define CW 64
static UBYTE lamp_key[2][NA], lamp_joy[2][NA], lamp_shown[2][NA];

static int fld_change(int p, int a) { return P.dev[p] == D_KEYB || a >= 4; }   /* kierunki pada są stałe */
static const char *fld_text(int p, int a)
{
    int pl = (T == txt_pl);
    if (wait_p == p && wait_a == a) return T[wait_pad ? T_PRESSPAD : T_PRESS];
    if (P.dev[p] == D_KEYB) return keyname(P.keys[a], fbuf[p][a]);
    if (a < 4) return pl ? "Krzyzak" : "D-pad";
    return (pl ? padname_pl : padname_en)[P.pad[p][a - 4]];
}
static void show_fields(void)
{
    for (int p = 0; p < NP; p++)
        for (int a = 0; a < NA; a++) {
            GT_SetGadgetAttrs(g_fld[p][a], win, NULL, GTTX_Text, (ULONG)fld_text(p, a), TAG_DONE);
            GT_SetGadgetAttrs(g_chg[p][a], win, NULL, GA_Disabled, !fld_change(p, a), TAG_DONE);
        }
}
static void draw_lamps(int force)
{
    struct RastPort *rp = win->RPort;
    for (int p = 0; p < NP; p++)
        for (int a = 0; a < NA; a++) {
            UBYTE st = (lamp_key[p][a] || lamp_joy[p][a]) ? 2 : 0;
            if (!force && st == lamp_shown[p][a]) continue;
            lamp_shown[p][a] = st;
            int x = col_x[p] + FW + 6 + CW + 8, y = row_y[a] + (fh - 3) / 2;   /* na prawo od „Zmien” */
            SetAPen(rp, st); RectFill(rp, x, y, x + 7, y + 6);
            SetAPen(rp, 1);
            Move(rp, x, y); Draw(rp, x + 7, y); Draw(rp, x + 7, y + 6); Draw(rp, x, y + 6); Draw(rp, x, y);
        }
}
static void ports_setup(void)
{
    if (P.dev[0] != D_CD32) return;
    if (!LowLevelBase) LowLevelBase = OpenLibrary("lowlevel.library", 40);
    if (LowLevelBase) SetJoyPortAttrs(port_of(0), SJA_Type, SJA_TYPE_GAMECTLR, TAG_DONE);
}
/* pad w oknie: lampki tak jak w grze */
static void poll_joy(void)
{
    memset(lamp_joy, 0, sizeof lamp_joy);
    if (!LowLevelBase || P.dev[0] != D_CD32) return;
    ULONG st = ReadJoyPort(port_of(0));
    UBYTE *l = lamp_joy[0];
    l[0] = (st & JPF_JOY_UP) != 0;   l[1] = (st & JPF_JOY_DOWN) != 0;
    l[2] = (st & JPF_JOY_LEFT) != 0; l[3] = (st & JPF_JOY_RIGHT) != 0;
    for (int k = 0; k < NB; k++) if (st & padbit[P.pad[0][k]]) l[4 + k] = 1;
}
static void draw_frames(void)
{
    struct RastPort *rp = win->RPort;
    char t[96];
    for (int i = 0; i < 2; i++)
        DrawBevelBox(rp, 8, sec_y[i], win_w - 16, sec_h[i], GT_VisualInfo, (ULONG)vi, GTBB_Recessed, TRUE, TAG_DONE);
    SetAPen(rp, 1);
    Move(rp, 16, sec_y[0] - 3); Text(rp, T[T_SOUND], strlen(T[T_SOUND]));
    Move(rp, 16, sec_y[1] - 3); Text(rp, T[T_CONTROL], strlen(T[T_CONTROL]));
    Move(rp, 20, sec_y[0] + 6 + rp->TxBaseline); Text(rp, T[T_OUTPUT], strlen(T[T_OUTPUT]));
    /* nagłówki kolumn z portem */
    for (int p = 0; p < NP; p++) {
        SetAPen(rp, 0); RectFill(rp, col_x[p], sec_y[1] + 4, col_x[p] + 200, sec_y[1] + 5 + fh);
        SetAPen(rp, 1);
        if (P.dev[p] == D_CD32) snprintf(t, sizeof t, "%s (%s)", T[T_PLAYER1 + p], T[port_of(p) ? T_PORTJOY : T_PORTMOUSE]);
        else snprintf(t, sizeof t, "%s", T[T_PLAYER1 + p]);
        Move(rp, col_x[p], sec_y[1] + 5 + rp->TxBaseline); Text(rp, t, strlen(t));
    }
    Move(rp, 16, sec_y[2] + rp->TxBaseline); Text(rp, T[T_NOTE1], strlen(T[T_NOTE1]));
    Move(rp, 16, sec_y[2] + fh + 2 + rp->TxBaseline); Text(rp, T[T_NOTE2], strlen(T[T_NOTE2]));
    /* klawiatura Amigi działa w grach źle – tylko klawiatura USB (użytkownik 13.12.2026) */
    Move(rp, 16, sec_y[2] + 2 * (fh + 2) + rp->TxBaseline); Text(rp, T[T_NOTE3], strlen(T[T_NOTE3]));
}

static int open_window(void)
{
    struct NewGadget ng;
    struct Gadget *g;
    scr = LockPubScreen(NULL);
    if (!scr) return 0;
    vi = GetVisualInfo(scr, TAG_DONE);
    struct TextAttr *ta = scr->Font;
    fh = ta->ta_YSize;
    WORD row_h = fh + 6;
    int top = scr->WBorTop + fh + 1;
    const int fw = FW, cw = CW;                    /* pole, przycisk „Zmień” */
    /* kolumna nazw akcji tak szeroka jak najdłuższa nazwa w czcionce ekranu */
    int lw = TextLength(&scr->RastPort, (STRPTR)T[T_DEVICE], strlen(T[T_DEVICE]));
    for (int a = 0; a < NA; a++) {
        int w = TextLength(&scr->RastPort, (STRPTR)ACT[a], strlen(ACT[a]));
        if (w > lw) lw = w;
    }
    col_x[0] = 16 + lw + 8;
    col_x[1] = col_x[0] + fw + 6 + cw + 28;
    win_w = col_x[1];                              /* jeden gracz: jedna kolumna */
    {   /* podpowiedzi pod listą muszą się zmieścić (były ucięte z prawej): czcionka ekranu i domyślna okna */
        struct RastPort trp; InitRastPort(&trp); SetFont(&trp, GfxBase->DefaultFont);
        for (int t = T_NOTE1; t <= T_NOTE3; t++) {
            int n = strlen(T[t]);
            int w1 = TextLength(&scr->RastPort, (STRPTR)T[t], n), w2 = TextLength(&trp, (STRPTR)T[t], n);
            int w = 16 + (w1 > w2 ? w1 : w2) + 16;
            if (w > win_w) win_w = w;
        }
    }
    /* napisy gry tylko angielskie (decyzja użytkownika 11.12.2026: po polsku tylko okno startowe, według
       języka systemu) – bez wyboru „Napisy w grze” */

    g = CreateContext(&glist);
    memset(&ng, 0, sizeof ng);
    ng.ng_TextAttr = ta; ng.ng_VisualInfo = vi;

    int y = top + fh + 10;
    sec_y[0] = y - 4;
    ng.ng_LeftEdge = 110; ng.ng_TopEdge = y + 2; ng.ng_Width = 17; ng.ng_Height = fh + 1;
    ng.ng_GadgetID = G_OUT; ng.ng_Flags = PLACETEXT_RIGHT;
    g = CreateGadget(MX_KIND, g, &ng, GTMX_Labels, (ULONG)out_lbl, GTMX_Active, P.ahi, GTMX_Spacing, 4, TAG_DONE);
    y += 2 * (fh + 5) + 6;
    sec_h[0] = y - sec_y[0];

    y += fh + 10;
    sec_y[1] = y - 4;
    y += fh + 6;                                   /* nagłówki kolumn (draw_frames) */
    for (int p = 0; p < NP; p++) {
        ng.ng_LeftEdge = col_x[p]; ng.ng_TopEdge = y; ng.ng_Width = fw + 6 + cw; ng.ng_Height = fh + 6;
        ng.ng_GadgetText = (UBYTE *)(p == 0 ? T[T_DEVICE] : NULL); ng.ng_GadgetID = G_DEV0 + p;
        ng.ng_Flags = PLACETEXT_LEFT;
        STRPTR *lab = T == txt_pl ? dev1_pl : dev1_en;
        g = g_dev[p] = CreateGadget(CYCLE_KIND, g, &ng, GTCY_Labels, (ULONG)lab,
                                    GTCY_Active, P.dev[p], TAG_DONE);
    }
    y += row_h + 8;
    for (int a = 0; a < NA; a++) {
        row_y[a] = y;
        for (int p = 0; p < NP; p++) {
            ng.ng_LeftEdge = col_x[p]; ng.ng_TopEdge = y; ng.ng_Width = fw; ng.ng_Height = fh + 4;
            ng.ng_GadgetText = (UBYTE *)(p == 0 ? ACT[a] : NULL); ng.ng_GadgetID = 0;
            ng.ng_Flags = PLACETEXT_LEFT;
            g = g_fld[p][a] = CreateGadget(TEXT_KIND, g, &ng, GTTX_Text, (ULONG)"", GTTX_Border, TRUE, TAG_DONE);
            ng.ng_LeftEdge = col_x[p] + fw + 6; ng.ng_Width = cw; ng.ng_GadgetText = (UBYTE *)T[T_CHANGE];
            ng.ng_GadgetID = G_CHG + p * 20 + a; ng.ng_Flags = PLACETEXT_IN;
            g = g_chg[p][a] = CreateGadget(BUTTON_KIND, g, &ng, TAG_DONE);
        }
        y += row_h;
    }
    y += 4;
    ng.ng_LeftEdge = col_x[0] + fw + 6; ng.ng_TopEdge = y; ng.ng_Width = cw; ng.ng_Height = fh + 4;
    ng.ng_GadgetText = (UBYTE *)T[T_DEFAULT]; ng.ng_GadgetID = G_DEFAULT; ng.ng_Flags = PLACETEXT_IN;
    g = CreateGadget(BUTTON_KIND, g, &ng, TAG_DONE);
    /* obrazek sterowania padem CD32 w MultiView (decyzja użytkownika 19.12.2026, wzór AvPJaguar) */
    ng.ng_LeftEdge = col_x[0]; ng.ng_Width = fw; ng.ng_GadgetText = (UBYTE *)T[T_PADPIC]; ng.ng_GadgetID = G_PADPIC;
    g = CreateGadget(BUTTON_KIND, g, &ng, TAG_DONE);
    y += row_h + 4;
    sec_h[1] = y - sec_y[1];

    y += 6;
    sec_y[2] = y;
    y += 3 * (fh + 2) + 8;
    int bwid = (win_w - 16 - 2 * 12) / 3;
    const int ids[3] = { G_PLAY, G_SAVE, G_QUIT };
    const int tx[3] = { T_PLAY, T_SAVE, T_QUIT };
    for (int i = 0; i < 3; i++) {
        ng.ng_LeftEdge = 8 + i * (bwid + 12); ng.ng_TopEdge = y; ng.ng_Width = bwid; ng.ng_Height = fh + 8;
        ng.ng_GadgetText = (UBYTE *)T[tx[i]]; ng.ng_GadgetID = ids[i]; ng.ng_Flags = PLACETEXT_IN;
        g = CreateGadget(BUTTON_KIND, g, &ng, TAG_DONE);
    }
    y += fh + 8 + 8 + scr->WBorBottom;
    if (!g) return 0;

    win = OpenWindowTags(NULL, WA_Title, (ULONG)T[T_TITLE], WA_Gadgets, (ULONG)glist,
                         WA_Left, (scr->Width - win_w) / 2, WA_Top, (scr->Height - y) / 3,
                         WA_Width, win_w, WA_Height, y,
                         WA_DragBar, TRUE, WA_DepthGadget, TRUE, WA_CloseGadget, TRUE, WA_Activate, TRUE,
                         WA_PubScreen, (ULONG)scr,
                         WA_IDCMP, IDCMP_CLOSEWINDOW | IDCMP_GADGETUP | IDCMP_GADGETDOWN | IDCMP_RAWKEY |
                                   IDCMP_REFRESHWINDOW | IDCMP_INTUITICKS |
                                   MXIDCMP | CYCLEIDCMP | BUTTONIDCMP,
                         TAG_DONE);
    if (!win) return 0;
    GT_RefreshWindow(win, NULL);
    draw_frames();
    show_fields();
    memset(lamp_key, 0, sizeof lamp_key);
    ports_setup();
    draw_lamps(1);
    return 1;
}

static void close_window(void)
{
    if (win) { CloseWindow(win); win = NULL; }
    if (glist) { FreeGadgets(glist); glist = NULL; }
    if (vi) { FreeVisualInfo(vi); vi = NULL; }
    if (scr) { UnlockPubScreen(NULL, scr); scr = NULL; }
}

static void wait_cancel(void)
{
    if (wait_p < 0) return;
    int p = wait_p, a = wait_a;
    wait_p = wait_a = -1; wait_pad = 0;
    GT_SetGadgetAttrs(g_fld[p][a], win, NULL, GTTX_Text, (ULONG)fld_text(p, a), TAG_DONE);
}
static void key_assign(int p, int a, UBYTE code) { (void)p; P.keys[a] = code; }
static void key_lamps(UBYTE k, int down)
{
    if (P.dev[0] != D_KEYB) return;
    for (int a = 0; a < NA; a++) if (P.keys[a] == k) lamp_key[0][a] = (UBYTE)down;
}
static void dev_changed(int p, int d)
{
    P.dev[p] = d ? D_CD32 : D_KEYB;
    wait_cancel();
    ports_setup();
    memset(lamp_key, 0, sizeof lamp_key);
    show_fields(); draw_frames(); draw_lamps(1);
}

static int run_game(void)
{
    char cmd[900], dir[256] = "";
    /* Pełna ścieżka katalogu gry: „PROGDIR:” w poleceniu dla SystemTags rozwiązuje nowa powłoka,
       nie ten program – wtedy system prosił o „volume PROGDIR” (Amiga 2, 30.11.2026). */
    BPTR pd = GetProgramDir();
    if (!pd || !NameFromLock(pd, (STRPTR)dir, sizeof dir - 2)) strcpy(dir, "PROGDIR:");
    int dl = strlen(dir);
    if (dl && dir[dl - 1] != ':' && dir[dl - 1] != '/') { dir[dl++] = '/'; dir[dl] = 0; }
    static const char *const romname[3] = { "rom/comixzone.md", "rom/Comix Zone (USA).md", "comixzone.md" };
    char rom[300] = "";
    for (int i = 0; i < 3 && !rom[0]; i++) {
        char p[300];
        snprintf(p, sizeof p, "%s%s", dir, romname[i]);
        BPTR l = Lock((STRPTR)p, ACCESS_READ);
        if (!l) continue;
        struct FileInfoBlock *fib = AllocDosObject(DOS_FIB, NULL);
        if (fib && Examine(l, fib) && fib->fib_DirEntryType < 0 && fib->fib_Size == 2097152) strcpy(rom, p);
        if (fib) FreeDosObject(DOS_FIB, fib);
        UnLock(l);
    }
    if (!rom[0]) return 2;
    char k[64]; keys_text(k);
    const UBYTE *b = P.pad[0];                    /* gra: A, B, C, Start, X, Y, Z */
    snprintf(cmd, sizeof cmd,
             "\"%sComixZoneNative\" \"%s\" bootstart 20000000 2000000000 NODEAD "
             "TRACE=none CLUT \"SOUND=%ssounds\" SNDOUT=%s CONTROL=%s KEYS=%s JOYPORT=%d PADBTN=%d,%d,%d,%d,%d,%d,%d",
             dir, rom, dir, P.ahi ? "AHI" : "PAULA", dev_opt[P.dev[0]], k, port_of(0),
             b[0], b[1], b[2], b[6], b[3], b[4], b[5]);
    /* Start asynchroniczny (użytkownik 1.12.2026): okno startowe zamyka się zaraz po starcie gry.
       Przy SYS_Asynch oba uchwyty zamyka system po końcu gry, więc muszą być osobne. */
    BPTR in = Open("NIL:", MODE_OLDFILE), out = Open("NIL:", MODE_NEWFILE);
    if (!in || !out) { if (in) Close(in); if (out) Close(out); return 0; }
    LONG rc = SystemTags(cmd, SYS_Input, (ULONG)in, SYS_Output, (ULONG)out,
                         SYS_Asynch, TRUE, NP_StackSize, 65536, TAG_DONE);
    if (rc == -1) { Close(in); Close(out); return 0; }
    return 1;
}

/* obrazek pada: SYS:Utilities/MultiView PROGDIR:doc/ComixZone_pad_<pl|en>.iff, okno na Workbenchu */
static void show_pad_picture(void)
{
    char dir[256] = "", pic[300], cmd[400];
    BPTR pd = GetProgramDir();
    if (!pd || !NameFromLock(pd, (STRPTR)dir, sizeof dir - 2)) strcpy(dir, "PROGDIR:");
    int dl = strlen(dir);
    if (dl && dir[dl - 1] != ':' && dir[dl - 1] != '/') { dir[dl++] = '/'; dir[dl] = 0; }
    snprintf(pic, sizeof pic, "%sdoc/ComixZone_pad_%s.iff", dir, T == txt_pl ? "pl" : "en");
    BPTR l = Lock((STRPTR)pic, ACCESS_READ);
    int ok = l != 0;
    if (l) UnLock(l);
    if (ok) {
        snprintf(cmd, sizeof cmd, "SYS:Utilities/MultiView \"%s\"", pic);
        BPTR in = Open("NIL:", MODE_OLDFILE), out = Open("NIL:", MODE_NEWFILE);
        ok = in && out && SystemTags(cmd, SYS_Input, (ULONG)in, SYS_Output, (ULONG)out, SYS_Asynch, TRUE, TAG_DONE) != -1;
        if (!ok) { if (in) Close(in); if (out) Close(out); }
    }
    if (!ok) {
        struct EasyStruct es = { sizeof(struct EasyStruct), 0, (UBYTE *)"Comix Zone", (UBYTE *)T[T_NOPIC], (UBYTE *)"OK" };
        EasyRequestArgs(win, &es, NULL, NULL);
    }
}

int main(void)
{
    int game_started = 0;                          /* gra uruchomiona: portów nie oddajemy (niżej) */
    IntuitionBase = (struct IntuitionBase *)OpenLibrary("intuition.library", 39);
    GfxBase = (struct GfxBase *)OpenLibrary("graphics.library", 39);
    GadToolsBase = OpenLibrary("gadtools.library", 39);
    LocaleBase = (struct LocaleBase *)OpenLibrary("locale.library", 38);
    if (!IntuitionBase || !GfxBase || !GadToolsBase) goto out;
    if (LocaleBase) {
        struct Locale *loc = OpenLocale(NULL);
        if (loc) {
            const char *n = (const char *)loc->loc_LanguageName;
            if (n && (n[0] == 'p' || n[0] == 'P') && (n[1] == 'o' || n[1] == 'O')) { T = txt_pl; ACT = act_pl; }
            CloseLocale(loc);
        }
    }
    prefs_load();
    if (!open_window()) goto out;
    int done = 0;
    /* przełącznik testowy: ENV:ComixZoneAutoPlay = od razu „Graj” (bez zapisu ustawień);
       po teście koniecznie UnSetEnv ComixZoneAutoPlay */
    { char ap[8]; if (GetVar((STRPTR)"ComixZoneAutoPlay", (STRPTR)ap, sizeof ap, GVF_GLOBAL_ONLY) > 0 && run_game() == 1) done = game_started = 1; }
    while (!done) {
        /* Ctrl-C (AmiAgent stop, Break) zamyka okno jak gadżet zamknięcia */
        ULONG got = Wait((1UL << win->UserPort->mp_SigBit) | SIGBREAKF_CTRL_C);
        if (got & SIGBREAKF_CTRL_C) break;
        struct IntuiMessage *m;
        while ((m = GT_GetIMsg(win->UserPort))) {
            ULONG cls = m->Class; UWORD code = m->Code;
            struct Gadget *gad = (struct Gadget *)m->IAddress;
            GT_ReplyIMsg(m);
            if (cls == IDCMP_REFRESHWINDOW) {
                GT_BeginRefresh(win); draw_frames(); draw_lamps(1); GT_EndRefresh(win, TRUE);
            } else if (cls == IDCMP_CLOSEWINDOW) done = 1;
            else if (cls == IDCMP_RAWKEY && wait_p >= 0 && !wait_pad && !(code & 0x80)) {
                int p = wait_p, a = wait_a;
                UBYTE k = (UBYTE)(code & 0x7F);
                wait_p = wait_a = -1;
                if (!key_reserved(k)) key_assign(p, a, k);   /* Esc = anuluj */
                show_fields();
            } else if (cls == IDCMP_RAWKEY && wait_p >= 0 && wait_pad && !(code & 0x80) && (code & 0x7F) == 0x45) {
                wait_cancel();
            } else if (cls == IDCMP_RAWKEY && wait_p < 0) {
                key_lamps((UBYTE)(code & 0x7F), !(code & 0x80));
                draw_lamps(0);
            } else if (cls == IDCMP_INTUITICKS && wait_p < 0) {
                poll_joy(); draw_lamps(0);
            } else if (cls == IDCMP_INTUITICKS && wait_pad && LowLevelBase) {
                ULONG st = ReadJoyPort(port_of(wait_p));   /* przycisk pada: nowo wciśnięty */
                ULONG rise = st & ~pad_prev; pad_prev = st;
                for (int b = 0; b < 7; b++) if (rise & padbit[b]) {
                    P.pad[wait_p][wait_a - 4] = (UBYTE)b;
                    wait_p = wait_a = -1; wait_pad = 0;
                    show_fields();
                    break;
                }
            } else if (cls == IDCMP_GADGETUP || cls == IDCMP_GADGETDOWN) {
                int id = gad->GadgetID;
                if (id == G_OUT) P.ahi = code;
                else if (id == G_DEV0) dev_changed(0, code);
                else if (id >= G_CHG && id < G_CHG + 40) {
                    int p = (id - G_CHG) / 20, a = (id - G_CHG) % 20;
                    wait_cancel();
                    wait_p = p; wait_a = a; wait_pad = 0;
                    if (P.dev[p] == D_CD32 && a >= 4 && LowLevelBase) {   /* pad CD32: czekaj na przycisk */
                        pad_prev = ReadJoyPort(port_of(p));
                        wait_pad = 1;
                    }
                    GT_SetGadgetAttrs(g_fld[p][a], win, NULL, GTTX_Text, (ULONG)fld_text(p, a), TAG_DONE);
                }
                else if (id == G_PADPIC) show_pad_picture();
                else if (id == G_DEFAULT) {
                    int d0 = P.dev[0], ahi = P.ahi;
                    prefs_default();
                    P.dev[0] = d0; P.ahi = ahi;            /* urządzenie i dźwięk zostają */
                    wait_p = wait_a = -1; wait_pad = 0;
                    show_fields();
                }
                else if (id == G_SAVE) prefs_save();
                else if (id == G_PLAY) {
                    /* gra startuje asynchronicznie, okno startowe się zamyka (użytkownik 1.12.2026) */
                    prefs_save();
                    wait_p = wait_a = -1; wait_pad = 0;
                    int ok = run_game();
                    if (ok != 1) {                        /* 0 nie ruszyła, 2 brak ROM-u */
                        struct EasyStruct es = { sizeof(struct EasyStruct), 0, (UBYTE *)"Comix Zone",
                                                 (UBYTE *)T[ok == 2 ? T_NOROM : T_NOGAME], (UBYTE *)"OK" };
                        EasyRequestArgs(win, &es, NULL, NULL);
                        ActivateWindow(win);
                        break;
                    }
                    done = game_started = 1;
                    break;
                }
                else if (id == G_QUIT) done = 1;
            }
        }
    }
out:
    close_window();
    if (LowLevelBase) {
        /* Porty z powrotem do systemu – ale nie po starcie gry: gra działa w tle (SYS_Asynch) i już
           ustawiła typ portu; SJA_Reinitialize cofnęłoby pad CD32 do autosense („joystick”: tylko
           kierunki, czerwony, niebieski). Typ portu jest jeden na system (AvPJaguar 18.12.2026). */
        if (!game_started && P.dev[0] == D_CD32) SetJoyPortAttrs(port_of(0), SJA_Reinitialize, TRUE, TAG_DONE);
        CloseLibrary(LowLevelBase);
    }
    if (LocaleBase) CloseLibrary((struct Library *)LocaleBase);
    if (GadToolsBase) CloseLibrary(GadToolsBase);
    if (GfxBase) CloseLibrary((struct Library *)GfxBase);
    if (IntuitionBase) CloseLibrary((struct Library *)IntuitionBase);
    return 0;
}
