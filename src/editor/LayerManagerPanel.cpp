#include <editor/LayerManagerPanel.h>
#include <ecs/Scene.h>
#include <command/LayerCommand.h>

namespace MANIC
{
    void LayerManagerPanel::Render(Scene& scene) {
        if (!m_IsOpen) return;
        auto& settings = scene.GetSettings();
        auto& cmdManager = scene.GetCommandManager();

        ImGui::Begin(m_Name.c_str(), &m_IsOpen);

        // --- Controls ---
        if (ImGui::Button("Add Layer")) {
            LayerInfo newLayer;
            newLayer.name = "Layer " + std::to_string(settings.layers.size() + 1);
            newLayer.color = ImVec4(1,1,1,1);
            newLayer.thickness = 1.0f;
            newLayer.zOffset = 0.0f;
            cmdManager.Run(std::make_unique<AddLayerCommand>(newLayer), scene);
        }
        ImGui::SameLine();
        if (ImGui::Button("Delete Selected") && settings.activeLayerIndex >= 0 &&
            settings.activeLayerIndex < (int)settings.layers.size()) {
            cmdManager.Run(std::make_unique<DeleteLayerCommand>(settings.activeLayerIndex), scene);
        }

        ImGui::Separator();

        // --- Layer list ---
        DrawLayerList(scene, cmdManager);


        // Handle undo/redo
        if (ImGui::IsKeyDown(ImGuiKey_ModCtrl) && ImGui::IsKeyPressed(ImGuiKey_Z)){
            cmdManager.Undo(scene);
        }
        if (ImGui::IsKeyDown(ImGuiKey_ModCtrl) && ImGui::IsKeyPressed(ImGuiKey_Y))
            cmdManager.Redo(scene);
        ImGui::End();
    }

    void LayerManagerPanel::DrawLayerList(Scene& scene, CommandManager& cmdManager) {
        auto& settings = scene.GetSettings();

        for (int i = 0; i < (int)settings.layers.size(); i++) {
            auto& layer = settings.layers[i];
            ImGui::PushID(i);

            ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_SpanAvailWidth |
                                    ImGuiTreeNodeFlags_DefaultOpen; // default open
            bool nodeOpen = ImGui::TreeNodeEx(layer.name.c_str(), flags);

            ImGui::SameLine(ImGui::GetContentRegionAvail().x - 100);
            ImGui::Checkbox("Visible", &layer.visible);

            // Drag source (start dragging layer)
            if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_None)) {
                ImGui::SetDragDropPayload("LAYER_DRAG", &i, sizeof(int));
                ImGui::Text("Move %s", layer.name.c_str());
                ImGui::EndDragDropSource();
            }

            // Drop target (accept reorder)
            if (ImGui::BeginDragDropTarget()) {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("LAYER_DRAG")) {
                    int fromIndex = *(const int*)payload->Data;
                    if (fromIndex != i) {
                        cmdManager.Run(std::make_unique<ReorderLayerCommand>(fromIndex, i), scene);
                    }
                }
                ImGui::EndDragDropTarget();
            }
            // Expanded section (details)
            if (nodeOpen) {
                ImGui::ColorEdit4("Color", (float*)&layer.color, ImGuiColorEditFlags_NoInputs);
                ImGui::DragFloat("Thickness", &layer.thickness, 0.1f, 0.0f, 10.0f);
                ImGui::DragFloat("Z Offset", &layer.zOffset, 0.1f, -100.0f, 100.0f);

                ImGui::InputText("Name", &layer.name);
                if (ImGui::Button("Delete")) {
                    cmdManager.Run(std::make_unique<DeleteLayerCommand>(i), scene);
                    ImGui::TreePop();
                    ImGui::PopID();
                    break; // layer removed; exit loop
                }

                ImGui::TreePop();
            }
            ImGui::PopID();
        }
    }

} // namespace MANIC
