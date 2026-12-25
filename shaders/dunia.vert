// dunia -> kamera -> layar. Sama dengan proyeksi() lama.
attribute vec3 a_pos;
attribute vec4 a_col;   // rgb = warna, a = nomor bahan
attribute vec4 a_par;   // ax, az, kilau, datar
uniform vec4 u_kam;     // posisi kamera
uniform vec4 u_arah;    // kc, ks, skala x, skala y
uniform vec4 u_geser;   // geser cakrawala
varying vec4 v_col;
varying vec4 v_par;
varying vec4 v_dunia;   // posisi dunia, w = jarak depan
varying vec3 v_klip;

void main()
{
    float dx = a_pos.x - u_kam.x;
    float dy = a_pos.y - u_kam.y;
    float dz = a_pos.z - u_kam.z;
    float cx = dx * u_arah.x - dz * u_arah.y;
    float cz = dx * u_arah.y + dz * u_arah.x;
    float px = cx * u_arah.z;
    float py = dy * u_arah.w + u_geser.x * cz;
    v_col = a_col;
    v_par = a_par;
    v_dunia = vec4(a_pos, cz);
    v_klip = vec3(px, py, cz);
    // bidang dekat 0.5, jauh 1000
    gl_Position = vec4(px, py, cz * 1.001 - 1.0005, cz);
}
