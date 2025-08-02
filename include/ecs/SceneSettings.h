#pragma once
#include <foundry/DRCRule.h>

#include <entt/entt.hpp>
#include <common/Logger.h>
#include <imgui.h>

namespace MANIC
{

    struct LayerInfo{
        std::string name;
        ImVec4 color;
        float thickness;
        float zOffset;
        bool visible = true;
    };

    enum class UnitType{
        Picometer,
        Nanometer,
        Micrometer,
        Millimeter,
        Centimeter,
        Meter
    };

    struct SceneSettings{
        // Grid
        bool snapToGrid = true;
        float gridSize = 50.0f;
        UnitType gridUnits = UnitType::Nanometer;
        int majorLineEvery = 5;
        ImVec2 panOffset = ImVec2(0,0);
        float zoom = 1.0f;
        // Layers
        int activeLayerIndex = 0;
        std::vector<LayerInfo> layers;
        std::vector<DRCRule> drcRules;

        LayerInfo* GetActiveLayer(){
            if(activeLayerIndex >=0 && activeLayerIndex <layers.size())
                return &layers[activeLayerIndex];
            return nullptr;
        }
    };

    // Utilities
    inline float ConvertToNanometers(float value, UnitType unit) {
        switch(unit) {
            case UnitType::Picometer:  return value * 0.001f;
            case UnitType::Nanometer:  return value;
            case UnitType::Micrometer: return value * 1000.0f;
            case UnitType::Millimeter: return value * 1e6f;
            // etc
        }
        return value;
    }

} // namespace MANIC


