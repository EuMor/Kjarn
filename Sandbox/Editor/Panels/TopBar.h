#pragma once
#include <string>
#include <algorithm>
#include "Sandbox/UI/Rendering/UIDrawList.h"
#include "Platform/Win32/Input.h"

namespace Kjarn::Editor {

    constexpr float MenuBarHeight = 28.0f;
    constexpr float ToolBarHeight = 40.0f;
    constexpr float TotalTopHeight = MenuBarHeight + ToolBarHeight; // 68.0f

    struct TopBarLayout {
        // Меню (верхний уровень)
        struct { float x, y, w, h; } menuFile, menuEdit, menuView, menuProject, menuBuild, menuHelp;
        // Инструменты (нижний уровень)
        struct { float x, y, w, h; } btnSelect, btnBrush, btnEraser, btnRectTool;
        // Действия (справа на нижнем уровне)
        struct { float x, y, w, h; } btnNew, btnSave, btnLoad, btnPlay;
    };

    class TopBar {
    public:
        static TopBarLayout CalculateLayout(float windowWidth) {
            TopBarLayout l;
            float gap = 6.0f;

            // --- ВЕРХНИЙ УРОВЕНЬ: Меню ---
            float mx = 12.0f;
            float my = 4.0f;
            float mh = 20.0f;

            l.menuFile = { mx, my, 50.0f, mh }; mx += 50.0f + 4.0f;
            l.menuEdit = { mx, my, 50.0f, mh }; mx += 50.0f + 4.0f;
            l.menuView = { mx, my, 55.0f, mh }; mx += 55.0f + 4.0f;
            l.menuProject = { mx, my, 65.0f, mh }; mx += 65.0f + 4.0f;
            l.menuBuild = { mx, my, 55.0f, mh }; mx += 55.0f + 4.0f;
            l.menuHelp = { mx, my, 50.0f, mh };

            // --- НИЖНИЙ УРОВЕНЬ: Инструменты ---
            float y = MenuBarHeight + 6.0f;
            float h = 28.0f;
            float x = 12.0f;

            l.btnSelect = { x, y, 60.0f, h }; x += 60.0f + gap;
            l.btnBrush = { x, y, 70.0f, h }; x += 70.0f + gap;
            l.btnEraser = { x, y, 70.0f, h }; x += 70.0f + gap;
            l.btnRectTool = { x, y, 80.0f, h }; x += 80.0f + 20.0f;

            // Правый блок
            float rightX = windowWidth - 12.0f;
            l.btnPlay = { rightX - 80.0f, y, 80.0f, h }; rightX -= 80.0f + gap;
            l.btnLoad = { rightX - 70.0f, y, 70.0f, h }; rightX -= 70.0f + gap;
            l.btnSave = { rightX - 70.0f, y, 70.0f, h }; rightX -= 70.0f + gap;
            l.btnNew = { rightX - 70.0f, y, 70.0f, h };

            return l;
        }

        static void Draw(
            Kjarn::UI::UIDrawList& ui,
            const TopBarLayout& layout,
            int currentTool,
            bool isPlaying,
            float windowWidth)
        {
            using namespace Kjarn::UI;

            // Фоны
            UIColor menuBg{ 30, 32, 38, 255 };
            UIColor toolBg{ 46, 49, 57, 255 };
            UIColor border{ 65, 69, 78, 255 };
            UIColor text{ 220, 223, 230, 255 };
            UIColor textDim{ 160, 165, 175, 255 };

            ui.AddFillRect({ 0.0f, 0.0f, windowWidth, MenuBarHeight }, menuBg);
            ui.AddFillRect({ 0.0f, MenuBarHeight, windowWidth, ToolBarHeight }, toolBg);
            ui.AddLine({ 0.0f, MenuBarHeight }, { windowWidth, MenuBarHeight }, border);
            ui.AddLine({ 0.0f, TotalTopHeight }, { windowWidth, TotalTopHeight }, border);

            // Хелпер для текстового меню (без фона, только hover)
            auto DrawMenu = [&](const auto& r, const std::string& label) {
                float mx, my;
                Core::Input::GetMousePosition(mx, my);
                bool hovered = (mx >= r.x && mx <= r.x + r.w && my >= r.y && my <= r.y + r.h);
                if (hovered)
                    ui.AddFillRect({ r.x, r.y, r.w, r.h }, { 55, 58, 68, 255 });
                ui.AddText({ r.x + 6.0f, r.y + 3.0f }, label, hovered ? text : textDim, 12.0f);
                };

            DrawMenu(layout.menuFile, "File");
            DrawMenu(layout.menuEdit, "Edit");
            DrawMenu(layout.menuView, "View");
            DrawMenu(layout.menuProject, "Project");
            DrawMenu(layout.menuBuild, "Build");
            DrawMenu(layout.menuHelp, "Help");

            // Хелпер для кнопки инструмента с иконкой
            auto DrawBtn = [&](const auto& r, const std::string& label, bool active, UIColor baseColor, int iconType) {
                float mx, my;
                Core::Input::GetMousePosition(mx, my);
                bool hovered = (mx >= r.x && mx <= r.x + r.w && my >= r.y && my <= r.y + r.h);

                UIColor color = active ? UIColor{ 85, 145, 220, 255 } : baseColor;
                if (hovered) {
                    color.r = std::min(255, color.r + 30);
                    color.g = std::min(255, color.g + 30);
                    color.b = std::min(255, color.b + 30);
                }
                ui.AddFillRect({ r.x, r.y, r.w, r.h }, color);

                // Иконка (слева от текста)
                float iconX = r.x + 8.0f;
                float iconY = r.y + r.h / 2.0f;
                UIColor iconColor{ 230, 232, 238, 255 };

                if (iconType == 0) {
                    // Select: стрелка (треугольник)
                    // Рисуем как маленький треугольник через 3 линии
                    ui.AddFillRect({ iconX, iconY - 6.0f, 2.0f, 12.0f }, iconColor);
                    ui.AddFillRect({ iconX, iconY - 6.0f, 6.0f, 2.0f }, iconColor);
                }
                else if (iconType == 1) {
                    // Brush: кисть (наклонная палочка + кончик)
                    ui.AddFillRect({ iconX, iconY - 4.0f, 3.0f, 10.0f }, iconColor);
                    ui.AddFillRect({ iconX - 2.0f, iconY + 4.0f, 7.0f, 3.0f }, iconColor);
                }
                else if (iconType == 2) {
                    // Eraser: ластик (прямоугольник с полоской)
                    ui.AddFillRect({ iconX, iconY - 5.0f, 10.0f, 8.0f }, iconColor);
                    ui.AddFillRect({ iconX, iconY + 1.0f, 10.0f, 2.0f }, { 85, 145, 220, 255 });
                }
                else if (iconType == 3) {
                    // Rect: рамка
                    ui.AddFillRect({ iconX, iconY - 5.0f, 10.0f, 2.0f }, iconColor);
                    ui.AddFillRect({ iconX, iconY + 4.0f, 10.0f, 2.0f }, iconColor);
                    ui.AddFillRect({ iconX, iconY - 5.0f, 2.0f, 10.0f }, iconColor);
                    ui.AddFillRect({ iconX + 8.0f, iconY - 5.0f, 2.0f, 10.0f }, iconColor);
                }

                // Текст (сдвинут правее иконки)
                float tw = label.length() * 6.5f;
                float textStartX = iconX + 16.0f;
                ui.AddText({ textStartX, r.y + 7.0f }, label, { 230, 232, 238, 255 }, 12.0f);
                };

            // Хелпер для кнопки действия
            auto DrawActionBtn = [&](const auto& r, const std::string& label, UIColor baseColor, int iconType) {
                float mx, my;
                Core::Input::GetMousePosition(mx, my);
                bool hovered = (mx >= r.x && mx <= r.x + r.w && my >= r.y && my <= r.y + r.h);

                UIColor color = baseColor;
                if (hovered) {
                    color.r = std::min(255, color.r + 30);
                    color.g = std::min(255, color.g + 30);
                    color.b = std::min(255, color.b + 30);
                }
                ui.AddFillRect({ r.x, r.y, r.w, r.h }, color);

                float iconX = r.x + 6.0f;
                float iconY = r.y + r.h / 2.0f;
                UIColor iconColor{ 230, 232, 238, 255 };

                if (iconType == 0) {
                    // New: плюс
                    ui.AddFillRect({ iconX + 4.0f, iconY - 6.0f, 2.0f, 12.0f }, iconColor);
                    ui.AddFillRect({ iconX, iconY - 1.0f, 10.0f, 2.0f }, iconColor);
                }
                else if (iconType == 1) {
                    // Save: дискета (прямоугольник + полоска)
                    ui.AddFillRect({ iconX, iconY - 6.0f, 10.0f, 12.0f }, iconColor);
                    ui.AddFillRect({ iconX + 2.0f, iconY + 2.0f, 6.0f, 4.0f }, baseColor);
                }
                else if (iconType == 2) {
                    // Load: папка (прямоугольник с уголком)
                    ui.AddFillRect({ iconX, iconY - 4.0f, 10.0f, 8.0f }, iconColor);
                    ui.AddFillRect({ iconX, iconY - 6.0f, 4.0f, 2.0f }, iconColor);
                }
                else if (iconType == 3) {
                    // Play: треугольник
                    ui.AddFillRect({ iconX + 2.0f, iconY - 6.0f, 2.0f, 12.0f }, iconColor);
                    ui.AddFillRect({ iconX + 4.0f, iconY - 4.0f, 2.0f, 8.0f }, iconColor);
                    ui.AddFillRect({ iconX + 6.0f, iconY - 2.0f, 2.0f, 4.0f }, iconColor);
                }

                float tw = label.length() * 6.5f;
                float textStartX = iconX + 16.0f;
                ui.AddText({ textStartX, r.y + 7.0f }, label, { 230, 232, 238, 255 }, 12.0f);
                };

            DrawBtn(layout.btnSelect, "Select", currentTool == 0, border, 0);
            DrawBtn(layout.btnBrush, "Brush", currentTool == 1, border, 1);
            DrawBtn(layout.btnEraser, "Eraser", currentTool == 2, border, 2);
            DrawBtn(layout.btnRectTool, "Rect", currentTool == 4, border, 3);

            DrawActionBtn(layout.btnNew, "New", border, 0);
            DrawActionBtn(layout.btnSave, "Save", border, 1);
            DrawActionBtn(layout.btnLoad, "Load", border, 2);
            DrawActionBtn(layout.btnPlay, isPlaying ? "STOP" : "PLAY",
                isPlaying ? UIColor{ 200, 60, 60, 255 } : UIColor{ 80, 180, 80, 255 }, 3);
        }
    };
}