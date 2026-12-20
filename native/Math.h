#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include <array>
#include <cstdint>
#include <string>
#include <utility>
namespace dot {
constexpr float pi = 3.14159265f, step = 1.f / 60;
inline float clamp(float t, float l = 0, float h = 1) {
    return std::clamp(t, l, h);
}
inline float ease(float t) {
    t = clamp(t);
    return t * t * (3 - 2 * t);
}
struct V {
    float x = 0, y = 0, z = 0;
    V operator+(V b) const { return {x + b.x, y + b.y, z + b.z}; }
    V operator-(V b) const { return {x - b.x, y - b.y, z - b.z}; }
    V operator*(float s) const { return {x * s, y * s, z * s}; }
    float length() const { return sqrtf(x * x + y * y + z * z); }
    V unit() const { return *this * (1 / std::max(.000001f, length())); }
};
// Quarter turns about Y. Keep the same exact axes for drawing and ray tests.
inline V turnY(V v, int quarters) {
    switch (quarters & 3) {
    case 1: return {-v.z, v.y, v.x};
    case 2: return {-v.x, v.y, -v.z};
    case 3: return {v.z, v.y, -v.x};
    default: return v;
    }
}
inline V cross(V a, V b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline float scalar(V a, V b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline V mix(V a, V b, float t) {
    return a + (b - a) * t;
}
struct Camera {
    V eye;
    float yaw = 0, pitch = 0, fov = 72;
    V forward() const { return {sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch)}; }
    V right() const { return {cosf(yaw), 0, -sinf(yaw)}; }
    V up() const { return cross(forward(), right()); }
    void look(V point) {
        V d = (point - eye).unit();
        yaw = atan2f(d.x, d.z);
        pitch = asinf(clamp(d.y, -1, 1));
    }
    void turn(float dx, float dy) {
        yaw += dx;
        pitch = clamp(pitch - dy, -1.54f, 1.54f);
    }
};
struct Box {
    V c, d;
    float top() const { return c.y + d.y * .5f; }
    bool covers(V p, float radius) const {
        return fabsf(c.x - p.x) < d.x * .5f + radius && fabsf(c.z - p.z) < d.z * .5f + radius;
    }
    float intersect(V origin, V ray) const;
};
struct Solid : Box {
    int id = -1;
};
struct Player {
    V p, v;
    bool grounded = false;
    int support = -1;
    float grace = 0, jump = 0;
    void advance(V wish, const std::vector<Solid> &blocks);
};
using Str = std::wstring;
inline Str num(int i) {
    return std::to_wstring(i);
}
inline Str two(int n) {
    return (n < 10 ? L"0" : L"") + num(n);
}
} // namespace dot
