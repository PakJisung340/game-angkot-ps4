// Simulasi Supir Angkot - prototipe 3D open world (render GPU 1920x1080).
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include <orbis/libkernel.h>
#include <sstream>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include "ps4gl.h"

#include "render.h"
#include "aset.h"

#include "jakarta.h"
#include "ramai.h"

// ------------------------------------------------------------ kota dan permainan
struct Titik { float x, z; };
static unsigned benih = 12345;
static Titik tepiJalan() {                     // titik acak di pinggir jalan
    for (;;) {
        benih = acak(benih + 99991);
        float a = (benih % N) * BLOK + 5, b = ((benih >> 8) % N) * BLOK + 20;
        Titik t = (benih >> 20) & 1 ? Titik{a, b} : Titik{b, a};
        if (!nabrak(t.x, t.z)) return t;
    }
}
static bool kenaAntrean(float x, float z);        // di spbu.h
struct Main {
    float x = 8 * BLOK - 3, z = 7 * BLOK + 8, h = 0, v = 0;   // mulai di Jl. Thamrin menghadap Monas
    float lihat = 0, zum = 12;                        // putaran dan jarak kamera
    int uang = 0, isi = 0, antar = 0, kursi = 4, narik = 0; float tenaga = 14;
    Titik tunggu[6], tujuan[4]; float ongkos[4];
    const char *kabar = "CARI PENUMPANG, BERHENTI DI DEKATNYA";
    void mulai() { for (auto &t : tunggu) t = tepiJalan(); mulaiRamai(x, z); }
    void maju(float gas, float rem, float setir, float dt) {
        v += (gas * tenaga - rem * 20 - v * .5f) * dt;
        if (v < -6) v = -6;
        h += setir * dt * 1.8f * (v / (fabsf(v) + 6));
        float nx = x + sinf(h) * v * dt, nz = z + cosf(h) * v * dt;
        if (nabrak(nx + sinf(h) * 2, nz + cosf(h) * 2) || nabrak(nx - sinf(h) * 2, nz - cosf(h) * 2)) { v = -v * .25f; kabar = "AWAS NABRAK!"; }
        else if (tabrakLalin(nx + sinf(h) * 2, nz + cosf(h) * 2, x + sinf(h) * 2, z + cosf(h) * 2) || tabrakLalin(nx - sinf(h) * 2, nz - cosf(h) * 2, x - sinf(h) * 2, z - cosf(h) * 2)) { v = -v * .25f; kabar = "HATI-HATI, KENA KENDARAAN!"; }
        else if (kenaAntrean(nx + sinf(h) * 2, nz + cosf(h) * 2) || kenaAntrean(nx - sinf(h) * 2, nz - cosf(h) * 2)) { v = 0; kabar = "ANTRE DULU, TEKAN L1"; }
        else { x = nx; z = nz; }
        if (fabsf(v) > 1.5f) return;
        for (int i = 0; i < isi; i++)          // turunkan penumpang
            if (hypotf(tujuan[i].x - x, tujuan[i].z - z) < 7) {
                uang += (int)ongkos[i]; narik += (int)ongkos[i]; antar++; isi--;
                tujuan[i] = tujuan[isi]; ongkos[i] = ongkos[isi]; i--;
                kabar = "KIRI, BANG! ONGKOS DITERIMA";
            }
        for (auto &t : tunggu)                 // naikkan penumpang
            if (isi < (kursi) && hypotf(t.x - x, t.z - z) < 7) {
                tujuan[isi] = tepiJalan();
                ongkos[isi] = 3000 + 500 * (int)(hypotf(tujuan[isi].x - t.x, tujuan[isi].z - t.z) / 40);
                isi++; t = tepiJalan(); kabar = "PENUMPANG NAIK";
            }
    }
};

#include "kelahi.h"
#include "cerita.h"
#include "warung.h"
#include "spbu.h"
#include "rumah.h"
#include "suara.h"
#include "bunyi.h"

static float guncang = 0;
static void latar(float arah) {
    for (int y = 0; y < H; y++) {
        float t = y / UFUK;
        kotakAsli(0, y, W, 1, y < UFUK ? rgb(104 + 88 * t, 146 + 54 * t, 196 + 12 * t) : rgb(104, 106, 92));
    }
    for (int x = 0; x < W; x++) {                // gunung di kejauhan
        float a = arah + atanf((x - W / 2) / FOKUS);
        float sk = (float)H / LH, g1 = sk * (34 + 14 * sinf(a * 3) + 8 * sinf(a * 7 + 1)), g2 = sk * (16 + 8 * sinf(a * 11) + 5 * sinf(a * 23 + 2));
        kotakAsli(x, (int)(UFUK - g1), 1, (int)g1 + 1, rgb(138, 158, 178));
        kotakAsli(x, (int)(UFUK - g2), 1, (int)g2 + 1, rgb(112, 132, 124));
    }
    for (int y = 0; y < (int)UFUK - 24; y += 2)     // awan tipis, dihitung per blok 2x2
        for (int x = 0; x < W; x += 2) {
            float a = arah + (x - W / 2) / FOKUS, t = derauHalus(a * 14, y * .09f) + derauHalus(a * 45 + 70, y * .25f) * .5f - .08f;
            if (t <= 0) continue;
            if (t > .55f) t = .55f;
            uint32_t c = layar[y * W + x]; int r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255;
            kotakAsli(x, y, 2, 2, rgb(r + (236 - r) * t, g + (234 - g) * t, b + (232 - b) * t));
        }
    if (siang < 1 || senja > 0) {                // warna langit mengikuti jam
        int batasY = (int)UFUK < H ? (int)UFUK : H;
        for (int y = 0; y < H; y++) {
            float dk = y < batasY ? batas01(y / UFUK) : 0, jingga = senja * dk * dk;
            float fr = ambR * (y < batasY ? .3f + .7f * siang : 1), fg = ambG * (y < batasY ? .35f + .65f * siang : 1), fb = ambB * (y < batasY ? .55f + .45f * siang : 1);
            for (int x = 0; x < W; x++) {
                uint32_t c = layar[y * W + x]; int r = ((c >> 16) & 255) * fr + 110 * jingga, g = ((c >> 8) & 255) * fg + 25 * jingga, bl = (c & 255) * fb;
                layar[y * W + x] = rgb(r > 255 ? 255 : r, g > 255 ? 255 : g, bl);
            }
        }
        if (siang < .4f) for (int i = 0; i < 160; i++) {    // bintang, ikut berputar dengan kamera
            unsigned h = acak(i * 977 + 13);
            float sudut = remainderf((h % 6283) * .001f - arah, 6.2831853f);
            int x = W / 2 + (int)(sudut * FOKUS), y = (h >> 13) % (batasY > 60 ? batasY - 50 : 10);
            if (fabsf(sudut) < 1) kotakAsli(x, y, 2, 2, rgb(200, 205, 225));
        }
    }
}

static void blokKota(int i, int j, const Main &g) {
    float x = i * BLOK + 20, z = j * BLOK + 20;
    float dx = x - kam.x, dz = z - kam.z;
    int t = jenis(i, j);
    if (hypotf(dx, dz) > (t >= MONAS || t == GEDUNG ? JAUH * 1.6f : JAUH) || dx * ks + dz * kc < -30) return;
    Pakai dasar_(POLOS);
    if (t == MONAS) {                            // taman Medan Merdeka
        Pakai rm_(RUMPUT);
        lantai(i * BLOK + (i == 7 ? 7 : 0), j * BLOK + (j == 8 ? 7 : 0), i * BLOK + (i == 7 ? 40 : 33), j * BLOK + (j == 8 ? 40 : 33), rgb(86, 116, 58));
        for (int k = 0; k < 5; k++) pohon(i * BLOK + (i == 7 ? 11 : 29), j * BLOK + 8 + k * 6, 2, false);
        return;
    }
    { Pakai ln_(t == TAMAN ? RUMPUT : BETON); lantai(x - 13, z - 13, x + 13, z + 13, t == TAMAN ? rgb(86, 112, 56) : rgb(142, 136, 124)); }
    if (t == KALI) {                             // air sampai ke jalan di kedua ujung, dengan pagar
        { Pakai ai_(AIR); lantai(x - 10, j * BLOK + 7, x + 10, j * BLOK + 33, rgb(96, 100, 74), .02f); }
        Bingkai f(x, z, 0);
        for (int s = -1; s <= 1; s += 2) f.kotak(s * 10.2f - .2f, s * 10.2f + .2f, 0, .8f, -12, 12, rgb(200, 196, 186));
        return;
    }
    bool dekatBlok = hypotf(x - g.x, z - g.z) < 75;
    if (dekatBlok) {                             // got di tepi jalan
        uint32_t got = rgb(52, 56, 52), bibir = rgb(166, 162, 150);
        Pakai bt_(BETON);
        for (int s = -1; s <= 1; s += 2) {
            lantai(x - 13, z + s * 12.45f - .3f, x + 13, z + s * 12.45f + .3f, got, .02f);
            lantai(x + s * 12.45f - .3f, z - 13, x + s * 12.45f + .3f, z + 13, got, .02f);
            lantai(x - 12, z + s * 12 - .15f, x + 12, z + s * 12 + .15f, bibir, .03f);
            lantai(x + s * 12 - .15f, z - 12, x + s * 12 + .15f, z + 12, bibir, .03f);
        }
    }
    if (t == SPBU || t == RUMAHKU) return;
    if (t == ISTIQLAL) { istiqlal(x, z); return; }
    if (t == KATEDRAL) { katedral(x, z); return; }
    if (t == MUSEUM) { museum(x, z); return; }
    if (t == STADION) { stadion(x, z); return; }
    for (int k = 0; k < 4; k++) {
        float px = x + (k % 2 ? 5.5f : -5.5f), pz = z + (k / 2 ? 5.5f : -5.5f);
        unsigned r = acak(i * 31 + j * 57 + k * 13 + 3);
        float jarak = hypotf(px - g.x, pz - g.z);
        bool dekat = jarak < 75, baca = jarak < 55;
        if (t == TAMAN) {
            pohon(px, pz, r, dekat);
            if (dekat && (r >> 9) % 2) pohon(px + 3, pz - 2, r / 7, dekat);
        } else {
            // muka bangunan menghadap jalan terdekat
            bool sumbuX = (k == 1 || k == 2);
            float h = sumbuX ? (k % 2 ? 1.5707963f : -1.5707963f) : (k / 2 ? 0 : 3.1415927f);
            Bingkai f(px, pz, h);
            int gaya = t == RUMAH ? 0 : t == RUKO ? 1 : t == PASAR ? 1 + (k % 2) : (r >> 5) % 3;
            bool halang = false;                 // bangunan di antara kamera dan angkot tidak digambar
            for (float a = 0; a <= 1; a += .125f)
                if (fabsf(kam.x + (g.x - kam.x) * a - px) < 5 && fabsf(kam.z + (g.z - kam.z) * a - pz) < 5) halang = true;
            if (halang) continue;
            if (t == GEDUNG) gedung(f, r, dekat);
            else if (t == CAMPUR && k == 3 && (i + j) % 3 == 0) masjid(f, dekat, baca);
            else if (gaya == 0) rumah(f, r, dekat);
            else if (gaya == 1) ruko(f, r, dekat, baca);
            else warung(f, r, dekat, baca);
            if (dekat && (r >> 13) % 3 == 0) {
                V m = f.p(gaya == 1 ? -2.5f : 4.6f, 0, 5.7f);
                motor(m.x, m.z, h + 1.45f, CAT[(r >> 17) % 8]);
            }
        }
    }
}

// peta kecil: digambar dari aturan jalan dan blok yang sama dengan dunia 3D, berputar mengikuti kamera
static void petaKecil(const Main &g, int mx, int my, int ms, float arah) {
    const float skala = .8f;                                   // piksel HUD per meter
    const Pemain &p = orangku;
    const float ox = p.jalan ? p.x : g.x, oz = p.jalan ? p.z : g.z, c = cosf(arah), sn = sinf(arah);
    const float tx0 = mx + ms * .5f, ty0 = my + ms * .5f, batas = ms * .5f - 5;
    for (int py = my * H / LH; py < (my + ms) * H / LH; py++)
        for (int px = mx * W / LW; px < (mx + ms) * W / LW; px++) {
            float r = ((px + .5f) * LW / W - tx0) / skala, f = (ty0 - (py + .5f) * LH / H) / skala;
            float x = ox + r * c + f * sn, z = oz - r * sn + f * c;
            uint32_t w = rgb(28, 32, 36);
            if (x >= -JALAN && z >= -JALAN && x <= BATAS + JALAN && z <= BATAS + JALAN) {
                int gi = (int)floorf(x / BLOK + .5f), gj = (int)floorf(z / BLOK + .5f);
                bool jalanRaya = (fabsf(x - gi * BLOK) <= JALAN || fabsf(z - gj * BLOK) <= JALAN) && !dalamMonas(x, z);
                if (jalanRaya) w = rgb(150, 152, 156);
                else {
                    int t = dalamMonas(x, z) ? MONAS : jenis((int)floorf(x / BLOK), (int)floorf(z / BLOK));
                    w = t == MONAS || t == TAMAN ? rgb(56, 104, 56) : t == KALI ? rgb(56, 100, 138)
                      : t == ISTIQLAL || t == KATEDRAL || t == MUSEUM || t == STADION ? rgb(150, 122, 96) : rgb(52, 58, 66);
                }
            }
            layar[py * W + px] = w;
        }
    auto titik = [&](float x, float z, int u, uint32_t w, bool tepi) {   // tepi: tetap tampil di pinggir peta
        float dx = x - ox, dz = z - oz;
        float r = (dx * c - dz * sn) * skala, f = (dx * sn + dz * c) * skala, jauh = fmaxf(fabsf(r), fabsf(f));
        if (jauh > batas) { if (!tepi) return; r *= batas / jauh; f *= batas / jauh; }
        kotak((int)(tx0 + r) - u / 2, (int)(ty0 - f) - u / 2, u, u, w);
    };
    for (auto &l : LAPAK) titik(lapakX(l), lapakZ(l), 5, rgb(255, 130, 40), false);
    for (int i = 0; i < SPBU_N; i++) titik(spbuX(i), spbuZ(i), 7, rgb(60, 220, 240), false);
    titik(RX, RZ, 8, rgb(230, 90, 230), false);
    for (auto &k : lalin) if (k.x > 0 && k.z > 0 && k.x < BATAS && k.z < BATAS) titik(k.x, k.z, 3, rgb(215, 225, 240), false);
    for (auto &t : g.tunggu) titik(t.x, t.z, 5, rgb(250, 200, 30), false);
    for (int i = 0; i < g.isi; i++) titik(g.tujuan[i].x, g.tujuan[i].z, 8, rgb(240, 50, 50), true);
    if (cer.bab < 32 && kurangSetoran() <= 0) { float x, z; sasaran(x, z); titik(x, z, 9, rgb(60, 255, 130), true); }
    if (p.jalan) titik(g.x, g.z, 7, rgb(220, 50, 40), true);
    float h = (p.jalan ? p.h : g.h) - arah, hs = sinf(h), hc = cosf(h);   // panah posisi sendiri
    for (int v = -7; v <= 7; v++) for (int u = -7; u <= 7; u++) {
        float maju = u * hs - v * hc, samping = u * hc + v * hs;
        if (maju >= -5 && maju <= 7 && fabsf(samping) <= (7 - maju) * .45f) kotak((int)tx0 + u, (int)ty0 + v, 1, 1, rgb(255, 255, 255));
    }
}

static void gambar(const Main &g) {
    const Pemain &p = orangku;
    Main v = g;                                  // titik pandang: angkot, pemain, atau warung
    if (p.jalan) { v.x = p.x; v.z = p.z; v.h = p.h; v.zum = 5; }
    if (cer.adegan) v.lihat = 0;
    if (makan.aktif) { v.x = lapakX(LAPAK[makan.lapak]); v.z = lapakZ(LAPAK[makan.lapak]); v.lihat = 0; }
    float arah = v.h + v.lihat;
    aturWaktu(waktu);
    if (rmh.dalam) {                              // di dalam rumah: hanya ruangan yang digambar
        siang = 1; senja = 0; ambR = ambG = ambB = 1;
        kameraRumah(); mulaiGambar(); kotakAsli(0, 0, W, H, rgb(10, 8, 12)); gambarDalam(); warnaiPiksel(); layarRumah(); aturWaktu(waktu);
        return;
    }
    sorotX = g.x; sorotZ = g.z; sorotS = sinf(g.h); sorotC = cosf(g.h);
    kc = cosf(arah); ks = sinf(arah);
    kam = {v.x - ks * v.zum, 1.0f + v.zum * .32f, v.z - kc * v.zum};
    UFUK = H * (.10f + .02f * v.zum);
    if (cer.adegan) kameraAdegan(g.x, g.z, g.h);
    UFUK += sinf(waktu * 45) * guncang * 40;
    if (makan.aktif) kameraMakan();
    if (isiDi >= 0) kameraSpbu(g.x, g.z);
    mulaiGambar();
    latar(cer.adegan || makan.aktif || isiDi >= 0 ? atan2f(ks, kc) : arah);
    bahan = ASPAL;
    for (int i = 0; i <= N; i++) {             // jalan
        float p = i * BLOK;
        for (float s = -JALAN; s < BATAS; s += BLOK) {
            float e = s + BLOK < BATAS + JALAN ? s + BLOK : BATAS + JALAN;
            if (!dalamMonas(p, s + 20)) lantai(p - JALAN, s, p + JALAN, e, rgb(74, 73, 72));
            if (!dalamMonas(s + 20, p)) lantai(s, p - JALAN, e, p + JALAN, rgb(74, 73, 72));
        }
    }
    bahan = MARKA;
    for (int i = 0; i <= N; i++) for (int j = 0; j <= N; j++) {   // marka dan tiang listrik
        float x = i * BLOK, z = j * BLOK;
        float d = hypotf(x + 10 - v.x, z + 10 - v.z);
        if (d > 110) continue;
        for (int m = 9; m < 32; m += 6) {
            if (i < N && !dalamMonas(x + 20, z)) lantai(x + m, z - .12f, x + m + 3, z + .12f, rgb(188, 186, 172), .015f);
            if (j < N && !dalamMonas(x, z + 20)) lantai(x - .12f, z + m, x + .12f, z + m + 3, rgb(188, 186, 172), .015f);
        }
        if (j < N && !dalamMonas(x, z + 20)) {
            Pakai pl_(POLOS);
            tiang(x + 7.6f, z + 9, 0, j < N - 1 ? 20 : 0, d < 70);
            tiang(x + 7.6f, z + 29, 0, j < N - 1 ? 20 : 0, d < 70);
            if (siang < .6f && d < 80) { Pakai ch_(CAHAYA); for (int a = 9; a <= 29; a += 20) Bingkai(x + 6.9f, z + a, 0).kotak(-.3f, .3f, 4.5f, 4.75f, -.3f, .3f, rgb(255, 222, 140)); }
        }
    }
    for (float s = 0; s < 8 * BLOK; s += BLOK)     // jalur TransJakarta Sudirman - Thamrin
        for (int a = -1; a <= 1; a += 2) { Pakai as_(ASPAL); lantai(HI_X + a * .3f, s + 8, HI_X + a * 2.4f, s + 32, rgb(108, 66, 60), .01f); }
    bahan = POLOS;
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) blokKota(i, j, v);
    monas();
    if (hypotf(HI_X - g.x, HI_Z - g.z) < JAUH) bundaranHI();
    int n = 0;
    for (auto &t : g.tunggu) {
        unsigned r = acak((unsigned)(t.x * 7 + t.z * 131));
        if (hypotf(t.x - g.x, t.z - g.z) < 90) orang(t.x, t.z, r, true);
        if (hypotf(t.x - g.x, t.z - g.z) < 120) {   // penanda kuning di atas calon penumpang
            Bingkai f(t.x, t.z, arah);
            Pakai c_(CAHAYA);
            segi3(f.p(-.35f, 3.1f, 0), f.p(.35f, 3.1f, 0), f.p(0, 2.5f, 0), rgb(255, 215, 20));
        }
        n++;
    }
    for (int i = 0; i < g.isi; i++) {            // penanda tujuan
        Bingkai f(g.tujuan[i].x, g.tujuan[i].z, arah);
        Pakai c_(CAHAYA);
        f.kotak(-.25f, .25f, 4, 12, -.25f, .25f, rgb(230, 40, 40));
        segi3(f.p(-.8f, 4, 0), f.p(.8f, 4, 0), f.p(0, 2.8f, 0), rgb(230, 40, 40));
    }
    gambarLampu(v.x, v.z);
    gambarLapak(v.x, v.z);
    gambarSpbu(v.x, v.z);
    gambarRumahLuar(v.x, v.z);
    if (!makan.aktif) {
        gambarRamai(v.x, v.z);
        if (p.jalan) gambarPemain();
        angkot(g.x, g.z, g.h, g.isi + cer.bawa);
    }
    if (cer.adegan) gambarPelaku(g.x, g.z, g.h);
    else if (!makan.aktif && cer.bab < 32 && kurangSetoran() <= 0 && !cer.ribut) {
        float tx, tz; sasaran(tx, tz); Bingkai f(tx, tz, arah);
        { Pakai c_(CAHAYA);
        f.kotak(-.15f, .15f, 4, 14, -.15f, .15f, rgb(60, 255, 130));
        segi3(f.p(-.9f, 4.2f, 0), f.p(.9f, 4.2f, 0), f.p(0, 2.9f, 0), rgb(60, 255, 130)); }
        if (!cer.bawa) { Bingkai d(f.x + (f.x < floorf(f.x / BLOK + .5f) * BLOK ? -4.5f : 4.5f), f.z, arah); manusia(d, rupaTokoh(), 1, 0); }
    }
    warnaiPiksel();
    if (cer.adegan) { layarAdegan(); return; }
    if (makan.aktif) { layarMakan(); return; }
    // HUD
    char b[80];
    auto panel = [](int x, int y, int w, int h) {                // kotak gelap tembus pandang, sudut tumpul
        x = x = x * W / LW; y = y * H / LH; w = w * W / LW; h = h * H / LH;
        for (int j = 0; j < h; j++) {
            int tepi = j < h - 1 - j ? j : h - 1 - j, s = tepi < 6 ? (6 - tepi) * (6 - tepi) / 6 : 0;
            for (int i = x + s; i < x + w - s; i++) { uint32_t &c = layar[(y + j) * W + i]; c = c >> 24 == 0x80 ? gelap(c, .4f) : 0x50000000u; }
        }
    };
    const uint32_t putih = rgb(245, 245, 240), abu = rgb(165, 170, 180), kuning = rgb(255, 208, 60);
    panel(16, 16, 250, p.jalan ? 144 : 124);                      // status
    snprintf(b, sizeof b, "RP %d", g.uang);
    teks(b, 30, 28, 4, kuning);
    teks("PENUMPANG", 30, 68, 2, abu);
    for (int i = 0; i < 4; i++) kotak(144 + i * 18, 68, 13, 13, i < g.isi ? rgb(80, 210, 110) : rgb(80, 84, 92));
    snprintf(b, sizeof b, "DIANTAR %d", g.antar);
    teks(b, 30, 88, 2, abu);
    snprintf(b, sizeof b, "%02d:%02d", (int)jam, (int)(jam * 60) % 60);
    teks(b, 196, 30, 2, putih);
    if (p.jalan) {                                               // batang darah
        kotak(30, 144, 222, 8, rgb(60, 62, 68));
        kotak(30, 144, (int)(p.darah * 2.22f), 8, p.darah > 35 ? rgb(80, 210, 110) : rgb(235, 65, 55));
    }
    teks("BENSIN", 30, 112, 2, abu);
    kotak(118, 114, 134, 10, rgb(60, 62, 68));
    kotak(118, 114, (int)(bensin * 1.34f), 10, bensin > 20 ? rgb(250, 170, 40) : rgb(235, 65, 55));
    if (isiDi >= 0) {
        if (sedangNgisi) snprintf(b, sizeof b, "MENGISI %d/100  RP %d", (int)bensin, (int)isiBayar);
        else snprintf(b, sizeof b, "ANTRE: %d KENDARAAN  OPTIONS: BATAL", spbu[isiDi].antre);
    } else {
        int sd = spbuDekat(g.x, g.z);
        if (sd >= 0 && !p.jalan && fabsf(g.v) < 1.5f) snprintf(b, sizeof b, "L1: ISI BENSIN  ANTREAN %d", spbu[sd].antre);
        else b[0] = 0;
    }
    if (b[0]) { int lebar = (int)strlen(b) * 12; panel((LW - lebar) / 2 - 14, LH - 134, lebar + 28, 30); teks(b, (LW - lebar) / 2, LH - 126, 2, kuning); }
    static const char *terakhir = 0; static float sejak = 0;     // pesan hilang sendiri setelah 4 detik
    if (g.kabar != terakhir) { terakhir = g.kabar; sejak = waktu; }
    if (waktu - sejak < 4) {
        int lebar = (int)strlen(g.kabar) * 12;
        panel((LW - lebar) / 2 - 16, LH - 92, lebar + 32, 34);
        teks(g.kabar, (LW - lebar) / 2, LH - 82, 2, putih);
    }
    int wd = lapakDekat(p.jalan ? p.x : g.x, p.jalan ? p.z : g.z);
    if (wd >= 0 && (p.jalan || fabsf(g.v) < 1.5f)) {
        const Menu &m = MENU[LAPAK[wd].jenis];
        snprintf(b, sizeof b, "L1: MAKAN %s - RP %d", m.nama, m.harga);
        int lebar = (int)strlen(b) * 12;
        panel((LW - lebar) / 2 - 14, LH - 134, lebar + 28, 30);
        teks(b, (LW - lebar) / 2, LH - 126, 2, kuning);
    }
    if (p.jalan && dekatPintu(p.x, p.z)) { panel(LW / 2 - 110, LH - 134, 220, 30); teks("X: MASUK RUMAH", LW / 2 - 84, LH - 126, 2, kuning); }
    const char *tempat = lokasi(v.x, v.z);
    panel(16, LH - 46, (int)strlen(tempat) * 12 + 40, 30);
    kotak(28, LH - 36, 8, 10, kuning);
    teks(tempat, 44, LH - 38, 2, putih);
    {                                                            // tujuan cerita
        const char *t = teksTugas();
        int lebar = (int)strlen(t) * 12, tx = LW / 2 - lebar / 2;
        int ty = 196;                                            // di bawah panel status dan peta
        panel(tx - 14, ty - 8, lebar + 28, 30);
        teks(t, tx, ty, 2, rgb(90, 255, 150));
        if (cer.bawa && misi().tipe == 1) { snprintf(b, sizeof b, "%d", (int)cer.sisa + 1); teks(b, LW / 2 - 24, ty + 30, 4, cer.sisa < 10 ? rgb(255, 80, 70) : putih); }
    }
    const int ms = 164, mx = LW - ms - 16, my = 16;               // peta kecil
    panel(mx - 5, my - 5, ms + 10, ms + 10);
    petaKecil(g, mx, my, ms, arah);
}

int main() {
    setvbuf(stdout, NULL, _IONBF, 0);
    if (!ps4glInit(0)) for (;;) sceKernelUsleep(100000);
    siapkanGpu();
    int user = 0;
    sceUserServiceInitialize(NULL);
    sceUserServiceGetInitialUser(&user);
    scePadInit();
    int pad = scePadOpen(user, 0, 0, NULL);
    Main g; g.mulai(); mulaiSpbu();
    parkirRapi(g.x, g.z, g.h, g.x, g.z); if (muat(g.uang, g.antar)) cer.adegan = 0; else mulaiAdegan(1);   // lanjutkan simpanan atau prolog
    mulaiSuara();
    if (muatRumah()) { parkirRapi(g.x, g.z, g.h, RX + 16.5f, RZ); mulaiRamai(g.x, g.z); }   // bangun di depan rumah
    uint64_t lama = sceKernelGetProcessTime();
    for (;;) {
        OrbisPadData d;
        float gas = 0, rem = 0, setir = 0, langkah = 0;
        static uint32_t sebelum = 0; uint32_t tekan = 0;            // tombol yang baru ditekan
        if (scePadReadState(pad, &d) == 0) {
            tekan = d.buttons & ~sebelum; sebelum = d.buttons;
            langkah = (128 - d.leftStick.y) / 127.f;
            if (fabsf(langkah) < .2f) langkah = 0;
            gas = d.analogButtons.r2 / 255.f;
            rem = d.analogButtons.l2 / 255.f;
            setir = (d.leftStick.x - 128) / 127.f;
            if (fabsf(setir) < .15f) setir = 0;
            float kx = (d.rightStick.x - 128) / 127.f;
            g.lihat = fabsf(kx) < .2f ? 0 : kx * 3.1415927f;   // tahan untuk melihat samping/depan
            float ky = (d.rightStick.y - 128) / 127.f;
            if (fabsf(ky) > .3f) g.zum += ky * .12f;           // dorong untuk mendekat
            g.zum = g.zum < 9 ? 9 : g.zum > 18 ? 18 : g.zum;
        }
        uint64_t kini = sceKernelGetProcessTime();
        float dt = (kini - lama) / 1e6f; lama = kini;
        if (dt > .1f) dt = .1f;
        if (cer.adegan) {                                        // dunia berhenti selama adegan
            majuAdegan(tekan & ORBIS_PAD_BUTTON_CROSS, tekan & ORBIS_PAD_BUTTON_OPTIONS, dt);
        } else if (rmh.dalam) {
            int k = majuRumah(setir, langkah, tekan & ORBIS_PAD_BUTTON_CROSS, tekan & ORBIS_PAD_BUTTON_SQUARE, g.uang, g.antar, dt);
            if (k == 1) teriak("bangun");
            if (k == 2) g.kabar = "HATI DI JALAN, BANG";
        } else if (orangku.jalan && dekatPintu(orangku.x, orangku.z) && (tekan & ORBIS_PAD_BUTTON_CROSS)) {
            masukRumah(); teriak("pulang");
        } else if (makan.aktif) {                                // dunia juga berhenti saat makan
            if (majuMakan(tekan & ORBIS_PAD_BUTTON_CROSS, tekan & ORBIS_PAD_BUTTON_OPTIONS, dt)) {
                g.uang -= MENU[LAPAK[makan.lapak].jenis].harga; orangku.darah = 100; g.kabar = "KENYANG! TENAGA PULIH";
                simpan(g.uang, g.antar);
            }
        } else {
        {
            bool tadi = isiDi >= 0;
            int k = majuSpbu(g.x, g.z, g.h, g.v, g.uang, tadi && (tekan & ORBIS_PAD_BUTTON_OPTIONS), orangku.jalan ? orangku.x : g.x, orangku.jalan ? orangku.z : g.z, dt);
            if (k == 1) teriak("nol");
            if (k == 2) { g.kabar = bensin >= 100 ? "TANGKI PENUH" : "SELESAI DI SPBU"; if (sedangNgisi) { teriak("lunas"); simpan(g.uang, g.antar); } sedangNgisi = false; }
        }
        if (isiDi >= 0) { gas = rem = setir = 0; tekan &= ~(ORBIS_PAD_BUTTON_TRIANGLE | ORBIS_PAD_BUTTON_L1); }
        if (tekan & ORBIS_PAD_BUTTON_L1 && !orangku.jalan) {
            int sd = spbuDekat(g.x, g.z);
            if (sd >= 0 && fabsf(g.v) < 1.5f) {
                if (bensin >= 99) g.kabar = "TANGKI MASIH PENUH";
                else if (g.uang < 1000) g.kabar = "UANG KURANG, NARIK DULU";
                else { masukAntrean(sd); if (spbu[sd].antre) teriak("antre"); }
            }
        }
        if (tekan & ORBIS_PAD_BUTTON_L1) {
            int wd = lapakDekat(orangku.jalan ? orangku.x : g.x, orangku.jalan ? orangku.z : g.z);
            if (wd >= 0 && (orangku.jalan || fabsf(g.v) < 1.5f)) {
                if (g.uang >= MENU[LAPAK[wd].jenis].harga) { makan = {true, wd, 0, 0}; g.v = 0; }
                else g.kabar = "UANG KURANG, NARIK DULU";
            }
        }
        if (tekan & ORBIS_PAD_BUTTON_TRIANGLE) turunNaik(g);
        Pemain &p = orangku;
        adaParkir = p.jalan; parkirX = g.x; parkirZ = g.z;
        gerakRamai(p.jalan ? p.x : g.x, p.jalan ? p.z : g.z, dt);
        if (p.jalan) majuKaki(g, setir, langkah, gas > .3f, tekan & ORBIS_PAD_BUTTON_SQUARE, tekan & ORBIS_PAD_BUTTON_CIRCLE, dt);
        else if (isiDi < 0) {
            float lx = g.x, lz = g.z;
            if (bensin <= 0) { gas *= .25f; if (g.v > 3) g.v = 3; }      // mogok: tinggal merayap ke SPBU
            g.maju(gas, rem, setir, dt);
            float lama = bensin;
            bensin = fmaxf(0, bensin - (fabsf(g.v) * .016f + .03f) * dt);
            if (lama > 20 && bensin <= 20) g.kabar = "BENSIN TINGGAL SEDIKIT";
            if (lama > 0 && bensin <= 0) g.kabar = "BENSIN HABIS! MERAYAP KE SPBU";
            static bool diLubang = false;                     // cek keempat roda
            Bingkai roda(g.x, g.z, g.h); bool kena = false;
            for (int i = 0; i < 4; i++) { V q = roda.p(i & 1 ? .9f : -.9f, 0, i & 2 ? 1.5f : -1.5f); unsigned h = 0; if (dalamLubang(q.x, q.z, h) < 1) kena = true; }
            float cepat = fabsf(g.v);
            if (kena && !diLubang && cepat > 2) {
                guncang = fminf(.5f, cepat * .04f); g.v *= cepat > 8 ? .72f : .9f;
                efek("tabrak", fminf(.6f, cepat * .05f), 0, .65f);
                if (cepat > 6) { g.kabar = "GUBRAK! JALAN BERLUBANG"; if (g.isi) teriak("lubang"); }
            }
            diLubang = kena;
            if (terobos(lx, lz, g.x, g.z)) g.kabar = "KAMU MENEROBOS LAMPU MERAH!";
        }
        guncang = fmaxf(0, guncang - dt * 1.2f);
        g.kursi = cer.bawa ? 3 : 4;
        g.tenaga = 14 + (cer.bab / 4) * .8f;
        static float tahanBentur = 0; tahanBentur -= dt;
        if (cer.bawa && misi().tipe == 2 && tahanBentur <= 0 && (strstr(g.kabar, "NABRAK") || strstr(g.kabar, "HATI-HATI,"))) {
            tahanBentur = 2; g.kabar = "BENTURAN!";
            if (++cer.benturan > 3) { cer.bawa = false; cer.titik = 0; g.kabar = "TERLALU KASAR. ULANGI DARI TANDA HIJAU"; }
        }
        cer.narik += g.narik; if (g.narik) simpan(g.uang, g.antar); g.narik = 0;
        const char *pesan = majuCerita(g.x, g.z, g.h, g.v, g.uang, g.antar, g.isi, orangku.jalan, dt); if (pesan) g.kabar = pesan;
        }
        gambar(g);
        bunyi(g, tekan & ORBIS_PAD_BUTTON_R1, gas, dt);      // setelah gambar: arah kamera sudah terbaru
        tampilkanHud();
        float kerja = (sceKernelGetProcessTime() - kini) / 1000.f;          // ms untuk frame ini
        mutu += kerja > 31 ? -.02f : kerja < 24 ? .005f : 0;
        mutu = mutu < .5f ? .5f : mutu > 1 ? 1 : mutu;
        uint64_t pakai = sceKernelGetProcessTime() - kini;
        if (pakai < 32000) sceKernelUsleep(32000 - pakai);                    // kunci di 30 fps
        ps4glSwapBuffers();
    }
}
