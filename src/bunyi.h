// Memantau keadaan game tiap frame lalu membunyikan suara yang sesuai.
#pragma once

static unsigned undiBunyi = 5;
static float sembarang() { undiBunyi = acak(undiBunyi + 1237); return ((undiBunyi >> 8) % 1000) / 1000.f; }
static float jedaTeriak = 0;
static void teriak(const char *jenisnya, float keras = .95f, float geser = 0, bool penting = true) {
    if (jedaTeriak > 0 && !penting) return;
    if (bunyiAktif(S_TERIAK) && !penting) return;
    int n = 0; char k[24];
    for (;; n++) { snprintf(k, sizeof k, "%s%d", jenisnya, n); if (!klip(PAK_NPC, k).d) break; }
    if (!n) return;
    snprintf(k, sizeof k, "%s%d", jenisnya, (int)(sembarang() * n) % n);
    putar(S_TERIAK, klip(PAK_NPC, k), keras, geser);
    jedaTeriak = 2;
}

static void bunyi(const Main &g, bool klaksonDitekan, float gas, float dt) {
    static bool awal = true; static int isi, uang, langkah, adeganLama, hp[WARGA_N]; static float v, darah, aksi, tWarga = 3, tNgetem = 8, tKlakson = 6, tTabrak = 0;
    static const char *teksLama = 0, *kabarLama = 0;
    const Pemain &p = orangku;
    if (awal) { isi = g.isi; uang = g.uang; v = g.v; darah = p.darah; for (int i = 0; i < WARGA_N; i++) hp[i] = warga[i].hp; awal = false; }
    jedaTeriak -= dt; tTabrak -= dt;

    if (cer.adegan) {                                            // adegan cerita: suara karakter
        const char *t = barisKini().teks;
        if (t != teksLama || cer.adegan != adeganLama) { teksLama = t; adeganLama = cer.adegan; diam(S_TERIAK); putar(S_DIALOG, klip(PAK_DIALOG, t), 1); }
        atur(S_ANGKOT, .05f, 0, .7f); atur(S_KOTA, .2f, 0, 1); atur(S_RIUH, .08f, 0, 1);
        for (int s = S_MOTOR; s <= S_BAJAJ; s++) atur(s, 0, 0, 1);
        isi = g.isi; uang = g.uang; v = g.v; kabarLama = g.kabar;
        return;
    }
    if (adeganLama) { adeganLama = 0; teksLama = 0; diam(S_DIALOG); }

    if (rmh.dalam) {                                             // suasana tenang di dalam rumah
        static bool tadiTidur = false;
        if (rmh.tidur > 0 && !tadiTidur) teriak("tidur");
        tadiTidur = rmh.tidur > 0;
        atur(S_ANGKOT, 0, 0, .7f); atur(S_KOTA, .05f, 0, 1); atur(S_RIUH, 0, 0, 1);
        for (int s = S_MOTOR; s <= S_BAJAJ; s++) atur(s, 0, 0, 1);
        uang = g.uang; kabarLama = g.kabar;
        return;
    }
    static int barisMakan = -1;
    if (makan.aktif) {                                           // suara penjual dan Jali saat makan
        if (makan.baris != barisMakan) { barisMakan = makan.baris; diam(S_TERIAK); putar(S_DIALOG, klip(PAK_DIALOG, MENU[LAPAK[makan.lapak].jenis].u[barisMakan].teks), 1); }
        atur(S_ANGKOT, 0, 0, .7f); atur(S_KOTA, .15f, 0, 1); atur(S_RIUH, .1f, 0, 1);
        for (int s = S_MOTOR; s <= S_BAJAJ; s++) atur(s, 0, 0, 1);
        uang = g.uang; kabarLama = g.kabar;
        return;
    }
    if (barisMakan >= 0) { barisMakan = -1; diam(S_DIALOG); uang = g.uang; }

    float px = p.jalan ? p.x : g.x, pz = p.jalan ? p.z : g.z;
    auto arahDari = [&](float x, float z, float &d) {            // jarak dan kiri/kanan menurut kamera
        float dx = x - px, dz = z - pz; d = hypotf(dx, dz);
        return d < .5f ? 0.f : (dx * kc - dz * ks) / d;
    };

    float d, geser = arahDari(g.x, g.z, d), laju = fabsf(g.v);    // mesin angkot
    if (p.jalan) atur(S_ANGKOT, .22f * fmaxf(0, 1 - d / 30), geser, .75f);
    else atur(S_ANGKOT, .2f + .12f * gas + .06f * fminf(laju / 14, 1), 0, .75f + laju / 14 + .15f * gas);

    float pasar = jenis((int)floorf(px / BLOK), (int)floorf(pz / BLOK)) == PASAR ? 1 : 0;
    int orangDekat = 0; for (auto &w : warga) if (hypotf(w.x - px, w.z - pz) < 25) orangDekat++;
    atur(S_KOTA, .12f + .16f * siang, 0, 1);
    atur(S_RIUH, fminf(.4f, .04f + orangDekat * .025f + pasar * .2f) * (.3f + .7f * siang), 0, 1);

    for (int jn = 0; jn < 4; jn++) {                             // satu suara untuk tiap jenis yang terdekat
        static const int kendaraanJn[] = {MOTOR, SEDAN, BUS, BAJAJ};
        const Kendaraan *dekat = 0; float jd = 32;
        for (auto &k : lalin) {
            bool cocok = k.jenis == kendaraanJn[jn] || (kendaraanJn[jn] == SEDAN && k.jenis == ANGKOT_LAIN);
            float j = hypotf(k.x - px, k.z - pz);
            if (cocok && j < jd) { jd = j; dekat = &k; }
        }
        if (!dekat) { atur(S_MOTOR + jn, 0, 0, 1); continue; }
        float g2 = arahDari(dekat->x, dekat->z, d), dkt = 1 - d / 32;
        atur(S_MOTOR + jn, dkt * dkt * (.15f + .25f * fminf(dekat->laju / 7, 1)), g2, .8f + dekat->laju / 20);
    }

    if (klaksonDitekan && !p.jalan) efek("klakson", .55f);
    if ((tKlakson -= dt) <= 0) { tKlakson = 5 + sembarang() * 10; efek("klakson", .07f + sembarang() * .08f, sembarang() * 2 - 1, .8f + sembarang() * .5f); }

    if (!p.jalan && tTabrak <= 0 && fabsf(v) > 2 && v * g.v < 0) { tTabrak = 1; efek("tabrak", .8f); teriak(g.isi ? "tabrak" : "serempet"); }
    if (g.isi > isi) teriak("naik");
    else if (g.isi < isi) { teriak("turun"); efek("koin", .5f); }
    else if (g.uang > uang) efek("koin", .5f);

    if (g.kabar != kabarLama) {
        kabarLama = g.kabar;
        if (strstr(g.kabar, "LAMPU MERAH")) teriak("merah");
        else if (strstr(g.kabar, "KESEREMPET")) { efek("tabrak", .5f); teriak("serempet"); }
        else if (strstr(g.kabar, "PINGSAN")) teriak("pingsan");
        else if (strstr(g.kabar, "PREMAN MENGHADANG")) teriak("preman");
    }

    if (p.jalan && p.aksi > aksi + .1f) efek("ayun", .35f);
    for (int i = 0; i < WARGA_N; i++) {                          // yang kena pukul bereaksi
        Warga &w = warga[i];
        if (w.hp < hp[i]) { float g2 = arahDari(w.x, w.z, d); efek("pukul", .9f, g2); teriak(w.jatuh > 0 ? "ko" : (w.r & 1) ? "lawan" : "kabur", .9f, g2); }
        hp[i] = w.hp;
    }
    if (p.darah < darah - 1) { efek("pukul", .7f); teriak("sakit", .9f, 0, false); }
    int lk = (int)(p.langkah / 3.1416f);
    if (p.jalan && p.langkah > 0 && lk != langkah) efek("langkah", .22f, 0, .9f + sembarang() * .2f);
    langkah = lk;

    if ((tWarga -= dt) <= 0) {                                   // celoteh pedagang dan pejalan kaki
        tWarga = 5 + sembarang() * 6;
        for (auto &w : warga) {
            float g2 = arahDari(w.x, w.z, d);
            if (d < 20 && !w.marah && w.jatuh <= 0) { teriak("warga", .25f + .45f * (1 - d / 20), g2, false); break; }
        }
    }
    if (p.jalan || g.isi >= g.kursi || laju > 1) tNgetem = 6;    // ngetem: kenek memanggil penumpang
    else if ((tNgetem -= dt) <= 0) { tNgetem = 10 + sembarang() * 6; teriak("ngetem", .7f, 0, false); }

    isi = g.isi; uang = g.uang; v = g.v; darah = p.darah; aksi = p.aksi;
}
