/* Medições do motor no PC (para os gráficos e WAVs). Só lê/escreve arquivos indicados.
 *   medir eq                      -> JSON: resposta (dB) de cada knob em 0, 5 e 10, regime linear, 20 Hz-20 kHz (impulso + DFT)
 *   medir sat                     -> JSON: THD e nível de saída x nível de entrada (seno 220 Hz) para Gain e Master em 0/2,5/5/7,5/10
 *   medir alias                   -> JSON: espectro com seno de 5, 7 e 10 kHz (Gain 10): harmônicos x componentes rebatidas
 *   medir render ent.f32 sai.f32 G B M T P Ms  -> processa áudio float32 a 48 kHz com os knobs dados
 * Compilar: gcc -O2 -std=gnu11 -I.. medir.c ../motor.c ../perfil_twin.c -o medir.exe -lm */
#define _USE_MATH_DEFINES
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>
#include "motor.h"

#define BL 128
static void rodar(motor_t *m, float *x, int n) { for (int i = 0; i < n; i += BL) motor_processar(m, x + i, n - i < BL ? n - i : BL); }
static double nivel_f(const float *y, int i0, int n, double f)
{
    double c = 0, s = 0; for (int i = i0; i < n; i++) { c += y[i] * cos(2 * M_PI * f * i / 48000.0); s += y[i] * sin(2 * M_PI * f * i / 48000.0); }
    return 2 * sqrt(c * c + s * s) / (n - i0);
}
static const char *NOMES[K_N] = { "Gain", "Bass", "Mid", "Treble", "Presence", "Master" };

static void eq(void)
{
    enum { N = 32768 }; static float x[N];
    printf("{\"freqs\":["); int nf = 0; for (double f = 20; f <= 20001; f *= 1.06) printf("%s%.1f", nf++ ? "," : "", f); printf("],\"curvas\":[");
    int primeiro = 1;
    for (int kn = 0; kn < K_N; kn++) for (int v = 0; v <= 10; v += 5) {
        float k[K_N] = { 5, 5, 5, 5, 5, 5 }; k[kn] = v;
        motor_t m; motor_iniciar(&m, &PERFIL_TWIN); m.linear = 1; motor_knobs_ja(&m, k);
        memset(x, 0, sizeof x); x[0] = 1e-3f; rodar(&m, x, N);
        printf("%s{\"knob\":\"%s\",\"valor\":%d,\"db\":[", primeiro ? "" : ",", NOMES[kn], v); primeiro = 0;
        int c = 0; for (double f = 20; f <= 20001; f *= 1.06) {
            double complex r = 0; for (int n = 0; n < N; n++) r += x[n] * cexp(-I * 2 * M_PI * f * n / 48000.0);
            printf("%s%.2f", c++ ? "," : "", 20 * log10(cabs(r) / 1e-3 + 1e-12)); }
        printf("]}");
    }
    printf("]}\n");
}
static void sat(void)
{
    enum { N = 19200 }; static float x[N];
    printf("{\"entrada_db\":["); int c = 0; for (int d = -40; d <= 0; d += 2) printf("%s%d", c++ ? "," : "", d); printf("],\"series\":[");
    int kns[2] = { K_GAIN, K_MASTER }; int primeiro = 1;
    for (int q = 0; q < 2; q++) for (int vi = 0; vi <= 4; vi++) {
        float v = vi * 2.5f; float k[K_N] = { 5, 5, 5, 5, 5, 5 }; k[kns[q]] = v;
        printf("%s{\"knob\":\"%s\",\"valor\":%.1f,\"thd\":[", primeiro ? "" : ",", NOMES[kns[q]], v); primeiro = 0;
        double saida[21]; int i = 0;
        for (int d = -40; d <= 0; d += 2) {
            motor_t m; motor_iniciar(&m, &PERFIL_TWIN); motor_knobs_ja(&m, k);
            double a = pow(10, d / 20.0); for (int n = 0; n < N; n++) x[n] = (float)(a * sin(2 * M_PI * 220 * n / 48000.0));
            rodar(&m, x, N);
            double h1 = nivel_f(x, N / 2, N, 220), hh = 0; for (int h = 2; h <= 9; h++) { double ah = nivel_f(x, N / 2, N, 220.0 * h); hh += ah * ah; }
            printf("%s%.3f", i ? "," : "", 100 * sqrt(hh) / h1); saida[i++] = 20 * log10(h1 + 1e-12);
        }
        printf("],\"saida_db\":["); for (int j = 0; j < i; j++) printf("%s%.2f", j ? "," : "", saida[j]); printf("]}");
    }
    printf("]}\n");
}
static void alias(void)
{
    enum { N = 16384 }; static float x[N]; const double fs[3] = { 5000, 7000, 10000 };
    printf("["); for (int q = 0; q < 3; q++) {
        float k[K_N] = { 10, 5, 5, 5, 5, 5 }; motor_t m; motor_iniciar(&m, &PERFIL_TWIN); motor_knobs_ja(&m, k);
        for (int n = 0; n < N; n++) x[n] = (float)(0.3 * sin(2 * M_PI * fs[q] * n / 48000.0));
        rodar(&m, x, N);
        /* espectro (janela de Hann) da segunda metade, de 50 em 50 Hz */
        printf("%s{\"f0\":%.0f,\"db\":[", q ? "," : "", fs[q]); double ref = 0; double esp[481];
        for (int b = 0; b <= 480; b++) { double f = b * 50.0; double complex r = 0; for (int n = N / 2; n < N; n++) { double w = 0.5 - 0.5 * cos(2 * M_PI * (n - N / 2) / (N / 2)); r += w * x[n] * cexp(-I * 2 * M_PI * f * n / 48000.0); } esp[b] = cabs(r); if (esp[b] > ref) ref = esp[b]; }
        for (int b = 0; b <= 480; b++) printf("%s%.1f", b ? "," : "", 20 * log10(esp[b] / ref + 1e-9));
        printf("]}");
    }
    printf("]\n");
}
static void render(const char *ent, const char *sai, float k[K_N])
{
    FILE *f = fopen(ent, "rb"); if (!f) { fprintf(stderr, "sem entrada\n"); exit(2); }
    fseek(f, 0, SEEK_END); long n = ftell(f) / 4; fseek(f, 0, SEEK_SET);
    float *x = malloc(n * sizeof(float)); if (fread(x, 4, n, f) != (size_t)n) { fprintf(stderr, "leitura\n"); exit(2); } fclose(f);
    motor_t m; motor_iniciar(&m, &PERFIL_TWIN); motor_knobs_ja(&m, k); rodar(&m, x, (int)n);
    f = fopen(sai, "wb"); fwrite(x, 4, n, f); fclose(f); free(x);
}
int main(int argc, char **argv)
{
    if (argc >= 2 && !strcmp(argv[1], "eq")) eq();
    else if (argc >= 2 && !strcmp(argv[1], "sat")) sat();
    else if (argc >= 2 && !strcmp(argv[1], "alias")) alias();
    else if (argc == 10 && !strcmp(argv[1], "render")) { float k[K_N]; for (int i = 0; i < K_N; i++) k[i] = (float)atof(argv[4 + i]); render(argv[2], argv[3], k); }
    else { fprintf(stderr, "uso: medir eq|sat|alias | medir render ent.f32 sai.f32 G B M T P Ms\n"); return 2; }
    return 0;
}
