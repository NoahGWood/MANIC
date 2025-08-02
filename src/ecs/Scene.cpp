#include <ecs/Scene.h>
#include <ecs/Components.h>

namespace MANIC
{
    entt::entity Scene::CreateEntity(const std::string& name){
        auto e = m_Registry.create();
        AddComponent<TagComponent>(e, name);
        return e;
    }
} // namespace MANIC


