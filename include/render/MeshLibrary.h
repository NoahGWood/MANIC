#pragma once
#include <unordered_map>
#include <string>
#include <memory>
#include <bgfx/bgfx.h>

namespace MANIC
{
    struct Mesh{
        std::string name;
        bgfx::VertexBufferHandle vb = BGFX_INVALID_HANDLE;
        bgfx::IndexBufferHandle ib = BGFX_INVALID_HANDLE;
        bgfx::VertexLayout layout;
        bgfx::VertexLayoutHandle layoutHandle = BGFX_INVALID_HANDLE;
        size_t numVertices = 0;
        size_t numIndices = 0;
        bool isValid() const {
            return bgfx::isValid(vb) && bgfx::isValid(ib);
        }
    };
    class MeshLibrary{
        public:
            void InitDefaults();
            std::shared_ptr<Mesh> Create(const std::string& name,
                const void* vertices,
                size_t vSize,
                const void* indices,
                size_t iSize,
                bgfx::VertexLayout layout);
            std::shared_ptr<Mesh> Get(const std::string& name);
            void Destroy(const std::string& name);
            void Shutdown();

        private:
            std::unordered_map<std::string, std::shared_ptr<Mesh>> m_Meshes;

    };
} // namespace MANIC
