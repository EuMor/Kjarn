#pragma once
#include "Core/Tilemap.h"
#include <vector>
#include <unordered_map>

namespace Kjarn::Editor {

    // Явное описание изменения одной клетки
    struct TileChange {
        int x, y;
        bool hadTileBefore;   // была ли клетка занята до
        Core::Tile before;    // если была — какая
        bool hasTileAfter;    // занята ли после
        Core::Tile after;     // если занята — какая
    };

    // Один мазок или одно действие (набор изменений)
    struct Stroke {
        std::vector<TileChange> changes;
    };

    class EditorHistory {
    public:
        void Push(const Stroke& stroke) {
            if (stroke.changes.empty()) return;
            m_undoStack.push_back(stroke);
            m_redoStack.clear();
        }

        void Undo(Core::Tilemap& tilemap) {
            if (m_undoStack.empty()) return;
            Stroke stroke = m_undoStack.back();
            m_undoStack.pop_back();

            for (auto it = stroke.changes.rbegin(); it != stroke.changes.rend(); ++it) {
                const auto& ch = *it;
                if (ch.hadTileBefore) tilemap.SetTile(ch.x, ch.y, ch.before);
                else tilemap.EraseTile(ch.x, ch.y);
            }
            m_redoStack.push_back(stroke);
        }

        void Redo(Core::Tilemap& tilemap) {
            if (m_redoStack.empty()) return;
            Stroke stroke = m_redoStack.back();
            m_redoStack.pop_back();

            for (const auto& ch : stroke.changes) {
                if (ch.hasTileAfter) tilemap.SetTile(ch.x, ch.y, ch.after);
                else tilemap.EraseTile(ch.x, ch.y);
            }
            m_undoStack.push_back(stroke);
        }

    private:
        std::vector<Stroke> m_undoStack;
        std::vector<Stroke> m_redoStack;
    };
}