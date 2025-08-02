#pragma once
#include <ui/IPanel.h>
#include <vector>

namespace MANIC
{
    struct DRCViolation {
        std::string rule;
        int layer;
        float x, y;
    };

    class DRCPanel : public IPanel
    {
    public:
        DRCPanel() { m_Name = "DRC Results"; }

        void Render(Scene& scene) override
        {
            if (!m_IsOpen) return;
            ImGui::Begin(m_Name.c_str(), &m_IsOpen);

            if (ImGui::Button("Run DRC")) {
                // Placeholder: populate violations vector
                violations.clear();
                violations.push_back({ "Min Width", 1, 10.0f, 20.0f });
                violations.push_back({ "Min Spacing", 2, 15.0f, 25.0f });
            }

            ImGui::Separator();
            for (auto& v : violations) {
                ImGui::Text("%s (Layer %d) at (%.2f, %.2f)",
                            v.rule.c_str(), v.layer, v.x, v.y);
            }

            ImGui::End();
        }

    private:
        std::vector<DRCViolation> violations;
    };
}
