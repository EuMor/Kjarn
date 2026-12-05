
#include "GAPI/Rasterizer.h"

#include <iostream>
#include <cstdlib>
#include <limits>

static void Check(bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << "[FAIL] " << message << '\n';
        std::exit(EXIT_FAILURE);
    }

    std::cout << "[PASS] " << message << '\n';
}

int main()
{
    using namespace GAPI;

    Rasterizer raster(800, 600);

    Check(raster.IsValid(), "Initial framebuffer");

    Check(
        raster.GetColorBuffer().size() == 800 * 600,
        "Initial buffer size"
    );

    raster.Resize(320, 240);

    Check(
        raster.GetWidth() == 320 &&
        raster.GetHeight() == 240,
        "Resize framebuffer"
    );

    Check(
        raster.GetColorBuffer().size() == 320 * 240,
        "Resized buffer size"
    );

    const auto* oldData = raster.GetColorBuffer().data();

    raster.Resize(320, 240);

    Check(
        oldData == raster.GetColorBuffer().data(),
        "No reallocation for identical dimensions"
    );

    raster.Resize(0, 0);

    Check(
        !raster.IsValid() &&
        raster.GetColorBuffer().empty(),
        "Zero dimensions"
    );

    raster.Resize(-100, 200);

    Check(
        !raster.IsValid() &&
        raster.GetWidth() == 0 &&
        raster.GetHeight() == 0,
        "Negative dimensions"
    );

    raster.Resize(100, 100);

    Check(
        raster.IsValid(),
        "Restore framebuffer"
    );

    raster.Clear(Color32(0, 0, 0));

    const ScreenVertex v0{
        10.0f, 10.0f, 0.5f,
        Color32(255, 0, 0)
    };

    const ScreenVertex v1{
        90.0f, 10.0f, 0.5f,
        Color32(0, 255, 0)
    };

    const ScreenVertex v2{
        50.0f, 90.0f, 0.5f,
        Color32(0, 0, 255)
    };

    raster.FillTriangle(v0, v1, v2);

    const auto& buffer = raster.GetColorBuffer();

    const auto& center = buffer[50 * 100 + 50];

    Check(
        center.r == 255 &&
        center.g == 0 &&
        center.b == 0,
        "Triangle rasterization"
    );

    Check(
        buffer[0].r == 0 &&
        buffer[0].g == 0 &&
        buffer[0].b == 0,
        "Background remains unchanged"
    );

    raster.Clear(Color32(0, 0, 0));

    ScreenVertex invalid = v0;

    invalid.x =
        std::numeric_limits<float>::quiet_NaN();

    raster.FillTriangle(invalid, v1, v2);

    Check(
        buffer[50 * 100 + 50].r == 0,
        "Reject invalid vertex"
    );

    raster.Resize(0, 0);

    raster.Clear();
    raster.FillTriangle(v0, v1, v2);

    Check(
        raster.GetColorBuffer().empty(),
        "Rendering to empty framebuffer"
    );

    std::cout << "\nAll GAPI rasterizer tests passed.\n";

    return EXIT_SUCCESS;
}
