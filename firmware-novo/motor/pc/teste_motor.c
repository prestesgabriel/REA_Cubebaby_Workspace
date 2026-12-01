/* Testes do motor no PC (w64devkit gcc). Cada verificação imprime "OK ..." ou "FALHOU ..."; código de saída = nº de falhas.
 * Compilar: gcc -O2 -std=c11 -I.. teste_motor.c ../motor.c ../perfil_twin.c -o teste_motor.exe -lm */
#define _USE_MATH_DEFINES
#include <stdio.h>
#include <math.h>
#include <complex.h>
#include <string.h>
#include <stdlib.h>
#include "motor.h"
#include "meiabanda.h"

static int falhas = 0, oks = 0;
static void conf(int ok, const char *fmt, double v) { printf("%s ", ok ? "OK" : "FALHOU"); printf(fmt, v); printf("\n"); if (ok) oks++; else falhas++; }

/* ---------- 1. tone stack: fórmula x solução nodal do circuito ---------- */
typedef double complex cx;
static cx resolver_no(const perfil_t *p, double t, double m, double l, double f)
{
    /* nós: 0 = topo do pot de agudos (depois de C1), 1 = saída (cursor), 2 = base do agudos/topo do graves, 3 = fim do graves/topo
     * do médios, 4 = nó A (depois de R4), 5 = cursor do médios (C3 chega nele; (1-m) R3 acima, m R3 até a terra). Vin = 1.
     * É a topologia que reproduz exatamente a fórmula de Yeh & Smith (conferido entre 4 variantes de ligação em 30/11). */
    enum { NN = 6 };
    cx Y[NN][NN + 1] = { { 0 } }; cx s = 2 * M_PI * f * I;
    double rmin = 1e-3;
    struct { int a, b; cx y; } el[] = {
        { -1, 0, s * p->C1 }, { 0, 1, 1.0 / fmax((1 - t) * p->R1, rmin) }, { 1, 2, 1.0 / fmax(t * p->R1, rmin) },
        { -1, 4, 1.0 / p->R4 }, { 4, 2, s * p->C2 }, { 4, 5, s * p->C3 },
        { 2, 3, 1.0 / fmax(l * p->R2, rmin) }, { 3, 5, 1.0 / fmax((1 - m) * p->R3, rmin) }, { 5, -2, 1.0 / fmax(m * p->R3, rmin) } };
    for (unsigned k = 0; k < sizeof el / sizeof el[0]; k++) {
        int a = el[k].a, b = el[k].b; cx y = el[k].y;
        if (a >= 0) Y[a][a] += y;
        if (b >= 0) Y[b][b] += y;
        if (a >= 0 && b >= 0) { Y[a][b] -= y; Y[b][a] -= y; }
        if (a == -1 && b >= 0) Y[b][NN] += y;
    }
    for (int c = 0; c < NN; c++) {
        int pv = c; for (int r = c + 1; r < NN; r++) if (cabs(Y[r][c]) > cabs(Y[pv][c])) pv = r;
        for (int k = 0; k <= NN; k++) { cx tmp = Y[c][k]; Y[c][k] = Y[pv][k]; Y[pv][k] = tmp; }
        for (int r = 0; r < NN; r++) if (r != c) { cx fa = Y[r][c] / Y[c][c]; for (int k = c; k <= NN; k++) Y[r][k] -= fa * Y[c][k]; }
    }
    return Y[1][NN] / Y[1][1];
}
static cx h_analog(const float b[4], const float a[4], double w)
{
    cx s = w * I; return (b[1] * s + b[2] * s * s + b[3] * s * s * s) / (a[0] + a[1] * s + a[2] * s * s + a[3] * s * s * s);
}
static void teste_tonestack(const perfil_t *p)
{
    const double v[] = { 0, 0.05, 0.25, 0.5, 0.75, 0.95, 1 };
    double pior = 0;
    for (int i = 0; i < 7; i++) for (int j = 0; j < 7; j++) for (int k = 0; k < 7; k++) {
        float b[4], a[4]; ts_analogico(p, v[i], v[j], v[k], b, a);
        for (double f = 20; f <= 20000; f *= 1.2) {
            double hf = 20 * log10(cabs(h_analog(b, a, 2 * M_PI * f))), hn = 20 * log10(cabs(resolver_no(p, v[i], v[j], v[k], f)));
            if (hn > -100 && fabs(hf - hn) > pior) pior = fabs(hf - hn);
        }
    }
    conf(pior < 0.01, "tone stack: fórmula de Yeh & Smith = solução nodal do circuito (343 ajustes, 20 Hz-20 kHz), maior diferença %.5f dB", pior);
    /* filtro digital do motor (TPT, float), medido rodando o código: impulso de 65536 amostras a 96 kHz */
    enum { NI = 65536 }; static float h[NI]; const double w[] = { 0, 0.25, 0.5, 0.75, 1 };
    double piord = 0;
    for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) for (int k = 0; k < 5; k++) {
        float b[4], a[4]; ts_t f; memset(&f, 0, sizeof f); ts_analogico(p, w[i], w[j], w[k], b, a); ts_preparar(&f, b, a, 96000.0f);
        for (int n = 0; n < NI; n++) h[n] = ts_amostra(&f, n == 0 ? 1.0f : 0.0f);
        for (double fr = 20; fr <= 20000; fr *= 1.33) {
            cx r = 0; for (int n = 0; n < NI; n++) r += h[n] * cexp(-I * 2 * M_PI * fr * n / 96000.0);
            double wa = 2 * 96000.0 * tan(M_PI * fr / 96000.0), ha = 20 * log10(cabs(h_analog(b, a, wa)));
            double d = fabs(20 * log10(cabs(r)) - ha); if (ha > -80 && d > piord) piord = d;
        }
    }
    conf(piord < 0.05, "tone stack: filtro digital do motor (TPT em float, 96 kHz) = analógico na frequência da bilinear, maior diferença %.5f dB", piord);
}

/* ---------- 2. meia-banda ---------- */
static void teste_meiabanda(void)
{
    double h[MB_N] = { 0 }; int M = (MB_N - 1) / 2, t = 0;
    for (int n = 0; n < MB_N; n++) h[n] = (n - M) % 2 ? MB_IMP[t++] : (n == M ? MB_CENTRO : 0);
    double pb = 0, sb = -999;
    for (double f = 0; f <= 48000; f += 25) {
        cx r = 0; for (int n = 0; n < MB_N; n++) r += h[n] * cexp(-I * 2 * M_PI * f * n / 96000.0);
        double d = 20 * log10(cabs(r) + 1e-30);
        if (f <= 18000 && d < pb) pb = d;
        if (f >= 28000 && d > sb) sb = d;
    }
    conf(pb > -0.01, "meia-banda: queda até 18 kHz %.4f dB", pb);
    conf(sb < -70, "meia-banda: rejeição a partir de 28 kHz %.1f dB", sb);
}

/* ---------- utilidades de sinal ---------- */
#define BL 128
static void rodar(motor_t *m, float *x, int n) { for (int i = 0; i < n; i += BL) motor_processar(m, x + i, n - i < BL ? n - i : BL); }
static double rms(const float *x, int n) { double s = 0; for (int i = 0; i < n; i++) s += (double)x[i] * x[i]; return sqrt(s / n); }
static void seno(float *x, int n, double f, double a) { for (int i = 0; i < n; i++) x[i] = (float)(a * sin(2 * M_PI * f * i / 48000.0)); }
/* nível (dB) da componente de frequência f (correlação), na segunda metade do sinal */
static double nivel_f(const float *y, int n, double f)
{
    double c = 0, s = 0; int i0 = n / 2;
    for (int i = i0; i < n; i++) { c += y[i] * cos(2 * M_PI * f * i / 48000.0); s += y[i] * sin(2 * M_PI * f * i / 48000.0); }
    return 20 * log10(2 * sqrt(c * c + s * s) / (n - i0) + 1e-12);
}
static double thd(const float *y, int n, double f)
{
    double h1 = pow(10, nivel_f(y, n, f) / 20), hh = 0;
    for (int k = 2; k <= 9 && k * f < 20000; k++) { double a = pow(10, nivel_f(y, n, k * f) / 20); hh += a * a; }
    return 100 * sqrt(hh) / h1;
}

/* ---------- 3. estabilidade e limites em todas as combinações 0/5/10 ---------- */
static void teste_combinacoes(const perfil_t *p)
{
    static float x[48000]; int ruins = 0, mudos = 0, oscila = 0, lin_ruins = 0, pnv = 0; double maior = 0, resto = 0, resto_ant = 0; float pk[K_N] = { 0 };
    const float vals[3] = { 0, 5, 10 }; const double niveis[3] = { 0.05, 0.3, 1.0 };
    for (int c = 0; c < 729; c++) {
        float k[K_N]; int cc = c; for (int i = 0; i < K_N; i++) { k[i] = vals[cc % 3]; cc /= 3; }
        for (int nv = 0; nv < 4; nv++) {
            motor_t m; motor_iniciar(&m, p); m.linear = nv == 3; motor_knobs_ja(&m, k);
            double a = nv == 3 ? 0.01 : niveis[nv];
            for (int i = 0; i < 24000; i++) { double f = 80 * pow(100.0, i / 24000.0); x[i] = (float)(a * sin(2 * M_PI * f * i / 48000.0)); }
            for (int i = 24000; i < 48000; i++) x[i] = 0;          /* 0,5 s de silêncio: a saída tem de morrer (sem auto-oscilação) */
            x[100] = (float)a;
            rodar(&m, x, 48000);
            for (int i = 0; i < 48000; i++) {
                if (nv == 3) { if (!isfinite(x[i]) || fabs(x[i]) > 10) lin_ruins++; continue; }
                if (!isfinite(x[i]) || fabs(x[i]) > 1.0) ruins++;
                if (fabs(x[i]) > maior) maior = fabs(x[i]);
            }
            /* oscilação = resto que não decai: entre 350 e 450 ms de silêncio tem de estar abaixo de 1e-5 (-100 dB) e menor que entre 150 e 250 ms */
            double r = rms(x + 40800, 4800), r0 = rms(x + 31200, 4800);
            if (r > resto) { resto = r; resto_ant = r0; for (int i = 0; i < K_N; i++) pk[i] = k[i]; pnv = nv; }
            if (r > 1e-5 || (r > 1e-9 && r >= r0)) oscila++;
            if (nv < 3 && rms(x + 12000, 12000) < 1e-6 && k[K_GAIN] > 0) mudos++;
        }
    }
    conf(ruins == 0, "estabilidade: 729 combinações x 3 níveis, amostras inválidas ou acima de 1,0: %.0f", ruins);
    conf(lin_ruins == 0, "estabilidade em regime linear (curvas desligadas): 729 combinações, amostras inválidas: %.0f", lin_ruins);
    printf("   (pior resto: knobs G%.0f B%.0f M%.0f T%.0f P%.0f Ms%.0f, nível %d; resto 150-250 ms = %.2e, razão %.4f)\n",
           pk[0], pk[1], pk[2], pk[3], pk[4], pk[5], pnv, resto_ant, resto / (resto_ant + 1e-30));
    conf(oscila == 0, "sem auto-oscilação: resto entre 350 e 450 ms de silêncio, maior %.2e (limite 1e-5 e decaindo)", resto);
    conf(maior <= 1.0, "sem clipping digital: maior saída %.4f (limite suave acima de 0,9)", maior);
    conf(mudos == 0, "nenhuma combinação muda (Gain > 0): %.0f mudas", mudos);
    double lg = p->gp * p->beta * (1 + p->pres_baixo);
    conf(lg < 1.0, "laço do power estável no pior Presence: gp x beta x (1 + pres_baixo) = %.2f < 1", lg);
}

/* ---------- 4. sem estalos (zipper): giro rápido de cada knob ---------- */
static double energia_alta(const float *y, int i0, int n)
{   /* energia acima de ~8 kHz: diferença segunda (realça agudos) normalizada */
    double e = 0; for (int i = i0 + 2; i < n; i++) { double d = y[i] - 2 * y[i - 1] + y[i - 2]; e += d * d; } return e / (n - i0);
}
static void teste_zipper(const perfil_t *p)
{
    static float a[19200], b[19200]; double pior = -999; int pk = 0;
    for (int kn = 0; kn < K_N; kn++) {
        float k0[K_N] = { 5, 5, 5, 5, 5, 5 }; k0[kn] = 0;
        motor_t m1, m2; motor_iniciar(&m1, p); motor_iniciar(&m2, p); m1.linear = m2.linear = 1;
        motor_knobs_ja(&m1, k0); float k10[K_N]; memcpy(k10, k0, sizeof k10); k10[kn] = 10; motor_knobs_ja(&m2, k10);
        seno(a, 19200, 220, 0.1); memcpy(b, a, sizeof a);
        for (int i = 0; i < 19200; i += BL) {
            if (i >= 4800 && i < 4800 + 1440) { float kk[K_N]; memcpy(kk, k0, sizeof kk); kk[kn] = 10.0f * (i - 4800) / 1440; motor_knobs(&m1, kk); }
            if (i >= 6240) motor_knobs(&m1, k10);
            motor_processar(&m1, a + i, BL); motor_processar(&m2, b + i, BL);
        }
        double eg = energia_alta(a, 4800, 9600), ef = energia_alta(b, 4800, 9600), es = rms(b + 9600, 9600);
        double rel = 10 * log10((eg + 1e-30) / (ef + 1e-30));
        (void)es; if (rel > pior) { pior = rel; pk = kn; }
    }
    char t[200]; snprintf(t, sizeof t, "sem estalos: giro 0->10 em 30 ms, energia de agudos durante o giro x knob parado no fim, pior %%+.1f dB (knob %d)", pk);
    conf(pior < 6.0, t, pior);
}

/* ---------- 5. percurso progressivo dos knobs de EQ (regime linear) ---------- */
static void teste_progressivo(const perfil_t *p)
{
    struct { int kn; double f; const char *nome; } c[] = { { K_BASS, 80, "Bass @80 Hz" }, { K_MID, 500, "Mid @500 Hz" }, { K_TREBLE, 3000, "Treble @3 kHz" }, { K_PRESENCE, 5000, "Presence @5 kHz" }, { K_MASTER, 1000, "Master @1 kHz" } };
    static float x[19200];
    for (unsigned q = 0; q < sizeof c / sizeof c[0]; q++) {
        double lv[11];
        for (int s = 0; s <= 10; s++) {
            float k[K_N] = { 5, 5, 5, 5, 5, 5 }; k[c[q].kn] = s;
            motor_t m; motor_iniciar(&m, p); m.linear = 1; motor_knobs_ja(&m, k);
            seno(x, 19200, c[q].f, 0.01); rodar(&m, x, 19200); lv[s] = nivel_f(x, 19200, c[q].f);
        }
        int mono = 1; double tot = lv[10] - lv[0], maxpasso = 0;
        for (int s = 1; s <= 10; s++) { double d = lv[s] - lv[s - 1]; if (d * tot < -0.01) mono = 0; if (fabs(d) > maxpasso) maxpasso = fabs(d); }
        char t[220]; snprintf(t, sizeof t, "%s: sobe sempre (%.1f dB de 0 a 10), maior passo de 1 ponto = %%.0f%%%% do total", c[q].nome, tot);
        conf(mono && maxpasso / fabs(tot) < 0.35 && fabs(tot) > 3, t, 100 * maxpasso / fabs(tot));
    }
}

/* ---------- 6. Gain e Master: saturação cresce com o knob ---------- */
static void teste_saturacao(const perfil_t *p)
{
    static float x[19200]; int kns[2] = { K_GAIN, K_MASTER }; const char *nm[2] = { "Gain", "Master" };
    for (int q = 0; q < 2; q++) {
        double th[11]; int mono = 1;
        for (int s = 0; s <= 10; s++) {
            float k[K_N] = { 5, 5, 5, 5, 5, 5 }; k[kns[q]] = s;
            motor_t m; motor_iniciar(&m, p); motor_knobs_ja(&m, k);
            seno(x, 19200, 220, 0.3); rodar(&m, x, 19200); th[s] = thd(x, 19200, 220);
            if (s && th[s] < th[s - 1] - 0.05) mono = 0;
        }
        char t[200]; snprintf(t, sizeof t, "%s: distorção (THD, seno 220 Hz, 0,3) sobe com o knob: 0 = %.2f%%%%, 5 = %.2f%%%%, 10 = %%.1f%%%%", nm[q], th[0], th[5]);
        conf(mono && th[10] > th[0], t, th[10]);
    }
}

/* ---------- 7. latência e determinismo ---------- */
static void teste_latencia(const perfil_t *p)
{
    static float x[4800]; motor_t m; motor_iniciar(&m, p); m.linear = 1;
    memset(x, 0, sizeof x); x[0] = 0.5f; rodar(&m, x, 4800);
    int pico = 0; for (int i = 1; i < 4800; i++) if (fabs(x[i]) > fabs(x[pico])) pico = i;
    conf(pico < 48, "latência do motor (pico da resposta ao impulso, regime linear): %.0f amostras a 48 kHz (< 1 ms)", pico);
    static float a[9600], b[9600]; seno(a, 9600, 330, 0.4); memcpy(b, a, sizeof a);
    motor_t m1, m2; motor_iniciar(&m1, p); motor_iniciar(&m2, p); rodar(&m1, a, 9600); rodar(&m2, b, 9600);
    conf(memcmp(a, b, sizeof a) == 0, "determinismo: mesma entrada, mesma saída bit a bit (%.0f diferenças)", 0);
}

int main(void)
{
    const perfil_t *p = &PERFIL_TWIN;
    printf("Motor de amp, perfil %s; estado %u B\n", p->nome, (unsigned)sizeof(motor_t));
    teste_tonestack(p); teste_meiabanda(); teste_combinacoes(p); teste_zipper(p); teste_progressivo(p); teste_saturacao(p); teste_latencia(p);
    printf("%d OK, %d falhas\n", oks, falhas);
    return falhas;
}
