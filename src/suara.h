// Mixer suara: thread sendiri, 48 kHz stereo, sumber PCM 16-bit mono 44100 Hz dari assets/audio/*.pak.
#pragma once
#include <orbis/AudioOut.h>
#include <pthread.h>

struct Klip { const int16_t *d; int n; };
struct Pak { uint8_t *isi; uint32_t n; };
enum { PAK_DIALOG, PAK_NPC, PAK_EFEK };
static Pak pak[3];
static void muatPak(int k, const char *nama) {
    char j[128]; snprintf(j, sizeof j, "/app0/assets/audio/%s", nama);
    FILE *f = fopen(j, "rb"); if (!f) return;
    fseek(f, 0, SEEK_END); long u = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *m = new uint8_t[u];
    if (u > 8 && fread(m, 1, u, f) == (size_t)u && !memcmp(m, "SPAK", 4)) { pak[k].isi = m; memcpy(&pak[k].n, m + 4, 4); }
    else delete[] m;
    fclose(f);
}
static uint32_t fnv(const char *s) { uint32_t h = 2166136261u; for (; *s; s++) h = (h ^ (uint8_t)*s) * 16777619u; return h; }
static Klip klip(int k, const char *kunci) {
    const Pak &p = pak[k]; if (!p.isi) return {0, 0};
    uint32_t h = fnv(kunci); const uint32_t *t = (const uint32_t *)(p.isi + 8);
    const int16_t *d = (const int16_t *)(p.isi + 8 + p.n * 12);
    for (uint32_t i = 0; i < p.n; i++) if (t[i * 3] == h) return {d + t[i * 3 + 1], (int)t[i * 3 + 2]};
    return {0, 0};
}

// saluran: 0..6 berulang (mesin, suasana, kendaraan sekitar), lalu dialog, teriakan, efek
enum { S_ANGKOT, S_KOTA, S_RIUH, S_MOTOR, S_MOBIL, S_BUS, S_BAJAJ, S_DIALOG, S_TERIAK, S_EFEK, S_N = S_EFEK + 8 };
struct Saluran { Klip k; double pos; float laju, ki, ka, kiKini, kaKini; bool ulang; };
static Saluran sal[S_N];
static pthread_mutex_t kunciSuara = PTHREAD_MUTEX_INITIALIZER;
static int port = -1;

static void atur(int s, float keras, float geser, float laju) {   // geser -1 kiri .. 1 kanan
    pthread_mutex_lock(&kunciSuara);
    sal[s].ki = keras * (geser > 0 ? 1 - geser * .8f : 1); sal[s].ka = keras * (geser < 0 ? 1 + geser * .8f : 1); sal[s].laju = laju;
    pthread_mutex_unlock(&kunciSuara);
}
static void putar(int s, Klip k, float keras, float geser = 0, float laju = 1, bool ulang = false) {
    pthread_mutex_lock(&kunciSuara);
    Saluran &c = sal[s]; c.k = k; c.pos = 0; c.ulang = ulang;
    pthread_mutex_unlock(&kunciSuara);
    atur(s, keras, geser, laju);
    pthread_mutex_lock(&kunciSuara); c.kiKini = c.ki; c.kaKini = c.ka; pthread_mutex_unlock(&kunciSuara);
}
static bool bunyiAktif(int s) { pthread_mutex_lock(&kunciSuara); bool a = sal[s].k.d != 0; pthread_mutex_unlock(&kunciSuara); return a; }
static void diam(int s) { pthread_mutex_lock(&kunciSuara); sal[s].k.d = 0; pthread_mutex_unlock(&kunciSuara); }
static void efek(const char *nama, float keras, float geser = 0, float laju = 1) {
    static int giliran = 0; putar(S_EFEK + giliran++ % 8, klip(PAK_EFEK, nama), keras, geser, laju);
}

static void campur(int16_t *keluar, int n) {
    static float redam = 1;
    float bus[512] = {0};
    pthread_mutex_lock(&kunciSuara);
    float mau = sal[S_DIALOG].k.d ? .3f : sal[S_TERIAK].k.d ? .7f : 1;      // kecilkan latar saat ada yang bicara
    redam += (mau - redam) * .08f;
    for (int s = 0; s < S_N; s++) {
        Saluran &c = sal[s];
        if (!c.k.d || c.k.n < 2) continue;
        float r = s == S_DIALOG || s == S_TERIAK ? 1 : redam, l = c.laju * 44100.f / 48000.f;
        float dki = (c.ki - c.kiKini) / n, dka = (c.ka - c.kaKini) / n;
        for (int i = 0; i < n; i++) {
            c.kiKini += dki; c.kaKini += dka;
            int p = (int)c.pos;
            if (p >= c.k.n - 1) { if (!c.ulang) { c.k.d = 0; break; } c.pos -= c.k.n - 1; p = (int)c.pos; }
            float a = c.k.d[p] + (c.k.d[p + 1] - c.k.d[p]) * (float)(c.pos - p);
            bus[2 * i] += a * c.kiKini * r; bus[2 * i + 1] += a * c.kaKini * r;
            c.pos += l;
        }
    }
    pthread_mutex_unlock(&kunciSuara);
    for (int i = 0; i < 2 * n; i++) keluar[i] = (int16_t)(bus[i] > 32767 ? 32767 : bus[i] < -32768 ? -32768 : bus[i]);
}
static void *threadSuara(void *) {
    static int16_t buf[2][512]; int b = 0;
    for (;;) { campur(buf[b], 256); sceAudioOutOutput(port, buf[b]); b ^= 1; }
    return 0;
}
static void mulaiSuara() {
    muatPak(PAK_DIALOG, "dialog.pak"); muatPak(PAK_NPC, "npc.pak"); muatPak(PAK_EFEK, "efek.pak");
    sceAudioOutInit();
    port = sceAudioOutOpen(ORBIS_USER_SERVICE_USER_ID_SYSTEM, ORBIS_AUDIO_OUT_PORT_TYPE_MAIN, 0, 256, 48000, ORBIS_AUDIO_OUT_PARAM_FORMAT_S16_STEREO);
    if (port < 0) return;                                        // tanpa suara, game tetap jalan
    static const char *nama[] = {"angkot", "kota", "riuh", "motor", "mobil", "bus", "bajaj"};
    for (int i = 0; i < 7; i++) putar(i, klip(PAK_EFEK, nama[i]), 0, 0, 1, true);
    pthread_t th; pthread_create(&th, 0, threadSuara, 0);
}
