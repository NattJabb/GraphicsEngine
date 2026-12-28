#version 450 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aCol;

struct GerstnerWave{
	vec2 dir;
    float k;
    float A;
    float omega;
    float phase;
    float Q;
};

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform float time;

out vec3 colPos;

void main() {
	mat4 vp = projection * view;

	vec4 pos = model * vec4(aPos, 1.0);
	pos.y += sin(pos.x + time) / 2;

	colPos = vec3(pos.x, pos.y, pos.z) * 0.05;

	gl_Position = vp * pos;
}