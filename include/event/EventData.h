#pragma once
#include <common/Base.h>
#include <ecs/Scene.h>

namespace MANIC
{
    struct AppTickData
    {
        double deltaTime = 0.0;
        uint64_t frame = 0;
        Scene* scene = nullptr;
    };

    struct AppShutdownData{
        bool immediate = true;
    };

    struct RenderPassData{
        uint16_t viewID;
        std::string tag; // e.g. Scene, UI, PostFX
        void* payload = nullptr; // Optional ptr to scene/ui/etc
    };
    
    using EventData = std::variant<
        AppTickData,
        AppShutdownData
    >;
    
} // namespace MANIC
