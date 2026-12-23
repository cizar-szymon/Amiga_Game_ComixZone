/* md/cz_raster.inc – handlery HBlank Comix Zone wykonane wprost w C (22.12.2026), dołączane do hint_sim.c.
 *
 * Gra wgrywa handler pod $FFFF0000. Rozpoznanie po pierwszych słowach w RAM-ie gry (bez bajtów ROM-u):
 *   rte                – nic;
 *   ori #$700,sr       – lista rastrowa ($25B8): bieżący wpis = długie słowo $FF000A; wpis: +8 następny, +$C procedura,
 *                        +$12 linia, +$14 rejestr VDP (R10 = odstęp do następnego przerwania), +$16 parametr;
 *   move #$2700,sr     – logo STI ($1E584A): co linię VSRAM planu B z tablicy, wskaźnik $FF0010;
 *   st $801A           – flaga „było przerwanie” ($23FE).
 * Procedury listy: $246C pusta; $1E4C88 15 kolorów palety 0 albo 1 z tablicy w RAM-ie; $1E44FE 15 kolorów palety 2 z ROM-u;
 * $1D1BE2 / $1D1C06 woda (R11 i VSRAM 0). Zmiana palety idzie po 3 kolory na koniec każdej z 5 kolejnych linii
 * (procedura czeka na HBlank licznikiem HV, przerwania zamaskowane) – cz_q.
 * Gra buduje listę od nowa w każdym VBlanku ($250C). Po klatce $FF000A stoi na ostatnim wpisie, jak po prawdziwych
 * HBlankach, a R10 zostaje $FF z ostatniego wpisu (cz_frame_end): gdy gra zwalnia listę (przejście do innego ekranu)
 * i przestaje ją budować, przerwań już nie ma. Bez tego symulacja szła co klatkę przez zwolnioną pamięć
 * (22.12.2026: przejście po „Game over”). */
uint32_t md_cz_unknown = 0, md_cz_unknown_pc = 0;
uint32_t md_cz_unknown_log[4];                        /* pierwszy: linia, wpis, następny, R0 << 8 | R10 */
#ifdef __AMIGA__
int md_cz_commit = 1;
#else
int md_cz_commit = 0;                                 /* PC: prawdziwe HBlanki, symulacja tylko do porównania */
#endif
uint32_t md_cz_seq = 0;                               /* numer VBlanku gry: druga symulacja w tym samym idzie od początku listy */
uint32_t md_cz_gaps = 0, md_cz_gap_seq = 0, md_cz_fxframes = 0;   /* klatki bez zmian w trakcie obrazu między dwiema z nimi (mignięcie) */
static uint32_t cz_fx, cz_fx1, cz_fx2;
static uint32_t cz_start, cz_end, cz_seq_last = 0xFFFFFFFFu;
static uint8_t cz_r10;
static uint32_t cz_node, cz_vsptr;
static uint32_t cz_vsstart, cz_vsend;                 /* tablica VSRAM (logo STI, rozwijanie tytułu): to samo co cz_start / cz_end */
uint32_t md_cz_vsagain = 0, md_cz_vsrun = 0;           /* powtórzona klatka: wskaźnik cofnięty; nowa klatka bez cofnięcia przez grę */
static int cz_stop;                                   /* lista w trakcie budowy (nieznana procedura): reszta klatki bez niej */
static int cz_busy;                                   /* linia, od której przerwania znów wchodzą */
static struct { int line; uint8_t reg; uint8_t n; uint8_t v[6]; } cz_q[5];
static int cz_qn;
static int cz_cram_dirty;

static void cz_frame_begin(void)
{
    cz_node = md_read32(0xFF000A); cz_vsptr = md_read32(0xFF0010);
    cz_busy = 0; cz_qn = 0; cz_stop = 0; cz_fx = 0;
    if (md_cz_commit && md_cz_seq == cz_seq_last && cz_node == cz_end) { cz_node = cz_start; md.vdp.regs[10] = cz_r10; }
    cz_start = cz_node; cz_r10 = md.vdp.regs[10];
    /* Druga symulacja w tym samym VBlanku gry (klatka zapasowa, gdy gra liczy dłużej): od początku tablicy, inaczej linie
       brały przewinięcie spoza niej – glicz przy rozwijaniu tytułu (zgłoszenie użytkownika 22.12.2026). */
    if (md_cz_commit && cz_vsend && cz_vsptr == cz_vsend) {
        if (md_cz_seq == cz_seq_last) { cz_vsptr = cz_vsstart; md_write32(0xFF0010, cz_vsptr); md_cz_vsagain++; } else md_cz_vsrun++;
    }
    cz_vsstart = cz_vsptr;
}
static void cz_frame_end(uint32_t vec, uint8_t r10)           /* po przywróceniu rejestrów; r10 = R10 z końca klatki */
{
    if (!md_cz_commit) return;
    if (md_cz_seq != cz_seq_last) { cz_fx2 = cz_fx1; cz_fx1 = 0; }       /* nowa klatka gry */
    if (cz_fx) { if (!cz_fx1 && cz_fx2 == 0 && md_cz_gap_seq == md_cz_seq - 1) md_cz_gaps++; md_cz_fxframes++; }
    if (cz_fx > cz_fx1) cz_fx1 = cz_fx;
    if (!cz_fx1 && cz_fx2) md_cz_gap_seq = md_cz_seq;                     /* pierwsza klatka bez efektów po klatce z nimi */
    cz_seq_last = md_cz_seq; cz_end = cz_node; cz_vsend = cz_vsptr != cz_vsstart ? cz_vsptr : 0;
    if (cz_node != cz_start && md_read16(vec) == 0x007C) { md_write32(0xFF000A, cz_node); md.vdp.regs[10] = r10; }
}
/* przed zapisem stanu linii ln: kolory, które doszły na końcu poprzednich linii */
static void cz_line_begin(int ln)
{
    for (int i = 0; i < cz_qn; i++)
        if (cz_q[i].n && cz_q[i].line <= ln) {
            memcpy(md.vdp.cram + cz_q[i].reg, cz_q[i].v, 6); cz_q[i].n = 0; cz_cram_dirty = 1; md.vdp.gen++;
        }
}
static void cz_pal(int ln, int cram, uint32_t src)
{
    cz_line_begin(MD_LS_MAX + 8);                       /* poprzednia seria już skończona (przerwania były zamaskowane) */
    for (int k = 0; k < 5; k++) {
        cz_q[k].line = ln + 1 + k; cz_q[k].reg = (uint8_t)(cram + k * 6); cz_q[k].n = 1;
        for (int i = 0; i < 6; i += 2) {
            uint32_t w = md_read16(src + (uint32_t)(k * 6 + i)) & 0x0EEE;
            cz_q[k].v[i] = (uint8_t)(w >> 8); cz_q[k].v[i + 1] = (uint8_t)w;
        }
    }
    cz_qn = 5; cz_busy = ln + 5;
}
static void cz_reg(uint32_t w)
{
    uint32_t r = (w >> 8) & 0x1F;
    if ((w & 0xC000) == 0x8000 && r < 24) { md.vdp.regs[r] = (uint8_t)w; md.vdp.gen++; }
}
static void cz_hint(int ln, uint32_t vec)
{
    uint32_t w0 = md_read16(vec);
    if (w0 == 0x4E73) return;
    if (w0 == 0x50F8) { md_write8(0xFF801A, 0xFF); return; }
    if (w0 == 0x46FC) {
        uint32_t v = md_read16(cz_vsptr); cz_vsptr += 2;
        md_write32(0xFF0010, cz_vsptr);                      /* wskaźnik biegnie dalej, gdy VBlank go nie cofa (tytuł po logo STI) */
        md.vdp.vsram[2] = (uint8_t)(v >> 8); md.vdp.vsram[3] = (uint8_t)v; md.vdp.gen++;
        return;
    }
    if (w0 != 0x007C) { md_cz_unknown++; md_cz_unknown_pc = vec; return; }
    if (cz_stop) return;
    if ((md_read16(cz_node + 0x12) & 0xFF) > (uint32_t)(ln & 0xFF)) return;
    uint32_t next = md_read32(cz_node + 8), nd = cz_node;
    if (!next) return;
    uint32_t pc = md_read32(nd + 0x0C) & 0xFFFFFF;
    /* Na Amidze symulacja może trafić na tyknięcie, w którym gra buduje listę z zamaskowanymi przerwaniami (przejście do
       przerywnika po „Game over”, 22.12.2026): na Mega Drive HBlank wtedy nie wchodzi. */
    if (pc != 0x00246C && pc != 0x1E4C88 && pc != 0x1E44FE && pc != 0x1D1BE2 && pc != 0x1D1C06) {
        if (!md_cz_unknown++) {
            md_cz_unknown_log[0] = (uint32_t)ln; md_cz_unknown_log[1] = nd; md_cz_unknown_log[2] = next;
            md_cz_unknown_log[3] = ((uint32_t)md.vdp.regs[0] << 8) | md.vdp.regs[10];
        }
        md_cz_unknown_pc = pc; cz_stop = 1; return;
    }
    cz_node = next;
    cz_reg(md_read16(nd + 0x14));
    if (pc != 0x00246C) cz_fx++;
    switch (pc) {
    case 0x00246C: break;
    case 0x1E4C88: {
        uint32_t p = md_read16(nd + 0x16); int odd = (int)(p & 1);
        md_write8(0xFF8008, md_read8(0xFF8008) | (odd ? 2u : 1u));      /* gra nie wgrywa wtedy palety w $1E4D1E */
        md_write16(odd ? 0xFFC186 : 0xFFC184, p);
        cz_pal(ln, odd ? 0x22 : 0x02, 0xFF0000u | ((0xC046u + (p << 5)) & 0xFFFF));
        break; }
    case 0x1E44FE: cz_pal(ln, 0x42, 0x06F25E); break;
    case 0x1D1BE2: {
        uint32_t v = md_read16(0xFFC006);
        cz_reg(0x8B03);
        md.vdp.vsram[0] = md.vdp.vsram[2] = (uint8_t)(v >> 8); md.vdp.vsram[1] = md.vdp.vsram[3] = (uint8_t)v;
        break; }
    case 0x1D1C06: cz_reg(0x8B00); break;
    }
}
