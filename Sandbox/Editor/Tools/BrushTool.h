#pragma once
#include "Core/Tilemap.h"
#include "Core/Color.h"
#include "Editor/History/EditorHistory.h"
#include <cmath>
#include <algorithm>

namespace Kjarn::Editor {

    class BrushTool {
    public:
        void PaintLine(Core::Tilemap& tilemap, int x0, int y0, int x1, int y1,
            Core::Color color, Core::TilePattern pattern, bool isErasing, Stroke& stroke)
        {
            int dx = std::abs(x1 - x0);
            int dy = std::abs(y1 - y0);
            int sx = (x0 < x1) ? 1 : -1;
            int sy = (y0 < y1) ? 1 : -1;
            int err = dx - dy;

            while (true) {
                ApplyBrush(tilemap, x0, y0, color, pattern, isErasing, stroke);
                if (x0 == x1 && y0 == y1) break;
                int e2 = 2 * err;
                if (e2 > -dy) { err -= dy; x0 += sx; }
                if (e2 < dx) { err += dx; y0 += sy; }
            }
        }

        void PaintRect(Core::Tilemap& tilemap, int x0, int y0, int x1, int y1,
            Core::Color color, Core::TilePattern pattern, bool isErasing, Stroke& stroke)
        {
            int minX = std::min(x0, x1);
            int maxX = std::max(x0, x1);
            int minY = std::min(y0, y1);
            int maxY = std::max(y0, y1);

            for (int x = minX; x <= maxX; ++x) {
                for (int y = minY; y <= maxY; ++y) {
                    ApplyBrush(tilemap, x, y, color, pattern, isErasing, stroke);
                }
            }
        }

    private:
        void ApplyBrush(Core::Tilemap& tilemap, int x, int y,
            Core::Color color, Core::TilePattern pattern, bool isErasing, Stroke& stroke)
        {
            const Core::Tile* existing = tilemap.GetTile(x, y);

            // Если стираем, а клетка уже пустая — ничего не делаем
            if (isErasing && !existing) return;

            // Если рисуем, а клетка уже с таким же тайлом — ничего не делаем
            if (!isErasing && existing && existing->color.r == color.r &&
                existing->color.g == color.g && existing->color.b == color.b &&
                existing->pattern == pattern) {
                return;
            }

            TileChange change;
            change.x = x;
            change.y = y;
            change.hadTileBefore = (existing != nullptr);
            if (existing) change.before = *existing;

            if (isErasing) {
                tilemap.EraseTile(x, y);
                change.hasTileAfter = false;
            }
            else {
                Core::Tile newTile{ color, pattern };
                tilemap.SetTile(x, y, newTile);
                change.hasTileAfter = true;
                change.after = newTile;
            }

            stroke.changes.push_back(change);
        }
    };
}