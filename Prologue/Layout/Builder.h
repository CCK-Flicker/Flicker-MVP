#pragma once
#include "../Map.h"
namespace dot {
struct Builder {
    Map &map;
    void block(float x, float z, float w, float d, float h = 4.f) {
        map.solids.push_back({{{x, h * .5f, z}, {w, h, d}}, -1});
    }
    void room(const wchar_t *name, float l, float a, float r, float b) {
        map.rooms.push_back({name, l, a, r, b});
        block(l, (a + b) * .5f, .18f, b - a);
        block(r, (a + b) * .5f, .18f, b - a);
    }
    void gate(float l, float r, float z, float x, float width = 2.4f) {
        float a = x - width * .5f, b = x + width * .5f;
        if (a > l)
            block((l + a) * .5f, z, a - l, .24f);
        if (r > b)
            block((b + r) * .5f, z, r - b, .24f);
    }
};
} // namespace dot
