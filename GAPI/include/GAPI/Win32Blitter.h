#pragma once
#include "GAPI/Rasterizer.h"
#include <windows.h>

namespace GAPI {

    // Выводит цветовой буфер растеризатора в окно через GDI StretchDIBits.
    // Это единственное место, где 3D-рендер касается GDI.
    inline void BlitToWindow(HDC hdc, const Rasterizer& raster) {
        if (hdc == nullptr || !raster.IsValid()) return;

        int w = raster.GetWidth();
        int h = raster.GetHeight();

        if (w <= 0 || h <= 0) return;

        // GDI ожидает BGRA (little-endian), а у нас Color32 = RGBA.
        // Сконвертируем в временный буфер BGRA.
        static std::vector<uint32_t> bgraBuffer;
        bgraBuffer.resize((size_t)w * h);

        const auto& src = raster.GetColorBuffer();
        for (size_t i = 0; i < src.size(); ++i) {
            const Color32& c = src[i];
            bgraBuffer[i] = (uint32_t(c.a) << 24) |
                (uint32_t(c.r) << 16) |
                (uint32_t(c.g) << 8) |
                (uint32_t(c.b));
        }

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h; // отрицательная высота = top-down
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        StretchDIBits(
            hdc,
            0, 0, w, h,
            0, 0, w, h,
            bgraBuffer.data(),
            &bmi,
            DIB_RGB_COLORS,
            SRCCOPY
        );
    }

} // namespace GAPI