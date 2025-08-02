#include <editor/DrawingPanel.h>
#include <command/AddShapeCommand.h>
#include <command/DeleteShapeCommand.h>
#include <ecs/Scene.h>

namespace MANIC
{
    ImVec2 LocalToScreen(ImVec2 local, const ImVec2& canvasP0, const SceneSettings& settings) {
        return ImVec2(
            canvasP0.x + settings.panOffset.x + local.x * settings.zoom,
            canvasP0.y + settings.panOffset.y + local.y * settings.zoom
        );
    }

    ImVec2 ScreenToLocal(ImVec2 screen, const ImVec2& canvasP0, const SceneSettings& settings) {
        return ImVec2(
            (screen.x - canvasP0.x - settings.panOffset.x) / settings.zoom,
            (screen.y - canvasP0.y - settings.panOffset.y) / settings.zoom
        );
    }


    float DistancePointToSegment(ImVec2 p, ImVec2 a, ImVec2 b) {
        ImVec2 ab = { b.x - a.x, b.y - a.y };
        ImVec2 ap = { p.x - a.x, p.y - a.y };
        float abLenSq = ab.x*ab.x + ab.y*ab.y;
        float t = (abLenSq > 0) ? (ap.x*ab.x + ap.y*ab.y) / abLenSq : 0.0f;
        t = std::clamp(t, 0.0f, 1.0f);
        ImVec2 closest = { a.x + t * ab.x, a.y + t * ab.y };
        ImVec2 diff = { p.x - closest.x, p.y - closest.y };
        return sqrtf(diff.x*diff.x + diff.y*diff.y);
    }


    entt::entity GetHoveredShape(Scene& scene, ImVec2 mouse) {
        auto view = scene.GetRegistry().view<ShapeComponent>();
        for (auto entity : view) {
            auto& shape = view.get<ShapeComponent>(entity);
            for (size_t i = 0; i < shape.vertices.size(); ++i) {
                ImVec2 a = shape.vertices[i];
                ImVec2 b = shape.vertices[(i + 1) % shape.vertices.size()];
                if (DistancePointToSegment(mouse, a, b) < 5.0f) {
                    return entity;
                }
            }
        }
        return entt::null;
    }

    void DrawPreviewLines(const std::vector<ImVec2>& verts, ImVec2 mouseLocal,
                        const ImVec2& canvasP0, const SceneSettings& settings, ImU32 color) {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        for (size_t i = 0; i < verts.size(); i++) {
            ImVec2 a = LocalToScreen(verts[i], canvasP0, settings);
            ImVec2 b = (i + 1 < verts.size())
                ? LocalToScreen(verts[i + 1], canvasP0, settings)
                : LocalToScreen(mouseLocal, canvasP0, settings);
            dl->AddLine(a, b, color, 2.0f);
        }
    }

    void DrawingPanel::HandlePolygonTool(Scene& scene, ImVec2 mouse, const ImVec2& canvasP0, const SceneSettings& settings, CommandManager& cmdManager) {
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            m_TempVertices.push_back(mouse);
        }
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Right) && m_TempVertices.size() > 2) {
            // finalize polygon
            std::string layerName = scene.GetSettings().layers[scene.GetSettings().activeLayerIndex].name;
            cmdManager.Run(std::make_unique<AddShapeCommand>(ShapeType::Polygon, m_TempVertices, layerName), scene);
            m_TempVertices.clear();
        }

        
        if (!m_TempVertices.empty()) {
            DrawPreviewLines(m_TempVertices, mouse, canvasP0, settings, IM_COL32(200,200,200,255));
            // draw closing line
            ImGui::GetWindowDrawList()->AddLine(mouse, m_TempVertices[0], IM_COL32(200,200,200,100), 1.0f);
        }
    }

    // Rectangle and line tools similar but use m_StartPoint / 2-click finalize
    void DrawingPanel::HandleRectTool(Scene& scene, ImVec2 mouse, const ImVec2& canvasP0, const SceneSettings& settings, CommandManager& cmdManager) {
        if (!m_DrawingInProgress && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            m_StartPoint = mouse;
            m_DrawingInProgress = true;
        } else if (m_DrawingInProgress && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            ImVec2 end = mouse;
            std::vector<ImVec2> verts = {
                m_StartPoint, {end.x, m_StartPoint.y}, end, {m_StartPoint.x, end.y}
            };
            std::string layerName = scene.GetSettings().layers[scene.GetSettings().activeLayerIndex].name;
            cmdManager.Run(std::make_unique<AddShapeCommand>(ShapeType::Rectangle, verts, layerName), scene);
            m_DrawingInProgress = false;
        }
        if (m_DrawingInProgress) {
            std::vector<ImVec2> preview = {
                m_StartPoint, {mouse.x, m_StartPoint.y}, mouse, {m_StartPoint.x, mouse.y}
            };
            DrawPreviewLines(preview, preview[0], canvasP0, settings, IM_COL32(200,200,200,255));
        }
    }

    void DrawingPanel::HandleLineTool(Scene& scene, ImVec2 mouse, const ImVec2& canvasP0, const SceneSettings& settings, CommandManager& cmdManager) {
        if (!m_DrawingInProgress && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            m_StartPoint = mouse;
            m_DrawingInProgress = true;
        } else if (m_DrawingInProgress && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            std::vector<ImVec2> verts = { m_StartPoint, mouse };
            std::string layerName = scene.GetSettings().layers[scene.GetSettings().activeLayerIndex].name;
            cmdManager.Run(std::make_unique<AddShapeCommand>(ShapeType::Line, verts, layerName), scene);
            m_DrawingInProgress = false;
        }
        // Draw preview lines
        if (m_DrawingInProgress) {
            DrawPreviewLines({ m_StartPoint }, mouse, canvasP0, settings, IM_COL32(200,200,200,255));
        }
    }

    void DrawingPanel::HandleEraseTool(Scene& scene, ImVec2 mouse, CommandManager& cmdManager) {
        // For now: check if mouse is near any shape (distance threshold) and delete
        auto view = scene.GetRegistry().view<ShapeComponent>();
        for (auto entity : view) {
            auto& shape = view.get<ShapeComponent>(entity);
            for (size_t i = 0; i < shape.vertices.size(); ++i) {
                ImVec2 a = shape.vertices[i];
                ImVec2 b = shape.vertices[(i + 1) % shape.vertices.size()];
                if (DistancePointToSegment(mouse, a, b) < 5.0f) {
                    if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)) 
                        cmdManager.Run(std::make_unique<DeleteShapeCommand>(entity), scene);
                    return;
                }
            }
        }
    }

    void DrawingPanel::HandleCircleTool(Scene& scene, ImVec2 mouse, const ImVec2& canvasP0, const SceneSettings& settings, CommandManager& cmdManager) {
        const int SEGMENTS = 32;
        if (!m_DrawingInProgress && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            m_StartPoint = mouse; // center
            m_DrawingInProgress = true;
        } else if (m_DrawingInProgress && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            float radius = sqrtf((mouse.x - m_StartPoint.x)*(mouse.x - m_StartPoint.x) +
                                (mouse.y - m_StartPoint.y)*(mouse.y - m_StartPoint.y));
            std::vector<ImVec2> verts;
            for (int i = 0; i < SEGMENTS; i++) {
                float theta = (2.0f * M_PI * i) / SEGMENTS;
                verts.push_back({
                    m_StartPoint.x + radius * cosf(theta),
                    m_StartPoint.y + radius * sinf(theta)
                });
            }
            std::string layerName = scene.GetSettings().layers[scene.GetSettings().activeLayerIndex].name;
            cmdManager.Run(std::make_unique<AddShapeCommand>(ShapeType::Circle, verts, layerName), scene);
            m_DrawingInProgress = false;
        }

        // Preview
        if (m_DrawingInProgress) {
            float radius = sqrtf((mouse.x - m_StartPoint.x)*(mouse.x - m_StartPoint.x) +
                                (mouse.y - m_StartPoint.y)*(mouse.y - m_StartPoint.y));
            ImDrawList* dl = ImGui::GetWindowDrawList();
            dl->AddCircle(m_StartPoint, radius, IM_COL32(200,200,200,255), SEGMENTS, 2.0f);
        }
    }

    void DrawingPanel::HandleEllipseTool(Scene& scene, ImVec2 mouse, const ImVec2& canvasP0, const SceneSettings& settings, CommandManager& cmdManager) {
        const int SEGMENTS = 32;
        if (!m_DrawingInProgress && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            m_StartPoint = mouse;
            m_DrawingInProgress = true;
        } else if (m_DrawingInProgress && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            ImVec2 end = mouse;
            float rx = fabsf(end.x - m_StartPoint.x) / 2.0f;
            float ry = fabsf(end.y - m_StartPoint.y) / 2.0f;
            ImVec2 center = {
                (m_StartPoint.x + end.x) / 2.0f,
                (m_StartPoint.y + end.y) / 2.0f
            };

            std::vector<ImVec2> verts;
            for (int i = 0; i < SEGMENTS; i++) {
                float theta = (2.0f * M_PI * i) / SEGMENTS;
                verts.push_back({
                    center.x + rx * cosf(theta),
                    center.y + ry * sinf(theta)
                });
            }
            std::string layerName = scene.GetSettings().layers[scene.GetSettings().activeLayerIndex].name;
            cmdManager.Run(std::make_unique<AddShapeCommand>(ShapeType::Ellipse, verts, layerName), scene);
            m_DrawingInProgress = false;
        }

        // Preview
        if (m_DrawingInProgress) {
            ImVec2 end = mouse;
            ImVec2 center = {
                (m_StartPoint.x + end.x) / 2.0f,
                (m_StartPoint.y + end.y) / 2.0f
            };
            float rx = fabsf(end.x - m_StartPoint.x) / 2.0f;
            float ry = fabsf(end.y - m_StartPoint.y) / 2.0f;
            ImDrawList* dl = ImGui::GetWindowDrawList();
            dl->AddEllipse(center, ImVec2(rx, ry), IM_COL32(200,200,200,255), SEGMENTS, 2.0f);
        }
    }



    void DrawingPanel::Render(Scene& scene) {
        if(!m_IsOpen) return;
        auto& settings = scene.GetSettings();
        auto& registry = scene.GetRegistry();
        auto& cmdManager = scene.GetCommandManager();

        if(ImGui::Begin("Tools")){
            if (ImGui::Button("Select")) m_CurrentTool = ToolMode::Select;
            ImGui::SameLine();
            if (ImGui::Button("Erase")) m_CurrentTool = ToolMode::Erase;              
            ImGui::SameLine();
            if (ImGui::Button("Draw Rectangle")) m_CurrentTool = ToolMode::DrawRectangle;
            ImGui::SameLine();
            if (ImGui::Button("Draw Polygon")) m_CurrentTool = ToolMode::DrawPolygon;
            ImGui::SameLine();
            if (ImGui::Button("Draw Line")) m_CurrentTool = ToolMode::DrawLine;
            ImGui::SameLine();
            if (ImGui::Button("Draw Circle")) m_CurrentTool = ToolMode::DrawCircle;
            ImGui::SameLine();
            if (ImGui::Button("Draw Ellipse")) m_CurrentTool = ToolMode::DrawEllipse;

        }
        ImGui::End();
        
        if(ImGui::Begin(m_Name.c_str(), &m_IsOpen)){
            // --- Canvas setup ---
            ImVec2 canvasP0 = ImGui::GetCursorScreenPos();
            ImVec2 canvasSize = ImGui::GetContentRegionAvail();
            ImVec2 canvasP1 = ImVec2(canvasP0.x + canvasSize.x, canvasP0.y + canvasSize.y);
            ImDrawList* drawList = ImGui::GetWindowDrawList();
            // Background + grid
            drawList->AddRectFilled(canvasP0, canvasP1, IM_COL32(30, 30, 30, 255));
            drawList->AddRect(canvasP0, canvasP1, IM_COL32(255, 255, 255, 255));

            ImGuiIO& io = ImGui::GetIO();
            bool isHovered = ImGui::IsWindowHovered();
            if (isHovered && ImGui::IsMouseDown(ImGuiMouseButton_Middle))
                settings.panOffset += io.MouseDelta;
            if(isHovered && io.MouseWheel != 0.0f){
                float zoomDelta = 1.0f + io.MouseWheel * 0.1f;
                settings.zoom = std::clamp(settings.zoom * zoomDelta, 0.1f, 10.0f);
            }


            // Draw grid
            float gridStep = settings.gridSize * settings.zoom;
            for (float x = fmodf(settings.panOffset.x, gridStep); x < canvasSize.x; x += gridStep){
                bool major = ((int)((x - settings.panOffset.x) / gridStep) % settings.majorLineEvery == 0);
                ImU32 col = major ? IM_COL32(90, 90, 90, 255) : IM_COL32(60, 60, 60, 255);
                drawList->AddLine(ImVec2(canvasP0.x + x, canvasP0.y), ImVec2(canvasP0.x + x, canvasP1.y), col);
            }
            for (float y = fmodf(settings.panOffset.y, gridStep); y < canvasSize.y; y += gridStep){
                bool major = ((int)((y - settings.panOffset.y) / gridStep) % settings.majorLineEvery == 0);
                ImU32 col = major ? IM_COL32(90, 90, 90, 255) : IM_COL32(60, 60, 60, 255);
                drawList->AddLine(ImVec2(canvasP0.x, canvasP0.y + y), ImVec2(canvasP1.x, canvasP0.y + y), col);
            }



            // --- Draw existing ECS shapes ---
            auto view = registry.view<ShapeComponent>();
            for (auto entity : view) {
                auto& shape = view.get<ShapeComponent>(entity);

                // Find layer color
                auto it = std::find_if(settings.layers.begin(), settings.layers.end(),
                    [&](const LayerInfo& l){ return l.name == shape.layer; });
                if (it == settings.layers.end() || !it->visible) continue;

                ImU32 color = ImGui::ColorConvertFloat4ToU32(it->color);

                for (size_t i = 0; i < shape.vertices.size(); ++i) {
                    ImVec2 a = LocalToScreen(shape.vertices[i], canvasP0, settings);
                    ImVec2 b = LocalToScreen(shape.vertices[(i + 1) % shape.vertices.size()], canvasP0, settings);
                    drawList->AddLine(a, b, color, 2.0f);
                }
            }

            ImVec2 mouse = ScreenToLocal(io.MousePos, canvasP0, settings);
            if (settings.snapToGrid) {
                mouse.x = roundf(mouse.x / settings.gridSize) * settings.gridSize;
                mouse.y = roundf(mouse.y / settings.gridSize) * settings.gridSize;
            }
            switch (m_CurrentTool) {
                case ToolMode::DrawPolygon:
                    HandlePolygonTool(scene, mouse, canvasP0, settings, cmdManager);
                    break;
                case ToolMode::DrawRectangle:
                    HandleRectTool(scene, mouse, canvasP0, settings, cmdManager);
                    break;
                case ToolMode::DrawLine:
                    HandleLineTool(scene, mouse, canvasP0, settings, cmdManager);
                    break;
                case ToolMode::DrawCircle:
                    HandleCircleTool(scene, mouse, canvasP0, settings, cmdManager);
                    break;
                case ToolMode::DrawEllipse:
                    HandleEllipseTool(scene, mouse, canvasP0, settings, cmdManager);
                    break;
                case ToolMode::Erase:
                    HandleEraseTool(scene, mouse, cmdManager);
                    break;
                default:
                    break;
            }



                        // Hover detection
            entt::entity hovered = GetHoveredShape(scene, mouse);

            if (hovered != entt::null && ImGui::IsMouseClicked(ImGuiMouseButton_Left) &&
                m_CurrentTool == ToolMode::Select) {
                m_SelectedEntity = hovered;
            }
            // Render highlight
            if (m_SelectedEntity != entt::null && registry.valid(m_SelectedEntity)) {
                auto& shape = *scene.GetComponent<ShapeComponent>(m_SelectedEntity);
                ImU32 highlight = IM_COL32(255, 255, 0, 255);
                for (size_t i = 0; i < shape.vertices.size(); ++i) {
                    ImVec2 a = LocalToScreen(shape.vertices[i], canvasP0, settings);
                    ImVec2 b = LocalToScreen(shape.vertices[(i + 1) % shape.vertices.size()], canvasP0, settings);
                    ImGui::GetWindowDrawList()->AddLine(a, b, highlight, 3.0f);
                }
                if(ImGui::IsKeyPressed(ImGuiKey_Delete)){
                    cmdManager.Run(std::make_unique<DeleteShapeCommand>(m_SelectedEntity), scene);
                    m_SelectedEntity = entt::null;
                }
            }

            // Handle undo/redo
            if (ImGui::IsKeyDown(ImGuiKey_ModCtrl) && ImGui::IsKeyPressed(ImGuiKey_Z)){
                cmdManager.Undo(scene);
            }
            if (ImGui::IsKeyDown(ImGuiKey_ModCtrl) && ImGui::IsKeyPressed(ImGuiKey_Y))
                cmdManager.Redo(scene);
            if((ImGui::IsKeyDown(ImGuiKey_Escape) || ImGui::IsMouseClicked(ImGuiMouseButton_Right) ) && m_DrawingInProgress){
                m_DrawingInProgress = false;
                if(m_CurrentTool == ToolMode::DrawPolygon){
                    m_TempVertices.clear();
                }
                m_SelectedEntity = entt::null;
            }
        }
        ImGui::End();
    }
} // namespace MANIC
