#pragma once
#include "GAPI/Math.h"
#include <vector>
#include <cstdint>
#include <algorithm>

namespace GAPI {

    struct Color32 {
        uint8_t r, g, b, a;
        Color32() : r(0), g(0), b(0), a(255) {}
        Color32(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) : r(r), g(g), b(b), a(a) {}

        static Color32 FromFloat(float r, float g, float b, float a = 1.0f) {
            return {
                (uint8_t)(Clamp(r, 0, 1) * 255),
                (uint8_t)(Clamp(g, 0, 1) * 255),
                (uint8_t)(Clamp(b, 0, 1) * 255),
                (uint8_t)(Clamp(a, 0, 1) * 255)
            };
        }
    };

    // Вершина после вершинного шейдера (в screen space)
    struct ScreenVertex {
        float x, y;      // экранные координаты
        float z;         // глубина (0..1)
        Color32 color;
    };

    class Rasterizer {
    public:
        Rasterizer(int width, int height)
            : m_width(width), m_height(height)
        {
            m_colorBuffer.resize(width * height);
            m_depthBuffer.resize(width * height);
        }

        void Resize(int width, int height) {
            if (width == m_width && height == m_height) return;
            m_width = width;
            m_height = height;
            m_colorBuffer.resize(width * height);
            m_depthBuffer.resize(width * height);
        }

        void Clear(const Color32& color = Color32(20, 22, 26)) {
            std::fill(m_colorBuffer.begin(), m_colorBuffer.end(), color);
            std::fill(m_depthBuffer.begin(), m_depthBuffer.end(), 1.0f);
        }

        // Заливка треугольника по алгоритму barycentric
        void FillTriangle(const ScreenVertex& v0, const ScreenVertex& v1, const ScreenVertex& v2) {
            // Bounding box
            int minX = (int)std::floor(std::min({ v0.x, v1.x, v2.x }));
            int maxX = (int)std::ceil(std::max({ v0.x, v1.x, v2.x }));
            int minY = (int)std::floor(std::min({ v0.y, v1.y, v2.y }));
            int maxY = (int)std::ceil(std::max({ v0.y, v1.y, v2.y }));

            minX = std::max(minX, 0);
            minY = std::max(minY, 0);
            maxX = std::min(maxX, m_width - 1);
            maxY = std::min(maxY, m_height - 1);

            // Площадь треугольника (удвоенная)
            float area = EdgeFunction(v0, v1, v2);
            if (std::abs(area) < 1e-6f) return;

            for (int y = minY; y <= maxY; ++y) {
                for (int x = minX; x <= maxX; ++x) {
                    float px = x + 0.5f;
                    float py = y + 0.5f;

                    float w0 = EdgeFunction(v1, v2, { px, py, 0, {} });
                    float w1 = EdgeFunction(v2, v0, { px, py, 0, {} });
                    float w2 = EdgeFunction(v0, v1, { px, py, 0, {} });

                    // Проверка на попадание внутрь (с учетом знака)
                    if ((w0 >= 0 && w1 >= 0 && w2 >= 0) || (w0 <= 0 && w1 <= 0 && w2 <= 0)) {
                        // Barycentric
                        float b0 = w0 / area;
                        float b1 = w1 / area;
                        float b2 = w2 / area;

                        // Интерполяция глубины
                        float z = b0 * v0.z + b1 * v1.z + b2 * v2.z;

                        int idx = y * m_width + x;
                        if (z < m_depthBuffer[idx]) {
                            m_depthBuffer[idx] = z;
                            m_colorBuffer[idx] = v0.color; // пока без интерполяции цвета
                        }
                    }
                }
            }
        }

        const std::vector<Color32>& GetColorBuffer() const { return m_colorBuffer; }
        int GetWidth() const { return m_width; }
        int GetHeight() const { return m_height; }

    private:
        float EdgeFunction(const ScreenVertex& a, const ScreenVertex& b, const ScreenVertex& c) const {
            return (c.x - a.x) * (b.y - a.y) - (c.y - a.y) * (b.x - a.x);
        }

        int m_width, m_height;
        std::vector<Color32> m_colorBuffer;
        std::vector<float> m_depthBuffer;
    };

} // namespace GAPI