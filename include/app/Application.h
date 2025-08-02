#pragma once
#include <window/Window.h>
#include <render/Renderer.h>
#include <ecs/Scene.h>
#include <ui/IPanel.h>
#include <ui/IMenu.h>

#include <chrono>
namespace MANIC
{
    class Application{
        public:
            static Application& Get() { return *s_Instance; }
            bool Init(const std::string& app_name, int width, int height);
            bool Tick();
            bool Shutdown();
            bool IsRunning() { return m_Running; }
            std::shared_ptr<UIManager> GetUIManager() { return m_UIManager; }
        private:
            inline static Application* s_Instance = nullptr;
            std::shared_ptr<EventRouter> m_EventRouter;
            std::shared_ptr<UIManager> m_UIManager;
            std::shared_ptr<Window> m_Window;
            std::shared_ptr<Renderer> m_Renderer;

            Scene m_Scene;
            
            bool m_Running = true;
            bool m_ShutdownCalled = false;
            uint64_t m_Frame = 0;
            double m_DeltaTime = 0.0;
            std::chrono::steady_clock::time_point m_LastFrame;
    };
} // namespace MANIC
