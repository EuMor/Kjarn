
#pragma once

#include <algorithm>

namespace Kjarn::Editor
{
    struct EditorViewport
    {
        int x = 0;
        int y = 0;

        int width = 0;
        int height = 0;

        [[nodiscard]]
        int Right() const noexcept
        {
            return x + width;
        }

        [[nodiscard]]
        int Bottom() const noexcept
        {
            return y + height;
        }

        [[nodiscard]]
        bool IsValid() const noexcept
        {
            return width > 0 && height > 0;
        }

        [[nodiscard]]
        bool Contains(
            float mouseX,
            float mouseY
        ) const noexcept
        {
            return IsValid() &&
                mouseX >= x &&
                mouseX < Right() &&
                mouseY >= y &&
                mouseY < Bottom();
        }

        [[nodiscard]]
        float ToLocalX(float screenX) const noexcept
        {
            return screenX - static_cast<float>(x);
        }

        [[nodiscard]]
        float ToLocalY(float screenY) const noexcept
        {
            return screenY - static_cast<float>(y);
        }

        [[nodiscard]]
        static EditorViewport Calculate(
            int windowWidth,
            int windowHeight,
            float leftPanelWidth,
            float rightPanelWidth,
            float topBarHeight,
            float bottomBarHeight
        ) noexcept
        {
            windowWidth = std::max(0, windowWidth);
            windowHeight = std::max(0, windowHeight);

            const int left = static_cast<int>(
                std::clamp(
                    leftPanelWidth,
                    0.0f,
                    static_cast<float>(windowWidth)
                )
                );

            const int top = static_cast<int>(
                std::clamp(
                    topBarHeight,
                    0.0f,
                    static_cast<float>(windowHeight)
                )
                );

            const int right = static_cast<int>(
                std::clamp(
                    windowWidth - rightPanelWidth,
                    static_cast<float>(left),
                    static_cast<float>(windowWidth)
                )
                );

            const int bottom = static_cast<int>(
                std::clamp(
                    windowHeight - bottomBarHeight,
                    static_cast<float>(top),
                    static_cast<float>(windowHeight)
                )
                );

            return {
                left,
                top,
                right - left,
                bottom - top
            };
        }
    };
}