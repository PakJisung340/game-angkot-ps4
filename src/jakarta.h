// Peta Jakarta yang disederhanakan (skematik, tidak sesuai skala). x = timur, z = utara.
#pragma once

static const float BLOK = 40, JALAN = 7;      // jarak antar jalan, setengah lebar jalan
static const int N = 16;                       // kota N x N blok
static const float BATAS = N * BLOK;
enum { TAMAN = 1, RUMAH, RUKO, WARUNG, CAMPUR, GEDUNG, PASAR, KALI, MONAS, ISTIQLAL, KATEDRAL, MUSEUM, STADION, SPBU, RUMAHKU };
static const int RUMAH_I = 6, RUMAH_J = 8;
static const int SPBU_N = 5;
static const int SPBU_BLOK[SPBU_N][2] = {{6,7},{10,4},{3,11},{13,12},{5,13}};
static const float HI_X = 8 * BLOK, HI_Z = 5 * BLOK;          // Bundaran HI

static int jenis(int i, int j) {
    if (i < 0 || j < 0 || i >= N || j >= N) return TAMAN;
    if (i == RUMAH_I && j == RUMAH_J) return RUMAHKU;
    for (auto &s : SPBU_BLOK) if (i == s[0] && j == s[1]) return SPBU;
    if ((i == 7 || i == 8) && (j == 8 || j == 9)) return MONAS;   // Medan Merdeka
    if (i == 9 && j == 10) return ISTIQLAL;
    if (i == 10 && j == 10) return KATEDRAL;
    if (i == 7 && j == 14) return MUSEUM;                          // Kota Tua
    if (i == 5 && j == 2) return STADION;                          // GBK
    if (i == 11) return KALI;                                      // Ciliwung
    if ((i == 7 || i == 8) && j < 7) return GEDUNG;                // Thamrin - Sudirman
    if ((i == 6 || i == 9) && j < 4) return GEDUNG;
    if ((i == 5 && j == 7) || (i == 12 && j == 9)) return PASAR;   // Tanah Abang, Senen
    if (j >= 13 && i >= 6 && i <= 9) return RUKO;
    unsigned a = i * 73 + j * 151 + 7;
    a ^= a << 13; a *= 2654435761u; a ^= a >> 15;
    static const int isian[] = {RUMAH, RUMAH, RUKO, WARUNG, CAMPUR, TAMAN};
    return isian[a % 6];
}
// ruas jalan di dalam kompleks Monas ditiadakan
static bool dalamMonas(float x, float z) { return x > 7 * BLOK + JALAN && x < 9 * BLOK - JALAN && z > 8 * BLOK + JALAN && z < 10 * BLOK - JALAN; }

static bool nabrak(float x, float z) {
    if (x < -JALAN || z < -JALAN || x > BATAS + JALAN || z > BATAS + JALAN) return true;
    if (dalamMonas(x, z) || hypotf(x - HI_X, z - HI_Z) < 3) return true;
    int i = (int)floorf(x / BLOK), j = (int)floorf(z / BLOK);
    float tu = x - i * BLOK, tv = z - j * BLOK;
    if (i >= 0 && i <= N && j >= 0 && j < N && fabsf(tu - 7.6f) < .35f && (fabsf(tv - 9) < .35f || fabsf(tv - 29) < .35f)) return true;
    if (i < 0 || j < 0 || i >= N || j >= N || jenis(i, j) == TAMAN) return false;
    if (jenis(i, j) == SPBU) return fabsf(tu - 20) < .8f && fabsf(tv - 20) < 2.4f;   // hanya pulau pompa
    if (jenis(i, j) == RUMAHKU) return fabsf(tu - 20) < 5 && fabsf(tv - 20) < 5;
    return tu > 9 && tu < 31 && tv > 9 && tv < 31;
}

// lubang jalan: posisinya tetap, satu kemungkinan tiap 10 meter; jalan protokol lebih mulus
static float dalamLubang(float x, float z, unsigned &h) {
    float terdekat = 99;
    for (int sumbu = 0; sumbu < 2; sumbu++) {
        float s = sumbu ? x : z, lintang = sumbu ? z : x;
        int garis = (int)floorf(lintang / BLOK + .5f), k = (int)floorf(s / 10);
        float off = lintang - garis * BLOK, tengah = k * 10 + 5;
        if (garis < 0 || garis > N || s < 0 || s > BATAS || fabsf(off) > JALAN || dalamMonas(x, z)) continue;
        unsigned a = (unsigned)(sumbu * 7919 + garis * 613 + k * 97 + 5);
        a ^= a << 13; a *= 2654435761u; a ^= a >> 15;
        if ((k & 3) == 0 || (k & 3) == 3 || a % (!sumbu && garis == 8 ? 9 : 3)) continue;   // tidak di persimpangan
        float jari = .7f + ((a >> 12) % 8) * .11f, du = off - (((int)((a >> 4) % 9)) - 4) * 1.2f, dw = (s - tengah) * .75f;
        float l = (du * du + dw * dw) / (jari * jari);
        if (l < terdekat) { terdekat = l; h = a >> 20; }
    }
    return terdekat;
}

static const char *lokasi(float x, float z) {
    int i = (int)floorf(x / BLOK + .5f), j = (int)floorf(z / BLOK + .5f);
    if (hypotf(x - HI_X, z - HI_Z) < 22) return "BUNDARAN HI";
    if (x > 7 * BLOK - 9 && x < 9 * BLOK + 9 && z > 8 * BLOK - 9 && z < 10 * BLOK + 9) return "JL. MEDAN MERDEKA - MONAS";
    if (fabsf(x - i * BLOK) <= JALAN + 2) {          // jalan utara-selatan
        if (i == 8) return j < 5 ? "JL. JEND. SUDIRMAN" : j < 9 ? "JL. M.H. THAMRIN" : "JL. GAJAH MADA";
        if (i == 11 || i == 12) return "JL. GUNUNG SAHARI";
        if (i == 5) return "JL. ABDUL MUIS";
    }
    if (fabsf(z - j * BLOK) <= JALAN + 2) {          // jalan timur-barat
        if (j == 14 || j == 15) return "KOTA TUA";
        if (j == 7) return "JL. TANAH ABANG";
        if (j == 10) return "JL. LAPANGAN BANTENG";
        if (j == 2 || j == 3) return "SENAYAN";
    }
    return z > 10 * BLOK ? "JAKARTA UTARA" : z < 6 * BLOK ? "JAKARTA SELATAN" : "JAKARTA PUSAT";
}

// ------------------------------------------------------------ landmark
static void monas() {
    float x = 8 * BLOK, z = 9 * BLOK;
    Bingkai f(x, z, 0);
    Pakai tb_(TEMBOK);
    f.bayangan(-6, 6, -6, 6, 6);
    f.bayangan(-1.8f, 1.8f, -1.8f, 1.8f, 13);
    lantai(x - 14, z - 14, x + 14, z + 14, rgb(186, 180, 168), .04f);
    f.kotak(-8, 8, 0, 2.4f, -8, 8, rgb(214, 208, 192));
    tabung(x, z, 4.5f, 8.5f, 2.4f, 5.6f, rgb(228, 222, 206), 4);
    f.kotak(-6, 6, 5.6f, 6.4f, -6, 6, rgb(236, 230, 216));
    tabung(x, z, 2.6f, 1.2f, 6.4f, 34, rgb(240, 236, 224), 4);
    tabung(x, z, 1.3f, 2.4f, 34, 35.5f, rgb(222, 216, 200), 4);
    tabung(x, z, 1.1f, 1.7f, 35.5f, 37.5f, rgb(245, 196, 40));
    tabung(x, z, 1.7f, .1f, 37.5f, 41, rgb(255, 214, 60));
}
static void bundaranHI() {
    tabung(HI_X, HI_Z, 3, 3, 0, .6f, rgb(206, 202, 192), 14);
    for (int i = 0; i < 14; i++) {
        float a = i * .448799f, b = a + .448799f;
        segi3({HI_X, .62f, HI_Z}, {HI_X + cosf(a) * 2.7f, .62f, HI_Z + sinf(a) * 2.7f}, {HI_X + cosf(b) * 2.7f, .62f, HI_Z + sinf(b) * 2.7f}, rgb(70, 150, 200));
    }
    tabung(HI_X, HI_Z, .5f, .35f, .6f, 6, rgb(214, 210, 200));
    for (int i = 0; i < 6; i++) tabung(HI_X + cosf(i * 1.047f) * 1.8f, HI_Z + sinf(i * 1.047f) * 1.8f, .12f, .02f, .6f, 2.4f, rgb(215, 238, 250), 4);
}
static void istiqlal(float x, float z) {
    Bingkai f(x, z, 3.1415927f);
    Pakai tb_(TEMBOK);
    f.bayangan(-9, 9, -8, 8, 8);
    uint32_t putih = rgb(232, 232, 226), abu = rgb(150, 152, 156);
    f.kotak(-9, 9, 0, 6, -8, 8, putih);
    for (float u = -8.2f; u < 8; u += 1.5f) f.depan(u, u + .7f, .5f, 5.2f, 8.03f, abu);
    f.kotak(-9.3f, 9.3f, 6, 6.6f, -8.3f, 8.3f, putih);
    static const float r[] = {5.6f, 5.4f, 4.4f, 2.6f, .2f}, y[] = {6.6f, 8.4f, 10.2f, 11.6f, 12.3f};
    for (int k = 0; k < 4; k++) tabung(x, z, r[k], r[k + 1], y[k], y[k + 1], rgb(222, 224, 228), 12);
    tabung(x, z, .12f, .12f, 12.3f, 13.8f, abu);
    tabung(x - 9.5f, z + 8, .8f, .55f, 0, 20, putih);
    tabung(x - 9.5f, z + 8, 1.2f, .1f, 20, 22, abu);
    tulis(f, "MASJID ISTIQLAL", 0, 6.3f, 8.33f, -1, 0, .5f, 12, rgb(60, 70, 80));
}
static void katedral(float x, float z) {
    Bingkai f(x, z, -1.5707963f);
    Pakai tb_(TEMBOK);
    f.bayangan(-5, 5, -9, 9, 11);
    uint32_t krem = rgb(204, 186, 160), tua = rgb(96, 82, 76), atapW = rgb(120, 90, 80);
    f.kotak(-5, 5, 0, 8, -9, 7, krem);
    segi4(f.p(-5, 8, -9), f.p(0, 11.5f, -9), f.p(0, 11.5f, 7), f.p(-5, 8, 7), atapW);
    segi4(f.p(5, 8, -9), f.p(0, 11.5f, -9), f.p(0, 11.5f, 7), f.p(5, 8, 7), gelap(atapW, .8f));
    segi3(f.p(-5, 8, 7), f.p(5, 8, 7), f.p(0, 11.5f, 7), krem);
    for (int s = -1; s <= 1; s += 2) {
        f.kotak(s * 4 - 1.5f, s * 4 + 1.5f, 0, 12, 6, 9, krem);
        Bingkai m(f.p(s * 4, 0, 7.5f).x, f.p(s * 4, 0, 7.5f).z, 0);
        tabung(m.x, m.z, 1.7f, .05f, 12, 21, tua);
        f.depan(s * 4 - .5f, s * 4 + .5f, 7.5f, 10.5f, 9.03f, tua);
    }
    f.depan(-1, 1, 0, 3.4f, 7.03f, tua);
    segi3(f.p(-1, 3.4f, 7.03f), f.p(1, 3.4f, 7.03f), f.p(0, 4.8f, 7.03f), tua);
    for (int i = 0; i < 8; i++) {                    // jendela mawar
        float a = i * .7853982f, b = a + .7853982f;
        segi3(f.p(0, 6.4f, 7.04f), f.p(cosf(a) * 1.3f, 6.4f + sinf(a) * 1.3f, 7.04f), f.p(cosf(b) * 1.3f, 6.4f + sinf(b) * 1.3f, 7.04f), i % 2 ? tua : rgb(90, 120, 160));
    }
}
static void museum(float x, float z) {
    Bingkai f(x, z, 3.1415927f);
    Pakai tb_(TEMBOK);
    f.bayangan(-10, 10, -5, 5, 8);
    uint32_t putih = rgb(236, 232, 218), hijau = rgb(80, 100, 76);
    f.kotak(-10, 10, 0, 7, -5, 5, putih);
    Bingkai a = f;
    segi4(a.p(-10.4f, 7, 5.4f), a.p(10.4f, 7, 5.4f), a.p(8, 9.6f, 0), a.p(-8, 9.6f, 0), rgb(160, 72, 50));
    segi4(a.p(-10.4f, 7, -5.4f), a.p(10.4f, 7, -5.4f), a.p(8, 9.6f, 0), a.p(-8, 9.6f, 0), rgb(130, 58, 42));
    f.kotak(-1.3f, 1.3f, 9, 11.4f, -1.3f, 1.3f, putih);
    tabung(x, z, 1.6f, .1f, 11.4f, 13.4f, rgb(120, 120, 110));
    for (float u = -9; u < 9; u += 2.2f)
        for (float y = 1.1f; y < 5; y += 2.9f) { f.depan(u, u + 1.1f, y, y + 1.9f, 5.03f, hijau); f.depan(u + .5f, u + .6f, y, y + 1.9f, 5.05f, putih); }
    f.depan(-1.2f, 1.2f, 0, 3.2f, 5.08f, rgb(70, 50, 36));
    segi3(f.p(-3, 7, 5.45f), f.p(3, 7, 5.45f), f.p(0, 9, 5.45f), putih);
    tulis(f, "MUSEUM FATAHILLAH", 0, 6.4f, 5.1f, -1, 0, .7f, 13, rgb(70, 60, 50));
}
static void stadion(float x, float z) {
    lantai(x - 11, z - 11, x + 11, z + 11, rgb(80, 130, 70), .04f);
    tabung(x, z, 9.5f, 11.5f, 0, 6, rgb(196, 198, 202), 14);
    tabung(x, z, 11.6f, 11.6f, 6, 6.8f, rgb(200, 40, 40), 14);
    tabung(x, z, 11.5f, 8, 6.8f, 8.6f, rgb(232, 234, 238), 14);
}
// gedung kaca: satu blok satu atau dua menara
static void gedung(const Bingkai &f, unsigned r, bool dekat) {
    static const uint32_t warna[] = {0x804A78A0u, 0x80587878u, 0x80708090u, 0x803C648Cu, 0x80A0A6ACu};
    uint32_t c = warna[r % 5];
    float tg = 16 + (r >> 4) % 22;
    f.bayangan(-4.6f, 4.6f, -4.6f, 4.6f, tg);
    Pakai tb_(TEMBOK);
    f.kotak(-4.6f, 4.6f, 0, 4, -4.6f, 4.6f, rgb(206, 202, 194));
    { Pakai kc_(KACA_B); f.kotak(-3.8f, 3.8f, 4, tg, -3.8f, 3.8f, gelap(c, .7f)); }
    f.kotak(-2, 2, tg, tg + 1.8f, -2, 2, gelap(c, .7f));
    uint32_t garis = gelap(c, 1.15f);
    if (dekat) for (float u = -3.8f; u < 3.9f; u += 1.27f) f.depan(u, u + .09f, 4, tg, 3.84f, garis);
    for (float y = 5.6f; y < tg; y += dekat ? 1.6f : 4.8f) f.depan(-3.6f, 3.6f, y, y + .2f, 3.83f, garis);
    if (!dekat) return;
    f.depan(-1.3f, 1.3f, 0, 2.6f, 4.63f, rgb(50, 70, 90));
    for (float u = -4; u < 4; u += 1.3f) f.depan(u, u + .9f, 3.0f, 3.6f, 4.63f, rgb(90, 130, 160));
}
