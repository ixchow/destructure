
//#extension GL_ARB_texture_rectangle : enable

//uniform sampler2DRect posvel_tex;
//uniform sampler2DRect color_tex;

uniform vec2 world;

void main() {
	vec2 pos = gl_Vertex.xy;
	vec3 color = gl_Color.xyz;
	gl_Position = vec4(pos.x / world.x * 2.0 - 1.0, pos.y / world.y * 2.0 - 1.0, 0.0, 1.0);
	gl_FrontColor = gl_BackColor = vec4(color, 1.0);
}
