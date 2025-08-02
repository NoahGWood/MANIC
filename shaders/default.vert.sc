$input a_position,  a_normal, a_texcoord0
$output v_texcoord0, v_normal
#include <bgfx_shader.sh>

void main() {
    gl_Position = mul(u_modelViewProj, vec4(a_position.xyz, 1.0));

    v_texcoord0 = a_texcoord0;
    v_normal = mul(u_modelView, vec4(a_normal.xyz, 0.0)).xyz;
}
