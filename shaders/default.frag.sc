$input v_texcoord0, v_normal

#include <bgfx_shader.sh>

SAMPLER2D(s_texColor, 0);

uniform vec4 u_lightDir;
uniform vec4 u_lightColor;


void main() {
    vec3 normal = normalize(v_normal);
    float NdotL = max(dot(normal, -u_lightDir.xyz), 0.01);

    vec4 texColor = texture2D(s_texColor, v_texcoord0);
    vec3 litColor = texColor.rgb * (0.2 + 0.8 * NdotL) * u_lightColor.xyz; // add ambient term

    gl_FragColor = vec4(litColor, texColor.a);
}
