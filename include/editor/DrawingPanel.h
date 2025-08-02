#pragma once
#include <ui/IPanel.h>
#include <ecs/Components.h>
#include <entt/entt.hpp>
namespace MANIC
{
    enum class ToolMode { Select, DrawPolygon, DrawRectangle, DrawLine, DrawCircle, DrawEllipse, Erase };

    class DrawingPanel : public IPanel {
        public:
            DrawingPanel(){
                m_Name = "Drawing Panel";
            }
            void Render(Scene& scene) override;

        private:
            ToolMode m_CurrentTool = ToolMode::DrawPolygon;
            std::vector<ImVec2> m_TempVertices;
            ImVec2 m_StartPoint{};
            bool m_DrawingInProgress = false;
            entt::entity m_SelectedEntity;


            void HandlePolygonTool(Scene& scene, ImVec2 mouse, const ImVec2& canvasP0, const SceneSettings& settings, CommandManager& cmdManager);
            void HandleRectTool(Scene& scene, ImVec2 mouse, const ImVec2& canvasP0, const SceneSettings& settings, CommandManager& cmdManager);
            void HandleLineTool(Scene& scene, ImVec2 mouse, const ImVec2& canvasP0, const SceneSettings& settings, CommandManager& cmdManager);
            void HandleCircleTool(Scene& scene, ImVec2 mouse, const ImVec2& canvasP0, const SceneSettings& settings, CommandManager& cmdManager);
            void HandleEllipseTool(Scene& scene, ImVec2 mouse, const ImVec2& canvasP0, const SceneSettings& settings, CommandManager& cmdManager);
            void HandleEraseTool(Scene& scene, ImVec2 mouse, CommandManager& cmdManager);

    };
} // namespace MANIC
