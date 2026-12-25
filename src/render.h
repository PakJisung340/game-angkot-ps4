// Mesin gambar: poligon digambar GPU (GNM lewat PS4GL), langit dan HUD digambar CPU, plus bantuan bentuk dan tulisan 3D.
#pragma once
#include <pthread.h>

enum { W = 1280, H = 720, LW = 960, LH = 540 };   // LW x LH: koordinat HUD
static uint32_t layar[W * H];
static const float FOKUS = W * 420 / 640.f, JAUH = 165;
static float UFUK = H * .34f;                  // garis cakrawala, naik saat kamera mendekat

static uint32_t rgb(int r, int g, int b) { return 0x80000000u | r << 16 | g << 8 | b; }
static uint32_t gelap(uint32_t c, float k) {
    int r = ((c >> 16) & 255) * k, g = ((c >> 8) & 255) * k, b = (c & 255) * k;
    return rgb(r > 255 ? 255 : r, g > 255 ? 255 : g, b > 255 ? 255 : b);
}
static void kotakAsli(int x, int y, int w, int h, uint32_t c) {
    for (int j = y < 0 ? 0 : y; j < y + h && j < H; j++)
        for (int i = x < 0 ? 0 : x; i < x + w && i < W; i++) layar[j * W + i] = c;
}
static void kotak(int x, int y, int w, int h, uint32_t c) {     // koordinat HUD
    int x0 = x * W / LW, y0 = y * H / LH;
    kotakAsli(x0, y0, (x + w) * W / LW - x0, (y + h) * H / LH - y0, c);
}
// huruf 5x7, tiap baris 5 bit
static const char *HURUF = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789:-/+>!.,?";
static const unsigned char BIT[][7] = {
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},
 {31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,2,18,12},
 {17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
 {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{31,2,4,2,1,17,14},{2,6,10,18,31,2,2},{31,16,30,1,1,17,14},
 {6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,2,12},
 {0,4,0,0,4,0,0},{0,0,0,31,0,0,0},{1,1,2,4,8,16,16},{0,4,4,31,4,4,0},{8,4,2,1,2,4,8},{4,4,4,4,4,0,4},{0,0,0,0,0,0,4},{0,0,0,0,0,4,8},
    {14, 17, 1, 2, 4, 0, 4}
};
static void teks(const char *t, int x, int y, int k, uint32_t c) {
    for (; *t; t++, x += 6 * k) {
        const char *p = strchr(HURUF, *t);
        if (!p) continue;
        for (int r = 0; r < 7; r++) for (int b = 0; b < 5; b++)
            if (BIT[p - HURUF][r] & (16 >> b)) kotak(x + b * k, y + r * k, k, k, c);
    }
}

// ------------------------------------------------------------ 3D
// Dua tahap: poligon dicatat ke G-buffer (id + kedalaman), lalu tiap piksel diberi tekstur sekali saja.
struct V { float x, y, z; };
static V kam; static float kc = 1, ks = 0;     // posisi dan arah kamera
static const V SURYA = {.50f, .72f, -.48f};    // arah matahari sore

// waktu: 1 hari = 2 jam nyata (1 jam game = 300 detik), mulai pukul 17.00 seperti prolog
static float jam = 17, siang = 1, senja = 0, ambR = 1, ambG = 1, ambB = 1;
static float sorotX, sorotZ, sorotS, sorotC;                   // lampu depan angkot
static float dalamLubang(float x, float z, unsigned &h);       // di jakarta.h; < 1 berarti di dalam lubang
static float batas01(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
static float geserJam = 0;                                     // bertambah saat tidur
static void aturWaktu(float detik) {
    jam = fmodf(17 + (detik + geserJam) / 300, 24);
    siang = batas01(jam < 12 ? (jam - 5) / 1.5f : (19 - jam) / 1.5f);
    senja = batas01(1 - fabsf(jam - (jam < 12 ? 5.8f : 17.8f)) / 1.3f);
    ambR = .30f + .70f * siang + .06f * senja; ambG = .34f + .66f * siang - .05f * senja; ambB = .52f + .48f * siang - .14f * senja;
}

enum Bahan { POLOS, ASPAL, TEMBOK, GENTENG, BETON, RUMPUT, CAT_MOBIL, KACA_B, SENG, DAUN, AIR, KULIT_KAYU, MARKA, CAHAYA };
static int bahan = POLOS;
struct Pakai { int lama; Pakai(int b) : lama(bahan) { bahan = b; } ~Pakai() { bahan = lama; } };

struct Titik3 { float x, y, z; uint32_t warna; float ax, az, kilau, datar; };   // warna: byte R,G,B,bahan
static const int MAKS_TITIK = 60000 * 6;
static Titik3 titik3[MAKS_TITIK]; static int jmlTitik = 0, jmlMuka = 0;
static unsigned char DERAU[256][256];
static void siapkanDerau() {
    static bool sudah = false; if (sudah) return; sudah = true;
    unsigned a = 2463534242u;
    static unsigned char kasar[32][32];
    for (int y = 0; y < 32; y++) for (int x = 0; x < 32; x++) { a ^= a << 13; a ^= a >> 17; a ^= a << 5; kasar[y][x] = a >> 24; }
    for (int y = 0; y < 256; y++) for (int x = 0; x < 256; x++) {
        a ^= a << 13; a ^= a >> 17; a ^= a << 5;
        float fx = (x & 7) / 8.f, fy = (y & 7) / 8.f; int i = x >> 3, j = y >> 3;
        float n = (kasar[j][i] * (1 - fx) + kasar[j][(i + 1) & 31] * fx) * (1 - fy) + (kasar[(j + 1) & 31][i] * (1 - fx) + kasar[(j + 1) & 31][(i + 1) & 31] * fx) * fy;
        DERAU[y][x] = (unsigned char)(n * .65f + (a >> 24) * .35f);
    }
}
static inline float derau(float a, float b) { return DERAU[(int)(b + 4096) & 255][(int)(a + 4096) & 255] / 255.f - .5f; }
static inline float derauHalus(float a, float b) {     // versi terinterpolasi, untuk awan
    float ia = floorf(a), ib = floorf(b), fa = a - ia, fb = b - ib;
    return (derau(ia, ib) * (1 - fa) + derau(ia + 1, ib) * fa) * (1 - fb) + (derau(ia, ib + 1) * (1 - fa) + derau(ia + 1, ib + 1) * fa) * fb;
}
static inline float pecahan(float v) { return v - floorf(v); }

static bool tampakKamera(const V *p, int n) {
    for (int i = 0; i < n; i++) if ((p[i].x - kam.x) * ks + (p[i].z - kam.z) * kc >= .5f) return true;
    return false;
}

static void poligon(const V *p, int n, uint32_t warna) {
    if (n < 3 || jmlTitik + (n - 2) * 3 > MAKS_TITIK || !tampakKamera(p, n)) return;
    V nr = {0, 0, 0};
    for (int i = 0; i < n; i++) {
        V a = p[i], b = p[(i + 1) % n];
        nr.x += (a.y - b.y) * (a.z + b.z); nr.y += (a.z - b.z) * (a.x + b.x); nr.z += (a.x - b.x) * (a.y + b.y);
    }
    float pj = sqrtf(nr.x * nr.x + nr.y * nr.y + nr.z * nr.z);
    if (pj < 1e-6f) return;
    V v = {kam.x - p[0].x, kam.y - p[0].y, kam.z - p[0].z};
    if (nr.x * v.x + nr.y * v.y + nr.z * v.z < 0) pj = -pj;           // hadapkan normal ke kamera
    nr = {nr.x / pj, nr.y / pj, nr.z / pj};
    float matahari = nr.x * SURYA.x + nr.y * SURYA.y + nr.z * SURYA.z;
    float terang = .56f + .50f * (matahari > 0 ? matahari : 0) + .07f * nr.y;
    float kilau = 0;
    if (bahan == CAT_MOBIL || bahan == KACA_B) {
        float pv = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
        V h = {SURYA.x + v.x / pv, SURYA.y + v.y / pv, SURYA.z + v.z / pv};
        float t = (nr.x * h.x + nr.y * h.y + nr.z * h.z) / sqrtf(h.x * h.x + h.y * h.y + h.z * h.z);
        if (t > 0) { t *= t; t *= t; t *= t; kilau = t * t * 90; }
    }
    jmlMuka++;
    uint32_t c = bahan == MARKA || bahan == CAHAYA ? warna : gelap(warna, terang);
    Titik3 t = {0, 0, 0, ((c >> 16) & 255) | (c & 0xFF00) | ((c & 255) << 16) | ((uint32_t)bahan << 24), nr.z, -nr.x, kilau, fabsf(nr.y) > .93f ? 1.f : 0.f};
    for (int i = 1; i + 1 < n; i++) {
        const int urut[3] = {0, i, i + 1};
        for (int k = 0; k < 3; k++) { t.x = p[urut[k]].x; t.y = p[urut[k]].y; t.z = p[urut[k]].z; titik3[jmlTitik++] = t; }
    }
}

// ------------------------------------------------------------ bayangan (diterapkan setelah semua benda)
struct Bayang { V p[10]; int n; };
static Bayang bayang[2500]; static int jmlBayang = 0;
static void jatuhkanBayangan(const V *alas, int n, float tinggi, float y = .045f) {
    if (jmlBayang >= 2500 || n > 4) return;
    if (tinggi > 13) tinggi = 13;
    V t[8]; int m = 0;
    for (int i = 0; i < n; i++) { t[m++] = {alas[i].x, y, alas[i].z}; t[m++] = {alas[i].x - SURYA.x / SURYA.y * tinggi, y, alas[i].z - SURYA.z / SURYA.y * tinggi}; }
    int awal = 0;                                 // cembung pembungkus
    for (int i = 1; i < m; i++) if (t[i].x < t[awal].x || (t[i].x == t[awal].x && t[i].z < t[awal].z)) awal = i;
    Bayang &b = bayang[jmlBayang]; b.n = 0;
    int kini = awal;
    do {
        b.p[b.n++] = t[kini];
        int lanjut = (kini + 1) % m;
        for (int i = 0; i < m; i++) {
            float c = (t[lanjut].x - t[kini].x) * (t[i].z - t[kini].z) - (t[lanjut].z - t[kini].z) * (t[i].x - t[kini].x);
            if (c < 0) lanjut = i;
        }
        kini = lanjut;
    } while (kini != awal && b.n < 8);
    jmlBayang++;
}

#include "gpu.h"
static void segi4(V a, V b, V c, V d, uint32_t w) { V p[4] = {a, b, c, d}; poligon(p, 4, w); }
static void segi3(V a, V b, V c, uint32_t w) { V p[3] = {a, b, c}; poligon(p, 3, w); }
static void lantai(float x0, float z0, float x1, float z1, uint32_t w, float y = 0) {
    segi4({x0, y, z0}, {x1, y, z0}, {x1, y, z1}, {x0, y, z1}, w);
}

// prisma/kerucut tegak bersisi n
static void tabung(float x, float z, float r0, float r1, float y0, float y1, uint32_t col, int n = 8) {
    for (int i = 0; i < n; i++) {
        float a = i * 6.2831853f / n, b = (i + 1) * 6.2831853f / n;
        segi4({x + cosf(a) * r0, y0, z + sinf(a) * r0}, {x + cosf(b) * r0, y0, z + sinf(b) * r0},
              {x + cosf(b) * r1, y1, z + sinf(b) * r1}, {x + cosf(a) * r1, y1, z + sinf(a) * r1}, col);
    }
}

// Bingkai lokal: u = kanan, y = atas, w = depan. h = arah hadap.
struct Bingkai {
    float x, z, c, s;
    Bingkai(float x_, float z_, float h) : x(x_), z(z_), c(cosf(h)), s(sinf(h)) {}
    V p(float u, float y, float w) const { return {x + u * c + w * s, y, z - u * s + w * c}; }
    // kecerahan sisi menurut arah matahari
    float terang(float nu, float nw) const { float nx = nu * c + nw * s, nz = -nu * s + nw * c; (void)nx; (void)nz; return 1; }
    void kotak(float u0, float u1, float y0, float y1, float w0, float w1, uint32_t col) const {
        segi4(p(u0, y0, w1), p(u1, y0, w1), p(u1, y1, w1), p(u0, y1, w1), gelap(col, terang(0, 1)));
        segi4(p(u0, y0, w0), p(u1, y0, w0), p(u1, y1, w0), p(u0, y1, w0), gelap(col, terang(0, -1)));
        segi4(p(u0, y0, w0), p(u0, y0, w1), p(u0, y1, w1), p(u0, y1, w0), gelap(col, terang(-1, 0)));
        segi4(p(u1, y0, w0), p(u1, y0, w1), p(u1, y1, w1), p(u1, y1, w0), gelap(col, terang(1, 0)));
        if (kam.y > y1) segi4(p(u0, y1, w0), p(u1, y1, w0), p(u1, y1, w1), p(u0, y1, w1), col);
    }
    void bayangan(float u0, float u1, float w0, float w1, float tinggi) const {
        V a[4] = {p(u0, 0, w0), p(u1, 0, w0), p(u1, 0, w1), p(u0, 0, w1)};
        jatuhkanBayangan(a, 4, tinggi);
    }
    // panel tipis di dinding depan (hadap +w)
    void depan(float u0, float u1, float y0, float y1, float w, uint32_t col) const {
        segi4(p(u0, y0, w), p(u1, y0, w), p(u1, y1, w), p(u0, y1, w), col);
    }
    // panel di sisi (bidang u tetap)
    void sisi(float u, float y0, float y1, float w0, float w1, uint32_t col) const {
        segi4(p(u, y0, w0), p(u, y0, w1), p(u, y1, w1), p(u, y1, w0), col);
    }
};

// Tulisan menempel di bidang: titik tengah (u,y,w), arah baca (du,dw), tinggi huruf.
static void tulis(const Bingkai &f, const char *t, float u, float y, float w, float du, float dw, float tinggi, float lebarMaks, uint32_t col) {
    Pakai huruf_(POLOS);
    float panjang = strlen(t) * 6 - 1, k = tinggi / 7;
    float kx = k;
    if (panjang * kx > lebarMaks) kx = lebarMaks / panjang;
    u -= du * panjang * kx / 2; w -= dw * panjang * kx / 2; y += tinggi / 2;
    for (int n = 0; t[n]; n++) {
        const char *p = strchr(HURUF, t[n]);
        if (!p) continue;
        for (int r = 0; r < 7; r++) for (int b = 0; b < 5; b++) {
            if (!(BIT[p - HURUF][r] & (16 >> b))) continue;
            int e = b;
            while (e < 4 && (BIT[p - HURUF][r] & (16 >> (e + 1)))) e++;
            float a0 = (n * 6 + b - .1f) * kx, a1 = (n * 6 + e + 1.1f) * kx, y1 = y - r * k, y0 = y1 - 1.15f * k;
            segi4(f.p(u + du * a0, y0, w + dw * a0), f.p(u + du * a1, y0, w + dw * a1),
                  f.p(u + du * a1, y1, w + dw * a1), f.p(u + du * a0, y1, w + dw * a0), col);
            b = e;
        }
    }
}
