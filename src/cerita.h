// Mode cerita dari nol: 8 babak, 32 misi, target setoran, upgrade, dan simpan otomatis.
#pragma once

struct Baris { int siapa; const char *teks; };            // 0 narasi, 1 Jali, 2 lawan bicara
// tipe: 0 antar, 1 kejar waktu, 2 hati-hati (maks 3 benturan), 3 hadapi preman. rute: huruf = titik di TITIK
struct Misi { const char *judul, *nama; int tipe; const char *rute, *minta, *jawab, *tutup; };
struct Babak { const char *pangkat, *narasi; int setoran; Misi m[4]; };
static const float TITIK[16][2] = {{317,300},{203,300},{203,260},{203,100},{317,140},{363,420},{363,460},{283,580},{283,540},{317,180},{43,140},{563,300},{597,500},{123,580},{483,60},{123,220}};

static const Babak BABAK[8] = {
{"SOPIR TEMBAK", "JALI CUMA PUNYA SIM, SERIBU PERAK, DAN UTANG ALMARHUM BAPAKNYA.", 0, {
 {"HARI PERTAMA", "BANG UCOK", 0, "ab", "LO MAU NARIK? ANTAR GUE DULU KE TANAH ABANG. GUE NILAI.", "SIAP, BANG. PEGANGAN.", "LUMAYAN. BESOK DATANG LAGI."},
 {"DAGANGAN BU SARI", "BU SARI", 0, "cbp", "KAIN SAYA DITUNGGU DI DUA TEMPAT, BANG.", "NAIK, BU. KITA KELILING.", "KAMU SABAR. SAYA LANGGANAN, YA."},
 {"SERAGAM BASAH", "DIMAS", 1, "cd", "BANG, UJIAN SAYA SEBENTAR LAGI DI SENAYAN!", "BARU BANGUN LO? AYO!", "MASIH SEMPAT! UTANG BUDI SAYA, BANG."},
 {"PALAK PERTAMA", "BANG UCOK", 3, "e", "ADA PREMAN MINTA JATAH DI PANGKALAN. TEMANI GUE.", "GUE GAK CARI RIBUT, TAPI GAK MUNDUR.", "NYALI LO ADA. ANGKOT CADANGAN LO PEGANG."}}},
{"SOPIR HARIAN", "ANGKOT PINJAMAN, SETORAN HARIAN. SALAH SEDIKIT, LANGSUNG DIPECAT.", 60000, {
 {"PESAN PAK HAJI", "PAK HAJI UMAR", 2, "ef", "ANTAR SAYA KE ISTIQLAL. PELAN SAJA.", "BAIK, PAK HAJI.", "BAPAKMU JUGA BEGITU. PENUMPANG ITU AMANAH."},
 {"KUE ULANG TAHUN", "MBAK LALA", 2, "bf", "KUE INI JANGAN SAMPAI PENYOK, BANG!", "TENANG, GUE BAWA KAYAK TELUR.", "UTUH! NANTI SAYA KASIH SEPOTONG."},
 {"KERETA SORE", "RINA", 1, "gh", "IBU SAYA PULANG KAMPUNG. SAYA BELUM MINTA MAAF.", "KITA KEJAR, MBAK.", "IBU MASIH ADA! MAKASIH, BANG."},
 {"ANTAR PULANG", "KAKEK SURYO", 0, "hiae", "SAYA LUPA RUMAH SAYA, NAK.", "KITA CARI SAMA-SAMA, KEK.", "ITU DIA! KAMU ANAK BAIK."}}},
{"SOPIR LANGGANAN", "NAMA JALI MULAI DIKENAL. TIDAK SEMUA ORANG SENANG.", 120000, {
 {"ROMBONGAN PASAR", "BU SARI", 0, "bpkb", "TEMAN PASAR MAU LANGGANAN SEMUA, BANG.", "SATU PUTARAN, SEMUA SAMPAI.", "MULAI BESOK KAMI CARI ANGKOT MERAH."},
 {"SAINGAN", "TOGAR", 1, "adj", "BERANI BALAPAN SAMPAI HI? YANG KALAH PINDAH TRAYEK.", "GAS, TAPI JANGAN NANGIS.", "SIAL. TRAYEK INI PUNYA LO."},
 {"ANAK BUAH TOGAR", "TOGAR", 3, "p", "KALAH BALAP BUKAN BERARTI SELESAI.", "GUE LADENI SEKALI INI.", "CUKUP! GUE NGAKU KALAH."},
 {"BIDAN MALAM", "BIDAN NUR", 1, "kbf", "ADA IBU MAU MELAHIRKAN. CEPAT, BANG!", "PEGANGAN, BU BIDAN!", "IBU DAN BAYINYA SELAMAT."}}},
{"PEMILIK ANGKOT", "TABUNGAN CUKUP UNTUK DP. UNTUK PERTAMA KALI, ANGKOT ITU MILIKNYA.", 180000, {
 {"SURAT PERTAMA", "BOS DARMA", 0, "ljg", "AMBIL BPKB LO. KITA URUS KE TIGA KANTOR.", "AKHIRNYA, BOS.", "SEKARANG LO JURAGAN DIRI SENDIRI."},
 {"PENGANTIN", "MBAK LALA", 2, "ajf", "BANG, JADI MOBIL PENGANTIN SAYA, YA.", "KEHORMATAN, MBAK.", "PERNIKAHAN PALING MERAH SEDUNIA!"},
 {"WARTAWAN", "SINTA", 0, "fmni", "SAYA MAU MENULIS SOAL SOPIR ANGKOT JAKARTA.", "TULIS YANG JUJUR, MBAK.", "CERITA ABANG BAKAL RAMAI."},
 {"PUNGLI", "BANG UCOK", 3, "o", "PEMALAK DI UTARA MAKIN BERANI. SOPIR PADA TAKUT.", "AYO KITA BERESIN.", "SOPIR LAIN MULAI IKUT LO, JAL."}}},
{"KETUA PANGKALAN", "SOPIR-SOPIR MEMILIH JALI. TANGGUNG JAWABNYA IKUT BESAR.", 250000, {
 {"IURAN SAKIT", "PAK SLAMET", 1, "mgf", "ANAK SAYA DEMAM TINGGI, KETUA.", "NAIK, PAK. SEKARANG.", "DIA SUDAH DITANGANI. TERIMA KASIH."},
 {"KUMPULKAN SOPIR", "BANG UCOK", 0, "kpbac", "JEMPUT PERWAKILAN DARI LIMA PANGKALAN.", "KITA BIKIN KOPERASI.", "SEMUA SEPAKAT. KOPERASI JALAN."},
 {"SIDANG TRAYEK", "SINTA", 1, "nia", "IZIN TRAYEK MAU DICABUT. SIDANGNYA HARI INI!", "BAWA BERKASNYA. KITA BERANGKAT.", "TULISAN SAYA DIBACA. TRAYEK AMAN."},
 {"TOGAR KEMBALI", "TOGAR", 2, "dlo", "GUE BUTUH KERJA. ANAK GUE BELUM MAKAN.", "IKUT GUE. BUKTIKAN.", "GUE GAK BAKAL LUPA INI, KETUA."}}},
{"KETUA KOPERASI", "KOPERASI TUMBUH. PEMODAL BESAR MULAI MELIRIK TRAYEK MEREKA.", 320000, {
 {"TAWARAN", "PAK WIJAYA", 2, "jem", "JUAL KOPERASIMU. SAYA BAYAR MAHAL.", "DENGARKAN DULU SOPIR-SOPIR SAYA.", "KAMU AKAN MENYESAL."},
 {"SABOTASE", "TOGAR", 3, "l", "ORANG BAYARAN WIJAYA MERUSAK ANGKOT KITA!", "TIDAK DI PANGKALAN GUE.", "MEREKA KABUR. KITA PUNYA BUKTI."},
 {"BUKTI", "SINTA", 1, "lcjh", "REKAMANNYA HARUS SAMPAI SEBELUM NAIK CETAK.", "PEGANGAN.", "TERBIT! SELURUH KOTA TAHU."},
 {"DUKUNGAN WARGA", "BU SARI", 0, "bpkacb", "WARGA PASAR MAU IKUT BERSAKSI.", "GUE JEMPUT SEMUA.", "KAMU DULU BANTU KAMI. SEKARANG GILIRAN KAMI."}}},
{"JURAGAN", "PULUHAN ANGKOT KINI MEMAKAI NAMA KOPERASI BAPAKNYA.", 400000, {
 {"ARMADA BARU", "BOS DARMA", 0, "amngd", "KITA AMBIL ARMADA BARU DARI LIMA DEALER.", "ATAS NAMA KOPERASI, BOS.", "GUE DULU MAU TARIK ANGKOT LO. LUCU, YA."},
 {"SEKOLAH SOPIR", "DIMAS", 2, "dkn", "SAYA SUDAH LULUS, BANG. AJARI SAYA NARIK.", "PELAJARAN SATU: HALUS.", "SAYA BAKAL BIKIN APLIKASI UNTUK KOPERASI."},
 {"MALAM GENTING", "PAK HAJI UMAR", 1, "flo", "GUDANG KOPERASI DIDATANGI ORANG. CEPAT!", "PEGANGAN, PAK HAJI.", "KITA TIBA TEPAT WAKTU."},
 {"PERHITUNGAN", "PAK WIJAYA", 3, "d", "KALAU TIDAK BISA DIBELI, KALIAN DIBUBARKAN PAKSA.", "COBA SAJA.", "CUKUP... SAYA MUNDUR."}}},
{"LEGENDA TRAYEK", "DARI SOPIR TEMBAK MENJADI ORANG YANG DIDENGAR SATU KOTA.", 500000, {
 {"UNDANGAN", "SINTA", 2, "nej", "GUBERNUR MENGUNDANG ABANG. JANGAN LECET.", "GUE TETAP NAIK ANGKOT.", "ITU YANG BIKIN MEREKA PERCAYA."},
 {"JANJI LAMA", "RINA", 0, "hgca", "IBU DAN SAYA MAU KELILING JAKARTA BARENG ABANG.", "GRATIS UNTUK LANGGANAN LAMA.", "IBU BILANG ABANG BAWA REZEKI."},
 {"KONVOI", "BANG UCOK", 1, "okndja", "SEMUA ANGKOT MENUNGGU KETUA DI TIAP PANGKALAN.", "KITA SAPA SATU-SATU.", "LIHAT ITU, JAL. SEMUA BUAT LO."},
 {"UNTUK BAPAK", "PAK HAJI UMAR", 2, "amnha", "ANTAR SAYA KE TEMPAT BAPAKMU DULU MANGKAL.", "SUDAH LAMA GUE INGIN KE SANA.", "DIA PASTI BANGGA, NAK."}}}};
struct Cerita { int bab = 0, baris = 0, adegan = 1, titik = 0, benturan = 0, narik = 0, ko = 0; bool bawa = false, ribut = false; float t = 0, sisa = 0; };   // adegan: 0 main, 1 prolog, 2 awal, 3 akhir
static Cerita cer;                                           // bab = nomor misi 0..31
static const char *BERKAS = "/data/angkot_simpan.bin";
static const Babak &babak() { return BABAK[cer.bab / 4]; }
static const Misi &misi() { return babak().m[cer.bab % 4]; }
static void simpan(int uang, int antar) {
    FILE *f = fopen(BERKAS, "wb"); if (!f) return;
    int lanjut = cer.adegan == 3, bab = cer.bab + lanjut;        // misi yang baru selesai ikut tercatat
    int d[5] = {0x414E474B, bab, lanjut && bab % 4 == 0 ? 0 : cer.narik, uang, antar}; fwrite(d, sizeof d, 1, f); fclose(f);
}
static bool muat(int &uang, int &antar) {
    FILE *f = fopen(BERKAS, "rb"); if (!f) return false;
    int d[5]; bool ok = fread(d, sizeof d, 1, f) == 1 && d[0] == 0x414E474B && d[1] >= 0 && d[1] <= 32; fclose(f);
    if (ok) { cer.bab = d[1]; cer.narik = d[2]; uang = d[3]; antar = d[4]; }
    return ok;
}
static int kurangSetoran() { return cer.bab < 32 && cer.bab % 4 == 0 && !cer.bawa ? babak().setoran - cer.narik : 0; }
static void sasaran(float &x, float &z) {                    // titik tujuan saat ini
    const float *t = TITIK[misi().rute[cer.titik] - 'a']; x = t[0]; z = t[1];
}
static Baris PROLOG[] = {{0, "JAKARTA, PUKUL LIMA SORE. KOTA INI TIDAK PERNAH BENAR-BENAR DIAM."}, {1, "GUE JALI. BAPAK PERGI, NINGGALIN UTANG. ANGKOT PUN GUE GAK PUNYA."}, {1, "BANG UCOK KATANYA CARI SOPIR TEMBAK. INI KESEMPATAN GUE."}, {0, "IKUTI TANDA HIJAU DI PETA UNTUK MEMULAI CERITA."}};
static int jumlahBaris() { return cer.adegan == 1 ? 4 : cer.adegan == 2 ? 2 + (cer.bab % 4 == 0) : 1; }
static Baris barisKini() {
    if (cer.adegan == 1) return PROLOG[cer.baris];
    if (cer.adegan == 3) return {2, misi().tutup};
    int i = cer.baris - (cer.bab % 4 == 0);                   // misi pertama tiap babak dibuka narasi
    return i < 0 ? Baris{0, babak().narasi} : i == 0 ? Baris{2, misi().minta} : Baris{1, misi().jawab};
}
static void mulaiAdegan(int jenisnya) {
    cer.adegan = jenisnya; cer.baris = 0; cer.t = 0;
    for (auto &k : lalin) if (hypotf(k.x - parkirX, k.z - parkirZ) < 16) lahirMobil(k, parkirX, parkirZ, 40);
}
static void selesaiAdegan() {
    if (cer.adegan == 2) {
        cer.bawa = true; cer.titik = 1; cer.benturan = 0; cer.ko = 0; cer.ribut = false;
        float jauh = 0;
        for (int i = 1; misi().rute[i]; i++) { const float *a = TITIK[misi().rute[i - 1] - 'a'], *b = TITIK[misi().rute[i] - 'a']; jauh += fabsf(a[0] - b[0]) + fabsf(a[1] - b[1]); }
        cer.sisa = misi().tipe == 1 ? jauh / 8 + 20 : 0;
        if (!misi().rute[1]) cer.titik = 0;
    }
    if (cer.adegan == 3) { cer.bawa = false; cer.titik = 0; cer.bab++; if (cer.bab % 4 == 0) cer.narik = 0; }
    cer.adegan = 0;
}
static void majuAdegan(bool lanjut, bool lewati, float dt) {
    cer.t += dt; waktu += dt;
    if (lewati) selesaiAdegan();
    else if (lanjut) { if (++cer.baris >= jumlahBaris()) selesaiAdegan(); cer.t = 0; }
}
// posisikan angkot rapi di tepi jalan supaya sudut kamera selalu bersih
static void parkirRapi(float &x, float &z, float &h, float px, float pz) {
    x = px; z = pz; h = px < floorf(px / BLOK + .5f) * BLOK ? 0 : 3.1415927f;
    parkirX = px; parkirZ = pz;
}
static void kameraAdegan(float x, float z, float h) {
    Bingkai f(x, z, h);
    int siapa = barisKini().siapa;
    float g = fminf(cer.t, 6) * .08f;
    V k, m;
    if (siapa == 0) { k = f.p(-5.5f + g, 4.2f - g, -9 + g * 3); m = f.p(-1, 1.4f, 3); }
    else if (siapa == 1) { k = f.p(-4.0f + g * .4f, 1.7f, -.4f); m = f.p(-2.3f, 1.5f, 1.5f); }
    else { k = f.p(-4.0f + g * .4f, 1.6f, 2.0f); m = f.p(-2.3f, 1.45f, .1f); }
    float dx = m.x - k.x, dz = m.z - k.z, d = hypotf(dx, dz), a = atan2f(dx, dz);
    kam = k; kc = cosf(a); ks = sinf(a); UFUK = H * .5f - FOKUS * (k.y - m.y) / d;
}
static unsigned rupaTokoh() { unsigned r = 0; for (const char *p = misi().nama; *p; p++) r = r * 31 + *p; return r; }
static void gambarPelaku(float x, float z, float h) {
    Bingkai f(x, z, h);
    V j = f.p(-2.3f, 0, 1.5f), p = f.p(-2.3f, 0, .1f);
    Bingkai a(j.x, j.z, h + (cer.adegan == 1 ? -1.5707963f : 3.1415927f));
    manusia(a, rupaPemain(), 0, 0);
    if (cer.adegan != 1) { Bingkai b(p.x, p.z, h); manusia(b, rupaTokoh(), barisKini().siapa == 2 && cer.t < 1.2f ? 1 : 0, 0); }
}
static void layarAdegan() {
    Baris b = barisKini();
    kotak(0, 0, LW, 62, rgb(0, 0, 0)); kotak(0, LH - 110, LW, 110, rgb(0, 0, 0));
    char s[96];
    if (cer.adegan == 1) snprintf(s, sizeof s, "PROLOG"); else snprintf(s, sizeof s, "BABAK %d: %s - %s", cer.bab / 4 + 1, babak().pangkat, misi().judul);
    teks(s, 24, 24, 2, rgb(255, 208, 60));
    const char *nama = b.siapa == 1 ? "JALI" : b.siapa == 2 ? misi().nama : "";
    teks(nama, (LW - (int)strlen(nama) * 12) / 2, LH - 94, 2, rgb(255, 208, 60));
    int n = (int)(cer.t * 45), pj = (int)strlen(b.teks);
    snprintf(s, sizeof s, "%.*s", n < pj ? n : pj, b.teks);
    teks(s, (LW - pj * 12) / 2, LH - 66, 2, rgb(245, 245, 240));
    teks("X: LANJUT   OPTIONS: LEWATI", LW - 340, LH - 24, 2, rgb(130, 134, 142));
}
static const char *teksTugas() {
    static char s[80];
    if (cer.bab >= 32) return "CERITA TAMAT - BEBAS NARIK";
    if (kurangSetoran() > 0) snprintf(s, sizeof s, "SETORAN: CARI RP %d LAGI DARI PENUMPANG", kurangSetoran());
    else if (!cer.bawa) snprintf(s, sizeof s, "%d/32  TEMUI %s DI TANDA HIJAU", cer.bab + 1, misi().nama);
    else if (cer.ribut) snprintf(s, sizeof s, "TURUN DAN JATUHKAN PREMAN: %d/%d", __builtin_popcount(cer.ko), 2 + cer.bab / 12);
    else if (misi().tipe == 2) snprintf(s, sizeof s, "%s: HATI-HATI, BENTURAN %d/3", misi().judul, cer.benturan);
    else snprintf(s, sizeof s, "%s: KE TANDA HIJAU", misi().judul);
    return s;
}
// dipanggil tiap frame saat bermain
static const char *majuCerita(float &x, float &z, float &h, float &v, int &uang, int antar, int isi, bool jalanKaki, float dt) {
    if (cer.bab >= 32 || kurangSetoran() > 0) return 0;
    const Misi &m = misi();
    if (cer.bawa && m.tipe == 1 && (cer.sisa -= dt) <= 0) { cer.bawa = false; cer.titik = 0; return "WAKTU HABIS! ULANGI DARI TANDA HIJAU"; }
    float tx, tz; sasaran(tx, tz);
    int n = 2 + cer.bab / 12;
    if (cer.ribut) {
        bool gagal = orangku.pingsan > 0;
        for (int i = 0; i < n; i++) {
            if (warga[i].jatuh > 0) cer.ko |= 1 << i;
            else if (!(cer.ko & 1 << i) && !gagal) warga[i].marah = 30;
        }
        if (gagal) { cer.ribut = false; cer.bawa = false; cer.titik = 0; return "KAMU KALAH. COBA LAGI DARI TANDA HIJAU"; }
        if (__builtin_popcount(cer.ko) < n || jalanKaki) return 0;   // naik angkot lagi untuk menyelesaikan
    }
    if (jalanKaki || (!cer.ribut && (hypotf(tx - x, tz - z) > 7 || fabsf(v) > 1.5f)) || (!cer.bawa && isi >= 4)) return 0;
    if (!cer.bawa) { v = 0; parkirRapi(x, z, h, tx, tz); mulaiAdegan(2); return m.judul; }
    if (m.rute[cer.titik + 1]) { cer.titik++; return "SAMPAI. LANJUT KE TITIK BERIKUTNYA"; }
    if (m.tipe == 3 && !cer.ribut) {                          // preman menghadang
        cer.ribut = true; cer.ko = 0;
        for (int i = 0; i < n; i++) { Warga &w = warga[i]; w.x = x + (x < floorf(x / BLOK + .5f) * BLOK ? -4.0f : 4.0f); w.z = z + i * 1.6f - 1.5f; w.hp = 3; w.r |= 1; w.jatuh = 0; w.marah = 30; }
        return "PREMAN MENGHADANG! TEKAN SEGITIGA";
    }
    uang += 20000 + cer.bab * 3000; v = 0; cer.ribut = false;
    parkirRapi(x, z, h, tx, tz); mulaiAdegan(3); simpan(uang, antar);
    return cer.bab % 4 == 3 ? "BABAK SELESAI! MESIN DITINGKATKAN" : "MISI SELESAI!";
}
