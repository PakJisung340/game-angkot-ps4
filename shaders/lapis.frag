// lapisan 2D buatan CPU (langit, HUD). Urutan byte di memori: B, G, R, A.
uniform sampler2D u_gambar;
varying vec2 v_uv;
void main()
{
    vec4 c = texture2D(u_gambar, v_uv);
    gl_FragColor = vec4(c.b, c.g, c.r, min(c.a * 2.0, 1.0));
}
