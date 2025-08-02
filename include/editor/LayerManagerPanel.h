#pragma once
#include <ui/IPanel.h>
#include <ui/IMenu.h>
#include <ecs/Scene.h>
namespace MANIC
{
    class LayerManagerPanel : public IPanel {
        public:
            LayerManagerPanel(){
                m_Name = "Layer Manager";
            }
            void Open() { m_IsOpen = true; }
            void Render(Scene& scene);
        private:
            void DrawLayerList(Scene& scene, CommandManager& cmdManager);
    };
} // namespace MANIC
