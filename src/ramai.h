// Lalu lintas (lajur kiri) dan pejalan kaki di sekitar angkot.
#pragma once

static const int MOBIL_N = 90, WARGA_N = 60;
enum { MOTOR, SEDAN, ANGKOT_LAIN, BUS, BAJAJ };
struct Jalur { int sumbu, garis, arah; float s; };          // sumbu 0 = utara-selatan
struct Kendaraan { Jalur j; int jenis; unsigned r; float laju, maks, macet, x, z, h; };
struct Warga { Jalur j; int sisi; unsigned r; float laju, x, z, h; int hp; float marah, jatuh, pukul, jeda; bool kembali; };
static bool adaParkir = false; static float parkirX, parkirZ;     // angkot yang ditinggal
static Kendaraan lalin[MOBIL_N]; static Warga warga[WARGA_N];
static unsigned undi = 99;
static unsigned lempar() { undi = acak(undi + 7919); return undi >> 7; }

static float setengah(int jn) { return jn == MOTOR ? .9f : jn == BUS ? 4.2f : jn == BAJAJ ? 1.3f : 2.1f; }
static void posisi(const Jalur &j, float geser, float &x, float &z, float &h) {   // geser > 0 = ke kiri arah jalan
    float g = j.garis * BLOK;
    if (j.sumbu == 0) { x = g - j.arah * geser; z = j.s; h = j.arah > 0 ? 0 : 3.1415927f; }
    else { x = j.s; z = g + j.arah * geser; h = j.arah * 1.5707963f; }
}
static bool ruasAda(int sumbu, int garis, float s) {
    if (s < 0 || s > BATAS || garis < 0 || garis > N) return false;
    return sumbu == 0 ? !dalamMonas(garis * BLOK, s) : !dalamMonas(s, garis * BLOK);
}
// siklus 22 detik: hijau 9, kuning 2 untuk utara-selatan, lalu sama untuk timur-barat
static bool adaLampu(int i, int j) {          // perempatan di dalam kota yang keempat ruasnya ada
    if (i < 1 || j < 1 || i >= N || j >= N) return false;
    float x = i * BLOK, z = j * BLOK;
    return !dalamMonas(x + 12, z) && !dalamMonas(x - 12, z) && !dalamMonas(x, z + 12) && !dalamMonas(x, z - 12);
}
static int warnaLampu(int i, int j, int sumbu) {   // 0 merah, 1 kuning, 2 hijau
    float t = fmodf(waktu + ((i + j) % 4) * 5.5f + (sumbu ? 11 : 0), 22);
    return t < 9 ? 2 : t < 11 ? 1 : 0;
}
// jarak ke garis henti perempatan di depan; 99 kalau boleh jalan
static float jarakMerah(const Jalur &j, float moncong) {
    float depan = j.s + j.arah * moncong;
    int k = (int)(j.arah > 0 ? ceilf(depan / BLOK) : floorf(depan / BLOK));
    float d = (k * BLOK - depan) * j.arah - (JALAN + 1);
    int i = j.sumbu ? k : j.garis, jj = j.sumbu ? j.garis : k;
    if (d < -.8f || !adaLampu(i, jj)) return 99;
    int w = warnaLampu(i, jj, j.sumbu);
    return w == 2 || (w == 1 && d < 3) ? 99 : fmaxf(d, 0);
}
static bool terobos(float x0, float z0, float x1, float z1) {   // angkot melewati garis henti saat merah
    for (int sumbu = 0; sumbu < 2; sumbu++) {
        float a = sumbu ? x0 : z0, b = sumbu ? x1 : z1, sisi = sumbu ? z1 : x1;
        int garis = (int)floorf(sisi / BLOK + .5f), k = (int)floorf(b / BLOK + .5f), arah = b > a ? 1 : -1;
        float henti = k * BLOK - arah * (JALAN + 1);
        int i = sumbu ? k : garis, j = sumbu ? garis : k;
        if (fabsf(sisi - garis * BLOK) < JALAN && (a - henti) * arah < 0 && (b - henti) * arah >= 0 && adaLampu(i, j) && warnaLampu(i, j, sumbu) == 0) return true;
    }
    return false;
}
static void gambarLampu(float px, float pz) {
    int ci = (int)floorf(px / BLOK + .5f), cj = (int)floorf(pz / BLOK + .5f);
    for (int i = ci - 2; i <= ci + 2; i++) for (int j = cj - 2; j <= cj + 2; j++) {
        float dx = i * BLOK - kam.x, dz = j * BLOK - kam.z;
        if (!adaLampu(i, j) || dx * ks + dz * kc < -8 || hypotf(dx, dz) > 85 * mutu) continue;
        for (int sumbu = 0; sumbu < 2; sumbu++) for (int arah = -1; arah <= 1; arah += 2) {
            Jalur jl = {sumbu, sumbu ? j : i, arah, (sumbu ? i : j) * BLOK - arah * (JALAN + 1.f)};
            float x, z, h; posisi(jl, 3.5f, x, z, h);
            { Pakai m(MARKA); Bingkai g(x, z, h); segi4(g.p(-3.3f, .02f, -.25f), g.p(3.3f, .02f, -.25f), g.p(3.3f, .02f, .25f), g.p(-3.3f, .02f, .25f), rgb(215, 215, 208)); }
            posisi(jl, 7.9f, x, z, h);
            Bingkai f(x, z, h + 3.1415927f);                       // menghadap kendaraan yang datang
            f.kotak(-.08f, .08f, 0, 3.6f, -.08f, .08f, rgb(70, 72, 78));
            f.kotak(-.26f, .26f, 3.3f, 4.7f, -.2f, .16f, rgb(24, 24, 28));
            int w = warnaLampu(i, j, sumbu);
            Pakai nyala_(CAHAYA);
            cakram(f, 0, 4.42f, .175f, .17f, w == 0 ? rgb(255, 40, 30) : rgb(80, 22, 20));
            cakram(f, 0, 4.0f, .175f, .17f, w == 1 ? rgb(255, 210, 30) : rgb(84, 66, 20));
            cakram(f, 0, 3.58f, .175f, .17f, w == 2 ? rgb(40, 255, 90) : rgb(20, 72, 32));
        }
    }
}

static Jalur jalurAcak(float px, float pz, float dmin, float dmaks) {
    for (int coba = 0; coba < 200; coba++) {
        Jalur j;
        j.sumbu = lempar() & 1; j.arah = lempar() & 1 ? 1 : -1;
        j.garis = (int)floorf((j.sumbu ? pz : px) / BLOK + .5f) + (int)(lempar() % 3) - 1;
        j.s = (j.sumbu ? px : pz) + (int)(lempar() % (int)(dmaks * 2)) - dmaks;
        float x, z, h; posisi(j, 3, x, z, h);
        float d = hypotf(x - px, z - pz);
        if (d >= dmin && d <= dmaks && ruasAda(j.sumbu, j.garis, j.s)) return j;
    }
    return {0, 8, 1, 20};
}
// maju sepanjang jalan; di persimpangan kadang belok, dan putar balik kalau buntu
static void jalan(Jalur &j, float d, int peluangBelok) {
    float lama = j.s; j.s += j.arah * d;
    float simpang = floorf((j.arah > 0 ? j.s : lama) / BLOK) * BLOK;
    if (!((lama - simpang) * (j.s - simpang) < 0)) return;
    int k = (int)(simpang / BLOK);
    if ((int)(lempar() % 100) < peluangBelok) {
        int a = lempar() & 1 ? 1 : -1;
        if (ruasAda(!j.sumbu, k, j.garis * BLOK + a * 10)) { j = {!j.sumbu, k, a, j.garis * BLOK}; return; }
    }
    if (!ruasAda(j.sumbu, j.garis, simpang + j.arah * 10)) j.arah = -j.arah;
}
static void lahirMobil(Kendaraan &k, float px, float pz, float dmin) {
    for (int coba = 0; coba < 12; coba++) {
        k.j = jalurAcak(px, pz, dmin, 90);
        float x, z, h; posisi(k.j, 3.5f, x, z, h);
        bool kosong = true;
        for (auto &o : lalin) if (&o != &k && fabsf(o.x - x) < 4 && fabsf(o.z - z) < 4) kosong = false;
        if (kosong) break;
    }
    unsigned a = lempar() % 100;
    k.jenis = a < 48 ? MOTOR : a < 74 ? SEDAN : a < 87 ? ANGKOT_LAIN : a < 93 ? BUS : BAJAJ;
    k.r = lempar(); k.macet = 0;
    k.maks = (k.jenis == MOTOR ? 9 : k.jenis == BUS || k.jenis == BAJAJ ? 5 : 7) + (k.r % 30) * .1f;
    k.laju = k.maks;
    posisi(k.j, k.jenis == MOTOR ? 4.7f : 2.9f, k.x, k.z, k.h);
}
static void lahirWarga(Warga &w, float px, float pz, float dmin) {
    w.j = jalurAcak(px, pz, dmin, 75);
    w.hp = 3; w.marah = w.jatuh = w.pukul = w.jeda = 0; w.kembali = false;
    w.sisi = lempar() & 1 ? 1 : -1; w.r = lempar(); w.laju = .9f + (w.r % 70) * .01f;
    posisi(w.j, w.sisi * 8.5f, w.x, w.z, w.h);
}
static void mulaiRamai(float px, float pz) {
    for (auto &k : lalin) lahirMobil(k, px, pz, 14);
    for (auto &w : warga) lahirWarga(w, px, pz, 5);
}
static float halus(float a, float b, float t) { return a + (b - a) * t; }
static void gerakRamai(float px, float pz, float dt) {
    waktu += dt;
    float t = dt * 7 > 1 ? 1 : dt * 7;
    for (int i = 0; i < MOBIL_N; i++) {
        Kendaraan &k = lalin[i];
        if (hypotf(k.x - px, k.z - pz) > 105) lahirMobil(k, px, pz, 55);
        float fx = sinf(k.h), fz = cosf(k.h), bebas = 99;
        bool antre = false;
        auto cek = [&](float ox, float oz, float pj, float oh) {      // jarak kosong di depan
            float dx = ox - k.x, dz = oz - k.z, m = dx * fx + dz * fz;
            if (m > .2f && m < 14 && fabsf(dx * fz - dz * fx) < 1.6f) {
                float sela = m - pj - setengah(k.jenis);
                if (sela < bebas) { bebas = sela; antre = cosf(oh - k.h) > .7f; }     // searah = antrean
            }
        };
        for (int n = 0; n < MOBIL_N; n++) if (n != i) cek(lalin[n].x, lalin[n].z, setengah(lalin[n].jenis), lalin[n].h);
        cek(px, pz, 2.4f, k.h);
        if (adaParkir) cek(parkirX, parkirZ, 2.4f, k.h);
        float mau = fminf(k.maks, fmaxf(0, (bebas - 1.2f) * 1.4f));
        float merah = jarakMerah(k.j, setengah(k.jenis));
        if (merah < 99) mau = fminf(mau, merah * 1.1f);
        if (antre || merah < 12) k.macet = 0;
        else k.macet = mau < .3f ? k.macet + dt : k.macet > 4 ? k.macet + dt : 0;
        if (k.macet > 4) { mau = 2; if (k.macet > 6) k.macet = 0; }          // urai saling kunci
        if (hypotf(k.x - px, k.z - pz) < 4.5f && bebas < 1) mau = 0;
        k.laju = halus(k.laju, mau, t);
        jalan(k.j, k.laju * dt, k.jenis == BUS ? 0 : 30);
        float x, z, h; posisi(k.j, k.jenis == MOTOR ? 4.7f : 2.9f, x, z, h);
        k.x = halus(k.x, x, t); k.z = halus(k.z, z, t);
        k.h += remainderf(h - k.h, 6.2831853f) * t;
    }
    for (auto &w : warga) {
        if (hypotf(w.x - px, w.z - pz) > 90) lahirWarga(w, px, pz, 50);
        if (w.marah || w.jatuh > 0 || w.kembali) continue;
        jalan(w.j, jarakMerah(w.j, 0) < 1.5f ? 0 : w.laju * dt, 0);     // ikut lampu saat menyeberang
        float x, z, h; posisi(w.j, w.sisi * 8.5f, x, z, h);
        w.x = x; w.z = z; w.h = h;
    }
}
static bool tabrakLalin(float x, float z, float lx, float lz) {   // hanya bila makin mendekat
    for (auto &k : lalin) {
        float dx = x - k.x, dz = z - k.z, m = dx * sinf(k.h) + dz * cosf(k.h), s = dx * cosf(k.h) - dz * sinf(k.h);
        float lebar = k.jenis == MOTOR ? .7f : 1.6f;
        if (fabsf(m) < setengah(k.jenis) + .3f && fabsf(s) < lebar && hypotf(dx, dz) < hypotf(lx - k.x, lz - k.z)) return true;
    }
    return false;
}
static void kendaraan(const Kendaraan &k, float jarak) {
    Bingkai f(k.x, k.z, k.h);
    Pakai cat_(CAT_MOBIL);
    if (k.jenis == MOTOR) {
        modelMotor(f, CAT[k.r % 8], jarak < 30);
        manusia(f, k.r, 2, 0, .06f);
        if (k.r % 4 == 0 && jarak < 40) { V q = f.p(0, 0, -.46f); Bingkai d(q.x, q.z, k.h); manusia(d, k.r / 3, 2, 0, .08f); ruas(d, 0, 1.66f, 0, .14f, .16f, 0, 1.92f, -.01f, .09f, .1f, rgb(40, 140, 70), 8); }   // penumpang ojek
        const uint32_t helm = k.r & 8 ? rgb(34, 36, 42) : rgb(40, 140, 70);
        ruas(f, 0, 1.66f, 0, .13f, .15f, 0, 1.8f, -.01f, .16f, .18f, helm, 8);
        ruas(f, 0, 1.8f, -.01f, .16f, .18f, 0, 1.93f, -.01f, .07f, .08f, helm, 8);
        return;
    }
    if (k.jenis == BAJAJ) { modelBajaj(f, jarak < 40); return; }
    static const uint32_t cat[] = {0x80D8D8D4u, 0x8030303Au, 0x809C2420u, 0x802C5490u, 0x80A8ACB0u, 0x80386850u};
    static const int mobil[] = {0, 3, 3, 4, 5};
    int tipe = k.jenis == BUS ? 2 : k.jenis == ANGKOT_LAIN ? 1 : mobil[(k.r >> 3) % 5];
    uint32_t c = tipe == 2 ? rgb(188, 40, 44) : tipe == 1 ? (k.r & 1 ? rgb(46, 110, 190) : rgb(52, 140, 80)) : cat[k.r % 6];
    modelRoda4(f, tipe, c, jarak < 35, k.r);
}
static void gambarRamai(float px, float pz) {
    auto tampak = [](float x, float z, float jauh) { float dx = x - kam.x, dz = z - kam.z; return dx * ks + dz * kc > 1.5f && hypotf(dx, dz) < jauh; };
    float dekatKam = hypotf(px - kam.x, pz - kam.z) - 2;
    auto halang = [&](const Kendaraan &k) {        // jangan menutupi angkot dari kamera
        float dx = k.x - kam.x, dz = k.z - kam.z;
        return dx * ks + dz * kc < dekatKam && fabsf(dx * kc - dz * ks) < 3.5f;
    };
    for (auto &k : lalin) if (tampak(k.x, k.z, 110 * mutu) && !halang(k)) kendaraan(k, hypotf(k.x - px, k.z - pz) / mutu);
    for (auto &w : warga) if (tampak(w.x, w.z, 65 * mutu)) {
        Bingkai f(w.x, w.z, w.h);
        bool diam = !w.marah && !w.kembali && jarakMerah(w.j, 0) < 1.5f;
        if (w.jatuh > 0) tergeletak(f, w.r);
        else manusia(f, w.r, w.pukul > 0 ? 3 : w.marah > 0 && hypotf(w.x - px, w.z - pz) < 1.6f ? 5 : 0, diam ? 0 : waktu * (w.marah ? 12 : w.laju * 4.6f) + (w.r % 7));
    }
}
