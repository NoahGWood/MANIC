#pragma once
#include <imgui.h>
#include <common/Base.h>
#include <ecs/Scene.h>

namespace MANIC
{
    // class Scene; // Forward declare
    class IPanel
    {
        public:
            virtual ~IPanel() = default;
            virtual const std::string Name() const { return m_Name; }
            bool IsOpen() const { return m_IsOpen; }
            void Open() { m_IsOpen = true; }
            virtual void Render(Scene& scene) { }

        protected:
            std::string m_Name = "IPanel";
            bool m_IsOpen = true;
    };
} // namespace MANIC
