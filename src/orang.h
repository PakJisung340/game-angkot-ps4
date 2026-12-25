// Model manusia: proporsi wajar, berwajah, berjalan, duduk, dengan tingkat detail menurut jarak.
#pragma once

static float waktu = 0, mutu = 1;                    // mutu < 1: detail dikurangi supaya lancar                              // detik permainan, untuk animasi

// penampang lonjong dari (u0,y0,w0) ke (u1,y1,w1); ru = setengah lebar, rw = setengah tebal
static void ruas(const Bingkai &f, float u0, float y0, float w0, float ru0, float rw0,
                 float u1, float y1, float w1, float ru1, float rw1, uint32_t col, int n) {
    for (int i = 0; i < n; i++) {
        float a = (i + .5f) * 6.2831853f / n, b = a + 6.2831853f / n;
        float k = .82f + .18f * cosf((a + b) / 2 - .9f);            // sisi kena matahari lebih terang
        segi4(f.p(u0 + cosf(a) * ru0, y0, w0 + sinf(a) * rw0), f.p(u0 + cosf(b) * ru0, y0, w0 + sinf(b) * rw0),
              f.p(u1 + cosf(b) * ru1, y1, w1 + sinf(b) * rw1), f.p(u1 + cosf(a) * ru1, y1, w1 + sinf(a) * rw1), gelap(col, k));
    }
}

// pose: 0 berdiri/jalan, 1 melambai, 2 duduk. y0 = tinggi alas, langkah = fase ayunan (0 = diam)
static void manusia(const Bingkai &f, unsigned r, int pose, float langkah, float y0 = 0) {
    float jarak = hypotf(f.x - kam.x, f.z - kam.z) / mutu;
    static const uint32_t baju[] = {0x80D8D6D0u, 0x80A83838u, 0x80386498u, 0x80B88C3Cu, 0x80685080u, 0x80308060u, 0x80303238u, 0x80D07850u};
    static const uint32_t cln[] = {0x80283450u, 0x80383430u, 0x80606468u, 0x80786850u};
    static const uint32_t kul[] = {0x80B8805Au, 0x80A06C4Au, 0x80C8946Cu, 0x808C5C40u};
    r = acak(r + 77);
    int gaya = (r >> 4) % 5;                         // 0 pelajar, 1 ibu berkerudung, 2 bapak berpeci, 3 pria, 4 wanita
    uint32_t b = gaya == 0 ? rgb(218, 218, 214) : baju[r % 8], c = gaya == 0 ? rgb(96, 104, 122) : cln[(r >> 8) % 4];
    uint32_t kulit = kul[(r >> 11) % 4], rambut = rgb(26, 20, 18), sepatu = rgb(34, 28, 26);
    float t = .93f + ((r >> 16) % 15) * .01f;        // variasi tinggi badan
    if (pose != 2) f.bayangan(-.25f, .25f, -.14f, .14f, 1.7f * t);
    int n = jarak < 16 ? 8 : jarak < 34 ? 6 : 4;
    float ayun = sinf(langkah), P = y0 + .9f * t, B = y0 + 1.45f * t, K = y0 + 1.66f * t;   // pinggul, bahu, kepala
    for (int s = -1; s <= 1; s += 2) {
        float u = s * .11f;
        if (pose == 4 && s > 0) {                    // tendangan
            ruas(f, u, P, 0, .095f, .1f, u, P + .02f, .45f, .07f, .075f, c, n);
            ruas(f, u, P + .02f, .45f, .07f, .075f, u, P + .08f, .92f, .048f, .052f, c, n);
            f.kotak(u - .065f, u + .065f, P + .02f, P + .16f, .9f, 1.02f, sepatu);
        } else if (pose == 2) {                      // paha mendatar, betis turun
            ruas(f, u, P, 0, .09f, .09f, u, P, .4f, .07f, .07f, c, n);
            ruas(f, u, P, .4f, .07f, .07f, u, P - .45f, .42f, .055f, .055f, c, n);
        } else {
            float kaki = ayun * s * .28f, angkat = fmaxf(0, cosf(langkah) * s) * .09f * (langkah != 0);
            ruas(f, u, P, 0, .095f * t, .1f, u, y0 + .5f * t + angkat * .5f, kaki * .5f + angkat, .07f, .075f, c, n);
            ruas(f, u, y0 + .5f * t + angkat * .5f, kaki * .5f + angkat, .07f, .075f, u, y0 + .07f + angkat, kaki, .048f, .052f, c, n);
            if (jarak < 40) f.kotak(u - .065f, u + .065f, y0 + angkat, y0 + .08f + angkat, kaki - .07f, kaki + .15f, sepatu);
        }
        float bu = s * .24f, sw = -ayun * s * .22f;
        if (pose >= 3) {                             // kuda-kuda; pose 3 meninju dengan tangan kanan
            bool tinju = pose == 3 && s > 0;
            float sy = tinju ? B - .05f : B - .28f, sw2 = tinju ? .32f : .1f, tu = tinju ? .1f : s * .14f, tyy = tinju ? B : B - .02f, tw2 = tinju ? .72f : .32f;
            ruas(f, bu, B - .05f, 0, .065f, .065f, s * .26f, sy, sw2, .048f, .048f, b, n);
            ruas(f, s * .26f, sy, sw2, .042f, .042f, tu, tyy, tw2, .038f, .038f, kulit, n);
            f.kotak(tu - .055f, tu + .055f, tyy - .05f, tyy + .06f, tw2 - .02f, tw2 + .1f, kulit);
        } else if (pose == 1 && s > 0) {                    // tangan melambai
            float g = sinf(waktu * 7 + (r & 7)) * .12f;
            ruas(f, bu, B - .05f, 0, .065f, .065f, .42f, B - .02f, .02f, .048f, .048f, b, n);
            ruas(f, .42f, B - .02f, .02f, .042f, .042f, .44f + g, B + .34f, .06f, .03f, .03f, kulit, n);
        } else {
            float ty = pose == 2 ? P + .18f : P - .04f, tw = pose == 2 ? .26f : sw;
            ruas(f, bu, B - .05f, 0, .065f, .065f, s * .29f, y0 + 1.15f * t, tw * .4f, .048f, .048f, b, n);
            ruas(f, s * .29f, y0 + 1.15f * t, tw * .4f, .042f, .042f, s * .28f, ty, tw, .03f, .03f, kulit, n);
        }
    }
    ruas(f, 0, P - .06f, 0, .17f, .11f, 0, y0 + 1.1f * t, 0, .15f, .095f, gaya == 4 ? b : c, n);       // pinggul
    ruas(f, 0, y0 + 1.1f * t, 0, .15f, .095f, 0, y0 + 1.36f * t, 0, .23f, .13f, b, n);                  // dada
    ruas(f, 0, y0 + 1.36f * t, 0, .23f, .13f, 0, B + .05f, 0, .09f, .07f, b, n);                        // bahu
    ruas(f, 0, B, 0, .055f, .055f, 0, K - .08f, .01f, .05f, .05f, kulit, 4);                            // leher
    ruas(f, 0, K - .13f, .02f, .05f, .05f, 0, K - .03f, .01f, .105f, .11f, kulit, n);                   // dagu
    ruas(f, 0, K - .03f, .01f, .105f, .11f, 0, K + .09f, 0, .095f, .11f, kulit, n);
    uint32_t tutup = gaya == 1 ? baju[(r >> 20) % 8] : gaya == 2 ? rgb(20, 20, 24) : rambut;
    ruas(f, 0, K + .07f, -.01f, .112f, .125f, 0, K + (gaya == 2 ? .19f : .16f), -.01f, gaya == 2 ? .09f : .04f, gaya == 2 ? .11f : .05f, tutup, n);
    if (gaya == 1) ruas(f, 0, B - .12f, -.03f, .25f, .14f, 0, K + .08f, -.05f, .12f, .1f, tutup, n);
    else ruas(f, 0, K - (gaya == 4 ? .24f : .04f), -.07f, gaya == 4 ? .13f : .09f, .06f, 0, K + .09f, -.03f, .11f, .1f, rambut, n);
    if (gaya == 0 && jarak < 40) f.kotak(-.16f, .16f, y0 + 1.0f * t, y0 + 1.4f * t, -.28f, -.12f, rgb(34, 46, 84));
    if (jarak < 18) {                                // wajah
        for (int s = -1; s <= 1; s += 2) {
            f.depan(s * .042f - .019f, s * .042f + .019f, K + .005f, K + .027f, .123f, rgb(38, 26, 22));
            f.depan(s * .044f - .028f, s * .044f + .028f, K + .042f, K + .054f, .122f, rambut);
        }
        f.kotak(-.016f, .016f, K - .045f, K + .015f, .1f, .138f, gelap(kulit, .92f));
        f.depan(-.035f, .035f, K - .08f, K - .064f, .112f, rgb(140, 72, 66));
    }
}
static void tergeletak(const Bingkai &f, unsigned r) {      // terbaring telentang
    unsigned a = acak(r + 77);
    uint32_t b = (a & 1) ? rgb(168, 56, 56) : rgb(56, 100, 152), c = rgb(44, 52, 76), kulit = rgb(176, 122, 86);
    for (int s = -1; s <= 1; s += 2) {
        ruas(f, s * .12f, .1f, -.9f, .06f, .06f, s * .1f, .14f, -.1f, .09f, .09f, c, 6);
        ruas(f, s * .24f, .16f, .4f, .06f, .06f, s * .55f, .05f, .05f, .035f, .035f, kulit, 6);
    }
    ruas(f, 0, .15f, -.15f, .17f, .11f, 0, .17f, .45f, .22f, .13f, b, 8);
    ruas(f, 0, .16f, .5f, .07f, .07f, 0, .16f, .62f, .11f, .11f, kulit, 8);
    ruas(f, 0, .16f, .62f, .11f, .11f, 0, .16f, .8f, .07f, .07f, rgb(26, 20, 18), 8);
}
static void orang(float x, float z, unsigned r, bool lambai) {
    Bingkai f(x, z, atan2f(kam.x - x, kam.z - z));
    manusia(f, r, lambai ? 1 : 0, 0);
}
