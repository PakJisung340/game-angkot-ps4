#!/usr/bin/env python3
"""Buat ulang semua suara game. Pakai: python3 tools/buat_suara.py <folder model supertonic-3>
Butuh: pip install sherpa-onnx numpy"""
import sys, re, struct, numpy as np, sherpa_onnx as so
R = 44100
d = sys.argv[1].rstrip('/') + '/'
tts = so.OfflineTts(so.OfflineTtsConfig(model=so.OfflineTtsModelConfig(num_threads=1, supertonic=so.OfflineTtsSupertonicModelConfig(
    duration_predictor=d+"duration_predictor.int8.onnx", text_encoder=d+"text_encoder.int8.onnx",
    vector_estimator=d+"vector_estimator.int8.onnx", vocoder=d+"vocoder.int8.onnx", tts_json=d+"tts.json",
    unicode_indexer=d+"unicode_indexer.bin", voice_style=d+"voice.bin"))))

def ubah(a, asal, tujuan):
    n = int(len(a) * tujuan / asal)
    return np.interp(np.arange(n) * asal / tujuan, np.arange(len(a)), a).astype(np.float32)

def rapikan(a, puncak=.9):
    return a * (puncak / max(1e-6, np.abs(a).max()))

def ucap(teks, suara, nada=1.0, laju=1.05):
    t = teks
    for lama, baru in (("BPKB", "be pe ka be"), (" HI?", " ha i?"), (" DP", " de pe")):
        t = t.replace(lama, baru)
    t = re.sub(r'(^|[.!?]\s+)([a-z])', lambda m: m.group(1) + m.group(2).upper(), t.lower())
    g = so.GenerationConfig(); g.sid = suara; g.speed = laju / nada; g.num_steps = 10; g.extra["lang"] = "id"
    r = tts.generate(t, g)
    a = np.array(r.samples, np.float32)
    keras = np.where(np.abs(a) > .012)[0]
    a = a[max(0, keras[0] - 600): keras[-1] + 2000]
    # nada: dibaca seolah sample rate-nya berbeda
    a = ubah(a, r.sample_rate * nada, R)
    return rapikan(a)

def fnv(s):
    h = 2166136261
    for c in s.encode(): h = ((h ^ c) * 16777619) & 0xffffffff
    return h

def tulis(nama, isi):
    kepala = b'SPAK' + struct.pack('<I', len(isi)); posisi = 0; data = b''
    for kunci, a in isi:
        p = (np.clip(a, -1, 1) * 32767).astype('<i2')
        kepala += struct.pack('<III', fnv(kunci), posisi, len(p)); posisi += len(p); data += p.tobytes()
    open('assets/audio/' + nama, 'wb').write(kepala + data)
    print(nama, len(isi), 'suara', (len(kepala) + len(data)) // 1024, 'KB')

# ------------------------------------------------------------ dialog cerita
# (suara 0-4 perempuan, 5-9 laki-laki), nada, laju
NARATOR, JALI = (9, .96, 1.0), (5, 1.0, 1.08)
TOKOH = {"BANG UCOK": (7, .93, 1.08), "BU SARI": (4, .97, 1.05), "DIMAS": (8, 1.1, 1.15), "PAK HAJI UMAR": (6, .93, .95),
         "MBAK LALA": (1, 1.04, 1.1), "RINA": (3, 1.0, 1.0), "KAKEK SURYO": (6, .97, .85), "TOGAR": (9, .9, 1.1),
         "BIDAN NUR": (2, 1.0, 1.1), "BOS DARMA": (7, .88, 1.0), "SINTA": (0, 1.02, 1.08), "PAK SLAMET": (8, .95, 1.05),
         "PAK WIJAYA": (9, 1.04, .98)}
S = r'"((?:[^"\\]|\\.)*)"'
kode = open('src/cerita.h').read()
dialog = {}
def tambah(teks, p):
    if teks not in dialog: dialog[teks] = ucap(teks, *p)
for siapa, teks in re.findall(r'\{([01]), ' + S + r'\}', kode.split('PROLOG[] =')[1].split(';')[0]):
    tambah(teks, JALI if siapa == '1' else NARATOR)
for teks in re.findall(r'\{' + S + ', ' + S + r', \d+, \{', kode): tambah(teks[1], NARATOR)
misi = re.findall(r'\{' + S + ', ' + S + r', \d, ' + S + ', ' + S + ', ' + S + ', ' + S + r'\}', kode)
assert len(misi) == 32
for judul, nama, rute, minta, jawab, tutup in misi:
    tambah(minta, TOKOH[nama]); tambah(jawab, JALI); tambah(tutup, TOKOH[nama])
kode_w = open('src/warung.h').read().split('MENU[3] =')[1].split('struct Lapak')[0]
for n, blok in enumerate(kode_w.split('spanduk')[0].split('{"')[1:]):
    suara = [(7, 1.02, 1.08), (6, 1.0, 1.0), (8, 1.0, 1.08)][n]
    for siapa, teks in re.findall(r'\{([012]), ' + S + r'\}', blok):
        tambah(teks, JALI if siapa == '1' else NARATOR if siapa == '0' else suara)
tulis('dialog.pak', list(dialog.items()))

# ------------------------------------------------------------ teriakan NPC, penumpang, Jali
W1, W2, W3 = (4, 1.0, 1.1), (1, 1.05, 1.1), (3, .97, 1.05)
L1, L2, L3 = (5, 1.03, 1.1), (8, .95, 1.1), (7, 1.0, 1.1)
NPC = {
 "naik": [("Bang, ikut ya!", W1), ("Tanah Abang lewat, Bang?", L2), ("Numpang ya, Bang.", W2), ("Geser dikit dong, Mas.", W3), ("Jalan, Bang. Buru-buru nih.", L1)],
 "turun": [("Kiri, Bang!", W1), ("Kiri, kiri!", L2), ("Depan situ aja, Bang. Ini ongkosnya.", W2), ("Stop, Bang. Makasih ya.", L1), ("Kiri depan, Bang!", W3)],
 "tabrak": [("Aduh, Bang! Pelan-pelan!", W1), ("Astaga! Hati-hati dong!", W3), ("Woi, nyetir yang bener!", L2), ("Ya ampun, kaget saya!", W2)],
 "merah": [("Bang! Itu lampu merah!", W3), ("Woi, merah woi!", L3)],
 "lawan": [("Wah, ngajak ribut lo!", L3), ("Sini lo kalau berani!", L2), ("Apa-apaan nih!", L1)],
 "kabur": [("Tolong! Tolong!", W2), ("Ampun, Bang, ampun!", L1), ("Kabur, kabur!", L2)],
 "ko": [("Aduh, sakit!", L2), ("Ampun, udah, udah!", L3)],
 "sakit": [("Aduh!", JALI), ("Waduh, sakit!", JALI), ("Sialan!", JALI)],
 "pingsan": [("Aduh, kepala gue pusing.", JALI)],
 "serempet": [("Woi! Lihat-lihat dong!", JALI)],
 "preman": [("Heh, setor dulu kalau mau lewat!", L3), ("Ini wilayah kami!", (9, .92, 1.1))],
 "lubang": [("Aduh, Bang, lubangnya!", W1), ("Pinggang saya, Bang!", W3), ("Waduh, jalannya kayak kolam lele.", L2)],
 "nol": [("Mulai dari nol ya, Bang.", (2, 1.0, 1.08))],
 "lunas": [("Sudah, Bang. Terima kasih, hati-hati di jalan.", (2, 1.0, 1.08))],
 "antre": [("Waduh, antreannya panjang.", JALI), ("Antre lagi, antre lagi.", JALI)],
 "pulang": [("Assalamualaikum, Jali pulang.", JALI)],
 "tidur": [("Capek banget. Tidur dulu, ah.", JALI)],
 "bangun": [("Udah pagi. Waktunya narik lagi.", JALI)],
 "ngetem": [("Ayo, ayo! Tanah Abang, Tanah Abang!", L1), ("Senen, Senen! Masih kosong!", L1), ("Blok M, Blok M! Yuk, naik!", L1)],
 "warga": [("Bakso! Bakso!", L3), ("Tahu bulat, digoreng dadakan!", L2), ("Sol sepatu! Sol!", (6, .95, .9)), ("Sayur, sayur! Sayurnya, Bu!", L1),
           ("Aqua, aqua! Tisu, tisu!", (8, 1.1, 1.15)), ("Eh, macet lagi nih.", W1), ("Panas banget hari ini.", W2), ("Udah makan belum, lo?", L2),
           ("Nasi uduknya masih ada, Bu?", W3), ("Ojek, Mbak? Ojek?", L3), ("Nanti sore kumpul di pos, ya.", (6, 1.0, 1.0)), ("Gorengan anget, gorengan!", W1)],
}
npc = []
for k, daftar in NPC.items():
    for i, (teks, p) in enumerate(daftar): npc.append((k + str(i), ucap(teks, *p)))
tulis('npc.pak', npc)

# ------------------------------------------------------------ ambience, kendaraan, efek (disintesis)
acak = np.random.default_rng(7)
def waktu(dt): return np.arange(int(R * dt)) / R
def derau(n, lo, hi):          # derau berfrekuensi terbatas, otomatis mulus saat diulang
    s = np.fft.rfft(acak.standard_normal(n)); f = np.fft.rfftfreq(n, 1 / R)
    s *= 1 / (1 + (lo / np.maximum(f, 1)) ** 4) / (1 + (f / hi) ** 4)
    return rapikan(np.fft.irfft(s, n), 1)
def mesin(dasar, kasar, terang, putus=0.0):
    t = waktu(2.0); a = 0
    for h in range(1, 14):
        a = a + np.sin(2*np.pi*dasar*h*t + h*h) / h ** terang
    a = a * (1 + putus * np.sin(2*np.pi*dasar/2*t)) + kasar * derau(len(t), 60, 900) * (1 + np.sin(2*np.pi*dasar*t))
    return rapikan(a, .8)

t = waktu(12.0); n = len(t)
kota = derau(n, 40, 320) * (.7 + .3*np.sin(2*np.pi*t/6)) + .12 * derau(n, 500, 2500)
def tempel(dst, a, detik, keras):
    i = (np.arange(len(a)) + int(detik * R)) % len(dst); dst[i] += a * keras
def klakson(dt, f1, f2):
    x = waktu(dt)
    a = np.sign(np.sin(2*np.pi*f1*x)) + np.sign(np.sin(2*np.pi*f2*x))
    a = np.convolve(a, np.ones(5) / 5, 'same')
    return a * .35 * np.minimum(1, np.minimum(x, dt - x) * 60)
for detik in (1.7, 5.2, 8.9): tempel(kota, klakson(.22, 420, 525), detik, .12)
for detik in (.5, 3.9, 4.1, 9.8, 10.05):        # kicau burung
    x = waktu(.14); tempel(kota, np.sin(2*np.pi*(2800*x + 5000*x*x)) * np.sin(np.pi*x/.14), detik, .09)
riuh = np.zeros(n)                              # keramaian: obrolan bertumpuk dan diredam
obrolan = [a for k, a in npc if k.startswith(('warga', 'naik', 'turun'))]
for i in range(40):
    a = obrolan[acak.integers(len(obrolan))]
    tempel(riuh, ubah(a, R * acak.uniform(.85, 1.15), R), acak.uniform(0, 12), acak.uniform(.2, .6))
s = np.fft.rfft(riuh); f = np.fft.rfftfreq(n, 1/R); riuh = np.fft.irfft(s / (1 + (f/1100)**4) / (1 + (200/np.maximum(f, 1))**4), n)

def ledakan(dt, lo, hi, redam, nada=0):
    x = waktu(dt)
    return rapikan((derau(len(x), lo, hi) + (np.sin(2*np.pi*nada*x) if nada else 0)) * np.exp(-x*redam), .9)
x = waktu(.35)
koin = rapikan((np.sin(2*np.pi*1568*x) + np.sin(2*np.pi*2093*x) * (x > .08)) * np.exp(-x*9), .6)
tulis('efek.pak', [
    ("angkot", mesin(46, .5, 1.1, .25)), ("motor", mesin(92, .25, .7, .15)), ("mobil", mesin(58, .35, 1.6)),
    ("bus", mesin(32, .8, 1.2, .3)), ("bajaj", mesin(27, .3, .5, .9)),
    ("kota", rapikan(kota, .7)), ("riuh", rapikan(riuh, .7)),
    ("klakson", rapikan(np.concatenate([klakson(.16, 440, 554), np.zeros(1500), klakson(.34, 440, 554)]), .9)),
    ("tabrak", ledakan(.6, 60, 3000, 8, 70)), ("pukul", ledakan(.18, 80, 1800, 30, 110)),
    ("ayun", ledakan(.14, 900, 5000, 22)), ("langkah", ledakan(.09, 120, 1400, 45)), ("koin", koin)])
