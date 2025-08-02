#include <window/Window.h>
#include <app/Application.h>
#include <common/Base.h>
#include <memory>

namespace MANIC
{
    bool Window::Init(std::shared_ptr<EventRouter> router,
        std::shared_ptr<UIManager> uiManager, std::shared_ptr<Renderer> renderer,
        const std::string& title, int width, int height){
        m_EventRouter = router;
        m_UIManager = uiManager;
        m_Renderer = renderer;
        m_Width = width;
        m_Height = height;
        // Create SDL window
        CORE_INFO("Initializing SDL...");
        if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0){
            CORE_ERROR("SDL_Init failed: {}", SDL_GetError());
            return false;
        }
        CORE_TRACE("SDL Initialized.");

        CORE_INFO("Creating Window...");
        m_Window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED,
                SDL_WINDOWPOS_CENTERED, m_Width, m_Height, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
            );
        if(!m_Window){
            CORE_ERROR("Error while creating window: {}",SDL_GetError());
            return false;
        }
        SDL_VERSION(&m_WMI.version);
        if(!SDL_GetWindowWMInfo(m_Window, &m_WMI)){
            CORE_FATAL("Failed to get WMInfo: {}", SDL_GetError());
        }

        CORE_INFO("Initializing UI manager");
        if(!m_UIManager->WindowInit(m_Window)){
            CORE_FATAL("Failed to setup UI manager!");
        }
        // Subscribe to tick event
        m_EventRouter->Subscribe(EventCategory::App, EventType::Tick, [this](Event& e){
            if(auto* tick = std::get_if<AppTickData>(&e.data)){
                Tick(tick->deltaTime);
                return false;
            }
            return false;
        });
        m_EventRouter->Subscribe(EventCategory::App, EventType::Shutdown, [this](Event& e){
            Shutdown();
            return false;
        });
        return true;    
    }

    bool Window::Tick(double dt){
        if(!PollEvents()) return false;

        return true;
    }

    bool Window::PollEvents(){
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_QUIT){
                Application::Get().Shutdown();
                return false;
            }            // Handle closing on multi-viewports
            else if (e.type == SDL_WINDOWEVENT){
                if(e.window.event == SDL_WINDOWEVENT_CLOSE){
                    if(e.window.windowID == SDL_GetWindowID(m_Window)) {
                        Application::Get().Shutdown();
                        return false;
                    }
                }
            }       // Handle resize
            if(e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_RESIZED){
                m_Width = e.window.data1;
                m_Height = e.window.data2;
                m_Renderer->OnWindowResize();
            }
            m_UIManager->WindowEvent(&e);
        }
        return true;
    }
    bool Window::Shutdown(){
        CORE_INFO("Shutting window down");
        m_UIManager->WindowShutdown();
        if(m_Window){
            SDL_DestroyWindow(m_Window);
            m_Window = nullptr;
        }
        SDL_Quit();
        m_Running = false;
        return m_Running;
    }

} // namespace MANIC
