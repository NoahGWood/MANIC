#include <app/Application.h>
#include <common/Base.h>
#include <ecs/Components.h>
namespace MANIC
{
    bool Application::Init(const std::string& app_name, int width, int height){
        CORE_INFO("Initializing {}", app_name);
        if(s_Instance){
            CORE_ERROR("Application already exists!");
            return false;
        }        
        s_Instance = this;
        CORE_INFO("Instantiating event router..");
        m_EventRouter = std::make_shared<EventRouter>();
        m_UIManager = std::make_shared<UIManager>(m_EventRouter);
        m_EventRouter->Subscribe(EventCategory::App, EventType::Shutdown, [this](Event& e){
            // Set to running=false here ensures that main loop won't continue running
            // but all Shutdown events can be called.
            m_Running = false;
            return false;
        });
        m_Renderer = std::make_shared<Renderer>();
        m_Window = std::make_shared<Window>();
        if(!m_Window->Init(m_EventRouter, m_UIManager, m_Renderer, app_name, width, height)){
            CORE_CRITICAL("Failed to create window.");
            return false;
        }
        if(!m_Renderer->Init(m_EventRouter, m_Window, m_UIManager)){
            CORE_CRITICAL("Failed to create renderer");
            return false;
        }
        auto main = m_Scene.CreateEntity("Main");
        m_Scene.AddComponent<CameraComponent>(main);
        return true;
    }
    
    bool Application::Tick(){
        auto now = std::chrono::steady_clock::now();
        m_DeltaTime = std::chrono::duration<double>(now - m_LastFrame).count();
        m_LastFrame = now;
        AppTickData data{
            .deltaTime = m_DeltaTime,
            .frame = ++m_Frame,
            .scene = &m_Scene
        };
        Event tick{
            .category = EventCategory::App,
            .type = EventType::Tick,
            .data = data
        };
        m_EventRouter->Emit(tick);
        m_EventRouter->DrainQueuedEvents();
        return m_Running;
    }

    bool Application::Shutdown(){
        if(m_ShutdownCalled) return false;
        m_ShutdownCalled = true;
        CORE_INFO("Shutting application down...");
        // m_Running = false;
        AppShutdownData data;
        Event sd{
            .category = EventCategory::App,
            .type = EventType::Shutdown,
            .data = data
        };
        m_EventRouter->Emit(sd);
        // m_EventRouter->DrainQueuedEvents();
        // CORE_INFO("Closing Window...");
        // m_Window.Shutdown();
        return true;
    }

    

} // namespace MANIC
