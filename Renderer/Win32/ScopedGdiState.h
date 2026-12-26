
#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>

namespace Renderer::Win32
{
    class ScopedGdiState final
    {
    public:
        explicit ScopedGdiState(HDC dc) noexcept
            : m_dc(dc),
            m_savedState(dc ? SaveDC(dc) : 0)
        {
        }

        ~ScopedGdiState()
        {
            if (IsValid())
            {
                RestoreDC(m_dc, m_savedState);
            }
        }

        ScopedGdiState(const ScopedGdiState&) = delete;

        ScopedGdiState& operator=(
            const ScopedGdiState&
            ) = delete;

        [[nodiscard]]
        bool IsValid() const noexcept
        {
            return m_dc != nullptr &&
                m_savedState != 0;
        }

    private:
        HDC m_dc = nullptr;
        int m_savedState = 0;
    };
}