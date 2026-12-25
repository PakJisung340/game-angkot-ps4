// Turun dari angkot, jalan kaki, dan berkelahi.
#pragma once

struct Pemain { bool jalan = false; float x, z, h, darah = 100, aksi = 0, langkah = 0, pingsan = 0, kebal = 0; int jurus = 3; };
static Pemain orangku;
static unsigned rupaPemain() { unsigned r = 1; while ((acak(r + 77) >> 4) % 5 != 3) r++; return r; }

static void geser(float &x, float &z, float dx, float dz) {     // gerak dengan tabrakan tembok
    if (!nabrak(x + dx, z)) x += dx;
    if (!nabrak(x, z + dz)) z += dz;
}
static void serang(Main &g, int jurus) {
    Pemain &p = orangku;
    for (auto &w : warga) {
        float dx = w.x - p.x, dz = w.z - p.z, d = hypotf(dx, dz);
        if (w.jatuh > 0 || d > (jurus == 4 ? 1.9f : 1.6f) || dx * sinf(p.h) + dz * cosf(p.h) < d * .5f) continue;
        w.hp -= jurus == 4 ? 2 : 1;
        geser(w.x, w.z, dx / (d + .01f) * .5f, dz / (d + .01f) * .5f);
        if (w.hp <= 0) { w.jatuh = 8; w.marah = 0; g.kabar = "K.O.! DIA TUMBANG"; }
        else if (w.r & 1) { w.marah = 12; g.kabar = "DIA MELAWAN!"; }
        else { w.marah = -7; g.kabar = "DIA KABUR!"; }
        return;                                                  // satu serangan, satu sasaran
    }
}
static void turunNaik(Main &g) {
    Pemain &p = orangku;
    if (!p.jalan) {
        if (fabsf(g.v) > 1.5f) { g.kabar = "BERHENTI DULU SEBELUM TURUN"; return; }
        Bingkai f(g.x, g.z, g.h);
        for (float u : {-2.0f, 2.0f}) {                         // pintu kiri dulu
            V q = f.p(u, 0, 0);
            if (nabrak(q.x, q.z)) continue;
            p.jalan = true; p.x = q.x; p.z = q.z; p.h = g.h; g.v = 0; g.kabar = "KOTAK: PUKUL  BULAT: TENDANG";
            return;
        }
    } else if (hypotf(g.x - p.x, g.z - p.z) < 4) { p.jalan = false; g.kabar = "KEMBALI MENYETIR"; }
    else g.kabar = "DEKATI ANGKOT UNTUK NAIK";
}
static void majuKaki(Main &g, float setir, float maju, bool lari, bool pukul, bool tendang, float dt) {
    Pemain &p = orangku;
    if (p.aksi > 0) p.aksi -= dt;
    if (p.kebal > 0) p.kebal -= dt;
    if (p.pingsan > 0) {
        p.pingsan -= dt;
        if (p.pingsan <= 0) { p.darah = 100; p.kebal = 3; }
    } else {
        p.h += setir * dt * 2.8f;
        float laju = p.aksi > 0 ? 0 : maju * (lari ? 5.5f : 2.4f), ox = p.x, oz = p.z;
        geser(p.x, p.z, sinf(p.h) * laju * dt, cosf(p.h) * laju * dt);
        if (tabrakLalin(p.x, p.z, ox, oz)) { p.x = ox; p.z = oz; }
        float dx = p.x - g.x, dz = p.z - g.z;                    // angkot yang diparkir itu padat
        if (fabsf(dx * cosf(g.h) - dz * sinf(g.h)) < 1.5f && fabsf(dx * sinf(g.h) + dz * cosf(g.h)) < 2.7f && hypotf(dx, dz) < hypotf(ox - g.x, oz - g.z)) { p.x = ox; p.z = oz; }
        p.langkah = fabsf(laju) > .2f ? p.langkah + dt * fabsf(laju) * 3.2f : 0;
        if (p.aksi <= 0 && (pukul || tendang)) { p.jurus = tendang ? 4 : 3; p.aksi = tendang ? .55f : .32f; serang(g, p.jurus); }
        p.darah = fminf(100, p.darah + dt * 1.5f);
        for (auto &k : lalin)                                    // tertabrak kendaraan yang melaju
            if (p.kebal <= 0 && k.laju > 3 && hypotf(k.x - p.x, k.z - p.z) < setengah(k.jenis) + .2f) { p.darah -= 30; p.kebal = 2; g.kabar = "KAMU KESEREMPET!"; }
    }
    for (auto &w : warga) {
        if (w.jatuh > 0) { w.jatuh -= dt; if (w.jatuh <= 0) { w.hp = 3; w.kembali = true; } continue; }
        if (w.pukul > 0) w.pukul -= dt;
        if (w.jeda > 0) w.jeda -= dt;
        float tx, tz, th;
        if (w.marah > 0) { w.marah = fmaxf(0, w.marah - dt); tx = p.x; tz = p.z; }
        else if (w.marah < 0) { w.marah = fminf(0, w.marah + dt); tx = 2 * w.x - p.x; tz = 2 * w.z - p.z; }
        else if (w.kembali) posisi(w.j, w.sisi * 8.5f, tx, tz, th);
        else continue;
        if (w.marah == 0) w.kembali = true;
        float dx = tx - w.x, dz = tz - w.z, d = hypotf(dx, dz);
        w.h = atan2f(dx, dz);
        if (w.marah > 0 && d < 1.3f) {                            // balas memukul
            if (w.jeda <= 0 && p.pingsan <= 0 && p.kebal <= 0) { w.pukul = .35f; p.darah -= 7; w.jeda = 1.1f; }
        } else if (d > .3f) {
            float s = (w.marah < 0 ? 4.5f : w.marah > 0 ? 3.0f : 1.4f) * dt, ox = w.x, oz = w.z;
            geser(w.x, w.z, dx / d * s, dz / d * s);
            if (!w.marah && ox == w.x && oz == w.z) { w.x = tx; w.z = tz; }
        } else if (!w.marah) w.kembali = false;
    }
    if (p.darah <= 0 && p.pingsan <= 0) {
        p.pingsan = 4; p.darah = 0; g.kabar = "KAMU PINGSAN...";
        for (auto &w : warga) if (w.marah > 0) { w.marah = 0; w.kembali = true; }
    }
}
static void gambarPemain() {
    const Pemain &p = orangku;
    Bingkai f(p.x, p.z, p.h);
    if (p.pingsan > 0) tergeletak(f, rupaPemain());
    else manusia(f, rupaPemain(), p.aksi > 0 ? p.jurus : 0, p.langkah);
}
