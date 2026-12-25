// Model kendaraan berbodi lengkung: penampang bersudut tumpul yang disambung dari belakang ke depan.
#pragma once

struct Pot { float w, yb, yt, hb, ht; };   // posisi, tinggi bawah/atas, setengah lebar bawah/atas

static void penampang(const Bingkai &f, const Pot &p, V *o) {   // 8 titik keliling
    float c = fminf(.16f, (p.yt - p.yb) * .3f);
    const float u[8] = {-p.hb + c, -p.hb, -p.ht, -p.ht + c, p.ht - c, p.ht, p.hb, p.hb - c};
    const float y[8] = {p.yb, p.yb + c, p.yt - c, p.yt, p.yt, p.yt - c, p.yb + c, p.yb};
    for (int i = 0; i < 8; i++) o[i] = f.p(u[i], y[i], p.w);
}
// kabin = true: sisi dan bidang miring jadi kaca, bidang datar tetap cat (atap)
static void bodi(const Bingkai &f, const Pot *p, int n, uint32_t c, bool kabin = false) {
    const uint32_t kaca = rgb(52, 76, 98);
    static const float t[8] = {.55f, .8f, .96f, 1.12f, .96f, .8f, .55f, .4f};
    V a[8], b[8];
    for (int i = 0; i + 1 < n; i++) {
        penampang(f, p[i], a); penampang(f, p[i + 1], b);
        bool miring = fabsf(p[i + 1].yt - p[i].yt) > .25f;
        for (int k = 0; k < 8; k++) {
            bool jendela = kabin && (k == 1 || k == 5 || (k >= 2 && k <= 4 && miring));
            Pakai m(jendela ? KACA_B : CAT_MOBIL);
            segi4(a[k], a[(k + 1) % 8], b[(k + 1) % 8], b[k], jendela ? kaca : gelap(c, t[k]));
        }
    }
    penampang(f, p[0], a); poligon(a, 8, gelap(c, .72f));
    penampang(f, p[n - 1], b); poligon(b, 8, gelap(c, .9f));
}
static void rodaBulat(const Bingkai &f, float u, float w, float r, float tebal, int n) {
    Pakai p(POLOS);
    float luar = u > 0 ? u + tebal : u - tebal, velg = luar + (u > 0 ? .012f : -.012f);
    for (int i = 0; i < n; i++) {
        float a = i * 6.2831853f / n, b = (i + 1) * 6.2831853f / n;
        float y0 = r + sinf(a) * r, w0 = w + cosf(a) * r, y1 = r + sinf(b) * r, w1 = w + cosf(b) * r;
        segi4(f.p(u - tebal, y0, w0), f.p(u + tebal, y0, w0), f.p(u + tebal, y1, w1), f.p(u - tebal, y1, w1), rgb(30, 30, 33));
        for (int s = -1; s <= 1; s += 2) segi3(f.p(u + s * tebal, r, w), f.p(u + s * tebal, y0, w0), f.p(u + s * tebal, y1, w1), rgb(22, 22, 24));
        segi3(f.p(velg, r, w), f.p(velg, r + sinf(a) * r * .6f, w + cosf(a) * r * .6f), f.p(velg, r + sinf(b) * r * .6f, w + cosf(b) * r * .6f), i & 1 ? rgb(190, 194, 200) : rgb(128, 132, 140));
    }
    if (n >= 12) {
        V h[8]; for (int i = 0; i < 8; i++) h[i] = f.p(velg + (u > 0 ? .012f : -.012f), r + sinf(i * .785398f) * r * .17f, w + cosf(i * .785398f) * r * .17f);
        poligon(h, 8, rgb(70, 72, 80));
    }
}
static void cakram(const Bingkai &f, float u, float y, float w, float r, uint32_t c) {   // lampu bulat hadap depan/belakang
    V p[8];
    for (int i = 0; i < 8; i++) p[i] = f.p(u + cosf(i * .785398f) * r, y + sinf(i * .785398f) * r, w);
    poligon(p, 8, c);
}
static void modelMotor(const Bingkai &f, uint32_t c, bool detail) {
    const uint32_t hitam = rgb(28, 28, 32), krom = rgb(170, 174, 182);
    f.bayangan(-.2f, .2f, -.8f, .8f, .8f);
    int n = detail ? 12 : 8;
    rodaBulat(f, 0, -.62f, .31f, .07f, n); rodaBulat(f, 0, .66f, .31f, .06f, n);
    const Pot buntut[] = {{-.86f, .66f, .8f, .06f, .05f}, {-.55f, .5f, .84f, .2f, .14f}, {-.1f, .38f, .78f, .21f, .15f}, {.14f, .34f, .52f, .15f, .13f}};
    const Pot jok[] = {{-.72f, .82f, .9f, .1f, .08f}, {-.35f, .82f, .94f, .15f, .12f}, {.06f, .76f, .86f, .1f, .07f}};
    const Pot tameng[] = {{.14f, .34f, .5f, .15f, .14f}, {.34f, .36f, .82f, .23f, .18f}, {.47f, .62f, 1.08f, .16f, .11f}, {.52f, .82f, 1.0f, .07f, .05f}};
    const Pot spatbor[] = {{.38f, .54f, .62f, .08f, .05f}, {.66f, .64f, .72f, .1f, .06f}, {.93f, .52f, .58f, .06f, .03f}};
    bodi(f, buntut, 4, c); bodi(f, jok, 3, hitam); bodi(f, tameng, 4, c); bodi(f, spatbor, 3, c);
    ruas(f, 0, .31f, .66f, .045f, .045f, 0, 1.1f, .44f, .045f, .045f, krom, 5);             // garpu
    f.kotak(-.36f, .36f, 1.1f, 1.15f, .4f, .45f, hitam);                                    // setang
    cakram(f, 0, 1.0f, .54f, .09f, rgb(255, 242, 190));
    cakram(f, 0, .72f, -.87f, .06f, rgb(220, 30, 26));
    ruas(f, .16f, .34f, -.2f, .05f, .05f, .18f, .4f, -.85f, .06f, .06f, krom, 6);           // knalpot
    if (detail) {
        f.kotak(-.11f, .11f, .5f, .63f, -.9f, -.87f, hitam);
        f.kotak(-.06f, .06f, 1.15f, 1.2f, .44f, .52f, hitam);
        for (int k = -1; k <= 1; k += 2) {
            cakram(f, k * .14f, .9f, .52f, .035f, rgb(245, 150, 30));
            cakram(f, k * .13f, .74f, -.88f, .03f, rgb(245, 150, 30));
            f.kotak(k * .2f - .08f, k * .2f + .08f, .3f, .34f, -.08f, .24f, hitam);
        }
    }
    if (detail) for (int s = -1; s <= 1; s += 2) {
        ruas(f, s * .28f, 1.15f, .42f, .012f, .012f, s * .36f, 1.3f, .4f, .012f, .012f, hitam, 4);
        f.kotak(s * .36f - .06f, s * .36f + .06f, 1.28f, 1.35f, .39f, .41f, krom);
    }
}
// mobil, angkot, bus: satu rangka. tipe 0 sedan, 1 angkot, 2 bus, 3 MPV, 4 hatchback, 5 pikap
static void modelRoda4(const Bingkai &f, int tipe, uint32_t c, bool detail, unsigned nomor = 0) {
    const uint32_t hitam = rgb(30, 30, 34), krom = rgb(200, 204, 212), sein = rgb(245, 150, 30), merah = rgb(214, 34, 28), putih = rgb(232, 232, 226);
    bool bus = tipe == 2, sedan = tipe == 0, pikap = tipe == 5, angkot = tipe == 1;
    float P = bus ? 4.2f : tipe == 4 ? 1.8f : 2.1f, L = bus ? 1.3f : .95f, yb = .36f, yp = bus ? 1.25f : 1.02f, r = bus ? .48f : .36f;
    float as = P * .64f, hidung = sedan ? .82f : bus ? yp : .9f, t = bus ? 2.75f : angkot ? 2.05f : tipe == 3 ? 1.78f : pikap ? 1.85f : 1.6f;
    f.bayangan(-L, L, -P, P, t);
    for (int s = -1; s <= 1; s += 2) for (int d = -1; d <= 1; d += 2) rodaBulat(f, s * (L - .1f), d * as, r, .13f, detail ? 12 : 8);
    const Pot bawah[] = {{-P, .5f, yp - .14f, L - .2f, L - .26f}, {-P + .22f, yb, yp, L, L - .05f}, {P - .75f, yb, yp, L, L - .05f},
                         {P - .18f, yb, hidung, L - .04f, L - .12f}, {P, .48f, hidung - .16f, L - .24f, L - .3f}};
    bodi(f, bawah, 5, c);
    float blk, dpn;                                              // batas atap belakang dan depan
    if (sedan) { blk = -.95f; dpn = .25f; const Pot k[] = {{-1.5f, yp, yp + .03f, .9f, .86f}, {blk, yp, t, .9f, .7f}, {dpn, yp, t, .9f, .7f}, {1.02f, yp, yp + .03f, .9f, .84f}}; bodi(f, k, 4, c, true); }
    else {
        blk = bus ? -P + .4f : pikap ? -.05f : -P + .35f;
        dpn = bus ? P - .5f : angkot ? P - .95f : .35f;
        float ekor = pikap ? -.2f : -P + .08f, muka = bus ? P - .1f : angkot ? P - .2f : 1.15f;
        const Pot k[] = {{ekor, yp, pikap ? t - .1f : t - .34f, L - .06f, L - .14f}, {blk, yp, t, L - .05f, L - .18f}, {dpn, yp, t, L - .05f, L - .18f}, {muka, yp, bus ? 2.2f : yp + .04f, L - .08f, L - .16f}};
        bodi(f, k, 4, bus ? putih : c, true);
    }
    if (pikap) {                                                 // bak terbuka berisi muatan
        for (int s = -1; s <= 1; s += 2) f.kotak(s * (L - .06f) - .05f, s * (L - .06f) + .05f, yp, yp + .34f, -P + .08f, -.25f, c);
        f.kotak(-L + .05f, L - .05f, yp, yp + .34f, -P + .05f, -P + .14f, c);
        for (int i = 0; i < 4; i++) { float u = i & 1 ? .4f : -.4f, w = i < 2 ? -1.5f : -.75f; ruas(f, u, yp, w, .36f, .34f, u, yp + .45f, w, .22f, .2f, rgb(196, 176, 130), 7); }
    }
    if (!detail) return;
    for (int s = -1; s <= 1; s += 2) {
        for (int d = -1; d <= 1; d += 2)                          // lengkung spatbor dan karet lumpur
            for (int i = 0; i < 6; i++) {
                float a = i * .5236f, b = a + .5236f, u = s * (L + .012f), R = r + .09f;
                segi4(f.p(u, r + sinf(a) * r, d * as + cosf(a) * r), f.p(u, r + sinf(a) * R, d * as + cosf(a) * R),
                      f.p(u, r + sinf(b) * R, d * as + cosf(b) * R), f.p(u, r + sinf(b) * r, d * as + cosf(b) * r), hitam);
            }
        f.kotak(s * (L - .12f) - .12f, s * (L - .12f) + .12f, .2f, .52f, -as - r - .12f, -as - r - .08f, hitam);
        f.sisi(s * (L + .01f), yb, yb + .12f, -as + r + .1f, as - r - .1f, hitam);                 // lis bawah
        f.sisi(s * (L - .03f), yp - .01f, yp + .035f, blk - .2f, dpn + .5f, sedan ? krom : hitam);  // lis kaca
        float tepi = s * (L - (sedan ? .23f : .17f)), atas = t - .14f;
        int pilar = bus ? 7 : pikap ? 2 : 3;
        for (int i = 0; i < pilar; i++) {                         // tiang jendela, garis pintu, gagang
            float w = blk + (dpn - blk) * i / (pilar - 1);
            ruas(f, s * (L - .04f), yp, w, .03f, .045f, tepi, atas, w, .03f, .045f, i == pilar - 1 || i == 0 ? gelap(c, .85f) : hitam, 4);
            f.sisi(s * (L + .006f), .48f, yp - .04f, w - .01f, w + .01f, gelap(c, .45f));
            if (i && !bus) f.kotak(s * (L + .01f) - .015f, s * (L + .01f) + .015f, yp - .17f, yp - .12f, w - .36f, w - .16f, krom);
        }
        float ws = sedan ? .88f : bus ? P - .35f : angkot ? P - .55f : .92f;                        // spion bertangkai
        ruas(f, s * (L - .05f), yp + .06f, ws, .025f, .025f, s * (L + .18f), yp + .14f, ws, .025f, .025f, hitam, 4);
        const Pot sp[] = {{ws - .07f, yp + .08f, yp + .24f, .07f, .06f}, {ws + .08f, yp + .1f, yp + .22f, .04f, .03f}};
        Bingkai m(f.p(s * (L + .24f), 0, 0).x, f.p(s * (L + .24f), 0, 0).z, atan2f(f.s, f.c)); bodi(m, sp, 2, c);
        // lampu depan, sein, lampu belakang
        f.depan(s * (L - .46f) - .19f, s * (L - .46f) + .19f, hidung - .34f, hidung - .18f, P + .006f, krom);
        cakram(f, s * (L - .5f), hidung - .26f, P + .014f, .07f, rgb(255, 250, 215));
        f.depan(s * (L - .34f) - .05f, s * (L - .34f) + .05f, hidung - .32f, hidung - .2f, P + .016f, sein);
        float tg = tipe == 3 || tipe == 4 ? .42f : .2f;
        f.depan(s * (L - .34f) - .08f, s * (L - .34f) + .08f, yp - .12f - tg, yp - .12f, -P - .012f, merah);
        f.depan(s * (L - .34f) - .06f, s * (L - .34f) + .06f, yp - .18f - tg, yp - .12f - tg, -P - .016f, sein);
        if (tipe == 3) ruas(f, s * .6f, t + .05f, blk + .1f, .03f, .03f, s * .6f, t + .05f, dpn - .1f, .03f, .03f, krom, 4);   // rel atap
    }
    f.kotak(-L + .18f, L - .18f, .38f, .55f, P - .1f, P + .07f, hitam);        // bumper
    f.kotak(-L + .18f, L - .18f, .38f, .55f, -P - .07f, -P + .1f, hitam);
    f.depan(-.3f, .3f, .57f, hidung - .2f, P + .012f, rgb(40, 42, 48));       // gril berbilah
    for (float y = .61f; y < hidung - .22f; y += .07f) f.depan(-.28f, .28f, y, y + .022f, P + .018f, krom);
    cakram(f, 0, (hidung + .37f) / 2, P + .026f, .05f, krom);
    for (int s = -1; s <= 1; s += 2) f.depan(s * .45f - .06f, s * .45f + .06f, .43f, .5f, P + .075f, putih);  // lampu kabut
    ruas(f, -.5f, .34f, -P + .2f, .05f, .05f, -.5f, .34f, -P - .16f, .05f, .05f, rgb(120, 122, 126), 6);     // knalpot
    f.depan(-.27f, .27f, .42f, .55f, P + .08f, hitam);                        // pelat nomor
    f.depan(-.27f, .27f, .6f, .75f, -P - .016f, hitam);
    if (hypotf(f.x - kam.x, f.z - kam.z) < 20) {
        char pelat[12]; snprintf(pelat, sizeof pelat, "B %u %c%c", 1000 + nomor % 8999, 'A' + nomor % 26, 'A' + (nomor >> 5) % 26);
        tulis(f, pelat, 0, .485f, P + .085f, -1, 0, .09f, .5f, putih);
        tulis(f, pelat, 0, .675f, -P - .02f, 1, 0, .1f, .5f, putih);
    }
    if (angkot) {                                                // pintu terbuka, strip, papan trayek, rak
        f.sisi(-L - .012f, .45f, yp + .72f, -.1f, .75f, rgb(24, 22, 24));
        for (int s = -1; s <= 1; s += 2) { f.sisi(s * (L + .016f), .72f, .8f, -as + r + .15f, -.15f, rgb(240, 200, 40)); ruas(f, s * .6f, t + .07f, blk, .03f, .03f, s * .6f, t + .07f, dpn - .1f, .03f, .03f, hitam, 4); }
        f.kotak(-.38f, .38f, t, t + .2f, dpn - .06f, dpn + .06f, rgb(240, 200, 40));
        tulis(f, "M 01", 0, t + .1f, dpn + .065f, -1, 0, .12f, .6f, hitam);
    }
    if (bus) {                                                   // pintu, AC atap, papan tujuan
        const Pot ac[] = {{-2.0f, t, t + .08f, .7f, .65f}, {-1.7f, t, t + .26f, .75f, .65f}, {.6f, t, t + .26f, .75f, .65f}, {.9f, t, t + .08f, .7f, .65f}};
        bodi(f, ac, 4, putih);
        for (float w = -1.2f; w < 3; w += 3.0f) { f.sisi(-L - .014f, .5f, 2.2f, w, w + .9f, hitam); f.sisi(-L - .02f, .6f, 2.1f, w + .43f, w + .47f, krom); }
        f.depan(-.7f, .7f, 2.28f, 2.56f, P - .28f, hitam);
        tulis(f, "1 BLOK M - KOTA", 0, 2.42f, P - .27f, -1, 0, .14f, 1.3f, sein);
        tulis(f, "TRANSJAKARTA", 0, .9f, -P - .02f, 1, 0, .2f, 2.0f, putih);
    }
}
static void modelBajaj(const Bingkai &f, bool detail) {
    const uint32_t biru = rgb(36, 96, 176), hitam = rgb(30, 30, 34);
    f.bayangan(-.7f, .7f, -1.3f, 1.3f, 1.6f);
    int n = detail ? 12 : 8;
    rodaBulat(f, -.6f, -.8f, .27f, .1f, n); rodaBulat(f, .6f, -.8f, .27f, .1f, n); rodaBulat(f, 0, 1.05f, .27f, .08f, n);
    const Pot bawah[] = {{-1.3f, .45f, .95f, .62f, .6f}, {-1.05f, .3f, 1.08f, .74f, .72f}, {.35f, .3f, .8f, .74f, .7f}, {.95f, .5f, 1.05f, .42f, .34f}, {1.25f, .62f, .9f, .18f, .12f}};
    const Pot kab[] = {{-1.25f, 1.0f, 1.55f, .66f, .6f}, {-1.0f, 1.0f, 1.82f, .7f, .56f}, {.55f, .9f, 1.82f, .66f, .52f}, {.98f, .9f, 1.1f, .4f, .34f}};
    bodi(f, bawah, 5, biru); bodi(f, kab, 4, biru, true);
    cakram(f, 0, .8f, 1.262f, .1f, rgb(255, 244, 196));
    if (detail) {
        for (int k = -1; k <= 1; k += 2) {
            f.sisi(k * .75f, .7f, .8f, -1.0f, .3f, rgb(240, 200, 40));
            f.sisi(k * .72f, .5f, 1.5f, -.45f, .15f, hitam);
            f.kotak(k * .56f - .05f, k * .56f + .05f, 1.15f, 1.3f, .72f, .8f, hitam);
        }
        ruas(f, -.2f, 1.14f, .97f, .012f, .012f, .2f, 1.42f, .84f, .012f, .012f, hitam, 4);
        f.depan(-.24f, .24f, .5f, .64f, -1.32f, hitam);
    }
    for (int s = -1; s <= 1; s += 2) cakram(f, s * .45f, .7f, -1.31f, .08f, rgb(214, 34, 28));
}
