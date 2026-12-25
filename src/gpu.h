// Bagian GPU. Urutan satu frame: CPU menggambar langit ke `layar`, mengumpulkan poligon,
// lalu warnaiPiksel() mengirim semuanya ke GPU. Setelah itu `layar` dipakai untuk HUD.
#pragma once
#include "shader_angkot.h"      // dibuat oleh tools/buat_shader.py

static GLuint progDunia, progTopeng, progLapis, bufDunia, bufTeduh, bufLayar;
static GLuint texDerau, texLubang, texTeduh, fboTeduh, texLangit[3], texHud[3];
static int putaran = 0;
static bool hudBelum = false;

static GLuint buatShader(GLenum jenis, const unsigned char *d, size_t n) {
    GLuint s = glCreateShader(jenis);
    glShaderBinary(1, &s, 0, d, (GLsizei)n);
    return s;
}
static GLuint buatProgram(const unsigned char *v, size_t nv, const unsigned char *f, size_t nf) {
    GLuint p = glCreateProgram();
    glAttachShader(p, buatShader(GL_VERTEX_SHADER, v, nv));
    glAttachShader(p, buatShader(GL_FRAGMENT_SHADER, f, nf));
    glBindAttribLocation(p, 0, "a_pos");
    glBindAttribLocation(p, 1, "a_col");
    glBindAttribLocation(p, 2, "a_par");
    glLinkProgram(p);
    GLint ok = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) ps4glLog("angkot: program gagal di-link");
    return p;
}
static GLuint buatTekstur(int w, int h, const void *isi, GLint saring, GLint ulang) {
    GLuint t; glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, saring);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, saring);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, ulang);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, ulang);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, isi);
    return t;
}
static bool dalamMonas(float x, float z);

static void siapkanGpu() {
    siapkanDerau();
    progDunia = buatProgram(g_dunia_vert, sizeof g_dunia_vert, g_dunia_frag, sizeof g_dunia_frag);
    progTopeng = buatProgram(g_dunia_vert, sizeof g_dunia_vert, g_topeng_frag, sizeof g_topeng_frag);
    progLapis = buatProgram(g_lapis_vert, sizeof g_lapis_vert, g_lapis_frag, sizeof g_lapis_frag);
    glGenBuffers(1, &bufDunia); glGenBuffers(1, &bufTeduh); glGenBuffers(1, &bufLayar);
    static const float layarPenuh[] = {-1, -1, 1, -1, 1, 1, -1, -1, 1, 1, -1, 1};
    glBindBuffer(GL_ARRAY_BUFFER, bufLayar);
    glBufferData(GL_ARRAY_BUFFER, sizeof layarPenuh, layarPenuh, GL_STATIC_DRAW);

    static uint32_t derauRgba[256 * 256];
    for (int y = 0; y < 256; y++) for (int x = 0; x < 256; x++) derauRgba[y * 256 + x] = 0xFF000000u | DERAU[y][x] * 0x010101u;
    texDerau = buatTekstur(256, 256, derauRgba, GL_NEAREST, GL_REPEAT);

    // tabel lubang jalan: hitungan sama persis dengan dalamLubang() di jakarta.h
    static uint32_t lubang[34 * 64];
    for (int sumbu = 0; sumbu < 2; sumbu++) for (int garis = 0; garis <= 16; garis++) for (int k = 0; k < 64; k++) {
        unsigned a = (unsigned)(sumbu * 7919 + garis * 613 + k * 97 + 5);
        a ^= a << 13; a *= 2654435761u; a ^= a >> 15;
        float s = k * 10 + 5, l = garis * 40.f;
        if ((k & 3) == 0 || (k & 3) == 3 || a % (!sumbu && garis == 8 ? 9 : 3) || dalamMonas(sumbu ? s : l, sumbu ? l : s)) continue;
        lubang[(sumbu * 17 + garis) * 64 + k] = 0xFF000000u | ((a >> 12) % 8) | (((a >> 4) % 9) << 8) | (((a >> 20) & 15) << 16);
    }
    texLubang = buatTekstur(64, 34, lubang, GL_NEAREST, GL_CLAMP_TO_EDGE);

    texTeduh = buatTekstur(W, H, 0, GL_LINEAR, GL_CLAMP_TO_EDGE);
    glGenFramebuffers(1, &fboTeduh);
    glBindFramebuffer(GL_FRAMEBUFFER, fboTeduh);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texTeduh, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // tiga salinan bergiliran: GPU masih membaca frame lama saat CPU menulis frame baru
    for (int i = 0; i < 3; i++) {
        texLangit[i] = buatTekstur(W, H, 0, GL_LINEAR, GL_CLAMP_TO_EDGE);
        texHud[i] = buatTekstur(W, H, 0, GL_LINEAR, GL_CLAMP_TO_EDGE);
    }
}

static void gambarLapisan(GLuint tex) {
    glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, tex);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, layar);
    glUseProgram(progLapis);
    glUniform1i(glGetUniformLocation(progLapis, "u_gambar"), 0);
    glBindBuffer(GL_ARRAY_BUFFER, bufLayar);
    glEnableVertexAttribArray(0); glDisableVertexAttribArray(1); glDisableVertexAttribArray(2);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8, 0);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

static void pakaiDunia(GLuint prog, GLuint buf, const Titik3 *data, int n) {
    glUseProgram(prog);
    glUniform4f(glGetUniformLocation(prog, "u_kam"), kam.x, kam.y, kam.z, 0);
    glUniform4f(glGetUniformLocation(prog, "u_arah"), kc, ks, FOKUS / (W / 2), FOKUS / (H / 2));
    glUniform4f(glGetUniformLocation(prog, "u_geser"), 1 - 2 * UFUK / H, 0, 0, 0);
    glBindBuffer(GL_ARRAY_BUFFER, buf);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)n * sizeof(Titik3), data, GL_STREAM_DRAW);
    for (int i = 0; i < 3; i++) glEnableVertexAttribArray(i);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Titik3), (void *)0);
    glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Titik3), (void *)12);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Titik3), (void *)16);
    glDrawArrays(GL_TRIANGLES, 0, n);
}

static void mulaiGambar() {
    jmlTitik = 0; jmlMuka = 0; jmlBayang = 0; bahan = POLOS;
}

static void warnaiPiksel() {
    putaran = (putaran + 1) % 3;
    static Titik3 tb[2500 * 18];
    int nb = 0;
    for (int i = 0; i < jmlBayang; i++) {
        const Bayang &b = bayang[i];
        for (int j = 1; j + 1 < b.n; j++) {
            const int urut[3] = {0, j, j + 1};
            for (int k = 0; k < 3; k++) { const V &q = b.p[urut[k]]; tb[nb++] = {q.x, q.y, q.z, 0, 0, 0, 0, 0}; }
        }
    }
    glDisable(GL_CULL_FACE); glDisable(GL_BLEND); glDisable(GL_DEPTH_TEST);

    // 1. topeng bayangan
    glBindFramebuffer(GL_FRAMEBUFFER, fboTeduh);
    glViewport(0, 0, W, H);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    if (nb) pakaiDunia(progTopeng, bufTeduh, tb, nb);

    // 2. langit, lalu dunia
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, 1920, 1080);
    glDepthMask(GL_TRUE);
    glClearDepthf(1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    gambarLapisan(texLangit[putaran]);

    glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LEQUAL);
    glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, texDerau);
    glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, texLubang);
    glActiveTexture(GL_TEXTURE2); glBindTexture(GL_TEXTURE_2D, texTeduh);
    glUseProgram(progDunia);
    glUniform1i(glGetUniformLocation(progDunia, "u_derau"), 0);
    glUniform1i(glGetUniformLocation(progDunia, "u_lubang"), 1);
    glUniform1i(glGetUniformLocation(progDunia, "u_teduh"), 2);
    glUniform4f(glGetUniformLocation(progDunia, "u_waktu"), siang, ambR, ambG, ambB);
    glUniform4f(glGetUniformLocation(progDunia, "u_sorot"), sorotX, sorotZ, sorotS, sorotC);
    if (jmlTitik) pakaiDunia(progDunia, bufDunia, titik3, jmlTitik);
    glDisable(GL_DEPTH_TEST);

    memset(layar, 0, sizeof layar);        // mulai sekarang `layar` = lapisan HUD yang tembus pandang
    hudBelum = true;
}

// tempelkan HUD / tulisan adegan yang digambar CPU setelah warnaiPiksel()
static void tampilkanHud() {
    if (!hudBelum) return;
    hudBelum = false;
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    gambarLapisan(texHud[putaran]);
    glDisable(GL_BLEND);
}
