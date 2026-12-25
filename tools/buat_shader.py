"""GLSL di shaders/ -> build/shader_angkot.h (butuh LLVM dengan target AMDGPU)."""
import os, subprocess, sys
akar = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
keluar = os.path.join(akar, "build")
os.makedirs(keluar, exist_ok=True)

def jabarkan(s):
    """DERAU(a, b) -> baca tekstur derau."""
    s = "\n".join(l for l in s.split("\n") if not l.startswith("//"))
    while True:
        i = s.find("DERAU(")
        if i < 0:
            return s
        j, dalam = i + 6, 1
        while dalam:
            dalam += {"(": 1, ")": -1}.get(s[j], 0)
            j += 1
        s = s[:i] + "(texture2D(u_derau, (floor(vec2(%s)) + 0.5) / 256.0).r - 0.5)" % s[i + 6:j - 1] + s[j:]


baris = ["// Dibuat oleh tools/buat_shader.py"]
for nama in ("dunia.vert", "dunia.frag", "topeng.frag", "lapis.vert", "lapis.frag"):
    sb = os.path.join(keluar, nama + ".sb")
    sumber = os.path.join(keluar, nama)
    open(sumber, "w").write(jabarkan(open(os.path.join(akar, "shaders", nama)).read()))
    subprocess.check_call([sys.executable, os.path.join(akar, "third_party/ps4gl/tools/shadersbC.py"),
                           sumber, "-o", sb])
    data = open(sb, "rb").read()
    print(nama, len(data), "byte")
    baris.append("static const unsigned char g_%s[] = {%s};" % (nama.replace(".", "_"), ",".join(map(str, data))))
open(os.path.join(keluar, "shader_angkot.h"), "w").write("\n".join(baris) + "\n")
