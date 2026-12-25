// SPBU: bensin berkurang saat jalan, antre di belakang kendaraan lain, lalu isi.
#pragma once

static float bensin = 60;                                // persen; tangki 10 liter, Rp 10000 per liter
struct Spbu { int antre; float t, maju; };
static Spbu spbu[SPBU_N];
static int isiDi = -1; static float isiT = 0, isiBayar = 0; static bool sedangNgisi = false;

static float spbuX(int i) { return SPBU_BLOK[i][0] * BLOK + 20; }
static float spbuZ(int i) { return SPBU_BLOK[i][1] * BLOK + 20; }
static int antreanAcak() { unsigned a = lempar() % 10; return a < 2 ? 0 : a < 5 ? 1 : a < 8 ? 2 : 3; }
static void mulaiSpbu() { for (auto &s : spbu) s = {antreanAcak(), 0, 0}; }
static int spbuDekat(float x, float z) {
    for (int i = 0; i < SPBU_N; i++) if (hypotf(spbuX(i) - x, spbuZ(i) - z) < 16) return i;
    return -1;
}
// posisi ke-k di lajur pompa; 0 = tepat di samping pompa
static float slotZ(int i, float k) { return spbuZ(i) - k * 4.4f; }
static bool kenaAntrean(float x, float z) {
    for (int i = 0; i < SPBU_N; i++) for (int k = 0; k < spbu[i].antre; k++)
        if (fabsf(x - (spbuX(i) - 3)) < 1.4f && fabsf(z - slotZ(i, k)) < 2.2f) return true;
    return false;
}
static void masukAntrean(int i) { isiDi = i; isiT = 0; isiBayar = 0; sedangNgisi = false; spbu[i].t = 0; }
// 0 biasa, 1 mulai mengisi, 2 selesai
static int majuSpbu(float &x, float &z, float &h, float &v, int &uang, bool batal, float px, float pz, float dt) {
    for (int i = 0; i < SPBU_N; i++) {
        Spbu &s = spbu[i];
        s.maju = fmaxf(0, s.maju - dt * .8f);
        float jauh = hypotf(spbuX(i) - px, spbuZ(i) - pz);
        if (i != isiDi && jauh < 25) continue;
        if (s.antre && (s.t += dt) > 7) { s.t = 0; s.antre--; s.maju = 1; if (i != isiDi && s.antre < 2) s.antre += 1 + lempar() % 2; }
        else if (!s.antre && i != isiDi && (s.t += dt) > 10) { s.t = 0; s.antre = antreanAcak(); }
    }
    if (isiDi < 0) return 0;
    Spbu &s = spbu[isiDi];
    x = spbuX(isiDi) - 3; z = slotZ(isiDi, s.antre + s.maju); h = 0; v = 0;
    if (batal) { isiDi = -1; x -= 3; return 2; }       // keluar dari lajur antrean
    if (s.antre || s.maju > 0) return 0;
    if (!sedangNgisi) { sedangNgisi = true; return 1; }
    isiT += dt * 14;                                     // persen per detik
    while (isiT >= 1 && bensin < 100 && uang >= 1000) { isiT -= 1; bensin = fminf(100, bensin + 1); uang -= 1000; isiBayar += 1000; }
    if (bensin >= 100 || uang < 1000) { isiDi = -1; return 2; }
    return 0;
}
static void gambarSpbu(float px, float pz) {
    for (int i = 0; i < SPBU_N; i++) {
        float x = spbuX(i), z = spbuZ(i), jauh = hypotf(x - px, z - pz);
        if (jauh > 110) continue;
        Bingkai f(x, z, 0);
        uint32_t putih = rgb(236, 236, 232), merah = rgb(200, 36, 40);
        for (int w = -1; w <= 1; w += 2) {
            f.kotak(-.45f, .45f, 0, 1.6f, w * 1.6f - .4f, w * 1.6f + .4f, merah);      // dispenser
            { Pakai c_(CAHAYA); f.kotak(-.47f, .47f, 1.1f, 1.45f, w * 1.6f - .3f, w * 1.6f + .3f, rgb(170, 230, 190)); }
            f.kotak(5.8f, 6.2f, 0, 4.4f, w * 6 - .2f, w * 6 + .2f, putih);             // tiang atap
        }
        if (jauh > 20 && isiDi != i) { f.kotak(-7, 7, 4.4f, 4.6f, -8, 8, putih); f.kotak(-7.1f, 7.1f, 4.6f, 5.1f, -8.1f, 8.1f, merah); }
        f.kotak(-11.6f, -10.4f, 0, 5.2f, 10.8f, 11.2f, merah);                          // tiang nama
        { Pakai c_(CAHAYA); tulis(f, "SPBU", -11, 4.4f, 10.75f, 1, 0, .5f, 1.1f, putih); tulis(f, "SPBU", -11, 4.4f, 11.25f, -1, 0, .5f, 1.1f, putih); }
        V o = f.p(1.3f, 0, .4f); Bingkai petugas(o.x, o.z, -1.5707963f);
        manusia(petugas, 91, 0, 0);
        for (int k = 0; k < spbu[i].antre; k++) {                                        // kendaraan yang mengantre
            static const int jn[] = {MOTOR, SEDAN, ANGKOT_LAIN, BAJAJ, MOTOR};
            Kendaraan n = {}; n.jenis = jn[(i * 3 + k) % 5]; n.r = i * 57 + k * 13 + 5;
            n.x = x - 3; n.z = slotZ(i, k + spbu[i].maju); n.h = 0;
            kendaraan(n, jauh);
        }
    }
}
static void kameraSpbu(float x, float z) {
    float dx = 9, dz = 5, d = hypotf(dx, dz), a = atan2f(dx, dz);
    kam = {x - dx, 3.0f, z - dz}; kc = cosf(a); ks = sinf(a); UFUK = H * .5f - FOKUS * 2.0f / d;
}
