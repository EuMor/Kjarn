#pragma once
#include <cmath>
#include <algorithm>

namespace GAPI {

    constexpr float PI = 3.14159265358979323846f;
    constexpr float DEG_TO_RAD = PI / 180.0f;

    // ---------- Vec2 ----------
    struct Vec2 {
        float x = 0.0f, y = 0.0f;
        Vec2() = default;
        Vec2(float x, float y) : x(x), y(y) {}
    };

    // ---------- Vec3 ----------
    struct Vec3 {
        float x = 0.0f, y = 0.0f, z = 0.0f;
        Vec3() = default;
        Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

        Vec3 operator+(const Vec3& o) const { return { x + o.x, y + o.y, z + o.z }; }
        Vec3 operator-(const Vec3& o) const { return { x - o.x, y - o.y, z - o.z }; }
        Vec3 operator*(float s) const { return { x * s, y * s, z * s }; }
        Vec3 operator/(float s) const { return { x / s, y / s, z / s }; }
        Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
        Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
        Vec3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
        Vec3 operator-() const { return { -x, -y, -z }; }

        float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
        Vec3 Cross(const Vec3& o) const {
            return { y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x };
        }
        float Length() const { return std::sqrt(x * x + y * y + z * z); }
        float LengthSq() const { return x * x + y * y + z * z; }
        Vec3 Normalized() const {
            float len = Length();
            return len > 1e-8f ? (*this) / len : Vec3{};
        }
    };

    // ---------- Vec4 ----------
    struct Vec4 {
        float x = 0.0f, y = 0.0f, z = 0.0f, w = 0.0f;
        Vec4() = default;
        Vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
        Vec4(const Vec3& v, float w) : x(v.x), y(v.y), z(v.z), w(w) {}

        Vec3 XYZ() const { return { x, y, z }; }

        Vec4 operator+(const Vec4& o) const { return { x + o.x, y + o.y, z + o.z, w + o.w }; }
        Vec4 operator*(float s) const { return { x * s, y * s, z * s, w * s }; }
    };

    // ---------- Mat4 ----------
    // Хранится по столбцам (column-major), как в OpenGL.
    // m[col][row] — индексация: m[0] это первый столбец.
    struct Mat4 {
        float m[4][4] = {};

        Mat4() = default;

        static Mat4 Identity() {
            Mat4 r;
            r.m[0][0] = r.m[1][1] = r.m[2][2] = r.m[3][3] = 1.0f;
            return r;
        }

        static Mat4 Zero() { return Mat4{}; }

        // Умножение матриц: result = this * other
        Mat4 operator*(const Mat4& o) const {
            Mat4 r;
            for (int c = 0; c < 4; ++c)
                for (int rw = 0; rw < 4; ++rw)
                    for (int k = 0; k < 4; ++k)
                        r.m[c][rw] += m[k][rw] * o.m[c][k];
            return r;
        }

        // Умножение матрицы на вектор (v — column vector)
        Vec4 operator*(const Vec4& v) const {
            return {
                m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0] * v.w,
                m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1] * v.w,
                m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z + m[3][2] * v.w,
                m[0][3] * v.x + m[1][3] * v.y + m[2][3] * v.z + m[3][3] * v.w
            };
        }

        // ---------- Трансформации ----------

        static Mat4 Translation(const Vec3& t) {
            Mat4 r = Identity();
            r.m[3][0] = t.x;
            r.m[3][1] = t.y;
            r.m[3][2] = t.z;
            return r;
        }

        static Mat4 Scale(const Vec3& s) {
            Mat4 r = Identity();
            r.m[0][0] = s.x;
            r.m[1][1] = s.y;
            r.m[2][2] = s.z;
            return r;
        }

        static Mat4 RotationX(float radians) {
            Mat4 r = Identity();
            float c = std::cos(radians), s = std::sin(radians);
            r.m[1][1] = c; r.m[2][1] = -s;
            r.m[1][2] = s; r.m[2][2] = c;
            return r;
        }

        static Mat4 RotationY(float radians) {
            Mat4 r = Identity();
            float c = std::cos(radians), s = std::sin(radians);
            r.m[0][0] = c;  r.m[2][0] = s;
            r.m[0][2] = -s; r.m[2][2] = c;
            return r;
        }

        static Mat4 RotationZ(float radians) {
            Mat4 r = Identity();
            float c = std::cos(radians), s = std::sin(radians);
            r.m[0][0] = c; r.m[1][0] = -s;
            r.m[0][1] = s; r.m[1][1] = c;
            return r;
        }

        // Перспективная проекция (правосторонняя, как OpenGL)
        static Mat4 Perspective(float fovRadians, float aspect, float nearZ, float farZ) {
            Mat4 r;
            float f = 1.0f / std::tan(fovRadians * 0.5f);
            r.m[0][0] = f / aspect;
            r.m[1][1] = f;
            r.m[2][2] = (farZ + nearZ) / (nearZ - farZ);
            r.m[2][3] = -1.0f;
            r.m[3][2] = (2.0f * farZ * nearZ) / (nearZ - farZ);
            return r;
        }

        // Ортографическая проекция
        static Mat4 Orthographic(float left, float right, float bottom, float top, float nearZ, float farZ) {
            Mat4 r = Identity();
            r.m[0][0] = 2.0f / (right - left);
            r.m[1][1] = 2.0f / (top - bottom);
            r.m[2][2] = -2.0f / (farZ - nearZ);
            r.m[3][0] = -(right + left) / (right - left);
            r.m[3][1] = -(top + bottom) / (top - bottom);
            r.m[3][2] = -(farZ + nearZ) / (farZ - nearZ);
            return r;
        }

        // Камера: lookAt (правосторонняя)
        static Mat4 LookAt(const Vec3& eye, const Vec3& center, const Vec3& up) {
            Vec3 f = (center - eye).Normalized(); // forward
            Vec3 s = f.Cross(up).Normalized();    // right
            Vec3 u = s.Cross(f);                  // true up

            Mat4 r = Identity();
            r.m[0][0] = s.x; r.m[1][0] = s.y; r.m[2][0] = s.z;
            r.m[0][1] = u.x; r.m[1][1] = u.y; r.m[2][1] = u.z;
            r.m[0][2] = -f.x; r.m[1][2] = -f.y; r.m[2][2] = -f.z;
            r.m[3][0] = -s.Dot(eye);
            r.m[3][1] = -u.Dot(eye);
            r.m[3][2] = f.Dot(eye);
            return r;
        }
    };

    // Вспомогательные утилиты
    inline float Clamp(float v, float lo, float hi) { return std::max(lo, std::min(hi, v)); }
    inline float Lerp(float a, float b, float t) { return a + (b - a) * t; }

} // namespace GAPI