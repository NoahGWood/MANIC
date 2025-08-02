#pragma once

#include <SDL2/SDL.h>
#include <bgfx/bgfx.h>
#include <render/ShaderLibrary.h>
#include <imgui.h>

#include <event/EventRouter.h>
#include <ui/IPanel.h>
#include <ui/IMenu.h>
#include <ecs/Scene.h>

#define IMGUI_FLAGS_NONE        UINT8_C(0x00)
#define IMGUI_FLAGS_ALPHA_BLEND UINT8_C(0x01)

namespace MANIC
{
    union ImGuiBGFXHandle {
        struct {
            bgfx::TextureHandle handle;
            uint8_t flags;
            uint8_t mip;
        } s;
        ImTextureID id;
    };

    struct ImDrawVertBGFX {
        float pos[3];
        float uv[2];
        uint32_t col;
    };

    ImTextureID ToImTextureID(bgfx::TextureHandle handle, uint8_t flags = 0, uint8_t mip = 0);
    ImGuiBGFXHandle ToBGFXTexture(ImTextureID texid);
    void ImGui_ImplBGFX_UpdateTexture(ImTextureData* tex);
    bool checkAvailTransientBuffers(uint32_t _numVertices, const bgfx::VertexLayout& _layout, uint32_t _numIndices);
    class UIManager{
        public:
            UIManager(std::shared_ptr<EventRouter> router)
                : m_EventRouter(router){}
            bool WindowInit(SDL_Window* window);
            bool WindowEvent(const SDL_Event* event);
            bool RenderInit(ShaderLibrary* shaderLib);
            bool BeginFrame(float width, float height);
            bool Render(Scene& scene);
            bool EndFrame();
            bool WindowShutdown();

            template<typename T, typename... Args>
            void AddPanel(Args&&... args){
                // static_assert(std::is_base_of_v<IPanel, T>, "Panel must inherit IPanel");
                m_Panels.push_back(std::make_unique<T>(std::forward<Args>(args)...));
            }

            template<typename T, typename... Args>
            void AddMenu(Args&&... args){
                m_Menus.push_back(std::make_unique<T>(std::forward<Args>(args)...));
            }

        private:
            std::vector<std::unique_ptr<IPanel>> m_Panels;
            std::vector<std::unique_ptr<IMenu>> m_Menus;
            bool m_WindowInitialized = false;
            bool m_RenderInitialized = false;
            std::shared_ptr<EventRouter> m_EventRouter;
            std::shared_ptr<Shader> m_ImGuiShader;
            std::shared_ptr<Shader> m_ImGuiImageShader;
            bgfx::ViewId m_ImGuiViewId = 1;
            bgfx::VertexLayout m_ImGuiLayout;
            bgfx::TextureHandle m_FontTexture;
            bgfx::UniformHandle m_ImageLodEnabled;
            bgfx::UniformHandle m_ImGuiSampler;
    };
} // namespace MANIC
