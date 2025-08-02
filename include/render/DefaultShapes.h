#pragma once
#include <bgfx/bgfx.h>

namespace MANIC
{
    class Mesh; // Forward declare
    class MeshLibrary; // Forward declare

    #pragma pack(push, 1)
    struct Vertex {
        float nx, ny, nz; // normals
        float x, y, z;
        float u, v;
    };
    #pragma pack(pop)

    static bool hasLayout = false;
    static const bgfx::VertexLayout& CreateDefaultLayout() {
        static bgfx::VertexLayout layout;
        if(!hasLayout){
        layout.begin()
            .add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
            .add(bgfx::Attrib::Normal,   3, bgfx::AttribType::Float)
            .add(bgfx::Attrib::TexCoord0, 2, bgfx::AttribType::Float)
            .end();
            hasLayout = true;
        }
        return layout;
    }

    std::shared_ptr<Mesh> CreateQuad(MeshLibrary*  ml);
    std::shared_ptr<Mesh> CreateCube(MeshLibrary*  ml);
    std::shared_ptr<Mesh> CreateSphere(MeshLibrary* ml, int stacks = 16, int slices = 32, float radius = 0.5f);
} // namespace MANIC
