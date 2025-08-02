#include <common/Base.h>
#include <render/MeshLibrary.h>
#include <render/DefaultShapes.h>

namespace MANIC
{
    std::shared_ptr<Mesh> MeshLibrary::Create(const std::string& name,
        const void* vertices,
        size_t vSize,
        const void* indices,
        size_t iSize,
        bgfx::VertexLayout layout
    ){
        auto it = m_Meshes.find(name);
        if(it != m_Meshes.end()){
            CORE_INFO("Mesh: {} already exists. Returning existing mesh.", name);
            return it->second;
        }
        std::shared_ptr<Mesh> mesh = std::make_shared<Mesh>();
        mesh->name = name;
        mesh->layout = layout;
        mesh->numVertices = vSize / sizeof(Vertex);
        mesh->numIndices = iSize / sizeof(uint16_t);
        mesh->layoutHandle = bgfx::createVertexLayout(layout);
        const bgfx::Memory* vmem = bgfx::copy(vertices, vSize);
        const bgfx::Memory* imem = bgfx::copy(indices, iSize);
        mesh->vb = bgfx::createVertexBuffer(vmem, layout);
        mesh->ib = bgfx::createIndexBuffer(imem);
        m_Meshes[name] = mesh;
        CORE_INFO("Registering mesh: {} (vSize={}, iSize={})", name, vSize, iSize);
        return mesh;
    }
    std::shared_ptr<Mesh> MeshLibrary::Get(const std::string& name){
        auto it = m_Meshes.find(name);
        return (it != m_Meshes.end() && it->second->isValid()) ? it->second : nullptr;
    }
    void MeshLibrary::Destroy(const std::string& name){
        auto it = m_Meshes.find(name);
        if(it != m_Meshes.end()){
            auto& mesh = it->second;
            if(bgfx::isValid(mesh->vb)) bgfx::destroy(mesh->vb);
            if(bgfx::isValid(mesh->ib)) bgfx::destroy(mesh->ib);
            m_Meshes.erase(it);
        }
    }
    void MeshLibrary::Shutdown(){
        for(auto& [_, mesh] : m_Meshes){
            if(mesh){
                if(bgfx::isValid(mesh->vb)) bgfx::destroy(mesh->vb);
                if(bgfx::isValid(mesh->ib)) bgfx::destroy(mesh->ib);
            }
        }
        m_Meshes.clear();
    }

    void MeshLibrary::InitDefaults(){
        auto quad_mesh = CreateQuad(this);
        auto cube_mesh = CreateCube(this);
        auto sphere_mesh = CreateSphere(this);
        auto it = m_Meshes.find("unit_quad");
        if(it == m_Meshes.end()) CORE_FATAL("Failed to generate unit_quad");
        if(quad_mesh->vb.idx != it->second->vb.idx) CORE_FATAL("Vertex buffer mismatch for unit quad!");
        if(quad_mesh->ib.idx != it->second->ib.idx) CORE_FATAL("Vertex buffer mismatch for unit quad!");
        it = m_Meshes.find("unit_cube");
        if(it == m_Meshes.end()) CORE_FATAL("Failed to generate unit_cube");
        if(cube_mesh->vb.idx != it->second->vb.idx) CORE_FATAL("Vertex buffer mismatch for unit cube!");
        if(cube_mesh->ib.idx != it->second->ib.idx) CORE_FATAL("Vertex buffer mismatch for unit cube!");
        it = m_Meshes.find("unit_sphere_16x32");
        if(it == m_Meshes.end()) CORE_FATAL("Failed to generate unit_sphere");
        if(sphere_mesh->vb.idx != it->second->vb.idx) CORE_FATAL("Vertex buffer mismatch for unit cube!");
        if(sphere_mesh->ib.idx != it->second->ib.idx) CORE_FATAL("Vertex buffer mismatch for unit cube!");
    }
} // namespace MANIC
