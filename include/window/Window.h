#pragma once
#include <event/EventRouter.h>
#include <render/UIManager.h>
#include <render/Renderer.h>
#include <SDL2/SDL.h>
#include <SDL_syswm.h>
#include <string>

namespace MANIC
{
    class Window{
        public:
            bool Init(std::shared_ptr<EventRouter> router,
                std::shared_ptr<UIManager> uiManager, std::shared_ptr<Renderer> renderer,
                const std::string& title, int width, int height);
            bool PollEvents();
            bool Tick(double dt);
            bool Shutdown();

            bool IsRunning() const { return m_Running; }
            SDL_Window* GetSDLWindow() const { return m_Window; }
            SDL_SysWMinfo GetWindowWMInfo() const { return m_WMI; }
            int GetWidth() const { return m_Width; }
            int GetHeight() const { return m_Height; }

        private:
            std::shared_ptr<EventRouter> m_EventRouter;
            std::shared_ptr<UIManager> m_UIManager;
            std::shared_ptr<Renderer> m_Renderer;
            SDL_Window* m_Window = nullptr;
            SDL_SysWMinfo m_WMI;
            bool m_Running = true;
            int m_Width=0, m_Height=0;
    };
} // namespace MANIC
