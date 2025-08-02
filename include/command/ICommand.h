#pragma once
#include <ecs/Scene.h>

namespace MANIC
{
    class Scene; // Forward declare
    class ICommand {
        public:
            virtual ~ICommand() = default;
            virtual const std::string Name() const = 0;
            virtual void Execute(Scene& scene) = 0;
            virtual void Undo(Scene& scene) = 0;
    };

} // namespace MANIC
