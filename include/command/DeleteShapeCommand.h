#pragma once
#include <command/ICommand.h>
#include <ecs/Components.h>

namespace MANIC
{
    class DeleteShapeCommand : public ICommand {
        public:
            DeleteShapeCommand(entt::entity entity)
                : m_Entity(entity) {}

            const std::string Name() const override { return "Delete Shape"; }

            void Execute(Scene& scene) override {
                if (!scene.GetRegistry().valid(m_Entity)) return;

                auto* shape = scene.GetComponent<ShapeComponent>(m_Entity);
                if (shape) {
                    m_SavedType = shape->type;
                    m_SavedVertices = shape->vertices;
                    m_SavedLayer = shape->layer;
                    scene.GetRegistry().destroy(m_Entity);
                }
            }

            void Undo(Scene& scene) override {
                if (m_Entity == entt::null || !scene.IsValid(m_Entity))
                    m_Entity = scene.CreateEntity("Shape");

                scene.AddComponent<ShapeComponent>(m_Entity,
                    ShapeComponent{m_SavedType, m_SavedVertices, m_SavedLayer});
            }

        private:
            entt::entity m_Entity;
            ShapeType m_SavedType;
            std::vector<ImVec2> m_SavedVertices;
            std::string m_SavedLayer;
    };

} // namespace MANIC
