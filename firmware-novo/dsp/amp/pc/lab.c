/* Laboratório offline do timbre (PC, gcc do host). Roda o MESMO código C que vai ao pedal e mede:
 *   alias  -> fizz: potência das componentes rebatidas (aliasing) x harmônicos, senos de 1 a 10 kHz, Gain 5/8/10
 *   sat    -> THD e nível de saída x nível de entrada (Gain e Master em 0/2,5/5/7,5/10)
 *   eq     -> resposta em pequeno sinal (-60 dBFS) de cada knob em 0/5/10
 *   estab  -> todos os knobs em 0/5/10 (729 combinações): saída finita, limitada e que silencia depois do sinal
 *   tempo  -> ns por amostra no PC (só comparação entre motores; não é a CPU do pedal)
 *   render ent.f32 sai.f32 G B M T P Ms -> processa áudio float32 a 48 kHz (passa-alta de fábrica incluído)
 *   espectro arq.f32 k -> métrica de aliasing de um sinal já processado (seno no bin k de N = 16384, ex.: amp de fábrica)
 *   laco   -> só v2: laço do power linearizado (curva com inclinação 1, sem sag), Presence 0/5/10: estável?, pico da
 *             resposta e ganho do laço em 24 kHz (estabilidade com a carga do falante)
 *   precisao  -> ADAA do motor v2 (float) x referência em long double, 4 milhões de pares; e m2_ln x log
 *   regressao -> motor v2 com o perfil da 1.0.5 (v2:twin105) x leve, amostra a amostra (tem de dar 0 diferenças)
 * Motores: leve  = Twin do Cube Baby Plus 1.0.1-1.0.5 (leve.h + leve_frio.c com TWIN_101, a 48 kHz, como no pedal);
 *          ref2x = motor.c (sobreamostragem 2x, referência no PC);
 *          v2:<perfil>[,campo=valor...] = motor v2 (motor2.h) com um perfil de perfis2.c (twin105, twin), com campos
 *          trocados para experimentar (ex.: v2:twin,adaa=0,spk_zout_re=1; estágio i: g0, a0, b0, bias0, hp0, lp0...).
 * O passa-alta de fábrica (FUN_00832b80, coeficientes do simulador.js) vem antes do motor, como no nó 0x17.
 * A RAM do pedal 0x800000-0x80FFFF é simulada por memória mapeada no mesmo endereço, porque leve_frio.c lê os knobs crus
 * por endereço fixo (tudo zero = LIVE com knobs 0); depois os knobs do teste são postos direto no estado.
 * Compilar (laboratorio.js faz isso):
 *   gcc -O2 -std=gnu11 -ffp-contract=off -I.. lab.c ../motor.c ../perfil_twin.c ../frio_101.c ../motor2_frio.c ../perfis2.c -lm */
#define _USE_MATH_DEFINES
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include "leve.h"
#include "motor2.h"
#ifdef _WIN32
#include <windows.h>
static int mapear_ram(void) { void *p = VirtualAlloc((void *)0x800000, 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE); return p == (void *)0x800000; }
#else
#include <sys/mman.h>
#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0
#endif
static int mapear_ram(void) { void *p = mmap((void *)0x800000, 0x10000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0); return p == (void *)0x800000; }
#endif

extern const perfil_t PERFIL_TWIN;
extern const perfil2_t PERFIL2_TWIN_105, PERFIL2_TWIN;
static const struct { const char *nome; const perfil2_t *p; } PERFIS2[] = { { "twin105", &PERFIL2_TWIN_105 }, { "twin", &PERFIL2_TWIN } };
#define FS 48000.0
#define BL 128
#define NF 16384                      /* janela da FFT: bins de 2,93 Hz */

/* ---------- passa-alta de fábrica (FUN_00832b80): biquad em float ---------- */
typedef struct { float x1, x2, y1, y2; } pa_t;
static float passa_alta(pa_t *s, float x)
{
    float y = 0.9980581f * x - 1.996116f * s->x1 + 0.9980581f * s->x2 + 1.996112f * s->y1 - 0.9961202f * s->y2;
    s->x2 = s->x1; s->x1 = x; s->y2 = s->y1; s->y1 = y; return y;
}

/* ---------- motores ---------- */
typedef struct motor_lab motor_lab;
struct motor_lab {
    const char *nome;
    void (*processar)(motor_lab *m, float *x, int n);
    pa_t pa;
    union { leve_t leve; motor_t ref; m2_t v2; } u;
};
static float limitar(float y) { return y > 0.99999994f ? 0.99999994f : y < -1.0f ? -1.0f : y; }

static void leve_proc(motor_lab *m, float *x, int n)      /* = laço de quente_101.c (sem os contadores) */
{
    leve_t *l = &m->u.leve; int i = 0;
    while (i < n) {
        int q = (n - i < LEVE_PASSO) ? n - i : LEVE_PASSO;
        leve_controle(l);
        for (int j = i; j < i + q; j++) x[j] = limitar(leve_amostra(l, passa_alta(&m->pa, x[j])));
        i += q;
    }
}
static void ref_proc(motor_lab *m, float *x, int n)
{
    for (int j = 0; j < n; j++) x[j] = passa_alta(&m->pa, x[j]);
    motor_processar(&m->u.ref, x, n);
    for (int j = 0; j < n; j++) x[j] = limitar(x[j]);
}
static void v2_proc(motor_lab *m, float *x, int n)        /* = laço da parte quente (16 amostras por passo de controle) */
{
    m2_t *v = &m->u.v2; int i = 0;
    while (i < n) {
        int q = (n - i < M2_PASSO) ? n - i : M2_PASSO;
        m2_controle(v);
        for (int j = i; j < i + q; j++) x[j] = limitar(m2_amostra(v, passa_alta(&m->pa, x[j])));
        i += q;
    }
}
/* "v2:twin,adaa=0,lp1=0": cópia do perfil com campos trocados (para experimentar sem recompilar) */
static perfil2_t perfil_v2;
static int v2_perfil(const char *desc)
{
    char buf[512]; strncpy(buf, desc, sizeof buf - 1); buf[sizeof buf - 1] = 0;
    char *t = strtok(buf, ","); int achou = 0;
    for (unsigned i = 0; i < sizeof PERFIS2 / sizeof PERFIS2[0]; i++) if (!strcmp(t, PERFIS2[i].nome)) { perfil_v2 = *PERFIS2[i].p; achou = 1; }
    if (!achou) return 0;
    while ((t = strtok(NULL, ","))) {
        char *ig = strchr(t, '='); if (!ig) return 0; *ig = 0; float v = (float)atof(ig + 1); perfil2_t *p = &perfil_v2;
        struct { const char *n; float *f; } F[] = {
            { "ts_lmin", &p->ts_lmin }, { "gain_db0", &p->gain_db0 }, { "gain_db10", &p->gain_db10 }, { "gain_comp", &p->gain_comp },
            { "c_pi", &p->c_pi }, { "master_db0", &p->master_db0 }, { "master_db10", &p->master_db10 },
            { "gp", &p->gp }, { "beta", &p->beta }, { "sag", &p->sag }, { "pres_fc", &p->pres_fc }, { "pres_alto", &p->pres_alto },
            { "pres_baixo", &p->pres_baixo }, { "fb_lp", &p->fb_lp }, { "cut_fc0", &p->cut_fc0 }, { "cut_fc10", &p->cut_fc10 },
            { "eq_fc", &p->eq_fc }, { "eq_q", &p->eq_q }, { "eq_db", &p->eq_db },
            { "spk_fres", &p->spk_fres }, { "spk_qms", &p->spk_qms }, { "spk_res_re", &p->spk_res_re }, { "spk_fle", &p->spk_fle },
            { "spk_zout_re", &p->spk_zout_re }, { "hp_saida", &p->hp_saida }, { "lp_saida", &p->lp_saida }, { "nivel", &p->nivel } };
        int ok = 0;
        for (unsigned i = 0; i < sizeof F / sizeof F[0]; i++) if (!strcmp(t, F[i].n)) { *F[i].f = v; ok = 1; }
        if (!strcmp(t, "adaa")) { p->adaa = (unsigned char)v; ok = 1; }
        if (!strcmp(t, "pres_tipo")) { p->pres_tipo = (unsigned char)v; ok = 1; }
        size_t L = strlen(t);
        if (!ok && L >= 2 && t[L - 1] >= '0' && t[L - 1] < '0' + M2_MAX_EST) {
            est2_t *e = &p->est[t[L - 1] - '0']; t[L - 1] = 0;
            if (!strcmp(t, "g")) { e->g = v; ok = 1; } else if (!strcmp(t, "a")) { e->a = v; ok = 1; } else if (!strcmp(t, "b")) { e->b = v; ok = 1; }
            else if (!strcmp(t, "bias")) { e->bias = v; ok = 1; } else if (!strcmp(t, "hp")) { e->hp = v; ok = 1; } else if (!strcmp(t, "lp")) { e->lp = v; ok = 1; }
        }
        if (!ok) { fprintf(stderr, "campo desconhecido: %s\n", t); return 0; }
    }
    return 1;
}
static int motor_criar(motor_lab *m, const char *nome, const float k[K_N])
{
    memset(m, 0, sizeof *m); m->nome = nome;
    if (!strncmp(nome, "v2:", 3)) {
        static char ultimo[512] = "";
        if (strcmp(ultimo, nome)) { if (!v2_perfil(nome + 3)) return 0; strncpy(ultimo, nome, sizeof ultimo - 1); }
        m2_iniciar(&m->u.v2, &perfil_v2); m2_knobs_ja(&m->u.v2, k); m->processar = v2_proc; return 1;
    }
    if (!strcmp(nome, "leve")) {
        leve_iniciar(&m->u.leve, &PERFIL_TWIN);
        for (int i = 0; i < K_N; i++) m->u.leve.alvo[i] = m->u.leve.k[i] = k[i];
        leve_controle(&m->u.leve);
        m->processar = leve_proc; return 1;
    }
    if (!strcmp(nome, "ref2x")) { motor_iniciar(&m->u.ref, &PERFIL_TWIN); motor_knobs_ja(&m->u.ref, k); m->processar = ref_proc; return 1; }
    return 0;
}
static void rodar(motor_lab *m, float *x, int n) { for (int i = 0; i < n; i += BL) m->processar(m, x + i, n - i < BL ? n - i : BL); }

/* ---------- FFT (radix 2, double) ---------- */
static void fft(double *re, double *im, int n)
{
    for (int i = 1, j = 0; i < n; i++) {
        int b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b;
        if (i < j) { double t = re[i]; re[i] = re[j]; re[j] = t; t = im[i]; im[i] = im[j]; im[j] = t; }
    }
    for (int len = 2; len <= n; len <<= 1) {
        double a = -2 * M_PI / len, wr = cos(a), wi = sin(a);
        for (int i = 0; i < n; i += len) {
            double cr = 1, ci = 0;
            for (int j = 0; j < len / 2; j++) {
                int p = i + j, q = p + len / 2;
                double tr = re[q] * cr - im[q] * ci, ti = re[q] * ci + im[q] * cr;
                re[q] = re[p] - tr; im[q] = im[p] - ti; re[p] += tr; im[p] += ti;
                double nr = cr * wr - ci * wi; ci = cr * wi + ci * wr; cr = nr;
            }
        }
    }
}
static double pot[NF / 2 + 1];
static void espectro(const float *y)                       /* potência por bin dos NF valores (janela retangular: seno no bin exato) */
{
    static double re[NF], im[NF];
    for (int i = 0; i < NF; i++) { re[i] = y[i]; im[i] = 0; }
    fft(re, im, NF);
    for (int b = 0; b <= NF / 2; b++) pot[b] = re[b] * re[b] + im[b] * im[b];
}
static double peso_a(double f)                              /* curva A (IEC 61672), em potência */
{
    double f2 = f * f, n = 12194.0 * 12194.0 * f2 * f2;
    double d = (f2 + 20.6 * 20.6) * sqrt((f2 + 107.7 * 107.7) * (f2 + 737.9 * 737.9)) * (f2 + 12194.0 * 12194.0);
    double a = n / d; return a * a * 1.5849;                /* +2 dB: 0 dB em 1 kHz */
}
typedef struct { double asr, asr_a, max_alias, f_max, thd; } metrica_t;
/* seno no bin k: harmônicos = bins h*k abaixo de Nyquist; o resto (acima de 50 Hz) = rebatido (aliasing) ou ruído */
static metrica_t medir_alias(const float *y, int k)
{
    espectro(y);
    static unsigned char eh_h[NF / 2 + 1]; memset(eh_h, 0, sizeof eh_h);
    double ph = 0, pha = 0, pn = 0, pna = 0, mx = 0, h2 = 0; int bmx = 0;
    for (int h = 1; h * k <= NF / 2; h++) eh_h[h * k] = 1;
    for (int b = 17; b <= NF / 2; b++) {
        double f = b * FS / NF, w = peso_a(f);
        if (eh_h[b]) { ph += pot[b]; pha += pot[b] * w; if (b != k && b <= 9 * k) h2 += pot[b]; }
        else { pn += pot[b]; pna += pot[b] * w; if (pot[b] > mx) { mx = pot[b]; bmx = b; } }
    }
    metrica_t r;
    r.asr = 10 * log10(pn / ph + 1e-30); r.asr_a = 10 * log10(pna / pha + 1e-30);
    r.max_alias = 10 * log10(mx / (pot[k] + 1e-30) + 1e-30); r.f_max = bmx * FS / NF;
    r.thd = 100 * sqrt(h2 / (pot[k] + 1e-30));
    return r;
}
static int bin_impar(double f) { int k = (int)lround(f * NF / FS); return k | 1; }
static float *seno(int k, double amp, int aquec)
{
    int n = aquec + NF; float *x = malloc(n * sizeof(float));
    for (int i = 0; i < n; i++) x[i] = (float)(amp * sin(2 * M_PI * (double)k * (i % NF) / NF));
    return x;
}

/* ---------- comandos ---------- */
static const char *NOMES[K_N] = { "Gain", "Bass", "Mid", "Treble", "Presence", "Master" };
static void cmd_alias(const char *nome)
{
    const double fs0[] = { 1000, 2000, 3520, 5000, 7000, 10000 }; const float gs[] = { 5, 8, 10 };
    printf("{\"motor\":\"%s\",\"amplitude\":0.3,\"itens\":[", nome); int pr = 1;
    for (int g = 0; g < 3; g++) for (int q = 0; q < 6; q++) {
        float k[K_N] = { gs[g], 5, 5, 5, 5, 5 }; motor_lab m; motor_criar(&m, nome, k);
        int kb = bin_impar(fs0[q]), aq = 48000; float *x = seno(kb, 0.3, aq); rodar(&m, x, aq + NF);
        metrica_t r = medir_alias(x + aq, kb); free(x);
        printf("%s{\"gain\":%g,\"f0\":%.1f,\"asr_db\":%.2f,\"asr_a_db\":%.2f,\"max_alias_db\":%.2f,\"f_max_alias\":%.0f}",
               pr ? "" : ",", gs[g], kb * FS / NF, r.asr, r.asr_a, r.max_alias, r.f_max); pr = 0;
    }
    printf("]}\n");
}
static void cmd_sat(const char *nome)
{
    int kns[2] = { K_GAIN, K_MASTER }, kb = bin_impar(220), aq = 24000;
    printf("{\"motor\":\"%s\",\"f0\":%.1f,\"entrada_db\":[", nome, kb * FS / NF);
    for (int d = -40, c = 0; d <= 0; d += 4) printf("%s%d", c++ ? "," : "", d);
    printf("],\"series\":["); int pr = 1;
    for (int q = 0; q < 2; q++) for (int vi = 0; vi <= 4; vi++) {
        float v = vi * 2.5f; printf("%s{\"knob\":\"%s\",\"valor\":%.1f,", pr ? "" : ",", NOMES[kns[q]], v); pr = 0;
        double thd[11], said[11]; int i = 0;
        for (int d = -40; d <= 0; d += 4) {
            float k[K_N] = { 5, 5, 5, 5, 5, 5 }; k[kns[q]] = v; motor_lab m; motor_criar(&m, nome, k);
            float *x = seno(kb, pow(10, d / 20.0), aq); rodar(&m, x, aq + NF);
            metrica_t r = medir_alias(x + aq, kb); thd[i] = r.thd; said[i++] = 10 * log10(pot[kb] + 1e-30) - 20 * log10(NF / 2.0); free(x);
        }
        printf("\"thd\":["); for (int j = 0; j < i; j++) printf("%s%.3f", j ? "," : "", thd[j]);
        printf("],\"saida_db\":["); for (int j = 0; j < i; j++) printf("%s%.2f", j ? "," : "", said[j]); printf("]}");
    }
    printf("]}\n");
}
static void cmd_eq(const char *nome)
{
    enum { NFR = 30 }; int kb[NFR]; for (int i = 0; i < NFR; i++) kb[i] = bin_impar(25.0 * pow(2, i / 3.0));   /* 25 Hz a 20 kHz */
    printf("{\"motor\":\"%s\",\"nivel_entrada_db\":-60,\"freqs\":[", nome);
    for (int i = 0; i < NFR; i++) printf("%s%.1f", i ? "," : "", kb[i] * FS / NF);
    printf("],\"curvas\":["); int pr = 1;
    for (int kn = 0; kn < K_N; kn++) for (int v = 0; v <= 10; v += 5) {
        printf("%s{\"knob\":\"%s\",\"valor\":%d,\"db\":[", pr ? "" : ",", NOMES[kn], v); pr = 0;
        for (int i = 0; i < NFR; i++) {
            float k[K_N] = { 5, 5, 5, 5, 5, 5 }; k[kn] = (float)v; motor_lab m; motor_criar(&m, nome, k);
            int aq = 24000; float *x = seno(kb[i], 1e-3, aq); rodar(&m, x, aq + NF); espectro(x + aq); free(x);
            printf("%s%.2f", i ? "," : "", 10 * log10(pot[kb[i]] + 1e-30) - 20 * log10(1e-3 * NF / 2));
        }
        printf("]}");
    }
    printf("]}\n");
}
static void cmd_estab(const char *nome)
{
    enum { NS = 12000, NQ = 24000 }; static float x[NS + NQ]; int falhas = 0, total = 0; double pior = -400, maxabs = 0;
    unsigned sem = 12345;
    for (int c = 0; c < 729; c++) {
        float k[K_N]; int r = c; for (int i = 0; i < K_N; i++) { k[i] = (float)(5 * (r % 3)); r /= 3; }
        for (int estimulo = 0; estimulo < 2; estimulo++) {
            for (int i = 0; i < NS; i++) {
                if (estimulo == 0) x[i] = (float)sin(2 * M_PI * 1000.0 * i / FS);          /* seno de 0 dBFS */
                else { sem = sem * 1103515245u + 12345u; x[i] = (float)((sem >> 8) / 8388608.0 - 1.0); } /* ruído branco de pico 1 */
            }
            for (int i = NS; i < NS + NQ; i++) x[i] = 0.0f;
            motor_lab m; motor_criar(&m, nome, k); rodar(&m, x, NS + NQ);
            int ok = 1; double cauda = 0;
            for (int i = 0; i < NS + NQ; i++) { if (!isfinite(x[i]) || fabs(x[i]) > 1.0) ok = 0; if (fabs(x[i]) > maxabs) maxabs = fabs(x[i]); }
            for (int i = NS + NQ - 4800; i < NS + NQ; i++) cauda += (double)x[i] * x[i];
            double cdb = 10 * log10(cauda / 4800 + 1e-30); if (cdb > pior) pior = cdb;
            if (cdb > -80) ok = 0;
            total++; if (!ok) falhas++;
        }
    }
    printf("{\"motor\":\"%s\",\"casos\":%d,\"falhas\":%d,\"pior_cauda_db\":%.1f,\"maior_saida\":%.4f}\n", nome, total, falhas, pior, maxabs);
}
static void cmd_tempo(const char *nome)
{
    enum { N = 48000 }; static float x[N]; float k[K_N] = { 8, 5, 5, 5, 5, 5 }; motor_lab m; motor_criar(&m, nome, k);
    unsigned sem = 1; long amostras = 0; clock_t t0 = clock();
    while (clock() - t0 < CLOCKS_PER_SEC / 2 || amostras < 4 * N) {
        for (int i = 0; i < N; i++) { sem = sem * 1103515245u + 12345u; x[i] = (float)(0.3 * ((sem >> 8) / 8388608.0 - 1.0)); }
        rodar(&m, x, N); amostras += N;
    }
    double ns = (double)(clock() - t0) / CLOCKS_PER_SEC * 1e9 / amostras;
    printf("{\"motor\":\"%s\",\"ns_por_amostra\":%.2f}\n", nome, ns);
}
/* laço do power linearizado, em double, com os coeficientes do estado m2_t (falante, Presence, ADAA do power) */
static void cmd_laco(const char *nome)
{
    if (strncmp(nome, "v2:", 3)) { fprintf(stderr, "laco: só motor v2\n"); exit(2); }
    enum { N = 65536 }; static double re[N], im[N];
    printf("{\"motor\":\"%s\",\"itens\":[", nome);
    for (int pv = 0; pv <= 10; pv += 5) {
        float k[K_N] = { 5, 5, 5, 5, (float)pv, 5 }; motor_lab ml; motor_criar(&ml, nome, k); m2_t *m = &ml.u.v2;
        double fb = 0, fbl = 0, xa = 0, r1 = 0, r2 = 0, lx = 0, ly = 0, px = 0, py = 0, cauda = 0, total = 0;
        for (int n = 0; n < N; n++) {
            double x = n == 0 ? 1.0 : 0.0, u = x - m->beta * fb, xg = m->gp * u, v = m->adaa_pot ? 0.5 * (xg + xa) : xg; xa = xg;
            double vs = v;
            if (m->spk_on) {
                const svf2_t *f = &m->res; double hp = (vs - (f->k + f->g) * r1 - r2) * f->hh, v1 = f->g * hp, bp = v1 + r1; r1 = bp + v1;
                double v2 = f->g * bp, lp = v2 + r2; r2 = lp + v2; vs = vs + f->mix * bp;
                double y = m->a_le * (ly + vs - lx); lx = vs; ly = y; vs = vs + m->le_mix * y;
            }
            double alto = m->a_hpp * (py + vs - px); px = vs; py = alto;
            fb = vs - m->pres * alto;
            if (m->fb_on) { fbl += m->a_fb * (fb - fbl); fb = fbl; }
            re[n] = vs; im[n] = 0; total += vs * vs; if (n >= N - 4800) cauda += vs * vs;
        }
        fft(re, im, N);
        double pico = 0, fpico = 0, ref = 0; int k1 = (int)lround(1000.0 * N / FS);
        for (int b = 1; b <= N / 2; b++) { double a = sqrt(re[b] * re[b] + im[b] * im[b]); if (a > pico) { pico = a; fpico = b * FS / N; } if (b == k1) ref = a; }
        /* ganho do laço em 24 kHz (z = -1): |gp beta H(-1) (Presence)| x (ADAA: 0) */
        double Lny = m->adaa_pot ? 0.0 : m->gp * m->beta * (1.0 - m->pres * 2 * m->a_hpp / (1 + m->a_hpp)) * (m->spk_on ? 1.0 + m->le_mix * 2 * m->a_le / (1 + m->a_le) : 1.0);
        printf("%s{\"presence\":%d,\"estavel\":%s,\"pico_db\":%.2f,\"f_pico\":%.0f,\"laco_24k\":%.3f}", pv ? "," : "", pv,
               (isfinite(total) && cauda < 1e-20 * total) ? "true" : "false", 20 * log10(pico / ref), fpico, Lny);
    }
    printf("]}\n");
}
/* precisão do ADAA (m2_sat_media) contra a média exata em long double; erro medido na escala do sinal (max |s(u0)|, |s(u1)|) */
static long double ref_Sp(long double t, long double a) { return (a * t - log1pl(a * t)) / (a * a); }
static long double ref_S(long double u, long double a, long double b) { return u >= 0 ? ref_Sp(u, a) : ref_Sp(-u, b); }
static long double ref_sat(long double u, long double a, long double b) { return u >= 0 ? u / (1 + a * u) : u / (1 - b * u); }
static unsigned sem_p = 99;
static double RND(void) { sem_p = sem_p * 1103515245u + 12345u; return (sem_p >> 8) / 16777216.0; }
static double sinal_aleat(void) { return RND() < 0.5 ? -1.0 : 1.0; }
static void cmd_precisao(void)
{
    double pior = 0, pl = 0; long nao_finitos = 0, n = 0;
    for (int it = 0; it < 4000000; it++) {
        float a = (float)(0.05 * pow(40, RND())), b = (float)(0.05 * pow(40, RND()));
        double e0 = pow(10, -4 + 7 * RND()); float m0 = (float)(e0 * sinal_aleat()), d;
        int tipo = it % 3;
        if (tipo == 0) d = (float)(m0 * (RND() - 0.5) * 1e-3);
        else if (tipo == 1) d = (float)(m0 * (RND() * 4 - 2));
        else { double e1 = pow(10, -4 + 7 * RND()); d = (float)(e1 * sinal_aleat()); }
        float u0 = m0, u1 = m0 + d, y = m2_sat_media(u0, u1, a, b, 1.0f / (a * a), 1.0f / (b * b));
        long double r = fabsl((long double)u1 - u0) < 1e-9L * (1 + fabsl(u0)) ? ref_sat(0.5L * ((long double)u0 + u1), a, b)
                      : (ref_S(u1, a, b) - ref_S(u0, a, b)) / ((long double)u1 - u0);
        double esc = fmax(fabs((double)ref_sat(u0, a, b)), fabs((double)ref_sat(u1, a, b))), e = fabs((double)(y - r)) / esc;
        if (!isfinite(y)) nao_finitos++;
        if (e > pior) pior = e;
        n++;
    }
    for (int i = 0; i < 1000000; i++) { float x = (float)pow(10, -6 + 12 * RND()); double e = fabs(m2_ln(x) - log((double)x)) / fmax(1, fabs(log((double)x))); if (e > pl) pl = e; }
    printf("{\"pares\":%ld,\"nao_finitos\":%ld,\"pior_erro_adaa\":%.3g,\"pior_erro_ln\":%.3g}\n", n, nao_finitos, pior, pl);
}
/* v2 com o perfil da 1.0.5 x leve: knobs em 0/5/10 (inclui Bass 0 + Mid 10) e mudanças de knob no meio do sinal */
static void cmd_regressao(void)
{
    enum { N = 9600 }; static float a[N], b[N]; long dif = 0, total = 0, nao_finitos = 0; double maxd = 0; unsigned sem = 777;
    for (int c = 0; c < 729; c += 7) {
        float k[K_N], k2[K_N]; int r = c; for (int i = 0; i < K_N; i++) { k[i] = (float)(5 * (r % 3)); k2[i] = 10 - k[i]; r /= 3; }
        for (int i = 0; i < N; i++) { sem = sem * 1103515245u + 12345u; a[i] = b[i] = (float)(0.5 * sin(2 * M_PI * 330.0 * i / FS) + 0.3 * ((sem >> 8) / 8388608.0 - 1.0)); }
        motor_lab ml, mv; motor_criar(&ml, "leve", k); motor_criar(&mv, "v2:twin105", k);
        rodar(&ml, a, N / 2); rodar(&mv, b, N / 2);
        for (int i = 0; i < K_N; i++) { ml.u.leve.alvo[i] = k2[i]; } m2_knobs(&mv.u.v2, k2);   /* rampa dos knobs no meio */
        rodar(&ml, a + N / 2, N / 2); rodar(&mv, b + N / 2, N / 2);
        for (int i = 0; i < N; i++) {
            double d = fabs((double)a[i] - b[i]);
            if (memcmp(&a[i], &b[i], sizeof(float))) dif++;            /* bit a bit: NaN = NaN também conta como diferente do esperado */
            if (!isfinite(a[i]) || !isfinite(b[i])) nao_finitos++;
            if (d > maxd) maxd = d;
            total++;
        }
    }
    printf("{\"amostras\":%ld,\"diferentes\":%ld,\"nao_finitos\":%ld,\"maior_diferenca\":%g}\n", total, dif, nao_finitos, maxd);
}
static float *ler_f32(const char *arq, long *n)
{
    FILE *f = fopen(arq, "rb"); if (!f) { fprintf(stderr, "sem %s\n", arq); exit(2); }
    fseek(f, 0, SEEK_END); *n = ftell(f) / 4; fseek(f, 0, SEEK_SET);
    float *x = malloc((*n + BL) * sizeof(float)); if (fread(x, 4, *n, f) != (size_t)*n) { fprintf(stderr, "leitura\n"); exit(2); } fclose(f);
    return x;
}
int main(int argc, char **argv)
{
    if (!mapear_ram()) { fprintf(stderr, "não consegui mapear a RAM simulada em 0x800000\n"); return 3; }
    if (argc == 4 && !strcmp(argv[1], "espectro")) {
        long n; float *x = ler_f32(argv[2], &n); int k = atoi(argv[3]); if (n < NF) return 2;
        metrica_t r = medir_alias(x + n - NF, k);
        printf("{\"asr_db\":%.2f,\"asr_a_db\":%.2f,\"max_alias_db\":%.2f,\"f_max_alias\":%.0f,\"thd\":%.3f}\n", r.asr, r.asr_a, r.max_alias, r.f_max, r.thd);
        return 0;
    }
    if (argc == 2 && !strcmp(argv[1], "regressao")) { cmd_regressao(); return 0; }
    if (argc == 2 && !strcmp(argv[1], "precisao")) { cmd_precisao(); return 0; }
    if (argc < 3) { fprintf(stderr, "uso: lab <leve|ref2x|v2:perfil[,campo=valor]> alias|sat|eq|estab|tempo | lab <motor> render ent sai G B M T P Ms | lab espectro arq k\n"); return 2; }
    const char *nome = argv[1]; float k0[K_N] = { 5, 5, 5, 5, 5, 5 }; motor_lab teste;
    if (!motor_criar(&teste, nome, k0)) { fprintf(stderr, "motor desconhecido: %s\n", nome); return 2; }
    if (!strcmp(argv[2], "alias")) cmd_alias(nome);
    else if (!strcmp(argv[2], "sat")) cmd_sat(nome);
    else if (!strcmp(argv[2], "eq")) cmd_eq(nome);
    else if (!strcmp(argv[2], "estab")) cmd_estab(nome);
    else if (!strcmp(argv[2], "tempo")) cmd_tempo(nome);
    else if (!strcmp(argv[2], "laco")) cmd_laco(nome);
    else if (!strcmp(argv[2], "render") && argc == 11) {
        float k[K_N]; for (int i = 0; i < K_N; i++) k[i] = (float)atof(argv[5 + i]);
        long n; float *x = ler_f32(argv[3], &n); motor_lab m; motor_criar(&m, nome, k); rodar(&m, x, (int)n);
        FILE *f = fopen(argv[4], "wb"); fwrite(x, 4, n, f); fclose(f); free(x);
    } else { fprintf(stderr, "comando desconhecido\n"); return 2; }
    return 0;
}
