#include "../Map.h"
namespace dot {
void Map::worksArt(Scene &s) {
    auto b = [&](V p, V d, int c, float a = 0) { s.box(p, d, c, a); };
    float t = time;
    for (int i = 0; i < 5; i++)
        for (float side : {-1.f, 1.f}) {
            V p{side * 4.53f, .04f, 9.78f + i * 1.56f};
            s.rod(p, p + V{0, 3.8f, 0}, .34f, steel);
            float h = 1.52f + (complete ? 0 : 1.05f * sinf(i * 1.45f + t * 3));
            s.rod(p + V{0, h, 0}, p + V{0, h + .86f, 0}, .6f, coal);
            ring(s, p + V{0, h + .33f, 0}, .58f, .053f, red, .8f, 16);
        }
    for (int j = 0; j < 6; j++)
        pipes(s, -8 + j * 3.f, 1, 26, 3.77f);
    s.rod({0, 2.12f, 8.926f}, {0, 2.12f, 9.07f}, 1.58f, steel);
    s.rod({0, 2.12f, 8.894f}, {0, 2.12f, 8.94f}, 1.29f, 0x10181a);
    for (int i = 0; i < 18; i++) {
        V d{1.41f * cosf(i * pi / 9), 1.41f * sinf(i * pi / 9), 0};
        V p{0, 2.12f, 8.83f};
        s.rod(p + d, p + d + V{0, 0, .15f}, .116f, steel);
        float a = i * pi / 9 + (complete ? 0 : t * 1.56f);
        V axis{sinf(a), cosf(a), 0}, side{cosf(a), -sinf(a), 0};
        s.add(Cube, p + axis * .79f, side * .21f + V{0, 0, .099f}, axis * .91f, {0, 0, .033f}, steel);
        s.rod(p + d - V{0, 0, .008f}, p + d - V{0, 0, .04f}, .046f, rust);
        s.rod(p + axis * 1.14f, p + axis * 1.22f, .049f, complete ? cyan : amber, .62f);
    }
    s.rod({0, 2.12f, 8.65f}, {0, 2.12f, 9}, .41f, steel);
    s.label({0, 2.1f, 8.61f}, L"R-07", casein, .161f);
    for (float side : {-1.f, 1.f}) {
        s.rod({side * 2.91f, 2.52f, 8.74f}, {side * 1.79f, 2.52f, 8.74f}, .18f, steel);
        s.rod({side * 1.79f, 2.52f, 8.74f}, {side * 1.79f, 0, 8.74f}, .18f, steel);
    }
    platform(s);
    s.label({-6, 2.38f, 18.5f}, L"승강장  →", white, .241f);
}
} // namespace dot
