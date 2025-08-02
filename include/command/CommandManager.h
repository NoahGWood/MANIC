#pragma once
#include <common/Base.h>
#include <command/ICommand.h>
namespace MANIC
{
    class Scene; // Forward declare
    class CommandManager {
        public:
            void Run(std::unique_ptr<ICommand> cmd, Scene& scene){
                cmd->Execute(scene);
                m_UndoStack.push_back(std::move(cmd));
                m_RedoStack.clear();
            }

            void Undo(Scene& scene){
                if(m_UndoStack.empty()){
                    CORE_INFO("Nothing to undo.");
                    return;
                }
                auto cmd = std::move(m_UndoStack.back());
                m_UndoStack.pop_back();
                cmd->Undo(scene);
                m_RedoStack.push_back(std::move(cmd));
            }

            void Redo(Scene& scene) {
                if (m_RedoStack.empty()){
                    CORE_INFO("Nothing to redo.");
                    return;
                }
                auto cmd = std::move(m_RedoStack.back());
                m_RedoStack.pop_back();

                cmd->Execute(scene);
                m_UndoStack.push_back(std::move(cmd));
            }

            bool CanUndo() const { return !m_UndoStack.empty(); }
            bool CanRedo() const { return !m_RedoStack.empty(); }
        private:
            std::vector<std::unique_ptr<ICommand>> m_UndoStack;
            std::vector<std::unique_ptr<ICommand>> m_RedoStack;
    };
} // namespace MANIC
