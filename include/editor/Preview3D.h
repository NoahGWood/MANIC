#pragma once
#include <ui/IPanel.h>

namespace MANIC
{
    class Preview3DPanel : public IPanel
    {
    public:
        Preview3DPanel() { m_Name = "3D Preview"; }

        void Render(Scene& scene) override
        {
            if (!m_IsOpen) return;
            ImGui::Begin(m_Name.c_str(), &m_IsOpen);

            ImGui::Text("3D View Controls");
            static bool orbitMode = true;
            ImGui::Checkbox("Orbit Camera", &orbitMode);

            static float transparency = 0.5f;
            ImGui::SliderFloat("Layer Transparency", &transparency, 0.0f, 1.0f);

            ImGui::Text("Viewport (placeholder)"); // actual BGFX viewport drawn separately

            ImGui::End();
        }
    };
}
