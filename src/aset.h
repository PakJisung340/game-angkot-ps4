// Aset: angkot, orang, rumah, ruko, warung, masjid, dan perabot jalan.
#pragma once

static unsigned acak(unsigned a) { a ^= a << 13; a *= 2654435761u; a ^= a >> 15; return a; }

#include "orang.h"
#include "kendaraan.h"

// ------------------------------------------------------------ angkot
static void roda(const Bingkai &f, float u0, float u1, float w, float r) {
    float luar = u1 > 0 ? u1 : u0, lebih = u1 > 0 ? .012f : -.012f;
    V a[16], b[16];
    for (int i = 0; i < 16; i++) {
        float t = (i + .5f) * 6.2831853f / 16;
        a[i] = f.p(u0, r + sinf(t) * r, w + cosf(t) * r); b[i] = f.p(u1, r + sinf(t) * r, w + cosf(t) * r);
    }
    for (int i = 0; i < 16; i++) segi4(a[i], a[(i + 1) % 16], b[(i + 1) % 16], b[i], i % 2 ? rgb(34, 34, 36) : rgb(24, 24, 26));
    const V *muk = u1 > 0 ? b : a;                                        // dinding ban
    for (int i = 0; i < 16; i += 2) segi4(f.p(luar, r, w), muk[i], muk[i + 1], muk[(i + 2) % 16], rgb(30, 30, 32));
    static const float jari[] = {.66f, .57f, .2f, .09f};
    static const uint32_t isi[] = {0x80B4B6BAu, 0x8084868Cu, 0x80A8AAAEu, 0x80505258u};
    for (int k = 0; k < 4; k++)
        for (int i = 0; i < 8; i++) {
            float t = i * .785398f, t2 = (i + 1) * .785398f, q = r * jari[k], uu = luar + lebih * (k + 1) * .6f;
            segi3(f.p(uu, r, w), f.p(uu, r + sinf(t) * q, w + cosf(t) * q), f.p(uu, r + sinf(t2) * q, w + cosf(t2) * q), isi[k]);
        }
    for (int i = 0; i < 6; i++) {                                          // lubang velg
        float t = i * 1.0471976f, cy = r + sinf(t) * r * .39f, cw = w + cosf(t) * r * .39f, d = r * .085f, uu = luar + lebih * 2.8f;
        segi4(f.p(uu, cy - d, cw), f.p(uu, cy, cw + d), f.p(uu, cy + d, cw), f.p(uu, cy, cw - d), rgb(30, 30, 34));
    }
}

// Angkot merah Jakarta: kabin depan rata, pintu penumpang di kiri terbuka, kabin dalam kelihatan.
// Titik di bidang samping: sgn -1 = kiri, +1 = kanan; (w, y) = (maju, tinggi).
struct WY { float w, y; };
static void bidang(const Bingkai &f, int sgn, float lebih, const WY *t, int n, uint32_t col) {
    V p[10];
    for (int i = 0; i < n; i++) p[i] = f.p(sgn * (1.22f + lebih), t[i].y, t[i].w);
    poligon(p, n, col);
}
static void samping(const Bingkai &f, int sgn, float lebih, float w0, float w1, float y0, float y1, uint32_t col) {
    f.sisi(sgn * (1.22f + lebih), y0, y1, w0, w1, col);
}
// kaca berbingkai karet hitam dengan sudut tumpul
static void kacaSamping(const Bingkai &f, int sgn, float w0, float w1, float y0, float y1) {
    for (int k = 0; k < 2; k++) {
        float d = k * .055f, c = .11f - k * .03f, a = w0 + d, b = w1 - d, lo = y0 + d, hi = y1 - d;
        WY t[8] = {{a + c, lo}, {b - c, lo}, {b, lo + c}, {b, hi - c}, {b - c, hi}, {a + c, hi}, {a, hi - c}, {a, lo + c}};
        { Pakai kc_(k ? KACA_B : POLOS); bidang(f, sgn, .006f + k * .004f, t, 8, k ? rgb(34, 44, 52) : rgb(20, 20, 22)); }
    }
    WY g[4] = {{w0 + .2f, y0 + .1f}, {w0 + .36f, y0 + .1f}, {w0 + .62f, y1 - .1f}, {w0 + .46f, y1 - .1f}};
    (void)g;
}
static void lengkungRoda(const Bingkai &f, int sgn, float w) {
    WY luar[8] = {{w - .66f, .5f}, {w - .62f, .8f}, {w - .42f, 1.03f}, {w - .16f, 1.1f}, {w + .16f, 1.1f}, {w + .42f, 1.03f}, {w + .62f, .8f}, {w + .66f, .5f}};
    WY dalam[8] = {{w - .56f, .45f}, {w - .53f, .76f}, {w - .36f, .95f}, {w - .14f, 1.01f}, {w + .14f, 1.01f}, {w + .36f, .95f}, {w + .53f, .76f}, {w + .56f, .45f}};
    bidang(f, sgn, .016f, luar, 8, rgb(186, 34, 30));
    bidang(f, sgn, .02f, dalam, 8, rgb(24, 22, 22));
}

static void angkot(float x, float z, float h, int isi) {
    Bingkai f(x, z, h);
    const uint32_t merah = rgb(184, 30, 28), merahTua = rgb(128, 22, 22), putih = rgb(222, 222, 216), kuning = rgb(214, 172, 40);
    const uint32_t hitam = rgb(26, 26, 28), jok = rgb(40, 40, 44), krom = rgb(198, 200, 206), alu = rgb(165, 168, 172);
    const uint32_t kulit = rgb(196, 140, 102), karat = rgb(140, 80, 45);
    const float L = 1.22f;
    f.bayangan(-1.2f, 1.2f, -2.45f, 2.4f, 1.5f);
    Pakai cat_(CAT_MOBIL);
    for (int k = 0; k < 4; k++) roda(f, k % 2 ? .94f : -1.3f, k % 2 ? 1.3f : -.94f, k / 2 ? 1.6f : -1.25f, .46f);

    // lantai dan isi kabin
    segi4(f.p(-L, .72f, -2.35f), f.p(L, .72f, -2.35f), f.p(L, .72f, 2.2f), f.p(-L, .72f, 2.2f), rgb(92, 94, 96));
    for (float u = -1.0f; u < 1.05f; u += .25f) segi4(f.p(u, .725f, -2.3f), f.p(u + .07f, .725f, -2.3f), f.p(u + .07f, .725f, .6f), f.p(u, .725f, .6f), alu);
    f.sisi(L - .05f, .72f, 1.55f, -2.35f, 2.2f, rgb(62, 52, 52));             // lapisan dinding kanan
    f.kotak(.62f, 1.14f, 1.0f, 1.18f, -2.2f, .5f, jok);                      // bangku panjang kanan
    f.kotak(1.04f, 1.15f, 1.18f, 1.62f, -2.2f, .5f, jok);
    f.kotak(-1.14f, -.62f, 1.0f, 1.18f, -2.2f, -.65f, jok);                  // bangku kiri
    f.kotak(-1.15f, -1.04f, 1.18f, 1.62f, -2.2f, -.65f, jok);
    for (float w = -2.0f; w < .4f; w += 1.1f) f.kotak(.66f, .74f, .72f, 1.0f, w, w + .08f, krom);
    for (int s = -1; s <= 1; s += 2) {                                        // jok depan
        f.kotak(s * .6f - .36f, s * .6f + .36f, 1.05f, 1.28f, .95f, 1.45f, jok);
        f.kotak(s * .6f - .36f, s * .6f + .36f, 1.28f, 2.05f, .82f, 1.0f, jok);
    }
    f.kotak(-L + .05f, L - .05f, 1.2f, 1.5f, 1.95f, 2.2f, hitam);            // dasbor
    { Bingkai d(f.p(.61f, 0, 1.2f).x, f.p(.61f, 0, 1.2f).z, h); manusia(d, 8, 2, 0, .33f); }   // supir (setir di kanan)
    for (int i = 0; i < isi && i < 4; i++) {                                  // penumpang duduk menghadap tengah
        float u = i % 2 ? -.82f : .82f, w = i == 0 ? -.2f : i == 1 ? -1.0f : i == 2 ? -1.3f : -1.85f;
        V q = f.p(u, 0, w);
        Bingkai d(q.x, q.z, h + (u > 0 ? -1.5707963f : 1.5707963f));
        manusia(d, 31 * i + 5, 2, 0, .3f);
    }

    // atap tinggi melengkung
    static const WY atapW[] = {{-2.4f, 2.4f}, {-2.3f, 2.66f}, {-1.9f, 2.74f}, {1.15f, 2.7f}, {1.55f, 2.6f}, {1.78f, 2.44f}};
    for (int i = 0; i < 5; i++) {
        WY a = atapW[i], b = atapW[i + 1];
        segi4(f.p(-L + .2f, a.y + .04f, a.w), f.p(L - .2f, a.y + .04f, a.w), f.p(L - .2f, b.y + .04f, b.w), f.p(-L + .2f, b.y + .04f, b.w), merah);
        for (int s = -1; s <= 1; s += 2) {          // sudut atap membulat
            float ya = a.y - .1f < 2.34f ? 2.34f : a.y - .1f, yb = b.y - .1f < 2.34f ? 2.34f : b.y - .1f;
            segi4(f.p(s * L, ya, a.w), f.p(s * (L - .07f), a.y, a.w), f.p(s * (L - .07f), b.y, b.w), f.p(s * L, yb, b.w), merah);
            segi4(f.p(s * (L - .07f), a.y, a.w), f.p(s * (L - .2f), a.y + .04f, a.w), f.p(s * (L - .2f), b.y + .04f, b.w), f.p(s * (L - .07f), b.y, b.w), merah);
        }
    }
    for (int sgn = -1; sgn <= 1; sgn += 2) {
        WY pinggir[8] = {{-2.4f, 2.34f}, {1.78f, 2.34f}, {1.55f, 2.5f}, {1.15f, 2.6f}, {-1.9f, 2.64f}, {-2.3f, 2.56f}, {-2.4f, 2.36f}, {-2.4f, 2.34f}};
        bidang(f, sgn, 0, pinggir, 7, merah);
        uint32_t c = merah;
        // pintu depan: panel bawah, bukaan jendela, pilar kaca depan miring
        WY bawah[6] = {{.65f, .5f}, {2.36f, .5f}, {2.36f, 1.2f}, {2.27f, 1.52f}, {.65f, 1.52f}, {.65f, .5f}};
        bidang(f, sgn, 0, bawah, 5, c);
        WY pilarA[4] = {{2.13f, 1.5f}, {2.27f, 1.5f}, {1.78f, 2.44f}, {1.64f, 2.44f}};
        bidang(f, sgn, .002f, pilarA, 4, c);
        samping(f, sgn, 0, .65f, .9f, 1.5f, 2.36f, c);
        WY lis[4] = {{.9f, 1.52f}, {2.16f, 1.52f}, {2.12f, 1.58f}, {.94f, 1.58f}};
        bidang(f, sgn, .008f, lis, 4, hitam);
        samping(f, sgn, .006f, .9f, .95f, 1.52f, 2.36f, hitam);
        samping(f, sgn, .006f, .9f, 1.7f, 2.28f, 2.36f, hitam);
        samping(f, sgn, .01f, .68f, .7f, .8f, 2.3f, merahTua);                // garis pintu
        samping(f, sgn, .012f, .78f, 1.05f, 1.24f, 1.34f, rgb(240, 140, 30)); // gagang
        lengkungRoda(f, sgn, 1.6f);
        // spion
        f.kotak(sgn * 1.34f - .1f, sgn * 1.34f + .1f, 1.55f, 1.98f, 1.92f, 2.08f, hitam);
        f.kotak(sgn * 1.24f - .06f, sgn * 1.24f + .06f, 1.56f, 1.62f, 1.96f, 2.04f, hitam);
        // sepertiga belakang
        samping(f, sgn, 0, -2.4f, -.55f, .5f, 1.56f, c);
        samping(f, sgn, 0, -2.4f, -.55f, 2.28f, 2.36f, c);
        samping(f, sgn, 0, -.72f, -.55f, 1.56f, 2.28f, c);
        samping(f, sgn, 0, -1.85f, -1.73f, 1.56f, 2.28f, c);
        samping(f, sgn, 0, -2.4f, -2.3f, 1.56f, 2.28f, c);
        kacaSamping(f, sgn, -1.74f, -.7f, 1.55f, 2.3f);
        kacaSamping(f, sgn, -2.32f, -1.84f, 1.55f, 2.3f);
        samping(f, sgn, .016f, -1.25f, -1.22f, 1.6f, 2.25f, hitam);           // sambungan kaca geser
        lengkungRoda(f, sgn, -1.25f);
        // strip koperasi
        float ujung = sgn < 0 ? -.55f : .65f;
        samping(f, sgn, .008f, -2.4f, ujung, 1.1f, 1.38f, hitam);
        WY putihS[4] = {{ujung - .08f, 1.27f}, {ujung - .5f, 1.27f}, {ujung - .7f, 1.34f}, {ujung - .08f, 1.34f}};
        bidang(f, sgn, .012f, putihS, 4, putih);
        WY hijauS[4] = {{ujung - .55f, 1.27f}, {ujung - .9f, 1.27f}, {ujung - 1.1f, 1.34f}, {ujung - .75f, 1.34f}};
        bidang(f, sgn, .012f, hijauS, 4, rgb(70, 170, 60));
        samping(f, sgn, .012f, -2.4f, ujung - .08f, 1.2f, 1.25f, kuning);
        samping(f, sgn, .012f, -2.4f, ujung - .08f, 1.11f, 1.17f, rgb(170, 140, 80));
        tulis(f, "KOPERASI WAHANA KALPIKA", sgn * (L + .018f), 1.47f, -1.45f, 0, sgn, .13f, 1.8f, kuning);
        tulis(f, "ANAK KOLONG", sgn * (L + .018f), 1.31f, -1.9f, 0, sgn, .08f, .85f, putih);
        tulis(f, "AKP", sgn * (L + .018f), .8f, -2.14f, 0, sgn, .24f, .42f, putih);
        samping(f, sgn, .014f, -2.3f, -2.0f, .96f, 1.08f, rgb(180, 215, 235));      // stiker izin
        samping(f, sgn, .014f, -2.4f, -2.1f, .5f, .55f, karat);
    }
    // sisi kanan tertutup, sisi kiri pintu terbuka
    samping(f, 1, 0, -.55f, .65f, .5f, 1.56f, merah);
    samping(f, 1, .002f, -.55f, .65f, 2.28f, 2.36f, merah);
    kacaSamping(f, 1, -.55f, .64f, 1.55f, 2.3f);
    samping(f, -1, 0, -.55f, .65f, .42f, .56f, merahTua);
    samping(f, -1, 0, -.55f, .65f, 2.3f, 2.36f, merah);
    segi4(f.p(-1.33f, .58f, -.5f), f.p(-.98f, .58f, -.5f), f.p(-.98f, .58f, .6f), f.p(-1.33f, .58f, .6f), alu);   // pijakan
    samping(f, -1, .115f, -.5f, .6f, .53f, .58f, krom);
    f.sisi(-1.0f, .56f, .72f, -.55f, .65f, rgb(130, 36, 32));
    for (int i = 0; i < 3; i++) samping(f, -1, .024f, .72f, .99f, .74f + i * .09f, .78f + i * .09f, hitam);        // ventilasi
    samping(f, -1, .014f, .65f, 1.0f, .5f, .56f, karat);

    // muka depan
    segi4(f.p(-L, .5f, 2.36f), f.p(L, .5f, 2.36f), f.p(L, 1.2f, 2.36f), f.p(-L, 1.2f, 2.36f), merah);
    segi4(f.p(-L, 1.2f, 2.36f), f.p(L, 1.2f, 2.36f), f.p(L, 1.52f, 2.27f), f.p(-L, 1.52f, 2.27f), gelap(merah, 1.1f));
    bahan = KACA_B;
    segi4(f.p(-1.13f, 1.54f, 2.25f), f.p(1.13f, 1.54f, 2.25f), f.p(1.13f, 2.38f, 1.81f), f.p(-1.13f, 2.38f, 1.81f), rgb(34, 44, 52));
    bahan = CAT_MOBIL;
    segi4(f.p(-L, 1.5f, 2.27f), f.p(L, 1.5f, 2.27f), f.p(L, 1.56f, 2.245f), f.p(-L, 1.56f, 2.245f), hitam);
    segi4(f.p(-L, 2.36f, 1.82f), f.p(L, 2.36f, 1.82f), f.p(L, 2.45f, 1.775f), f.p(-L, 2.45f, 1.775f), merah);
    for (int s = -1; s <= 1; s += 2)                                          // wiper
        segi4(f.p(s * .55f - .45f, 1.6f, 2.235f), f.p(s * .55f + .3f, 1.66f, 2.205f), f.p(s * .55f + .3f, 1.7f, 2.185f), f.p(s * .55f - .45f, 1.64f, 2.215f), hitam);
    tulis(f, "06", -.8f, 2.2f, 1.97f, -1, 0, .2f, .5f, kuning);
    f.kotak(-L + .02f, -L + .05f, 1.55f, 3.0f, 2.12f, 2.15f, hitam);          // antena
    f.depan(-.62f, .62f, .92f, 1.18f, 2.372f, krom);                          // gril
    for (float y = .95f; y < 1.16f; y += .06f) f.depan(-.58f, .58f, y, y + .03f, 2.378f, rgb(60, 62, 66));
    f.depan(-.07f, .07f, .98f, 1.12f, 2.384f, krom);
    for (int s = -1; s <= 1; s += 2) {
        f.depan(s * .9f - .27f, s * .9f + .27f, .9f, 1.19f, 2.372f, krom);
        f.depan(s * .86f - .18f, s * .86f + .18f, .93f, 1.16f, 2.38f, rgb(255, 250, 215));
        f.depan(s * 1.12f - .06f, s * 1.12f + .06f, .93f, 1.16f, 2.382f, rgb(255, 165, 40));
    }
    f.kotak(-L - .04f, L + .04f, .46f, .84f, 2.34f, 2.54f, rgb(206, 40, 34));  // bumper sewarna bodi
    f.depan(-.42f, .42f, .52f, .76f, 2.548f, kuning);
    tulis(f, "B 1906 VD", 0, .64f, 2.555f, -1, 0, .13f, .76f, hitam);
    // belakang
    segi4(f.p(-L, .5f, -2.4f), f.p(L, .5f, -2.4f), f.p(L, 2.42f, -2.4f), f.p(-L, 2.42f, -2.4f), merah);
    f.depan(-.95f, .95f, 1.52f, 2.3f, -2.408f, hitam);
    { Pakai kc_(KACA_B); f.depan(-.89f, .89f, 1.57f, 2.25f, -2.414f, rgb(34, 44, 52)); }
    f.depan(-L, L, 1.1f, 1.38f, -2.41f, hitam);
    f.depan(-L, L, 1.2f, 1.25f, -2.416f, kuning);
    for (int s = -1; s <= 1; s += 2) {
        f.depan(s * 1.08f - .1f, s * 1.08f + .1f, .8f, 1.08f, -2.42f, rgb(235, 40, 35));
        for (int i = 0; i < 4; i++) f.kotak(s * 1.2f - .13f, s * 1.2f + .04f, .85f + i * .36f, .89f + i * .36f, -2.5f, -2.42f, hitam);   // tralis
    }
    tulis(f, "DOA IBU", 0, 2.12f, -2.422f, 1, 0, .2f, 1.5f, putih);
    tulis(f, "06 KOTA - SENEN", 0, 1.76f, -2.422f, 1, 0, .15f, 1.7f, kuning);
    f.depan(-.45f, .45f, .74f, 1.02f, -2.42f, kuning);
    tulis(f, "B 1906 VD", 0, .88f, -2.428f, 1, 0, .14f, .82f, hitam);
    f.kotak(-L - .04f, L + .04f, .46f, .66f, -2.56f, -2.4f, hitam);
    for (int s = -1; s <= 1; s += 2) {
        ruas(f, s * 1.17f, .55f, -2.37f, .09f, .09f, s * 1.17f, 2.34f, -2.37f, .09f, .09f, merah, 8);   // sudut membulat
        ruas(f, s * 1.17f, 2.34f, -2.37f, .09f, .09f, s * 1.0f, 2.62f, -2.3f, .05f, .05f, merah, 8);
        cakram(f, s * 1.08f, 1.0f, -2.475f, .075f, rgb(245, 50, 40));
        cakram(f, s * 1.08f, .86f, -2.475f, .06f, rgb(245, 150, 30));
        f.kotak(s * 1.05f - .17f, s * 1.05f + .17f, .14f, .56f, -1.82f, -1.78f, hitam);               // karet lumpur
    }
    ruas(f, -.7f, .4f, -2.1f, .07f, .07f, -.7f, .4f, -2.68f, .07f, .07f, alu, 8);                      // knalpot
    f.depan(-.2f, .2f, 2.42f, 2.5f, -2.412f, rgb(235, 40, 35));                                       // lampu rem atas
    ruas(f, -.1f, 1.6f, -2.44f, .015f, .015f, .5f, 1.72f, -2.44f, .015f, .015f, hitam, 4);             // wiper belakang
    // rak atap dan palang belakang
    for (int s = -1; s <= 1; s += 2) {
        f.kotak(s * 1.0f - .05f, s * 1.0f + .05f, 2.84f, 2.9f, -2.0f, 1.1f, krom);
        for (float w = -1.95f; w < 1.2f; w += 1.5f) f.kotak(s * 1.0f - .07f, s * 1.0f + .07f, 2.7f, 2.86f, w, w + .14f, hitam);
        f.kotak(s * 1.05f - .08f, s * 1.05f + .08f, 2.68f, 2.96f, -2.3f, -2.12f, hitam);
    }
    f.kotak(-1.13f, 1.13f, 2.92f, 3.0f, -2.32f, -2.14f, hitam);
}

// ------------------------------------------------------------ bangunan
static const uint32_t CAT[] = {0x80CFC3A6u, 0x8092B0A6u, 0x80C29478u, 0x8097AAB8u, 0x80C9B272u, 0x80C6C4BAu, 0x80A9B48Au, 0x80BC9C9Au};
static const uint32_t WARNA_GENTENG = 0x80934A36u, KUSEN = 0x8058402Eu, KACA = 0x80303E48u;

// atap pelana genteng; bubungan sejajar fasad
static void atap(const Bingkai &f, float hu, float hw, float y0, float y1, uint32_t dinding, bool dekat) {
    float e = .5f;
    Pakai gt_(GENTENG);
    segi4(f.p(-hu - e, y0, hw + e), f.p(hu + e, y0, hw + e), f.p(hu + e, y1, 0), f.p(-hu - e, y1, 0), WARNA_GENTENG);
    segi4(f.p(-hu - e, y0, -hw - e), f.p(hu + e, y0, -hw - e), f.p(hu + e, y1, 0), f.p(-hu - e, y1, 0), gelap(WARNA_GENTENG, .78f));
    for (int s = -1; s <= 1; s += 2) { Pakai tb_(TEMBOK); segi3(f.p(s * hu, y0, -hw), f.p(s * hu, y0, hw), f.p(s * hu, y1 - .2f, 0), dinding); }
    if (!dekat) return;
    f.kotak(-hu - e, hu + e, y1 - .05f, y1 + .18f, -.18f, .18f, gelap(WARNA_GENTENG, .7f));
}
static void jendela(const Bingkai &f, float u, float y, float w) {
    f.depan(u - .8f, u + .8f, y, y + 1.3f, w + .03f, KUSEN);
    { Pakai kc_(KACA_B); f.depan(u - .68f, u - .05f, y + .12f, y + 1.18f, w + .05f, KACA);
      f.depan(u + .05f, u + .68f, y + .12f, y + 1.18f, w + .05f, KACA); }
    f.kotak(u - .9f, u + .9f, y - .12f, y, w, w + .14f, rgb(176, 170, 158));
    f.depan(u - .68f, u + .68f, y + .62f, y + .7f, w + .07f, KUSEN);
}

static void rumah(const Bingkai &f, unsigned r, bool dekat) {
    uint32_t cat = CAT[r % 8];
    f.bayangan(-4.2f, 4.2f, -4.2f, 2.0f, 4.4f);
    Pakai tb_(TEMBOK);
    f.kotak(-4.2f, 4.2f, 0, 3.4f, -4.2f, 2.0f, cat);
    Bingkai a(f.p(0, 0, -1.1f).x, f.p(0, 0, -1.1f).z, atan2f(f.s, f.c));
    atap(a, 4.2f, 3.1f, 3.4f, 5.6f, cat, dekat);
    { Pakai gt_(GENTENG); segi4(f.p(-4.5f, 2.7f, 4.3f), f.p(4.5f, 2.7f, 4.3f), f.p(4.5f, 3.35f, 2.0f), f.p(-4.5f, 3.35f, 2.0f), WARNA_GENTENG); }
    for (int s = -1; s <= 1; s += 2) f.kotak(s * 3.9f - .14f, s * 3.9f + .14f, 0, 2.75f, 3.9f, 4.15f, rgb(235, 235, 228));
    if (!dekat) return;
    segi4(f.p(-4.2f, .03f, 2), f.p(4.2f, .03f, 2), f.p(4.2f, .03f, 4.3f), f.p(-4.2f, .03f, 4.3f), rgb(205, 190, 170));
    f.depan(-.7f, .7f, 0, 2.3f, 2.03f, KUSEN);
    f.depan(.35f, .5f, 1.05f, 1.2f, 2.05f, rgb(230, 200, 90));
    jendela(f, -2.5f, .9f, 2.0f);
    jendela(f, 2.5f, .9f, 2.0f);
    f.kotak(-4.2f, 4.2f, 0, .3f, 1.98f, 2.08f, gelap(cat, .6f));
    for (float u = -4.3f; u < 4.4f; u += .55f)                // pagar besi
        if (fabsf(u) > 1.0f) f.depan(u, u + .12f, 0, 1.05f, 4.8f, rgb(40, 70, 60));
    for (int s = -1; s <= 1; s += 2) {
        f.depan(s > 0 ? 1.0f : -4.3f, s > 0 ? 4.4f : -1.0f, .82f, .92f, 4.81f, rgb(40, 70, 60));
        f.kotak(s * 1.1f - .2f, s * 1.1f + .2f, 0, 1.3f, 4.65f, 4.95f, rgb(225, 220, 210));
        f.kotak(s * 3.2f - .3f, s * 3.2f + .3f, 0, .45f, 2.6f, 3.2f, rgb(170, 85, 55));    // pot
        { Pakai dn_(DAUN); for (int k = 0; k < 4; k++) { float a = k * .785f; segi4(f.p(s * 3.2f - cosf(a) * .6f, .4f, 2.9f - sinf(a) * .6f), f.p(s * 3.2f + cosf(a) * .6f, .4f, 2.9f + sinf(a) * .6f), f.p(s * 3.2f + cosf(a) * .5f, 1.4f, 2.9f + sinf(a) * .5f), f.p(s * 3.2f - cosf(a) * .5f, 1.4f, 2.9f - sinf(a) * .5f), rgb(58, 108, 46)); } }
    }
}

static void ruko(const Bingkai &f, unsigned r, bool dekat, bool baca) {
    static const char *nama[] = {"TOKO BERKAH JAYA", "BENGKEL MOTOR SLAMET", "APOTEK SEHAT", "PULSA + KUOTA", "FOTOCOPY CAHAYA", "TOKO BESI MAKMUR", "PANGKAS RAMBUT ASEP", "TOKO SERBA ADA"};
    static const uint32_t papan[] = {0x80983030u, 0x8028486Eu, 0x802A6446u, 0x80583868u, 0x80A8602Cu, 0x802C3844u, 0x807C2C40u, 0x80245C82u};
    uint32_t cat = CAT[(r >> 3) % 8];
    int n = r % 8;
    float tg = (r >> 7) % 3 ? 7.0f : 9.6f;
    f.bayangan(-4.7f, 4.7f, -4.5f, 3.1f, tg);
    Pakai tb_(TEMBOK);
    f.kotak(-4.6f, 4.6f, 0, tg, -4.4f, 3.0f, cat);
    f.kotak(-4.75f, 4.75f, tg, tg + .5f, -4.55f, 3.15f, gelap(cat, .8f));
    f.kotak(1.5f, 3.3f, tg + .5f, tg + 1.9f, -3.0f, -1.4f, rgb(172, 98, 44));
    segi4(f.p(-4.6f, 2.75f, 4.5f), f.p(4.6f, 2.75f, 4.5f), f.p(4.6f, 3.35f, 3.0f), f.p(-4.6f, 3.35f, 3.0f), papan[(n + 3) % 8]);   // kanopi
    f.depan(-4.5f, 4.5f, 3.45f, 4.55f, 3.08f, papan[n]);
    if (!dekat) return;
    if (baca) tulis(f, nama[n], 0, 4.0f, 3.12f, -1, 0, .7f, 8.4f, rgb(255, 250, 225));
    for (float y = 4.9f; y + 1.4f < tg; y += 2.5f) { jendela(f, -2.6f, y, 3.0f); jendela(f, 0, y, 3.0f); jendela(f, 2.6f, y, 3.0f); }
    for (int s = 0; s < 2; s++) {                             // rolling door; satu dibuka
        float u0 = s ? .25f : -4.2f, u1 = s ? 4.2f : -.25f;
        bool buka = ((r >> 11) & 1) == (unsigned)s;
        f.depan(u0, u1, 0, 2.7f, 3.03f, buka ? rgb(52, 44, 40) : rgb(150, 158, 165));
        if (!buka) for (float y = .25f; y < 2.7f; y += .3f) f.depan(u0, u1, y, y + .07f, 3.05f, rgb(105, 112, 120));
        else for (float y = .5f; y < 2.4f; y += .75f) {
            f.depan(u0 + .2f, u1 - .2f, y, y + .08f, 3.05f, KUSEN);
            for (int k = 0; k < 6; k++) f.depan(u0 + .35f + k * .6f, u0 + .75f + k * .6f, y + .08f, y + .5f, 3.06f, CAT[acak(r + k + (int)(y * 9)) % 8]);
        }
    }
}

static void warung(const Bingkai &f, unsigned r, bool dekat, bool baca) {
    static const char *nama[] = {"WARTEG BAHARI", "WARKOP KANG DEDI", "BAKSO MAS JOKO", "RM PADANG MINANG"};
    int n = r % 4;
    uint32_t terpal = n % 2 ? rgb(40, 76, 130) : rgb(172, 92, 40);
    f.bayangan(-3.8f, 3.8f, -4.0f, 2.6f, 2.8f);
    Pakai tb_(TEMBOK);
    f.kotak(-3.8f, 3.8f, 0, 3.0f, -4.0f, 0, rgb(158, 140, 108));
    { Pakai sg_(SENG); segi4(f.p(-4.1f, 3.7f, -4.3f), f.p(4.1f, 3.7f, -4.3f), f.p(4.1f, 3.05f, .6f), f.p(-4.1f, 3.05f, .6f), rgb(142, 146, 148)); }
    segi4(f.p(-4.0f, 2.95f, .3f), f.p(4.0f, 2.95f, .3f), f.p(4.0f, 2.35f, 3.4f), f.p(-4.0f, 2.35f, 3.4f), terpal);
    for (int s = -1; s <= 1; s += 2) f.kotak(s * 3.8f - .08f, s * 3.8f + .08f, 0, 2.4f, 3.2f, 3.36f, KUSEN);
    f.kotak(-3.2f, 1.4f, 0, 1.05f, 1.4f, 2.0f, KUSEN);                                      // meja
    f.kotak(-3.0f, 1.2f, .3f, .55f, 2.6f, 3.0f, gelap(KUSEN, 1.3f));                        // bangku panjang
    if (!dekat) return;
    f.depan(-3.3f, 3.3f, 1.3f, 2.7f, .03f, rgb(60, 48, 40));
    f.depan(-3.6f, 3.6f, 3.1f, 3.9f, .68f, rgb(245, 240, 220));
    if (baca) tulis(f, nama[n], 0, 3.5f, .72f, -1, 0, .5f, 6.8f, rgb(170, 30, 30));
    for (int k = 0; k < 7; k++) f.kotak(-2.9f + k * .6f, -2.55f + k * .6f, 1.05f, 1.5f, 1.55f, 1.85f, CAT[acak(r + k) % 8]);   // toples
    for (float u = -4.0f; u < 3.9f; u += 1.0f) f.depan(u, u + .5f, 2.1f, 2.36f, 3.41f, rgb(245, 245, 240));
    f.kotak(2.0f, 3.5f, .55f, 1.5f, 2.2f, 3.0f, rgb(40, 110, 190));                         // gerobak
    f.kotak(2.05f, 3.45f, 1.5f, 2.0f, 2.25f, 2.95f, rgb(190, 220, 230));
    f.kotak(1.95f, 3.55f, 2.0f, 2.12f, 2.15f, 3.05f, rgb(200, 40, 40));
    f.kotak(2.1f, 2.35f, 0, .55f, 2.45f, 2.75f, rgb(25, 25, 28));
    f.kotak(3.15f, 3.4f, 0, .55f, 2.45f, 2.75f, rgb(25, 25, 28));
}

static void masjid(const Bingkai &f, bool dekat, bool baca) {
    uint32_t dinding = rgb(206, 204, 194), hijau = rgb(44, 108, 80), emas = rgb(190, 154, 58);
    f.bayangan(-4.4f, 3.0f, -4.4f, 3.2f, 5.5f);
    f.bayangan(3.2f, 4.6f, 1.6f, 3.0f, 10);
    Pakai tb_(TEMBOK);
    f.kotak(-4.4f, 3.0f, 0, 4.2f, -4.4f, 3.2f, dinding);
    f.kotak(-4.55f, 3.15f, 4.2f, 4.6f, -4.55f, 3.35f, hijau);
    float cu = -.7f, cw = -.6f;                               // kubah
    static const float rad[] = {2.5f, 2.7f, 2.35f, 1.5f, .1f}, ty[] = {4.6f, 5.5f, 6.5f, 7.3f, 8.0f};
    for (int k = 0; k < 4; k++) for (int i = 0; i < 8; i++) {
        float a = i * .7853982f, b = a + .7853982f;
        segi4(f.p(cu + cosf(a) * rad[k], ty[k], cw + sinf(a) * rad[k]), f.p(cu + cosf(b) * rad[k], ty[k], cw + sinf(b) * rad[k]),
              f.p(cu + cosf(b) * rad[k + 1], ty[k + 1], cw + sinf(b) * rad[k + 1]), f.p(cu + cosf(a) * rad[k + 1], ty[k + 1], cw + sinf(a) * rad[k + 1]),
              hijau);
    }
    f.kotak(cu - .06f, cu + .06f, 8.0f, 8.8f, cw - .06f, cw + .06f, emas);
    f.kotak(3.2f, 4.6f, 0, 9.5f, 1.6f, 3.0f, dinding);                                       // menara
    f.kotak(3.0f, 4.8f, 7.6f, 8.0f, 1.4f, 3.2f, hijau);
    f.kotak(3.3f, 4.5f, 9.5f, 10.4f, 1.7f, 2.9f, hijau);
    f.kotak(3.82f, 3.98f, 10.4f, 11.4f, 2.22f, 2.38f, emas);
    if (!dekat) return;
    for (float u = -3.9f; u < 2.0f; u += 1.9f) {
        f.depan(u, u + 1.1f, 0, 2.5f, 3.23f, rgb(70, 90, 80));
        segi3(f.p(u, 2.5f, 3.23f), f.p(u + 1.1f, 2.5f, 3.23f), f.p(u + .55f, 3.25f, 3.23f), rgb(70, 90, 80));
    }
    if (baca) tulis(f, "MASJID AL-IKHLAS", -.7f, 3.75f, 3.25f, -1, 0, .42f, 6.6f, gelap(hijau, .8f));
}

// ------------------------------------------------------------ alam dan perabot jalan
// rumpun daun: beberapa bidang berlubang dengan arah acak
static void rumpun(float x, float y, float z, float r, unsigned benih, uint32_t col, int n) {
    Pakai dn_(DAUN);
    for (int i = 0; i < n; i++) {
        unsigned a = acak(benih + i * 2654435u + 11);
        float ox = ((a & 255) / 255.f - .5f) * r, oy = (((a >> 8) & 255) / 255.f - .5f) * r * .8f, oz = (((a >> 16) & 255) / 255.f - .5f) * r;
        float t = (a >> 24) * .0246f, c = cosf(t) * r * .7f, s = sinf(t) * r * .7f, m = .25f * r * ((i % 3) - 1);
        V p[6];
        for (int k = 0; k < 6; k++) {
            float q = k * 1.0472f, e = cosf(q), g = sinf(q) * r * .65f;
            p[k] = {x + ox + c * e + m * g / r, y + oy + g, z + oz + s * e - m * g / r};
        }
        poligon(p, 6, gelap(col, .82f + (i % 4) * .12f));
    }
}
static void pohon(float x, float z, unsigned r, bool dekat) {
    Bingkai f(x, z, (r % 7) * .4f);
    V a[4] = {{x - 1.2f, 0, z - 1.2f}, {x + 1.2f, 0, z - 1.2f}, {x + 1.2f, 0, z + 1.2f}, {x - 1.2f, 0, z + 1.2f}};
    if (r % 3 == 0) {                                         // kelapa
        { Pakai kk_(KULIT_KAYU); tabung(x, z, .28f, .16f, 0, 6.6f, rgb(112, 96, 76), 8); }
        Pakai dn_(DAUN);
        for (int i = 0; i < 9; i++) {
            float t = i * .698f, cu = cosf(t), cw = sinf(t);
            static const float jauh[] = {0, 1.2f, 2.4f, 3.5f}, tinggi[] = {6.6f, 7.2f, 6.8f, 5.5f}, lebar[] = {.15f, .75f, .65f, .05f};
            for (int k = 0; k < 3; k++)
                segi4(f.p(cu * jauh[k] - cw * lebar[k], tinggi[k], cw * jauh[k] + cu * lebar[k]), f.p(cu * jauh[k + 1] - cw * lebar[k + 1], tinggi[k + 1], cw * jauh[k + 1] + cu * lebar[k + 1]),
                      f.p(cu * jauh[k + 1] + cw * lebar[k + 1], tinggi[k + 1], cw * jauh[k + 1] - cu * lebar[k + 1]), f.p(cu * jauh[k] + cw * lebar[k], tinggi[k], cw * jauh[k] - cu * lebar[k]), rgb(62, 108 + i * 4, 44));
        }
        jatuhkanBayangan(a, 4, 7);
    } else if (r % 3 == 1) {                                  // pisang
        tabung(x, z, .18f, .12f, 0, 2.2f, rgb(108, 124, 70), 7);
        for (int i = 0; i < 6; i++) {
            float t = i * 1.047f, cu = cosf(t), cw = sinf(t);
            segi4(f.p(0, 2.1f, 0), f.p(cu * 1.1f - cw * .5f, 3.4f, cw * 1.1f + cu * .5f), f.p(cu * 2.4f, 2.4f, cw * 2.4f),
                  f.p(cu * 1.1f + cw * .5f, 3.4f, cw * 1.1f - cu * .5f), rgb(76 + i * 6, 126, 52));
        }
        jatuhkanBayangan(a, 4, 3);
    } else {                                                  // mangga
        { Pakai kk_(KULIT_KAYU); tabung(x, z, .32f, .2f, 0, 2.8f, rgb(92, 74, 56), 8); }
        rumpun(x, 3.9f, z, 2.4f, r, rgb(54, 96, 40), dekat ? 16 : 7);
        jatuhkanBayangan(a, 4, 4.5f);
    }
}
static void motor(float x, float z, float h, uint32_t warna) {
    Bingkai f(x, z, h);
    modelMotor(f, warna, hypotf(x - kam.x, z - kam.z) < 30);
}
// tiang listrik dengan kabel menjuntai ke tiang berikutnya (sepanjang +w)
static void tiang(float x, float z, float h, float bentang, bool dekat) {
    Bingkai f(x, z, h);
    f.bayangan(-.13f, .13f, -.13f, .13f, 8);
    { Pakai tb_(TEMBOK); tabung(x, z, .17f, .12f, 0, 8, rgb(126, 124, 118), 7); }
    f.kotak(-.8f, .8f, 7.5f, 7.65f, -.08f, .08f, rgb(80, 80, 80));
    if (!dekat) return;
    for (int s = -1; s <= 1; s++) for (int i = 0; i < 4; i++) {
        float a = i / 4.f, b = (i + 1) / 4.f;
        float ya = 7.65f - 3.2f * a * (1 - a) - (s ? 0 : .9f), yb = 7.65f - 3.2f * b * (1 - b) - (s ? 0 : .9f);
        segi4(f.p(s * .7f, ya, a * bentang), f.p(s * .7f, yb, b * bentang), f.p(s * .7f, yb + .09f, b * bentang), f.p(s * .7f, ya + .09f, a * bentang), rgb(35, 35, 38));
    }
}
