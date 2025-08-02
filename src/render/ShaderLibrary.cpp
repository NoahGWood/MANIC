#include <render/ShaderLibrary.h>
#include <common/Base.h>
namespace MANIC
{
    std::shared_ptr<Shader> ShaderLibrary::Load(const std::string& name){
        auto it = m_Shaders.find(name);
        if(it != m_Shaders.end()){
            CORE_WARN("Shader: {} already exists. Returning loaded shader.", name);
            return it->second;
        }
        auto vsPath = "shaders_bin/" + name + ".vert.bin";
        auto fsPath = "shaders_bin/" + name + ".frag.bin";
        
        // bgfx::ShaderHandle vs = LoadShader(name + ".vert.bin");
        // bgfx::ShaderHandle fs = LoadShader(name + ".frag.bin");
        bgfx::ProgramHandle prog = LoadProgram(vsPath, fsPath);
        if(!bgfx::isValid(prog)) {
            CORE_ERROR("Failed to create program: {}", name);
            return nullptr;
        }
        auto shader = std::make_shared<Shader>();
        shader->name = name;
        shader->handle = prog;
        m_Shaders[name] = shader;
        return shader;
    }

    std::shared_ptr<Shader> ShaderLibrary::Get(const std::string& name){
        auto it = m_Shaders.find(name);
        return (it != m_Shaders.end() && it->second->isValid()) ? it->second : nullptr;
    }

    void ShaderLibrary::Destroy(const std::string& name){
        auto it = m_Shaders.find(name);
        if(it != m_Shaders.end()){
            if(it->second->isValid()){
                bgfx::destroy(it->second->handle);
            }
            m_Shaders.erase(it);
        }
    }

    void ShaderLibrary::Shutdown(){
        for(auto& [_, shader] : m_Shaders){
            if(shader && shader->isValid()){
                bgfx::destroy(shader->handle);
            }
        }
        m_Shaders.clear();
    }

    bgfx::ShaderHandle LoadShader(const std::string& path){
        std::ifstream file(path, std::ios::binary);
        if(!file || !file.is_open()){
            CORE_FATAL("Failed to open shader: {}", path);
        }
        file.seekg(0, std::ios::end);
        size_t size = file.tellg();
        file.seekg(0);
        std::vector<char> buffer(size);
        file.read(buffer.data(), size);
        const bgfx::Memory* mem = bgfx::copy(buffer.data(), static_cast<uint32_t>(size));
        if(!mem){
            CORE_FATAL("bgfx::copy failed for shader: {}", path);
        }
        bgfx::ShaderHandle handle = bgfx::createShader(mem);
        if (!bgfx::isValid(handle)) {
            CORE_FATAL("Shader creation failed: {}", path);
        }
        return handle;
    }

    bgfx::ProgramHandle LoadProgram(const std::string& vsPath, const std::string& fsPath){
        CORE_INFO("Creating Shader: \n\t{}\n\t{}", vsPath, fsPath);
        bgfx::ShaderHandle vs = LoadShader(vsPath);
        bgfx::ShaderHandle fs = LoadShader(fsPath);
        CORE_INFO("Shader Created!");
        if(!bgfx::isValid(vs)){
            CORE_FATAL("Vertex shader handle invalid!");
        }
        if(!bgfx::isValid(fs)){
            CORE_FATAL("Fragment shader handle invalid!");
        }
        bgfx::ProgramHandle handle = bgfx::createProgram(vs, fs, true);
        if(!bgfx::isValid(handle)){
            CORE_FATAL("Failed to create shader!");
        }
        return handle;
    }
} // namespace MANIC
