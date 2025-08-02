#pragma once
#include <common/Base.h>

namespace MANIC
{
    struct LayerRule{
        float min_width_nm;
        float min_spacing_nm;
    };

    struct LefLayer{
        std::string name;
        float minWidth;
        float minSpacing;
        ImVec4 color;
    };

    struct LefPin {
        std::string name;
        std::string layer;
        ImVec2 rectMin;
        ImVec2 rectMax;
    };

    struct LefMacro {
        std::string name;
        ImVec2 size; // width, height
        std::vector<LefPin> pins;
    };

    struct PDK{
        double dbu_per_nm = 1.0;
        std::vector<LefLayer> layers;
        std::vector<LefMacro> macros;  // standard cells
    };


} // namespace MANIC
