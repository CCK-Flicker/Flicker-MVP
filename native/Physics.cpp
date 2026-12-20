#include "Math.h"
namespace dot {
float Box::intersect(V origin, V ray) const {
    float low = 0, high = 1000;
    auto slab = [&](float o, float r, float h) {
        if (fabsf(r) < .000001f)
            return fabsf(o) <= h;
        float a = (-h - o) / r, b = (h - o) / r;
        if (a > b)
            std::swap(a, b);
        low = std::max(low, a);
        high = std::min(high, b);
        return high >= low;
    };
    V o = origin - c;
    return slab(o.x, ray.x, d.x * .5f) && slab(o.y, ray.y, d.y * .5f) && slab(o.z, ray.z, d.z * .5f)
               ? low
               : 1000;
}
void Player::advance(V wish, const std::vector<Solid> &blocks) {
    constexpr float radius = .3f, height = 1.8f;
    float blend = grounded ? .4f : .12f;
    v.x += (wish.x - v.x) * blend;
    v.z += (wish.z - v.z) * blend;
    grace = grounded ? .10f : grace - step;
    if (jump > 0 && grace > 0) {
        v.y = 6.85f;
        jump = grace = 0;
    }
    jump -= step;
    v.y = std::max(-28.f, v.y - 18 * step);
    auto axis = [&](bool x) {
        float &value = x ? p.x : p.z;
        float &speed = x ? v.x : v.z;
        float prev = value;
        value += speed * step;
        for (auto &b : blocks) {
            if (!b.covers(p, radius) || p.y >= b.top() - .001f ||
                p.y + height <= b.c.y - b.d.y * .5f + .001f)
                continue;
            if (grounded && b.top() - p.y < .21f) {
                p.y = b.top();
                continue;
            }
            float mid = x ? b.c.x : b.c.z, h = (x ? b.d.x : b.d.z) * .5f + radius;
            if (fabsf(prev - mid) >= h - .0001f) {
                value = mid + (prev < mid ? -h : h);
                speed = 0;
            }
        }
    };
    axis(true);
    axis(false);
    grounded = false;
    support = -1;
    float ny = p.y + v.y * step;
    for (auto &b : blocks) {
        if (!b.covers(p, radius - .0001f))
            continue;
        if (p.y >= b.top() - .002f && ny <= b.top() && v.y <= 0) {
            ny = b.top();
            grounded = true;
            support = b.id;
            v.y = 0;
        }
        float bottom = b.c.y - b.d.y * .5f;
        if (p.y + height <= bottom && ny + height > bottom) {
            ny = bottom - height;
            v.y = 0;
        }
    }
    p.y = ny;
}
} // namespace dot
