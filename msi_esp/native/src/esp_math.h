#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

struct Vec2 { float x{}, y{}; };
struct Vec3 { float x{}, y{}, z{}; };
struct Quaternion { float x{}, y{}, z{}, w{}; };
struct Matrix4 { std::array<float, 16> m{}; };

inline Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 operator*(Vec3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }

inline bool IsFinite(Vec3 v) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}

inline bool IsZero(Vec3 v) { return v.x == 0.f && v.y == 0.f && v.z == 0.f; }

inline float Distance(Vec3 a, Vec3 b) {
    const Vec3 d = a - b;
    return std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
}

inline Vec3 Rotate(Quaternion q, Vec3 v) {
    return {
        v.x * (1 - 2 * (q.y * q.y + q.z * q.z)) +
            v.y * 2 * (q.x * q.y - q.w * q.z) +
            v.z * 2 * (q.x * q.z + q.w * q.y),
        v.x * 2 * (q.x * q.y + q.w * q.z) +
            v.y * (1 - 2 * (q.x * q.x + q.z * q.z)) +
            v.z * 2 * (q.y * q.z - q.w * q.x),
        v.x * 2 * (q.x * q.z - q.w * q.y) +
            v.y * 2 * (q.y * q.z + q.w * q.x) +
            v.z * (1 - 2 * (q.x * q.x + q.y * q.y))
    };
}

inline bool WorldToScreen(const Matrix4& view, Vec3 p, int width, int height, Vec2& out) {
    const auto& m = view.m;
    const float w = p.x * m[3] + p.y * m[7] + p.z * m[11] + m[15];
    if (!std::isfinite(w) || w < 0.001f) return false;

    const float x = p.x * m[0] + p.y * m[4] + p.z * m[8] + m[12];
    const float y = p.x * m[1] + p.y * m[5] + p.z * m[9] + m[13];
    const float halfW = width * 0.5f;
    const float halfH = height * 0.5f;
    out = {halfW + x * halfW / w, halfH - y * halfH / w};
    return std::isfinite(out.x) && std::isfinite(out.y);
}
