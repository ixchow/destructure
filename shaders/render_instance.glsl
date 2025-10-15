#extension GL_ARB_texture_rectangle : enable

uniform sampler2DRect instance_tex;

uniform vec2 dir;
//uniform vec2 trans;
//uniform float rot;

uniform float att;

void main() {
	vec3 field = texture2DRect(instance_tex, gl_TexCoord[0].xy).xyz;
	gl_FragColor = vec4(field.x * dir.x + field.y *-dir.y, field.x * dir.y + field.y * dir.x, 0.0, field.z * att);
}
