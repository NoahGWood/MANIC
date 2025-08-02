#include <common/Base.h>
#include <render/Renderer.h>
#include <render/RenderLogger.h>
#include <window/Window.h>
#include <ecs/Components.h>
#include <ecs/Scene.h>
#include <bx/bx.h>
#include <bx/math.h>
#include <bx/allocator.h>
#include <bgfx/embedded_shader.h>
#include <fstream>
#include <render/DefaultShapes.h>
#include <ImGuizmo.h>


namespace MANIC
{

    static const bgfx::ViewId s_RenderViewId = 0;
    static const bgfx::ViewId s_ImGuiViewId = 1;
    static const bgfx::ViewId viewOrder[2] = { s_RenderViewId, s_ImGuiViewId };
    // Camera
    static float view[16];
    static float proj[16];
    static glm::vec4 lightDir = glm::normalize(glm::vec4(0.5f, -0.5f, -1.0f, 0.0f));
    static glm::vec4 lightColor = glm::vec4(1.0f);

    static float fov = 60.0f;
    static float nearClip = 0.1f;
    static float farClip  = 100.0f;

    static CameraComponent* s_Camera = nullptr;
    static TransformComponent* s_CamTransform = nullptr;

    // Line drawing
    static bgfx::VertexLayout lineLayout;
    static std::shared_ptr<Shader> s_LineShader;

    void Renderer::ResizeSceneFBO(float width, float height){
        // Destroy old resources
        if (bgfx::isValid(m_SceneFBO))
            bgfx::destroy(m_SceneFBO);
        if (bgfx::isValid(m_SceneColor))
            bgfx::destroy(m_SceneColor);
        if (bgfx::isValid(m_SceneDepth))
            bgfx::destroy(m_SceneDepth);
        if (bgfx::isValid(m_SceneAttachments))
            bgfx::destroy(m_SceneAttachments);

        // Create new textures
        m_SceneColor = bgfx::createTexture2D(
            width, height, false, 1,
            bgfx::TextureFormat::RGBA8,
            BGFX_TEXTURE_RT
        );

        m_SceneAttachments = bgfx::createTexture2D(
            width, height, false, 1,
            bgfx::TextureFormat::RGBA8,
            BGFX_TEXTURE_RT
        );

        m_SceneDepth = bgfx::createTexture2D(
            width, height, false, 1,
            bgfx::TextureFormat::D24S8,
            BGFX_TEXTURE_RT_WRITE_ONLY
        );

        bgfx::TextureHandle attachments[2] = { m_SceneColor, m_SceneDepth};
        m_SceneFBO = bgfx::createFrameBuffer(2, attachments, true);

        m_FBOWidth  = width;
        m_FBOHeight = height;
    }

    bool Renderer::Init(std::shared_ptr<EventRouter> router, std::shared_ptr<Window> window, std::shared_ptr<UIManager> uiManager){
        m_EventRouter = router;
        m_Window = window;
        m_UIManager = uiManager;
        // Setup BGFX Logger
        static RenderLogger s_Logger;

        bx::mtxIdentity(view);
        bx::mtxIdentity(proj);   // ensure both matrices are valid

        SDL_SysWMinfo wmi;
        SDL_VERSION(&wmi.version);
        if(!SDL_GetWindowWMInfo(m_Window->GetSDLWindow(), &wmi)){
            CORE_FATAL("Failed to get WMInfo: {}", SDL_GetError());
        }
        bgfx::Init init;
        init.callback = &s_Logger;
        init.type = bgfx::RendererType::OpenGL;
        // init.type = bgfx::RendererType::Count;
        init.platformData.nwh = (void*)(uintptr_t)wmi.info.x11.window;
        init.platformData.ndt = wmi.info.x11.display;
        init.resolution.width = m_Window->GetWidth();
        init.resolution.height = m_Window->GetHeight();
        if(!bgfx::init(init)){
            CORE_CRITICAL("Failed to initialize BGFX.");
            return false;
        }
        // bgfx::setDebug(BGFX_DEBUG_TEXT | BGFX_DEBUG_STATS);
        // bgfx::setDebug(BGFX_DEBUG_TEXT | BGFX_DEBUG_STATS | BGFX_DEBUG_IFH);

        // bgfx::setDebug(BGFX_DEBUG_TEXT);
        m_EventRouter->Subscribe(EventCategory::App, EventType::Shutdown, [this](Event& e){
            m_ShutdownCalled = true;
            Shutdown();
            return false;
        });
        CORE_INFO("Initializing Default Uniform");

        // Init default uniform
        CORE_INFO("Creating Sampler Uniform");
        m_SamplerUniform = bgfx::createUniform("s_texColor", bgfx::UniformType::Sampler);
        m_LightDir = bgfx::createUniform("u_lightDir", bgfx::UniformType::Vec4);
        m_LightColor = bgfx::createUniform("u_lightColor", bgfx::UniformType::Vec4);
        m_EntityHandle = bgfx::createUniform("u_EntityID", bgfx::UniformType::Vec4);

        lineLayout.begin()
            .add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
            .add(bgfx::Attrib::Color0,   4, bgfx::AttribType::Uint8, true) // optional
            .end();
        // Init default meshes
        CORE_INFO("Initializing Default Meshes");
        m_MeshLibrary.InitDefaults();
        CORE_INFO("Adding Default Texture");
        // Add default/white texture
        uint32_t white = 0xffffffff;
        auto defaultTex = m_TextureLibrary.Load("default", &white, 1, 1, bgfx::TextureFormat::RGBA8);
        CORE_INFO("Loading default shaders");
        // Add default shaders
        auto shader = m_ShaderLibrary.Load("default");
        s_LineShader = m_ShaderLibrary.Load("line");

        // Reset once
        bgfx::reset(m_Window->GetWidth(), m_Window->GetHeight(), BGFX_RESET_VSYNC);
        

        // Create framebuffer for scene
        ResizeSceneFBO(512,512);

        // Init ImGui
        m_UIManager->RenderInit(&m_ShaderLibrary);
        m_EventRouter->Subscribe(EventCategory::App, EventType::Tick, [this](Event& e){
            if(m_ShutdownCalled) return false;
            // Grab scene
            if(auto* tick = std::get_if<AppTickData>(&e.data)){
                // CORE_INFO("Render called!");
                if(tick->scene != nullptr){
                    BeginFrame();
                    // CORE_INFO("Render BeginFrame Complete");
                    RenderScene(*tick->scene);
                    // CORE_INFO("Render Scene Complete");
                    m_UIManager->Render(*tick->scene);
                    // RenderUI(m_Scene);
                    EndFrame();
                    // CORE_INFO("Render EndFrame Complete");
                }
    
            }
            return false;
        });

        return true;
    }

    void Renderer::OnWindowResize(){
        bgfx::reset((uint32_t)m_Window->GetWidth(), (uint32_t)m_Window->GetHeight(), BGFX_RESET_VSYNC);
    }
    bool Renderer::BeginFrame(){
        float width = m_Window->GetWidth();
        float height = m_Window->GetHeight();
        bgfx::setViewFrameBuffer(s_RenderViewId, m_SceneFBO);
        bgfx::setViewName(s_RenderViewId, "Renderer");
        bgfx::setViewRect(s_RenderViewId, 0, 0, m_FBOWidth, m_FBOHeight);
        bgfx::setViewClear(s_RenderViewId, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH | BGFX_CLEAR_STENCIL, 0x303030ff);
        bgfx::setViewClear(s_ImGuiViewId, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0x000000ff);
        bgfx::setViewTransform(s_RenderViewId, view, proj);
        bgfx::setViewOrder(0,3,viewOrder);
        bgfx::touch(s_RenderViewId); // Scene
        bgfx::touch(s_ImGuiViewId); // Scene
        // ImGui:
        m_UIManager->BeginFrame(width, height);
        return true;
    }

    bool Renderer::RenderScene(Scene& scene){
        // Iterate over mesh/camera components and raw
        auto& registry = scene.GetRegistry();

        registry.view<CameraComponent, TransformComponent>().each(
            [this](entt::entity entity, CameraComponent& cam, TransformComponent& tf){
                if(cam.primary){
                    if(s_Camera != nullptr && s_Camera != &cam) {
                        CORE_ERROR("Scene camera already active!");
                        return;
                    }
                    glm::vec3 pos = tf.position;
                    glm::vec3 target = pos + tf.Forward();
                    glm::vec3 up = tf.Up();
                    bx::mtxLookAt(view, {pos.x,pos.y,pos.z}, {target.x, target.y, target.z}, {up.x,up.y,up.z});
                    float aspect = m_FBOWidth / m_FBOHeight;
                    if(cam.orthographic){
                        bx::mtxOrtho(proj, -cam.orthoSize*aspect, cam.orthoSize*aspect, -cam.orthoSize, cam.orthoSize, cam.nearClip, cam.farClip, 0.0f, bgfx::getCaps()->homogeneousDepth);
                    }
                    else{
                        bx::mtxProj(proj, cam.fov, aspect, cam.nearClip, cam.farClip, bgfx::getCaps()->homogeneousDepth);
                    }
                    s_Camera = &cam;
                    s_CamTransform = &tf;

                    // if(ImGui::Begin("ECS Camera System!")){
                    //     ImGui::Checkbox("Primary", &cam.primary);
                    //     ImGui::Checkbox("Orthographic", &cam.orthographic);
                    //     ImGui::SliderFloat("FOV", &cam.fov, 30.f, 120.f);
                    //     ImGui::DragFloat("Near", &cam.nearClip, 0.01f, 0.01f, 10.f);
                    //     ImGui::DragFloat("Far", &cam.farClip, 1.f, 1.f, 1000.f);
                    //     // DrawTransformInspector(tf);
                    // }
                    // ImGui::End();
                }
            }
        );
    
        registry.view<LineComponent>().each(
            [this](entt::entity entity, const auto& line){
                bgfx::TransientVertexBuffer tvb;
                bgfx::allocTransientVertexBuffer(&tvb, 2, lineLayout);
                LineVertex* verts = (LineVertex*)tvb.data;
                verts[0] = { line.start.x, line.start.y, line.start.z, line.color };
                verts[1] = { line.end.x, line.end.y, line.end.z, line.color };
                bgfx::setVertexBuffer(0, &tvb);
                bgfx::setState(BGFX_STATE_DEFAULT | BGFX_STATE_PT_LINES | BGFX_STATE_WRITE_RGB | BGFX_STATE_WRITE_Z | BGFX_STATE_DEPTH_TEST_LESS);
                bgfx::submit(s_RenderViewId, s_LineShader->handle);
            }
        );


        registry.view<GridComponent>().each(
            [this](entt::entity entity, const auto& grid){
                bgfx::TransientVertexBuffer tvb;
                uint32_t vertexCount = static_cast<uint32_t>(grid.lines.size() * 2);
                bgfx::allocTransientVertexBuffer(&tvb, vertexCount, lineLayout);
                LineVertex* verts = (LineVertex*)tvb.data;
                for(int i=0; i<grid.lines.size(); ++i){
                    auto line = grid.lines[i];
                    verts[i * 2 ] = { line.start.x, line.start.y, line.start.z, line.color };
                    verts[i * 2 + 1] = { line.end.x, line.end.y, line.end.z, line.color };
                }
                // First pass: Color
                bgfx::setVertexBuffer(0, &tvb);
                bgfx::setState(BGFX_STATE_DEFAULT | BGFX_STATE_PT_LINES | BGFX_STATE_WRITE_RGB | BGFX_STATE_WRITE_Z | BGFX_STATE_DEPTH_TEST_LESS);
                bgfx::submit(s_RenderViewId, s_LineShader->handle);

            }
        );

        registry.view<TransformComponent, MeshComponent, MaterialComponent>().each(
            [this](entt::entity entity, const auto& tf, const auto& mesh, const auto& mat){
                auto meshRes = m_MeshLibrary.Get(mesh.name);
                auto shader = m_ShaderLibrary.Get(mat.shader);
                auto texture = m_TextureLibrary.Get(mat.texture);
                // CORE_INFO("Submitting draw for entity {}", (uint32_t)entity);
                if (!meshRes || !shader || !texture) {
                    CORE_INFO("Failed to find info for mesh: {}", mesh.name);
                    // CORE_ERROR("Null resource retrieved.");
                    return;
                }
                if(!meshRes->isValid()){
                    CORE_ERROR("Invalid mesh!");
                    return;
                }
                if(!shader->isValid()){
                    CORE_ERROR("Invalid shader!");
                    return;
                }
                if(!texture->isValid()){
                    CORE_ERROR("Invalid texture!");
                    return;
                }
                // float idVal[4] = {(float)entity,0,0,0};
                auto matrix = tf.GetMatrix();
                auto model = glm::value_ptr(matrix);
                bgfx::setTransform(model);
                bgfx::setVertexBuffer(0, meshRes->vb);
                bgfx::setIndexBuffer(meshRes->ib);
 
                // First pass: Color
                bgfx::setUniform(m_LightDir, &lightDir);
                bgfx::setUniform(m_LightColor, &lightColor);
                bgfx::setTexture(0, m_SamplerUniform, texture->handle);
                bgfx::setState(BGFX_STATE_DEFAULT | BGFX_STATE_WRITE_Z | BGFX_STATE_DEPTH_TEST_LESS);
                bgfx::submit(s_RenderViewId, shader->handle);
                
            });
        return true;
    }

    bool Renderer::RenderUI(Scene& scene){
        auto& registry = scene.GetRegistry();
        m_UIManager->Render(scene);
        ImGui::ShowDemoWindow();
        registry.view<UIPanelComponent>().each([this](entt::entity entity, const UIPanelComponent& panel){
            if (panel.isOpen)
                panel.drawCallback();
        });
        return true;
    }
    bool Renderer::EndFrame(){
        m_UIManager->EndFrame();
        bgfx::frame();
        return true;
    }
    bool Renderer::Shutdown(){
        bgfx::destroy(m_SamplerUniform);
        m_MeshLibrary.Shutdown();
        m_ShaderLibrary.Shutdown();
        m_TextureLibrary.Shutdown();
        if(m_Window->IsRunning()){
            bgfx::shutdown();
        }
        return true;
    }
} // namespace MANIC
