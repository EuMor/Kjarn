
#pragma once

#include "GAPI/Math.h"

#include <vector>
#include <cstdint>
#include <cstddef>
#include <algorithm>
#include <limits>
#include <cmath>
#include <stdexcept>

namespace GAPI
{
    struct Color32
    {
        uint8_t r, g, b, a;

        Color32()
            : r(0), g(0), b(0), a(255)
        {
        }

        Color32(
            uint8_t r,
            uint8_t g,
            uint8_t b,
            uint8_t a = 255
        )
            : r(r), g(g), b(b), a(a)
        {
        }

        static Color32 FromFloat(
            float r,
            float g,
            float b,
            float a = 1.0f
        )
        {
            return {
                static_cast<uint8_t>(Clamp(r, 0, 1) * 255),
                static_cast<uint8_t>(Clamp(g, 0, 1) * 255),
                static_cast<uint8_t>(Clamp(b, 0, 1) * 255),
                static_cast<uint8_t>(Clamp(a, 0, 1) * 255)
            };
        }
    };

    // Vertex in screen space.
    struct ScreenVertex
    {
        float x;
        float y;
        float z;

        Color32 color;
    };

    class Rasterizer
    {
    public:
        Rasterizer(int width, int height)
        {
            Resize(width, height);
        }

        void Resize(int width, int height)
        {
            // Invalid dimensions represent an empty surface.
            if (width <= 0 || height <= 0)
            {
                m_colorBuffer.clear();
                m_depthBuffer.clear();

                m_width = 0;
                m_height = 0;

                return;
            }

            // Avoid unnecessary allocations.
            if (width == m_width && height == m_height)
                return;

            const auto w = static_cast<std::size_t>(width);
            const auto h = static_cast<std::size_t>(height);

            // Prevent integer overflow.
            if (w > (std::numeric_limits<std::size_t>::max)() / h)
            {
                throw std::length_error(
                    "GAPI: framebuffer size overflow"
                );
            }

            const std::size_t pixelCount = w * h;

            if (pixelCount > m_colorBuffer.max_size() ||
                pixelCount > m_depthBuffer.max_size())
            {
                throw std::length_error(
                    "GAPI: framebuffer is too large"
                );
            }

            // Allocate both buffers before modifying state.
            std::vector<Color32> newColorBuffer(
                pixelCount,
                Color32(20, 22, 26)
            );

            std::vector<float> newDepthBuffer(
                pixelCount,
                1.0f
            );

            m_colorBuffer.swap(newColorBuffer);
            m_depthBuffer.swap(newDepthBuffer);

            m_width = width;
            m_height = height;
        }

        bool IsValid() const noexcept
        {
            return m_width > 0 &&
                m_height > 0 &&
                !m_colorBuffer.empty() &&
                !m_depthBuffer.empty();
        }

        void Clear(
            const Color32& color = Color32(20, 22, 26)
        )
        {
            if (!IsValid())
                return;

            std::fill(
                m_colorBuffer.begin(),
                m_colorBuffer.end(),
                color
            );

            std::fill(
                m_depthBuffer.begin(),
                m_depthBuffer.end(),
                1.0f
            );
        }

        void FillTriangle(
            const ScreenVertex& v0,
            const ScreenVertex& v1,
            const ScreenVertex& v2
        )
        {
            if (!IsValid())
                return;

            if (!IsFinite(v0) ||
                !IsFinite(v1) ||
                !IsFinite(v2))
            {
                return;
            }

            // Calculate bounds in floating point.
            const double minXF = std::floor(
                std::min({ v0.x, v1.x, v2.x })
            );

            const double maxXF = std::ceil(
                std::max({ v0.x, v1.x, v2.x })
            );

            const double minYF = std::floor(
                std::min({ v0.y, v1.y, v2.y })
            );

            const double maxYF = std::ceil(
                std::max({ v0.y, v1.y, v2.y })
            );

            // Reject triangles outside the framebuffer.
            if (maxXF < 0.0 ||
                maxYF < 0.0 ||
                minXF >= m_width ||
                minYF >= m_height)
            {
                return;
            }

            // Clamp before converting to integers.
            const int minX = static_cast<int>(
                std::max(minXF, 0.0)
                );

            const int minY = static_cast<int>(
                std::max(minYF, 0.0)
                );

            const int maxX = static_cast<int>(
                std::min(
                    maxXF,
                    static_cast<double>(m_width - 1)
                )
                );

            const int maxY = static_cast<int>(
                std::min(
                    maxYF,
                    static_cast<double>(m_height - 1)
                )
                );

            const float area = EdgeFunction(v0, v1, v2);

            if (!std::isfinite(area) ||
                std::abs(area) < 1e-6f)
            {
                return;
            }

            for (int y = minY; y <= maxY; ++y)
            {
                for (int x = minX; x <= maxX; ++x)
                {
                    const float px =
                        static_cast<float>(x) + 0.5f;

                    const float py =
                        static_cast<float>(y) + 0.5f;

                    const ScreenVertex p{
                        px, py, 0.0f, {}
                    };

                    const float w0 = EdgeFunction(v1, v2, p);
                    const float w1 = EdgeFunction(v2, v0, p);
                    const float w2 = EdgeFunction(v0, v1, p);

                    const bool inside =
                        (w0 >= 0 && w1 >= 0 && w2 >= 0) ||
                        (w0 <= 0 && w1 <= 0 && w2 <= 0);

                    if (!inside)
                        continue;

                    const float b0 = w0 / area;
                    const float b1 = w1 / area;
                    const float b2 = w2 / area;

                    const float z =
                        b0 * v0.z +
                        b1 * v1.z +
                        b2 * v2.z;

                    if (!std::isfinite(z) ||
                        z < 0.0f ||
                        z > 1.0f)
                    {
                        continue;
                    }

                    const std::size_t index =
                        static_cast<std::size_t>(y) *
                        static_cast<std::size_t>(m_width) +
                        static_cast<std::size_t>(x);

                    if (z < m_depthBuffer[index])
                    {
                        m_depthBuffer[index] = z;

                        // Color interpolation will be added later.
                        m_colorBuffer[index] = v0.color;
                    }
                }
            }
        }

        const std::vector<Color32>& GetColorBuffer() const
        {
            return m_colorBuffer;
        }

        int GetWidth() const noexcept
        {
            return m_width;
        }

        int GetHeight() const noexcept
        {
            return m_height;
        }

    private:
        static bool IsFinite(
            const ScreenVertex& vertex
        ) noexcept
        {
            return std::isfinite(vertex.x) &&
                std::isfinite(vertex.y) &&
                std::isfinite(vertex.z);
        }

        static float EdgeFunction(
            const ScreenVertex& a,
            const ScreenVertex& b,
            const ScreenVertex& c
        ) noexcept
        {
            return
                (c.x - a.x) * (b.y - a.y) -
                (c.y - a.y) * (b.x - a.x);
        }

    private:
        int m_width = 0;
        int m_height = 0;

        std::vector<Color32> m_colorBuffer;
        std::vector<float> m_depthBuffer;
    };
}
