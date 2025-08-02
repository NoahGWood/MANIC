#include <bgfx_shader.sh>

uniform vec4 u_EntityID;

void main() {
    gl_FragColor = u_EntityID / 255.0;
}
