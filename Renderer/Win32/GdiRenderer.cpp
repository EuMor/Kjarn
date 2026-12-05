
#include "Renderer/Win32/GdiRenderer.h"

namespace Renderer::Win32
{
    GdiRenderer::GdiRenderer(HDC backBufferDC, int width, int height)
        : m_width(width), m_height(height)
    {
        m_memDC = CreateCompatibleDC(backBufferDC);
        m_memBitmap = CreateCompatibleBitmap(backBufferDC, width, height);
        m_oldBitmap = (HBITMAP)SelectObject(m_memDC, m_memBitmap);
    }

    GdiRenderer::~GdiRenderer() {
        if (m_memDC) {
            SelectObject(m_memDC, m_oldBitmap);
            DeleteObject(m_memBitmap);
            DeleteDC(m_memDC);
        }
    }

    void GdiRenderer::ReleaseBackBuffer()
    {
        m_frameReady = false;

        if (m_memDC != nullptr)
        {
            if (m_oldBitmap != nullptr)
                SelectObject(m_memDC, m_oldBitmap);

            if (m_memBitmap != nullptr)
                DeleteObject(m_memBitmap);

            DeleteDC(m_memDC);
        }

        m_memDC = nullptr;
        m_memBitmap = nullptr;
        m_oldBitmap = nullptr;
    }

    void GdiRenderer::BeginFrame() {
        m_frameReady = true;
        // Заливаем фон (тёмный)
        HBRUSH bgBrush = CreateSolidBrush(RGB(20, 22, 26));
        RECT rc = { 0, 0, m_width, m_height };
        FillRect(m_memDC, &rc, bgBrush);
        DeleteObject(bgBrush);
    }
    void GdiRenderer::EndFrame() {
        m_frameReady = false;
        // Ничего не делаем — копирование в окно делает Window::Present()
    }

    void GdiRenderer::Resize(int width, int height) {
        if (width == m_width && height == m_height) return;
        m_width = width;
        m_height = height;
        // Пересоздать буфер...
    }

    void GdiRenderer::DrawRect(
        const Core::Camera& camera,
        float x,
        float y,
        float width,
        float height,
        Core::Color color
    )
    {
        if (!m_frameReady || width <= 0.0f || height <= 0.0f)
            return;

        float screenX = 0.0f;
        float screenY = 0.0f;

        camera.WorldToScreen(
            x,
            y,
            static_cast<float>(m_width),
            static_cast<float>(m_height),
            screenX,
            screenY
        );

        const float screenW = width * camera.zoom;
        const float screenH = height * camera.zoom;

        HBRUSH brush =
            CreateSolidBrush(RGB(color.r, color.g, color.b));

        if (brush == nullptr)
            return;

        RECT rect{
            static_cast<LONG>(screenX),
            static_cast<LONG>(screenY),
            static_cast<LONG>(screenX + screenW),
            static_cast<LONG>(screenY + screenH)
        };

        FillRect(m_memDC, &rect, brush);

        DeleteObject(brush);
    }

    void GdiRenderer::DrawCircle(const Core::Camera& camera, float x, float y, float width, float height, Core::Color color) {
        float screenX, screenY;
        camera.WorldToScreen(x, y, (float)m_width, (float)m_height, screenX, screenY);
        float w = width * camera.zoom;
        float h = height * camera.zoom;

        HBRUSH brush = CreateSolidBrush(RGB(color.r, color.g, color.b));
        HBRUSH oldBrush = (HBRUSH)SelectObject(m_memDC, brush);

        // Рисуем круг без обводки (используем NULL_PEN для скорости)
        HPEN pen = (HPEN)GetStockObject(NULL_PEN);
        HPEN oldPen = (HPEN)SelectObject(m_memDC, pen);

        Ellipse(m_memDC, (int)screenX, (int)screenY, (int)(screenX + w), (int)(screenY + h));

        SelectObject(m_memDC, oldBrush);
        SelectObject(m_memDC, oldPen);
        DeleteObject(brush);
    }

    void GdiRenderer::DrawTriangle(const Core::Camera& camera, float x, float y, float width, float height, Core::Color color) {
        float screenX, screenY;
        camera.WorldToScreen(x, y, (float)m_width, (float)m_height, screenX, screenY);
        float w = width * camera.zoom;
        float h = height * camera.zoom;

        HBRUSH brush = CreateSolidBrush(RGB(color.r, color.g, color.b));
        HBRUSH oldBrush = (HBRUSH)SelectObject(m_memDC, brush);
        HPEN pen = (HPEN)GetStockObject(NULL_PEN);
        HPEN oldPen = (HPEN)SelectObject(m_memDC, pen);

        // Треугольник смотрящий вверх: вершина сверху по центру, основание снизу
        POINT points[3];
        points[0] = { (LONG)(screenX + w / 2.0f), (LONG)screenY };               // Верхушка
        points[1] = { (LONG)screenX,              (LONG)(screenY + h) };          // Левый нижний
        points[2] = { (LONG)(screenX + w),        (LONG)(screenY + h) };          // Правый нижний

        Polygon(m_memDC, points, 3);

        SelectObject(m_memDC, oldBrush);
        SelectObject(m_memDC, oldPen);
        DeleteObject(brush);
    }

    
    void GdiRenderer::DrawLine(const Core::Camera& camera, float x1, float y1, float x2, float y2, Core::Color color) {
        float sx1, sy1, sx2, sy2;
        camera.WorldToScreen(x1, y1, (float)m_width, (float)m_height, sx1, sy1);
        camera.WorldToScreen(x2, y2, (float)m_width, (float)m_height, sx2, sy2);

        HPEN pen = CreatePen(PS_SOLID, 1, RGB(color.r, color.g, color.b));
        HPEN oldPen = (HPEN)SelectObject(m_memDC, pen);

        MoveToEx(m_memDC, (int)sx1, (int)sy1, nullptr);
        LineTo(m_memDC, (int)sx2, (int)sy2);

        SelectObject(m_memDC, oldPen);
        DeleteObject(pen);
    }

    int GdiRenderer::GetWidth() const
    {
        return m_width;
    }

    int GdiRenderer::GetHeight() const
    {
        return m_height;
    }
    HDC GdiRenderer::GetFrameDeviceContext() const
    {
        if (!m_frameReady)
            return nullptr;

        return m_memDC;
    }

}
