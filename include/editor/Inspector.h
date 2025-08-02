#pragma once
#include <ui/IPanel.h>

namespace MANIC
{
    
    class InspectorPanel : public IPanel {
        public:
            InspectorPanel(){
                m_Name = "Inspector";
            }
            void Open() { m_IsOpen = true; }
            void Render(Scene& scene){
                ImGui::Begin("Inspector", &m_IsOpen);

                ImGui::End();
            }
    };
} // namespace MANIC
