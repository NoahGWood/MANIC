#pragma once
#include <command/ICommand.h>
#include <ecs/Components.h>
#include <foundry/DRCRule.h>

namespace MANIC
{
    class AddDRCRuleCommand : public ICommand {
        public:
            AddDRCRuleCommand(const DRCRule& rule) : m_Rule(rule) {}

            const std::string Name() const override { return "Add DRC Rule"; }

            void Execute(Scene& scene) override {
                scene.GetSettings().drcRules.push_back(m_Rule);
            }

            void Undo(Scene& scene) override {
                auto& rules = scene.GetSettings().drcRules;
                rules.erase(std::remove_if(rules.begin(), rules.end(),
                    [&](const DRCRule& r){ return r.name == m_Rule.name; }), rules.end());
            }

        private:
            DRCRule m_Rule;
    };
} // namespace MANIC
