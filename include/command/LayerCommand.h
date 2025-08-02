#pragma once
#include <command/ICommand.h>
#include <ecs/Components.h>

namespace MANIC
{
    class AddLayerCommand : public ICommand {
        public:
            AddLayerCommand(const LayerInfo& layer) : m_Layer(layer) {}

            const std::string Name() const override { return "Add Layer"; }

            void Execute(Scene& scene) override {
                auto& layers = scene.GetSettings().layers;
                layers.push_back(m_Layer);
            }

            void Undo(Scene& scene) override {
                auto& layers = scene.GetSettings().layers;
                layers.pop_back();
            }

        private:
            LayerInfo m_Layer;
    };

    class DeleteLayerCommand : public ICommand {
        public:
            DeleteLayerCommand(int index) : m_Index(index) {}

            const std::string Name() const override { return "Delete Layer"; }

            void Execute(Scene& scene) override {
                auto& layers = scene.GetSettings().layers;
                if (m_Index >= 0 && m_Index < (int)layers.size()) {
                    m_DeletedLayer = layers[m_Index];
                    layers.erase(layers.begin() + m_Index);
                    if (scene.GetSettings().activeLayerIndex >= (int)layers.size())
                        scene.GetSettings().activeLayerIndex = layers.size() - 1;
                }
            }

            void Undo(Scene& scene) override {
                auto& layers = scene.GetSettings().layers;
                layers.insert(layers.begin() + m_Index, m_DeletedLayer);
            }

        private:
            int m_Index;
            LayerInfo m_DeletedLayer;
    };

    class ReorderLayerCommand : public ICommand {
        public:
            ReorderLayerCommand(int fromIndex, int toIndex)
                : m_From(fromIndex), m_To(toIndex) {}

            const std::string Name() const override { return "Reorder Layer"; }

            void Execute(Scene& scene) override {
                auto& layers = scene.GetSettings().layers;
                if (m_From < 0 || m_To < 0 || m_From >= (int)layers.size() || m_To >= (int)layers.size())
                    return;

                m_Layer = layers[m_From];
                layers.erase(layers.begin() + m_From);
                layers.insert(layers.begin() + m_To, m_Layer);
            }

            void Undo(Scene& scene) override {
                auto& layers = scene.GetSettings().layers;
                layers.erase(layers.begin() + m_To);
                layers.insert(layers.begin() + m_From, m_Layer);
            }

        private:
            int m_From, m_To;
            LayerInfo m_Layer;
    };


} // namespace MANIC
