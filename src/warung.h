// Warung kaki lima di trotoar, lengkap dengan adegan makan. Tekan L1 di dekatnya.
#pragma once

struct Ucapan { int siapa; const char *teks; };          // 0 narasi, 1 Jali, 2 penjual
struct Menu { const char *spanduk, *nama, *penjual; int harga; uint32_t terpal; Ucapan u[5]; };
static const Menu MENU[3] = {
 {"PECEL LELE LAMONGAN", "PECEL LELE", "CAK NO", 15000, 0x802E7D4Bu, {
   {2, "MONGGO, BOS. LELE APA AYAM?"},
   {1, "LELE DUA, CAK. SAMBALNYA YANG PEDAS."},
   {2, "SIAP. DIGORENG DULU BIAR GARING."},
   {0, "SAMBAL TERASI, LALAPAN, DAN NASI HANGAT."},
   {1, "MANTAP, CAK. KERINGAT GUE SAMPAI NETES."}}},
 {"SATE MADURA", "SATE AYAM", "PAK MAT", 20000, 0x80A83232u, {
   {2, "TE SATE! SATE AYAM APA KAMBING, DIK?"},
   {1, "AYAM SEPULUH TUSUK, PAK. PAKAI LONTONG."},
   {2, "BUMBU KACANGNYA SAYA BANYAKIN, YA."},
   {0, "ASAP ARANG MENGEPUL DI PINGGIR JALAN."},
   {1, "ENAK BENER, PAK. BESOK GUE MAMPIR LAGI."}}},
 {"NASI GORENG", "NASI GORENG", "MAS TOPO", 14000, 0x802C5490u, {
   {2, "NASI GORENG, BANG? PEDAS APA SEDANG?"},
   {1, "PEDAS, MAS. TELURNYA DIDADAR."},
   {2, "SIAP, PAKAI KERUPUK SEKALIAN."},
   {0, "BUNYI WAJAN BERADU DENGAN SUTIL."},
   {1, "KENYANG. SIAP NARIK LAGI."}}}};
struct Lapak { int garis, j, sisi, jenis; };             // jalan utara-selatan ke-garis; sisi +1 timur, -1 barat
static const Lapak LAPAK[] = {{8,7,1,0},{8,5,-1,2},{5,7,1,1},{9,11,1,0},{7,2,-1,1},{12,9,1,2},{3,4,1,0},{14,12,-1,1},{2,10,1,2}};
static const int LAPAK_N = sizeof LAPAK / sizeof LAPAK[0];
struct Makan { bool aktif; int lapak, baris; float t; };
static Makan makan = {false, 0, 0, 0};

static float lapakX(const Lapak &l) { return l.garis * BLOK + l.sisi * 8.4f; }
static float lapakZ(const Lapak &l) { return l.j * BLOK + 19; }
static Bingkai lapakBingkai(const Lapak &l) { return Bingkai(lapakX(l), lapakZ(l), l.sisi > 0 ? -1.5707963f : 1.5707963f); }  // w menghadap jalan
static int lapakDekat(float x, float z) {
    for (int i = 0; i < LAPAK_N; i++) if (hypotf(lapakX(LAPAK[i]) - x, lapakZ(LAPAK[i]) - z) < 7) return i;
    return -1;
}

static void gambarLapak(float px, float pz) {
    for (int i = 0; i < LAPAK_N; i++) {
        const Lapak &l = LAPAK[i];
        if (hypotf(lapakX(l) - px, lapakZ(l) - pz) > 80) continue;
        Bingkai f = lapakBingkai(l);
        const Menu &m = MENU[l.jenis];
        bool sedang = makan.aktif && makan.lapak == i;
        uint32_t kayu = rgb(122, 84, 50), besi = rgb(90, 92, 98), putih = rgb(240, 238, 228);
        for (int u = -1; u <= 1; u += 2) for (int w = -1; w <= 1; w += 2) f.kotak(u * 2.1f - .04f, u * 2.1f + .04f, 0, 2.35f, w * .8f - .04f, w * .8f + .04f, besi);
        segi4(f.p(-2.3f, 2.3f, -1), f.p(2.3f, 2.3f, -1), f.p(2.3f, 2.55f, .2f), f.p(-2.3f, 2.55f, .2f), m.terpal);      // terpal
        segi4(f.p(-2.3f, 2.55f, .2f), f.p(2.3f, 2.55f, .2f), f.p(2.3f, 2.25f, 1.1f), f.p(-2.3f, 2.25f, 1.1f), m.terpal);
        f.kotak(-2.3f, 2.3f, 1.95f, 2.28f, 1.08f, 1.12f, putih);                                                          // spanduk
        tulis(f, m.spanduk, 0, 1.98f, 1.14f, -1, 0, .24f, 4.3f, rgb(170, 24, 24));
        f.kotak(-1.9f, -.6f, .35f, 1.0f, -.35f, .45f, kayu);                                                              // gerobak
        { Pakai k_(KACA_B); f.kotak(-1.85f, -.65f, 1.0f, 1.45f, .2f, .42f, rgb(150, 190, 200)); }
        for (int s = 0; s < 2; s++) f.kotak(-1.75f + s * .9f, -1.55f + s * .9f, 0, .4f, .3f, .5f, rgb(30, 30, 34));
        { Pakai c_(CAHAYA); f.kotak(-1.3f, -1.2f, 1.8f, 1.92f, .2f, .3f, rgb(255, 232, 150));                             // lampu petromak
          if (l.jenis == 2) f.kotak(-1.6f, -1.1f, 1.0f, 1.1f, -.2f, .1f, rgb(255, 130, 30)); }                            // api kompor
        if (l.jenis == 2) f.kotak(-1.65f, -1.05f, 1.1f, 1.18f, -.25f, .15f, rgb(36, 36, 40));                             // wajan
        if (l.jenis == 1) for (int s = 0; s < 6; s++) {                                                                   // tusuk sate dan asap
            f.kotak(-1.75f + s * .14f, -1.71f + s * .14f, 1.02f, 1.07f, -.3f, .12f, rgb(120, 66, 30));
            float t = fmodf(waktu * .5f + s / 6.f, 1); V a = f.p(-1.4f + sinf(t * 7 + s) * .2f, 1.15f + t * 1.2f, -.1f);
            float r = .04f + t * .08f; segi3({a.x - r, a.y, a.z}, {a.x + r, a.y, a.z}, {a.x, a.y + r * 1.6f, a.z}, rgb(190, 190, 192));
        }
        V j = f.p(-1.25f, 0, -.65f); Bingkai jual(j.x, j.z, l.sisi > 0 ? -1.5707963f : 1.5707963f);
        manusia(jual, 40 + l.jenis * 13, 0, 0);
        f.kotak(.1f, 1.9f, .68f, .76f, -.1f, .5f, kayu);                                                                  // meja dan bangku
        f.kotak(.2f, .28f, 0, .68f, .1f, .3f, kayu); f.kotak(1.72f, 1.8f, 0, .68f, .1f, .3f, kayu);
        f.kotak(.1f, 1.9f, .4f, .47f, -.65f, -.35f, kayu);
        if (sedang) {
            V d = f.p(.95f, 0, -.5f); Bingkai jali(d.x, d.z, l.sisi > 0 ? -1.5707963f : 1.5707963f);
            manusia(jali, rupaPemain(), 2, 0, -.42f);
            f.kotak(.72f, 1.18f, .76f, .79f, .0f, .36f, putih);                                                           // piring
            uint32_t lauk = l.jenis == 0 ? rgb(150, 96, 34) : l.jenis == 1 ? rgb(130, 68, 28) : rgb(206, 112, 40);
            float sisa = makan.baris >= 4 ? .3f : 1;
            f.kotak(.8f, .8f + .3f * sisa, .79f, .86f, .08f, .28f, lauk);
            f.kotak(1.3f, 1.42f, .76f, .98f, .05f, .17f, rgb(176, 110, 44));                                              // es teh
            if (makan.baris >= 3) {                                                                                       // suapan naik turun
                float t = .5f - .5f * cosf(waktu * 4);
                f.kotak(1.02f, 1.12f, .82f + t * .55f, .9f + t * .55f, .18f - t * .5f, .26f - t * .5f, lauk);
            }
        }
    }
}
static void kameraMakan() {
    Bingkai f = lapakBingkai(LAPAK[makan.lapak]);
    float g = fminf(makan.t, 6) * .08f;
    bool penjual = MENU[LAPAK[makan.lapak].jenis].u[makan.baris].siapa == 2;
    V k = penjual ? f.p(.5f - g, 1.75f, 3.4f) : f.p(2.4f - g, 1.7f, 3.0f), m = penjual ? f.p(-.8f, 1.2f, -.4f) : f.p(.6f, .95f, -.2f);
    float dx = m.x - k.x, dz = m.z - k.z, d = hypotf(dx, dz), a = atan2f(dx, dz);
    kam = k; kc = cosf(a); ks = sinf(a); UFUK = H * .5f - FOKUS * (k.y - m.y) / d;
}
static void layarMakan() {
    const Menu &m = MENU[LAPAK[makan.lapak].jenis];
    const Ucapan &b = m.u[makan.baris];
    kotak(0, 0, LW, 62, rgb(0, 0, 0)); kotak(0, LH - 110, LW, 110, rgb(0, 0, 0));
    char s[96];
    snprintf(s, sizeof s, "MAKAN %s - RP %d", m.nama, m.harga);
    teks(s, 24, 24, 2, rgb(255, 208, 60));
    const char *nama = b.siapa == 1 ? "JALI" : b.siapa == 2 ? m.penjual : "";
    teks(nama, (LW - (int)strlen(nama) * 12) / 2, LH - 94, 2, rgb(255, 208, 60));
    int n = (int)(makan.t * 45), pj = (int)strlen(b.teks);
    snprintf(s, sizeof s, "%.*s", n < pj ? n : pj, b.teks);
    teks(s, (LW - pj * 12) / 2, LH - 66, 2, rgb(245, 245, 240));
    teks("X: LANJUT   OPTIONS: LEWATI", LW - 340, LH - 24, 2, rgb(130, 134, 142));
}
// true saat adegan selesai
static bool majuMakan(bool lanjut, bool lewati, float dt) {
    makan.t += dt; waktu += dt;
    if (lanjut) { makan.baris++; makan.t = 0; }
    if (lewati || makan.baris >= 5) { makan.aktif = false; return true; }
    return false;
}
