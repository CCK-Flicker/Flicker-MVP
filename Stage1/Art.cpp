#include "Art.h"
namespace dot::stage1 {
void bolt(Scene &s, V p) {
    s.rod(p, p - V{0, 0, .012f}, .018f, alloy);
    s.box(p - V{0, 0, .013f}, {.022f, .004f, .003f}, dark);
}
void conduit(Scene &s, V a, V b, float radius, int col) {
    s.rod(a, b, radius, col);
    V d = (b - a).unit() * .026f;
    for (float u : {.06f, .94f}) {
        V p = mix(a, b, u);
        s.rod(p - d, p + d, radius * 1.36f, trim);
        s.rod(p, p + d * .5f, radius * 1.39f, brass);
    }
}
// Model the same desktop, marked drawer and legs at full size and in the photograph.
void desk(Scene &s, V origin, float scale, float slide, float highlight) {
    auto part = [&](V p, V d, int color) {
        if (scale < 1) {
            p.z = (p.z - 1) * .04f;
            d.z *= .04f;
        }
        s.box(origin + p * scale, d * scale, color);
    };
    for (float x : {-1.66f, .74f})
        part({x, .535f, .5f}, {.13f, 1.07f, .92f}, trim);
    part({-.46f, 1.07f, .5f}, {2.62f, .1f, 1}, ivory);
    part({.08f, .62f, .47f - slide}, {1.32f, .07f, .93f}, dark);
    for (float x : {-.54f, .7f})
        part({x, .76f, .47f - slide}, {.055f, .3f, .93f}, alloy);
    s.tag = highlight;
    part({.08f, .81f, .03f - slide}, {1.33f, .39f, .08f}, 0x54707b);
    for (float x : {-.256f, .115f})
        part({x, .84f, -.045f - slide}, {.063f, .081f, .09f}, dark);
    part({-.07f, .84f, -.09f - slide}, {.43f, .046f, .04f}, brass);
    for (float x : {-.43f, -.35f})
        part({x, .81f, -.016f - slide}, {.05f, .35f, .02f}, 0xffb646);
    s.tag = 0;
}
} // namespace dot::stage1
