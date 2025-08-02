#pragma once
#include <entt/entt.hpp>
#include <common/Logger.h>
#include <ecs/SceneSettings.h>
#include <command/CommandManager.h>
namespace MANIC
{
    class Scene{
        public:
            Scene(){
                // Default layer
                m_Settings.layers.push_back({"metal1", ImVec4(0.8f,0.1f,0.1f,1.0f), 0.5f, 0.0f});
                m_Settings.activeLayerIndex = 0;
            }
            entt::entity CreateEntity(const std::string& name = "Entity");

            bool IsValid(const entt::entity& entity) const {
                return m_Registry.valid(entity);
            }

            template<typename T, typename... Args>
            T& AddComponent(entt::entity e, Args&&... args){
                return m_Registry.emplace<T>(e, std::forward<Args>(args)...);
            }

            template<typename T>
            bool HasComponent(entt::entity e){
                return m_Registry.any_of<T>(e);
            }

            template<typename T>
            T* GetComponent(entt::entity e){
                return m_Registry.try_get<T>(e);
            }

            template<typename T>
            void RemoveComponent(entt::entity e){
                if(!HasComponent<T>(e)) return;
                m_Registry.remove<T>(e);
            }

            entt::registry& GetRegistry() { return m_Registry; }

            // Settings
            SceneSettings& GetSettings() { return m_Settings; }

            // Commands
            CommandManager& GetCommandManager() { return m_CommandManager; }
        private:
            entt::registry m_Registry;
            SceneSettings m_Settings;
            CommandManager m_CommandManager;
    };
    
} // namespace MANIC


