
uniform sampler2D field_tex;

void main() {
	vec4 field = texture2D(field_tex, gl_TexCoord[0].xy);
	float amt = length(field);
	gl_FragColor = vec4(amt, amt, amt, 0.1);
}
