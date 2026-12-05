#include "GAPI/Math.h"
#include <cassert>
#include <iostream>

int main() {
    using namespace GAPI;

    Vec3 v(1, 2, 3);
    Vec3 n = v.Normalized();
    std::cout << "Normalized length: " << n.Length() << "\n"; // ~1.0

    Mat4 t = Mat4::Translation({ 10, 0, 0 });
    Vec4 p = t * Vec4(1, 0, 0, 1); // должно быть (11, 0, 0, 1)
    std::cout << "Translated: " << p.x << ", " << p.y << ", " << p.z << "\n";

    Mat4 persp = Mat4::Perspective(60.0f * DEG_TO_RAD, 16.0f / 9.0f, 0.1f, 100.0f);
    Vec4 clip = persp * Vec4(0, 0, -5, 1); // точка перед камерой
    std::cout << "Clip W: " << clip.w << "\n"; // должно быть 5 (положительное)

    return 0;
}