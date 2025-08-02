#include <render/UIManager.h>
#include <ecs/Components.h>

#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <bx/bx.h>
#include <bx/math.h>
#include <bx/allocator.h>

namespace MANIC
{   
    static float view[16];
    static float proj[16];

    bool UIManager::WindowInit(SDL_Window* window){
        if(m_WindowInitialized) CORE_FATAL("ImGui Windows Already Initialized!");
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        // Cannot yet support:
        // io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
        // io.BackendFlags |= ImGuiBackendFlags_RendererHasViewports;
        // io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
        ImGui::StyleColorsDark();
        m_WindowInitialized = ImGui_ImplSDL2_InitForOther(window);
        return m_WindowInitialized;
    }
    bool UIManager::WindowEvent(const SDL_Event* event){
        return ImGui_ImplSDL2_ProcessEvent(event);
    }

    bool UIManager::WindowShutdown(){
        ImGui_ImplSDL2_Shutdown();
        return true;
    }

    bool UIManager::RenderInit(ShaderLibrary* shaderLib){
        if(m_RenderInitialized) CORE_FATAL("ImGui Renderer Already Initialized!");

        // Setup ImGui
        // Setup shader layout
        m_ImGuiLayout.begin()
            .add(bgfx::Attrib::Position, 2, bgfx::AttribType::Float)
            .add(bgfx::Attrib::TexCoord0, 2, bgfx::AttribType::Float)
            .add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true)
            .end();
        // Create shader
        m_ImGuiShader = shaderLib->Load("imgui_ocornut");
        m_ImGuiImageShader = shaderLib->Load("imgui_image");
        m_ImageLodEnabled = bgfx::createUniform("u_imageLodEnabled", bgfx::UniformType::Vec4);
        if(m_ImGuiShader == nullptr || !m_ImGuiShader->isValid()){
            CORE_FATAL("Failed to create shader for ImGui");
        }
        m_ImGuiSampler = bgfx::createUniform("s_uiTex", bgfx::UniformType::Sampler);
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        // Upload font texture
        io.Fonts->Clear();
        io.Fonts->AddFontFromFileTTF("fonts/DroidSans.ttf", 16.0f);
        io.Fonts->AddFontFromFileTTF("fonts/fa-regular-400.ttf", 16.0f);
        io.Fonts->AddFontDefault();
        io.Fonts->Build(); // ImGui_ImplBGFX_UpdateTexture will handle
        m_RenderInitialized = true;
        return true;
    }

    bool UIManager::BeginFrame(float width, float height){
        // bgfx::setViewClear(m_ImGuiViewId, 0);
        // bx::mtxIdentity(view);
        // bx::mtxIdentity(proj);
        // bx::mtxOrtho(proj, 0, width, 0, height, 0.0f, 1.0f, 0.0f, true);
        // bgfx::setViewRect(m_ImGuiViewId, 0, 0, width, height);
        // bgfx::setViewClear(m_ImGuiViewId, BGFX_CLEAR_COLOR, 0x110000ff);
        // bgfx::setViewTransform(m_ImGuiViewId, view, proj);
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
        auto io = ImGui::GetIO();
        // Create dockspace if needed
        if(io.ConfigFlags & ImGuiConfigFlags_DockingEnable){
            ImGui::DockSpaceOverViewport();
        }
        return true;
    }

    bool UIManager::Render(Scene& scene){
        if(ImGui::BeginMainMenuBar()){
            if(ImGui::BeginMenu("Window")){
                for(auto& p : m_Panels){
                    if(ImGui::MenuItem(p->Name().c_str())){
                        p->Open();
                    }
                }
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }
        for(auto& p : m_Panels){
            if(p->IsOpen()) p->Render(scene);
        }
        // Render ECS data:
        auto& registry = scene.GetRegistry();
        ImGui::ShowDemoWindow();
        registry.view<UIPanelComponent>().each([this](entt::entity entity, const UIPanelComponent& panel){
            if (panel.isOpen)
                panel.drawCallback();
        });
        return true;
    }

    bool UIManager::EndFrame(){
        ImGui::Render();
        ImDrawData* draw_data = ImGui::GetDrawData();
        int fb_width = int(draw_data->DisplaySize.x * draw_data->FramebufferScale.x);
        int fb_height = int(draw_data->DisplaySize.y * draw_data->FramebufferScale.y);
        if (fb_width == 0 || fb_height == 0) {
            CORE_WARN("INVALID FRAMEBUFFER SIZE");
            return false;
        }
        bgfx::setViewName(m_ImGuiViewId, "ImGui");
        bgfx::setViewMode(m_ImGuiViewId, bgfx::ViewMode::Sequential);

        for(int i=0; i<draw_data->Textures->size(); i++){
            for(auto* tex : draw_data->Textures[i]){
                ImGui_ImplBGFX_UpdateTexture(tex);
            }
        }
        const bgfx::Caps* caps = bgfx::getCaps();
		{
			float ortho[16];
			float x = draw_data->DisplayPos.x;
			float y = draw_data->DisplayPos.y;
			float width = draw_data->DisplaySize.x;
			float height = draw_data->DisplaySize.y;
            // CORE_INFO("Setting Ortho, Transform, and ViewRect");

			bx::mtxOrtho(ortho, x, x + width, y + height, y, 0.0f, 1000.0f, 0.0f, caps->homogeneousDepth);
			bgfx::setViewTransform(m_ImGuiViewId, NULL, ortho);
			bgfx::setViewRect(m_ImGuiViewId, 0, 0, uint16_t(width), uint16_t(height) );
		}

        const ImVec2 clipPos = draw_data->DisplayPos;
        const ImVec2 clipScale = draw_data->FramebufferScale;
        // Render command lists
        for(int32_t ii = 0, num = draw_data->CmdListsCount; ii < num; ++ii){
            // CORE_INFO("Rendering command lists");
            bgfx::TransientVertexBuffer tvb;
            bgfx::TransientIndexBuffer tib;

            const ImDrawList* drawList = draw_data->CmdLists[ii];
			uint32_t numVertices = (uint32_t)drawList->VtxBuffer.size();
			uint32_t numIndices  = (uint32_t)drawList->IdxBuffer.size();
            if(!checkAvailTransientBuffers(numVertices, m_ImGuiLayout, numIndices)){
                CORE_ERROR("Not enough space in transient buffers!");
                // Not enough space in transient buffer
                break;
            }
            // CORE_INFO("Allocating transient buffers.");

            bgfx::allocTransientVertexBuffer(&tvb, numVertices, m_ImGuiLayout);
    		bgfx::allocTransientIndexBuffer(&tib, numIndices);

            // CORE_INFO("Copying vertices to buffer.");
            ImDrawVert* verts = (ImDrawVert*)tvb.data;
            bx::memCopy(verts, drawList->VtxBuffer.begin(), numVertices * sizeof(ImDrawVert));

            // CORE_INFO("Copying indices to buffer.");
			ImDrawIdx* indices = (ImDrawIdx*)tib.data;
			bx::memCopy(indices, drawList->IdxBuffer.begin(), numIndices * sizeof(ImDrawIdx) );

            // CORE_INFO("Initializing encoder.");
            // bgfx::Encoder* encoder = bgfx::begin();
            // Clear old scissor
            // bgfx::setScissor(0, 0, 0, 0);

            // CORE_INFO("Drawing list.");
            for(const ImDrawCmd* cmd = drawList->CmdBuffer.begin(), *cmdEnd = drawList->CmdBuffer.end(); cmd != cmdEnd; ++cmd){
                if (cmd->UserCallback)
				{
                    // CORE_INFO("Callback started.");
					cmd->UserCallback(drawList, cmd);
                    // CORE_INFO("Callback succeeded.");
                } else if(cmd->ElemCount != 0){
                    // CORE_INFO("Drawing started.");
                    uint64_t state = BGFX_STATE_WRITE_RGB | BGFX_STATE_WRITE_A | BGFX_STATE_MSAA |
                        BGFX_STATE_BLEND_FUNC(BGFX_STATE_BLEND_SRC_ALPHA, BGFX_STATE_BLEND_INV_SRC_ALPHA);

                    bgfx::TextureHandle th;
                    ImGuiBGFXHandle texId = ToBGFXTexture(cmd->GetTexID());
                    th = texId.s.handle;
                    bgfx::ProgramHandle prog = m_ImGuiShader->handle;
                    // CORE_WARN("TexID Used: {}", (uintptr_t)cmd->GetTexID());
                    if(ImU64(0) != texId.id){
                    //     // CORE_INFO("Using custom ImGui Texture!");
                        union {
                            ImTextureID ptr;
                            struct {
                                bgfx::TextureHandle handle;
                                uint8_t flags;
                                uint8_t mip;
                            } s;
                        }
                        texture = { texId.id };
						th = texture.s.handle;
                        // if(texture.s.flags & IMGUI_FLAGS_ALPHA_BLEND){
                        //     state |= BGFX_STATE_BLEND_FUNC(BGFX_STATE_BLEND_SRC_ALPHA, BGFX_STATE_BLEND_INV_SRC_ALPHA);
                        // }                        
    					if (texture.s.mip != 0)
						{
                            CORE_INFO("Using Image Texture!");
                            // CORE_FATAL("Images not implemented!");
							const float lodEnabled[4] = { float(texture.s.mip), 1.0f, 0.0f, 0.0f };
							bgfx::setUniform(m_ImageLodEnabled, lodEnabled);
							prog = m_ImGuiImageShader->handle;
						}
                    }
                    // CORE_INFO("Projecting scissor into framebuffer!");
    				// Project scissor/clipping rectangles into framebuffer space
    				ImVec4 clipRect;
    				clipRect.x = (cmd->ClipRect.x - clipPos.x) * clipScale.x;
    				clipRect.y = (cmd->ClipRect.y - clipPos.y) * clipScale.y;
    				clipRect.z = (cmd->ClipRect.z - clipPos.x) * clipScale.x;
    				clipRect.w = (cmd->ClipRect.w - clipPos.y) * clipScale.y;
                    if(clipRect.x < fb_width
                        && clipRect.y < fb_height
                        && clipRect.z >= 0.0f
                        && clipRect.w >= 0.0f
                    ){
                        // CORE_INFO("Applying scissor");
                        const uint16_t xx = uint16_t(bx::max(clipRect.x, 0.0f));
                        const uint16_t yy = uint16_t(bx::max(clipRect.y, 0.0f));
    					bgfx::setScissor(xx, yy
    							, uint16_t(bx::min(clipRect.z, 65535.0f)-xx)
    							, uint16_t(bx::min(clipRect.w, 65535.0f)-yy)
    							);
                        // CORE_INFO("Setting state");
                        bgfx::setState(state);
                        // CORE_INFO("Setting texture");
                        bgfx::setTexture(0, m_ImGuiSampler, th);
                        // CORE_INFO("Setting VBuffer");
                        bgfx::setVertexBuffer(0, &tvb, cmd->VtxOffset, numVertices);
                        // CORE_INFO("Setting IBuffer");
                        bgfx::setIndexBuffer(&tib, cmd->IdxOffset, cmd->ElemCount);
                        // CORE_INFO("Submitting Draw Calls");
                        // bgfx::setScissor(0, 0, 0, 0); // disable scissor after each draw
                        bgfx::submit(m_ImGuiViewId, prog);
                    }
                }
            }
            // CORE_INFO("Ending encoder.");
            // bgfx::end(encoder);
        }
        
        return true;
    }
    


    bool checkAvailTransientBuffers(uint32_t _numVertices, const bgfx::VertexLayout& _layout, uint32_t _numIndices)
    {
        return _numVertices == bgfx::getAvailTransientVertexBuffer(_numVertices, _layout)
            && (0 == _numIndices || _numIndices == bgfx::getAvailTransientIndexBuffer(_numIndices) );
    }

    ImTextureID ToImTextureID(bgfx::TextureHandle handle, uint8_t flags, uint8_t mip) {
        ImGuiBGFXHandle img;
        img.s.handle = handle;
        img.s.flags  = flags;
        img.s.mip    = mip;
        return (ImTextureID)(uintptr_t)img.id;
    }
    ImGuiBGFXHandle ToBGFXTexture(ImTextureID texid){
        ImGuiBGFXHandle out{};
        memcpy(&out, &texid, sizeof(out));
        return out;
    }

     void ImGui_ImplBGFX_UpdateTexture(ImTextureData* tex){
        if(tex->Status == ImTextureStatus_WantCreate){
            // TODO:
            /*
                1. Store an array of texture pointers
                2. Create texture from bgfx::createTexture2D
                3. Set TexID to bgfx::TextureHandle
            */
           auto fmt = tex->BytesPerPixel == 1 ? bgfx::TextureFormat::R8 : bgfx::TextureFormat::RGBA8;
           const bgfx::Memory* mem = bgfx::copy(tex->GetPixels(), tex->Width * tex->Height * tex->BytesPerPixel);
           bgfx::TextureHandle texHandle = bgfx::createTexture2D((uint16_t)tex->Width, (uint16_t)tex->Height, false, 1, fmt, 0, mem);
           tex->SetTexID(ToImTextureID(texHandle));
           tex->BackendUserData = nullptr;
           tex->SetStatus(ImTextureStatus_OK);
           return;
        }
        if(tex->Status == ImTextureStatus_WantUpdates){
            // Upload a rectangle of pixels to the existing texture
            // - We only ever write to textures regions which have never been used before!
            // - Use tex->TexID or tex->BackendUserData to retrieve your stored data.
            ImGuiBGFXHandle convert = ToBGFXTexture(tex->TexID);
            bgfx::TextureHandle handle = convert.s.handle;
            if(!bgfx::isValid(handle)){
                tex->SetStatus(ImTextureStatus_OK); // Silently ignore
                CORE_ERROR("Invalid handle!");
            }
            // - Use tex->UpdateRect.x/y, tex->UpdateRect.w/h to obtain the block position and size.
            //   - Use tex->Updates[] to obtain individual sub-regions within tex->UpdateRect. Not recommended.
            // - Read from our CPU-side copy of the texture and copy to your graphics API.
            // - Use tex->Width, tex->Height, tex->GetPixels(), tex->GetPixelsAt(), tex->GetPitch() as needed.
            int x = tex->UpdateRect.x;
            int y = tex->UpdateRect.y;
            int w = tex->UpdateRect.w;
            int h = tex->UpdateRect.h;
            int pitch = tex->GetPitch();
            const void* data = tex->GetPixelsAt(x, y);
            // Note: BGFX_COPY_IGNORE == 0, so no flags needed
            const bgfx::Memory* mem = bgfx::copy(data, h * pitch);
            bgfx::updateTexture2D(handle, 0, 0, (uint16_t)x, (uint16_t)y, (uint16_t)w, (uint16_t)h, mem);

            // Acknowledge update
            tex->SetStatus(ImTextureStatus_OK);
            return;
        }
        if (tex->Status == ImTextureStatus_WantDestroy && tex->UnusedFrames > 0)
        {
            // If you use staged rendering and have in-flight renders, changed tex->UnusedFrames > 0 check to higher count as needed e.g. > 2

            // Destroy texture
            // - Use tex->TexID or tex->BackendUserData to retrieve your stored data.
            // - Destroy texture in your graphics API.
            ImGuiBGFXHandle h = ToBGFXTexture(tex->TexID);
            bgfx::TextureHandle handle = h.s.handle;
            if(bgfx::isValid(handle)) bgfx::destroy(handle);
            // Acknowledge destruction
            tex->SetTexID(ImTextureID_Invalid);
            tex->BackendUserData = nullptr;
            tex->SetStatus(ImTextureStatus_Destroyed);
        }
    }
} // namespace MANIC
