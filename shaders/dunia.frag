uniform sampler2D u_derau;
uniform sampler2D u_lubang;    // x = k (64), y = sumbu*17 + garis
uniform sampler2D u_teduh;     // topeng bayangan seukuran layar
uniform vec4 u_waktu;          // siang, ambR, ambG, ambB
uniform vec4 u_sorot;          // x, z, sin, cos
varying vec4 v_col;
varying vec4 v_par;
varying vec4 v_dunia;
varying vec3 v_klip;

float sisaBagi(float v, float n) { return v - n * floor(v / n); }
// DERAU(a, b) = derau acak dari tekstur; dijabarkan oleh tools/buat_shader.py
// (penerjemah shader hanya mengizinkan baca tekstur di dalam main)

void main()
{
    float bahan = floor(v_col.a * 255.0 + 0.5);
    float ax = v_par.x;
    float az = v_par.y;
    float datar = v_par.w;
    float dx = v_dunia.x;
    float dy = v_dunia.y;
    float dz = v_dunia.z;
    float z = v_dunia.w;
    float a = dx * ax + dz * az;
    float b = dy;
    if (datar > 0.5) { a = dx; b = dz; }
    float cr = v_col.r * 255.0;
    float cg = v_col.g * 255.0;
    float cb = v_col.b * 255.0;
    float f = 1.0;
    float tambah = 0.0;
    float halus = 0.0;
    if (z < 45.0) halus = 1.0 - z / 45.0;

    if (bahan < 0.5) {                       // polos
        f = 1.0 + DERAU(a * 8.0, b * 8.0) * 0.05;
    } else if (bahan < 1.5) {                // aspal
        f = 1.0 + DERAU(a * 40.0, b * 40.0) * 0.30 * halus + DERAU(a * 2.3, b * 2.3) * 0.16 + DERAU(a * 0.7 + 90.0, b * 0.35) * 0.10;
        if (z < 30.0) {
            float ha = a * 1.7;
            float hb = b * 1.7;
            float ia = floor(ha);
            float ib = floor(hb);
            float n0 = mix(DERAU(ia, ib), DERAU(ia + 1.0, ib), ha - ia);
            float n1 = mix(DERAU(ia, ib + 1.0), DERAU(ia + 1.0, ib + 1.0), ha - ia);
            if (abs(mix(n0, n1, hb - ib)) < 0.012 && DERAU(a * 0.3, b * 0.3) > 0.1) f = f * 0.68;
        }
        if (z < 75.0) {                      // jalan berlubang
            float l = 99.0;
            float jenisL = 0.0;
            for (int sumbu = 0; sumbu < 2; sumbu++) {
                float s = dz;
                float lintang = dx;
                if (sumbu == 1) { s = dx; lintang = dz; }
                float garis = floor(lintang / 40.0 + 0.5);
                float k = floor(s / 10.0);
                float off = lintang - garis * 40.0;
                if (garis >= 0.0 && garis <= 16.0 && s >= 0.0 && s <= 640.0 && abs(off) <= 7.0) {
                    float baris = float(sumbu) * 17.0 + garis;
                    vec4 t = texture2D(u_lubang, vec2((k + 0.5) / 64.0, (baris + 0.5) / 34.0));
                    if (t.a > 0.5) {
                        float jari = 0.7 + floor(t.r * 255.0 + 0.5) * 0.11;
                        float du = off - (floor(t.g * 255.0 + 0.5) - 4.0) * 1.2;
                        float dw = (s - (k * 10.0 + 5.0)) * 0.75;
                        float q = (du * du + dw * dw) / (jari * jari);
                        if (q < l) { l = q; jenisL = floor(t.b * 255.0 + 0.5); }
                    }
                }
            }
            l = l + DERAU(dx * 9.0, dz * 9.0) * 0.5;
            if (l < 1.0) {
                if (sisaBagi(jenisL, 4.0) < 0.5 && l < 0.6) {
                    cr = 70.0 + 60.0 * u_waktu.x;
                    cg = 80.0 + 70.0 * u_waktu.x;
                    cb = 95.0 + 90.0 * u_waktu.x;
                    f = 1.0 + DERAU(dx * 3.0, dz * 9.0) * 0.15;
                } else {
                    cr = 104.0; cg = 82.0; cb = 60.0;
                    f = 0.65 + 0.4 * l + DERAU(dx * 30.0, dz * 30.0) * 0.6;
                }
            } else if (l < 1.45) {
                f = f * 1.3;
            } else if (floor(sisaBagi(jenisL, 16.0) / 4.0) == 1.0 && l < 4.0) {
                f = f * 0.7;
            }
        }
    } else if (bahan < 2.5) {                // tembok
        f = 1.0 + DERAU(a * 3.0, b * 3.0) * 0.13 + DERAU(a * 26.0, b * 26.0) * 0.07 * halus + DERAU(a * 14.0, b * 1.3) * 0.09;
        if (datar < 0.5 && dy < 1.1) f = f * (0.72 + 0.25 * dy + DERAU(a * 9.0, b * 9.0) * 0.15);
        if (datar < 0.5 && z < 30.0) {
            float baris = dy * 6.0;
            float kolom = a * 3.0 + sisaBagi(floor(baris), 2.0) * 0.5;
            if (fract(baris) < 0.1 || fract(kolom) < 0.05) f = f * (1.0 - 0.12 * (1.0 - z / 30.0));
        }
    } else if (bahan < 3.5) {                // genteng
        float baris = dy * 5.2;
        float kolom = (dx + dz) * 4.3 + sisaBagi(floor(baris), 2.0) * 0.5;
        f = 0.80 + fract(baris) * 0.34 + DERAU(floor(kolom) * 7.3, floor(baris) * 9.1) * 0.30 + DERAU(a * 2.0, dy * 4.0) * 0.18;
        if (fract(kolom) < 0.14) f = f * 0.76;
    } else if (bahan < 4.5) {                // beton
        f = 1.0 + DERAU(a * 20.0, b * 20.0) * 0.14 * halus + DERAU(a * 2.5, b * 2.5) * 0.14;
        if (z < 40.0 && (fract(a * 1.6) < 0.045 || fract(b * 1.6) < 0.045)) f = f * 0.74;
    } else if (bahan < 5.5) {                // rumput
        f = 1.0 + DERAU(a * 22.0, b * 22.0) * 0.55 * halus + DERAU(a * 3.0, b * 3.0) * 0.26;
    } else if (bahan < 6.5) {                // cat mobil
        f = 1.0 + (dy - 1.2) * 0.11 + DERAU(a * 3.0, b * 3.0) * 0.04;
        tambah = v_par.z;
        if (dy > 1.45) tambah = tambah + (dy - 1.45) * 14.0;
        if (datar < 0.5 && dy < 0.95) {
            float kotor = clamp((0.95 - dy) * (0.55 + DERAU(a * 11.0, b * 11.0)), 0.0, 0.6);
            cr = mix(cr, 118.0, kotor); cg = mix(cg, 100.0, kotor); cb = mix(cb, 78.0, kotor);
        }
    } else if (bahan < 7.5) {                // kaca
        float pantul = 0.10 + DERAU((a - dy * 0.8) * 2.2, 7.0) * 0.24;
        if (dy > 1.9) pantul = pantul + 0.14;
        pantul = clamp(pantul, 0.0, 0.55);
        cr = mix(cr, 178.0, pantul); cg = mix(cg, 200.0, pantul); cb = mix(cb, 218.0, pantul);
        tambah = v_par.z;
    } else if (bahan < 8.5) {                // seng
        if (z < 60.0) {
            if (fract((dx + dz) * 5.0) < 0.5) f = 1.12;
            else f = 0.86;
        }
        float karat = DERAU(a * 2.2 + 31.0, b * 2.2);
        if (karat > 0.08) {
            float t = clamp((karat - 0.08) * 2.4, 0.0, 0.8);
            cr = mix(cr, 128.0, t); cg = mix(cg, 76.0, t); cb = mix(cb, 48.0, t);
        }
    } else if (bahan < 9.5) {                // daun, berlubang-lubang
        if (DERAU(a * 17.0 + floor((ax + az) * 97.0), b * 17.0) < -0.02) discard;
        f = 1.0 + DERAU(a * 9.0, b * 9.0) * 0.75 + DERAU(a * 2.0, b * 2.0) * 0.35;
    } else if (bahan < 10.5) {               // air
        f = 1.0 + DERAU(dx * 1.2, dz * 5.0) * 0.22;
    } else if (bahan < 11.5) {               // kulit kayu
        f = 1.0 + DERAU(a * 30.0, b * 4.0) * 0.45;
    } else if (bahan < 12.5) {               // marka
        f = 0.92 + DERAU(a * 16.0, b * 16.0) * 0.30;
    }

    cr = cr * f + tambah;
    cg = cg * f + tambah;
    cb = cb * f + tambah;
    float cahaya = 0.0;
    if (bahan > 12.5) cahaya = 1.0;
    float siang = u_waktu.x;

    // bayangan hanya jatuh ke permukaan dekat tanah
    if (cahaya < 0.5 && dy < 0.08) {
        vec2 uv = v_klip.xy / v_klip.z * 0.5 + vec2(0.5, 0.5);
        float teduh = texture2D(u_teduh, uv).r;
        cr = cr * (1.0 - 0.44 * siang * teduh);
        cg = cg * (1.0 - 0.41 * siang * teduh);
        cb = cb * (1.0 - 0.32 * siang * teduh);
    }
    if (cahaya < 0.5 && siang < 1.0) {       // malam: redup, diterangi lampu
        float lr = u_waktu.y;
        float lg = u_waktu.z;
        float lb = u_waktu.w;
        float gelapnya = 1.0 - siang;
        float sx = dx - u_sorot.x;
        float sz = dz - u_sorot.y;
        float maju = sx * u_sorot.z + sz * u_sorot.w;
        float sisi = abs(sx * u_sorot.w - sz * u_sorot.z);
        if (maju > 2.0 && maju < 24.0 && sisi < 1.2 + maju * 0.25) {
            float t = (1.0 - maju / 24.0) * (1.0 - sisi / (1.2 + maju * 0.25)) * gelapnya * 1.6;
            lr = lr + t; lg = lg + t * 0.95; lb = lb + t * 0.75;
        }
        float tu = dx - 40.0 * floor(dx / 40.0) - 6.6;
        float tv = dz - 40.0 * floor(dz / 40.0);
        float ta = min(abs(tv - 9.0), abs(tv - 29.0));
        float jl = tu * tu + ta * ta;
        if (jl < 49.0 && dy < 6.0) {
            float t = (1.0 - jl / 49.0) * gelapnya * 0.9;
            lr = lr + t; lg = lg + t * 0.75; lb = lb + t * 0.35;
        }
        cr = cr * lr; cg = cg * lg; cb = cb * lb;
        if (bahan > 6.5 && bahan < 7.5 && dy > 1.9 && DERAU(floor(a * 0.7) * 13.0, floor(dy * 0.5) * 29.0) > 0.0) {
            cr = mix(cr, 255.0, gelapnya * 0.8); cg = mix(cg, 205.0, gelapnya * 0.8); cb = mix(cb, 110.0, gelapnya * 0.8);
        }
    }
    float kabut = (z - 45.0) / (165.0 * 1.25 - 45.0);
    if (kabut > 0.0) {
        kabut = min(kabut, 0.85);
        cr = mix(cr, 188.0 * u_waktu.y, kabut);
        cg = mix(cg, 195.0 * u_waktu.z, kabut);
        cb = mix(cb, 200.0 * u_waktu.w, kabut);
    }
    gl_FragColor = vec4(cr / 255.0, cg / 255.0, cb / 255.0, 1.0);
}
