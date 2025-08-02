#pragma once
#include <ui/IPanel.h>

namespace MANIC
{
    class PropertiesPanel : public IPanel
    {
    public:
        PropertiesPanel() { m_Name = "Properties"; }

        void Render(Scene& scene) override
        {
            if (!m_IsOpen) return;
            ImGui::Begin(m_Name.c_str(), &m_IsOpen);

            // Placeholder: selected object details
            ImGui::Text("Selected Object: None");
            ImGui::Separator();

            // Layer assignment
            static int layerIndex = 0;
            ImGui::InputInt("Layer", &layerIndex);

            // Dimensions
            static float width = 1.0f, height = 1.0f;
            ImGui::DragFloat("Width", &width, 0.01f);
            ImGui::DragFloat("Height", &height, 0.01f);

            // Flags
            static bool isNURBS = false;
            ImGui::Checkbox("Render as NURBS", &isNURBS);

            ImGui::End();
        }
    };
}
