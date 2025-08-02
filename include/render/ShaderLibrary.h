#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include <bgfx/bgfx.h>

namespace MANIC
{
    struct Shader{
        std::string name;
        bgfx::ProgramHandle handle = BGFX_INVALID_HANDLE;
        bool isValid() const { return bgfx::isValid(handle); }
    };

    class ShaderLibrary {
        public:
            std::shared_ptr<Shader> Load(const std::string& name);
            std::shared_ptr<Shader> Get(const std::string& name);
            void Destroy(const std::string& name);
            void Destroy(std::shared_ptr<Shader> shader) { return Destroy(shader->name); }
            void Shutdown();
        private:
            std::unordered_map<std::string, std::shared_ptr<Shader>> m_Shaders;
    };

    bgfx::ShaderHandle LoadShader(const std::string& path);
    bgfx::ProgramHandle LoadProgram(const std::string& vsPath, const std::string& fsPath);
} // namespace MANIC
