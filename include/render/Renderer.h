#pragma once

#include <render/UIManager.h>
#include <event/EventRouter.h>
#include <bgfx/bgfx.h>
#include <ecs/Scene.h>
#include <render/ShaderLibrary.h>
#include <render/TextureLibrary.h>
#include <render/MeshLibrary.h>
#include <imgui.h>
namespace MANIC
{
    class Window; // Forward declare

    struct LineVertex {
        float x,y,z;
        uint32_t color;
    };
    class Renderer{
        public:
            bool Init(std::shared_ptr<EventRouter> router, std::shared_ptr<Window> window, std::shared_ptr<UIManager> uiManager);
            bool BeginFrame();
            bool RenderScene(Scene& scene);
            bool RenderUI(Scene& scene);
            bool EndFrame();
            bool Shutdown();

            void OnWindowResize();

            std::shared_ptr<Shader> GetShader(const std::string& name) { return m_ShaderLibrary.Get(name); }
            std::shared_ptr<Texture> GetTexture(const std::string& name) { return m_TextureLibrary.Get(name); }
            std::shared_ptr<Shader> LoadShader(const std::string& name) { return m_ShaderLibrary.Load(name); }
            std::shared_ptr<Texture> LoadTexture(const std::string &name,
                const void *data,
                uint16_t w, uint16_t h,
                bgfx::TextureFormat::Enum fmt){ return m_TextureLibrary.Load(name, data, w, h, fmt); }

            void ResizeSceneFBO(float width, float height);
        private:
            std::shared_ptr<EventRouter> m_EventRouter;
            std::shared_ptr<Window> m_Window;
            std::shared_ptr<UIManager> m_UIManager;
            ShaderLibrary m_ShaderLibrary;
            TextureLibrary m_TextureLibrary;
            MeshLibrary m_MeshLibrary;
            bgfx::UniformHandle m_SamplerUniform = BGFX_INVALID_HANDLE;
            bgfx::UniformHandle m_LightDir = BGFX_INVALID_HANDLE;
            bgfx::UniformHandle m_LightColor = BGFX_INVALID_HANDLE;
            bgfx::UniformHandle m_ModelViewProj = BGFX_INVALID_HANDLE;
            bgfx::UniformHandle m_EntityHandle = BGFX_INVALID_HANDLE;
            bgfx::FrameBufferHandle m_SceneFBO = BGFX_INVALID_HANDLE;
            bgfx::TextureHandle m_SceneColor = BGFX_INVALID_HANDLE;
            bgfx::TextureHandle m_SceneDepth = BGFX_INVALID_HANDLE;
            bgfx::TextureHandle m_SceneAttachments = BGFX_INVALID_HANDLE;
            uint16_t m_FBOWidth = 512;
            uint16_t m_FBOHeight = 512;
            bool m_ShutdownCalled = false;
    };
} // namespace MANIC
