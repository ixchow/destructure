
uniform sampler2D large_tex;

void main() {
	vec2 at = gl_TexCoord[0].xy;
	gl_FragColor = texture2D(large_tex, at); //assume linear blending. whoo.
}
