// Rumah Jali: turun dari angkot, masuk lewat pintu, jalan di dalam, tidur dan simpan.
#pragma once

struct Rumah { bool dalam; float u, w, h, langkah, tidur, pesanT; const char *pesan; };
static Rumah rmh = {false, 0, 0, 0, 0, 0, 0, ""};
static const float RX = RUMAH_I * BLOK + 20, RZ = RUMAH_J * BLOK + 20, IX = -500, IZ = -500;   // luar dan ruang dalam
static const char *BERKAS_RUMAH = "/data/angkot_rumah.bin";

static bool dekatPintu(float x, float z) { return hypotf(x - (RX + 5.8f), z - RZ) < 2.6f; }
static bool dekatKasur() { return rmh.u < -1.2f && rmh.w > .2f; }
static bool dekatKeluar() { return rmh.u > 2.2f && fabsf(rmh.w) < .9f; }

static void simpanRumah(int uang, int antar) {
    simpan(uang, antar);
    FILE *f = fopen(BERKAS_RUMAH, "wb"); if (!f) return;
    float d[3] = {1, fmodf(waktu + geserJam, 7200), bensin}; fwrite(d, sizeof d, 1, f); fclose(f);
}
static bool muatRumah() {
    FILE *f = fopen(BERKAS_RUMAH, "rb"); if (!f) return false;
    float d[3]; bool ok = fread(d, sizeof d, 1, f) == 1 && d[0] == 1; fclose(f);
    if (ok) { geserJam = d[1]; bensin = d[2]; }
    return ok;
}
static void pesanRumah(const char *p) { rmh.pesan = p; rmh.pesanT = 3; }
static void masukRumah() { rmh = {true, 2.0f, -1.2f, -.6f, 0, 0, 0, ""}; pesanRumah("SELAMAT DATANG DI RUMAH"); }
// kembalikan 1 saat bangun tidur, 2 saat keluar
static int majuRumah(float sx, float sy, bool x, bool kotakTekan, int uang, int antar, float dt) {
    waktu += dt; rmh.pesanT -= dt;
    if (rmh.tidur > 0) {
        if ((rmh.tidur -= dt) > 0) return 0;
        geserJam += fmodf(6 - jam + 24, 24) * 300;       // bangun pukul 06.00
        aturWaktu(waktu); orangku.darah = 100;
        simpanRumah(uang, antar); pesanRumah("SELAMAT PAGI! GAME TERSIMPAN"); return 1;
    }
    float nu = rmh.u + sx * 2.6f * dt, nw = rmh.w + sy * 2.6f * dt;
    auto boleh = [](float u, float w) {
        return fabsf(u) < 3.5f && w > -2.7f && w < 2.6f && !(u < -1.9f && w > .7f) && !(u > 1.4f && w > 1.7f);   // kasur, meja TV
    };
    if (boleh(nu, rmh.w)) rmh.u = nu;
    if (boleh(rmh.u, nw)) rmh.w = nw;
    if (fabsf(sx) + fabsf(sy) > 0) { rmh.h = atan2f(sx, sy); rmh.langkah += dt * 8; } else rmh.langkah = 0;
    if (x && dekatKasur()) rmh.tidur = 4;
    else if (x && dekatKeluar()) { rmh.dalam = false; return 2; }
    if (kotakTekan && dekatKasur()) { simpanRumah(uang, antar); pesanRumah("GAME TERSIMPAN"); }
    return 0;
}
static void gambarRumahLuar(float px, float pz) {
    if (hypotf(RX - px, RZ - pz) > 110) return;
    Bingkai f(RX, RZ, 0);
    uint32_t tembok = rgb(120, 180, 170), atap = rgb(168, 76, 48), kayu = rgb(104, 68, 40);
    f.kotak(-5, 5, 0, 3.2f, -5, 5, tembok);
    segi4(f.p(-5.6f, 3.1f, -5.6f), f.p(5.6f, 3.1f, -5.6f), f.p(3, 4.8f, 0), f.p(-3, 4.8f, 0), atap);
    segi4(f.p(-5.6f, 3.1f, 5.6f), f.p(5.6f, 3.1f, 5.6f), f.p(3, 4.8f, 0), f.p(-3, 4.8f, 0), atap);
    segi3(f.p(5.6f, 3.1f, -5.6f), f.p(5.6f, 3.1f, 5.6f), f.p(3, 4.8f, 0), atap);
    segi3(f.p(-5.6f, 3.1f, -5.6f), f.p(-5.6f, 3.1f, 5.6f), f.p(-3, 4.8f, 0), atap);
    f.kotak(5, 5.06f, 0, 2.3f, -.65f, .65f, kayu);                                   // pintu
    { Pakai k_(KACA_B); for (int s = -1; s <= 1; s += 2) f.kotak(5, 5.05f, 1.1f, 2.2f, s * 2.8f - .9f, s * 2.8f + .9f, rgb(70, 100, 120)); }
    tulis(f, "RUMAH JALI", 5.09f, 2.45f, 0, 0, 1, .35f, 3.2f, rgb(255, 240, 180));
    { Pakai c_(CAHAYA); f.kotak(5.05f, 5.2f, 2.35f, 2.55f, 1.0f, 1.2f, rgb(255, 225, 140)); }
}
static void gambarDalam() {
    Bingkai f(IX, IZ, 0);
    uint32_t tembok = rgb(178, 200, 172), kayu = rgb(122, 84, 50), putih = rgb(232, 230, 220);
    lantai(IX - 4, IZ - 3, IX + 4, IZ + 3, rgb(160, 150, 134));
    lantai(IX - .9f, IZ - 1.2f, IX + 1.3f, IZ + .6f, rgb(150, 54, 50), .02f);          // tikar
    segi4(f.p(-4, 0, 3), f.p(4, 0, 3), f.p(4, 3, 3), f.p(-4, 3, 3), tembok);
    for (int s = -1; s <= 1; s += 2) segi4(f.p(s * 4, 0, -3), f.p(s * 4, 0, 3), f.p(s * 4, 3, 3), f.p(s * 4, 3, -3), gelap(tembok, .9f));
    f.kotak(-3.95f, -2.25f, 0, .45f, 1.0f, 2.95f, kayu);                               // kasur
    f.kotak(-3.9f, -2.3f, .45f, .65f, 1.05f, 2.9f, rgb(70, 110, 180));
    f.kotak(-3.6f, -2.6f, .65f, .82f, 2.35f, 2.8f, putih);
    f.kotak(1.8f, 3.6f, 0, .6f, 2.2f, 2.9f, kayu);                                     // meja dan TV tabung
    f.kotak(2.2f, 3.2f, .6f, 1.35f, 2.4f, 2.85f, rgb(50, 50, 56));
    { Pakai c_(CAHAYA); f.kotak(2.3f, 3.1f, .7f, 1.25f, 2.37f, 2.4f, rgb(90, 150, 190)); }
    f.kotak(-.5f, .5f, 1.5f, 2.4f, 2.95f, 2.99f, kayu);                                // foto bapak
    f.kotak(-.4f, .4f, 1.6f, 2.3f, 2.91f, 2.95f, rgb(200, 180, 140));
    tulis(f, "BAPAK", 0, 1.3f, 2.93f, 1, 0, .12f, .9f, rgb(40, 40, 40));
    f.kotak(3.95f, 3.99f, 0, 2.3f, -.6f, .6f, gelap(kayu, .8f));                    // pintu keluar
    Bingkai j(IX + (rmh.tidur > 0 ? -3.1f : rmh.u), IZ + (rmh.tidur > 0 ? 1.9f : rmh.w), rmh.tidur > 0 ? 3.1415927f : rmh.h);
    if (rmh.tidur > 0) f.kotak(-3.4f, -2.8f, .65f, .95f, 1.2f, 2.3f, rgb(180, 140, 110));   // berbaring berselimut
    else manusia(j, rupaPemain(), 0, rmh.langkah);
}
static void kameraRumah() {
    kam = {IX, 4.2f, IZ - 7.2f}; kc = 1; ks = 0; UFUK = H * .5f - FOKUS * 3.4f / 7.4f;
}
static void layarRumah() {
    if (rmh.tidur > 0) {
        kotak(0, 0, LW, LH, rgb(4, 6, 14));
        teks("ZZZ...", LW / 2 - 72, LH / 2 - 14, 4, rgb(170, 190, 255));
        return;
    }
    char b[64]; snprintf(b, sizeof b, "JAM %02d:%02d", (int)jam, (int)(jam * 60) % 60);
    teks(b, 24, 24, 3, rgb(245, 245, 240));
    const char *p = dekatKasur() ? "X: TIDUR SAMPAI PAGI   KOTAK: SIMPAN" : dekatKeluar() ? "X: KELUAR RUMAH" : "JALAN KE KASUR ATAU PINTU";
    teks(p, (LW - (int)strlen(p) * 12) / 2, LH - 40, 2, rgb(255, 208, 60));
    if (rmh.pesanT > 0) teks(rmh.pesan, (LW - (int)strlen(rmh.pesan) * 12) / 2, 70, 2, rgb(90, 255, 150));
}
