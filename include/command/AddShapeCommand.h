#pragma once
#include <command/ICommand.h>
#include <ecs/Components.h>

namespace MANIC
{
    class AddShapeCommand : public ICommand {
        public:
            AddShapeCommand(ShapeType type, const std::vector<ImVec2>& vertices, const std::string& layer)
                : m_Type(type), m_Vertices(vertices), m_Layer(layer) {}

            const std::string Name() const override { return "Add Shape"; }

            void Execute(Scene& scene) override {
                m_Entity = scene.CreateEntity("Shape");
                scene.AddComponent<ShapeComponent>(m_Entity, ShapeComponent{m_Type, m_Vertices, m_Layer});
            }

            void Undo(Scene& scene) override {
                if (m_Entity != entt::null && scene.GetRegistry().valid(m_Entity))
                    scene.GetRegistry().destroy(m_Entity);
            }

        private:
            ShapeType m_Type;
            std::vector<ImVec2> m_Vertices;
            std::string m_Layer;
            entt::entity m_Entity = entt::null;
    };

    
} // namespace MANIC
