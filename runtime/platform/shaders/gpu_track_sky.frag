#version 450
#extension GL_GOOGLE_include_directive : require
#include "gpu_track.glsl"
layout(location = 0) in vec3 v_to;
layout(location = 0) out vec4 out_colour;
void main() { out_colour = vec4(shown(textureLod(sky_picture, sky_at(normalize(v_to)), 0.0).rgb * frame.sky.x), 1.0); }
