#include "GAPI/Rasterizer.h"
#include <iostream>

int main() {
    using namespace GAPI;

    Rasterizer raster(100, 100);
    raster.Clear(Color32(0, 0, 0));

    ScreenVertex v0{ 10, 10, 0.5f, Color32(255, 0, 0) };
    ScreenVertex v1{ 90, 10, 0.5f, Color32(0, 255, 0) };
    ScreenVertex v2{ 50, 90, 0.5f, Color32(0, 0, 255) };

    raster.FillTriangle(v0, v1, v2);

    // Проверим, что центр (50, 50) красный
    const auto& buf = raster.GetColorBuffer();
    int idx = 50 * 100 + 50;
    std::cout << "Pixel at (50,50): ("
        << (int)buf[idx].r << ", " << (int)buf[idx].g << ", " << (int)buf[idx].b << ")\n";
    std::cout << "Expect: (255, 0, 0) — color of v0\n";

    return 0;
}