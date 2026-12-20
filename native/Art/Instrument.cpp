#include "Materials.h"
namespace dot {
void clockFace(Scene &m, V c, float r, float t) {
    float thickness = std::min(r * 1.7f, 1.f);
    auto disk = [&](float z, float scale, int ink) {
        m.rod(c - V{0, 0, z * thickness}, c - V{0, 0, (z + .05f) * thickness}, scale * r, ink);
    };
    disk(0, 1, black);
    disk(.05f, .91f, ivory);
    c.z -= .115f * thickness;
    for (int i = 0; i < 12; i++) {
        V v{sinf(i * pi / 6), cosf(i * pi / 6), 0};
        m.rod(c + v * (r * .74f), c + v * (r * .85f), r * .017f, black);
    }
    for (int i = 0; i < 3; i++) {
        float a = i == 0 ? -pi / 2 + t * .018f : i == 1 ? t * .15f : t;
        c.z -= .013f * thickness;
        m.rod(c, c + V{sinf(a), cosf(a), 0} * (r * (.52f + i * .14f)), r * (i == 2 ? .012f : .034f),
              i == 2 ? red : black);
    }
}
void Scene::instrument(const Game &g, V c, float scale) {
    auto b = [&](V pos, V dim, int color) { box(c + pos * scale, dim * scale, color); };
    auto r = [&](V a, V end, float radius, int col, float light = 0) {
        rod(c + a * scale, c + end * scale, radius * scale, col, light);
    };
    int col = g.tx.active() ? amber : cyan;
    b({0, -.09f, 0}, {.083f, .16f, .1f}, green);
    b({0, 0, 0}, {.183f, .14f, .128f}, ivory);
    b({0, 0, -.067f}, {.148f, .094f, .014f}, green);
    b({0, .014f, -.076f}, {.115f, .041f, .009f}, black);
    // Screw-down faceplate and matching graduations under the illuminated bars.
    for (float side : {-1.f, 1.f})
        for (float y : {-.034f, .033f}) {
            float x = side * .066f;
            r({x, y, -.073f}, {x, y, -.079f}, .0047f, gold);
            b({x, y, -.08f}, {.005f, .0013f, .002f}, black);
        }
    for (int i = 0; i < 12; ++i)
        b({-.048f + .0084f * i, -.018f, -.075f}, {.0019f, i % 2 ? .005f : .01f, .003f}, ivory);
    for (int i = 0; i < g.tx.unit; i++)
        r({-.048f + .0084f * i, .003f, -.083f}, {-.048f + .0084f * i, .026f, -.083f}, .002f, col, 1);
    r({0, .016f, .04f}, {0, .016f, .28f}, .046f, 0x375757);
    for (int i = 0; i < 7; i++) {
        float z = .072f + .023f * i;
        r({0, .016f, z}, {0, .016f, z + .012f}, .05f, i == int(g.t * 9) % 7 ? white : col, .85f);
    }
    r({0, .016f, .224f}, {0, .016f, .318f}, .072f, ivory);
    r({0, .016f, .307f}, {0, .016f, .34f}, .06f, green);
    r({0, .016f, .266f}, {0, .016f, .282f}, .079f, steel);
    for (float a : {-1.f, 1.f}) {
        r({a * .056f, .042f, .04f}, {a * .056f, .042f, .28f}, .007f, steel);
        r({a * .071f, -.022f, .023f}, {a * .107f, -.044f, .102f}, .009f, gold);
        r({a * .107f, -.044f, .102f}, {a * .051f, -.018f, .31f}, .008f, gold);
    }
    r({.05f, .07f, 0}, {.05f, .109f, 0}, .029f, green);
    r({.05f, .11f, 0}, {.05f, .117f, 0}, .031f, gold);
    for (int i = 0; i < 16; ++i) {
        float a = i * pi / 8;
        V edge{.05f + .029f * cosf(a), .079f, .029f * sinf(a)};
        r(edge, edge + V{0, .027f, 0}, .0021f, steel);
    }
    r({.05f, .117f, 0}, {.05f, .12f, 0}, .022f, green);
    float turn = g.tx.unit * .42f;
    r({.05f, .121f, 0}, {.05f + .021f * sinf(turn), .121f, -.021f * cosf(turn)}, .002f, ivory);
    for (int j = 0; j < 12; j++) {
        float a = j * pi / 6 + g.phase * (g.tx.active() ? 5.f : .26f);
        V d{cosf(a) * .074f, sinf(a) * .074f, 0};
        r(d + V{0, .016f, .255f}, d + V{0, .016f, .295f}, .008f, j % 3 ? green : gold);
    }
    for (float a : {-1.f, 1.f}) {
        for (int j = -2; j <= 2; j++)
            b({a * .092f, .013f + j * .009f, .015f}, {.006f, .004f, .047f}, steel);
        for (float y : {-.046f, .046f})
            r({a * .071f, y, -.064f}, {a * .071f, y, -.069f}, .004f, steel);
    }
    b({0, -.041f, -.068f}, {.117f, .011f, .013f}, gold);
    b({0, -.057f, .18f}, {.093f, .042f, .27f}, green);
    r({-.055f, .103f, .026f}, {-.055f, .103f, -.023f}, .049f, gold);
    clockFace(*this, c + V{-.055f, .103f, -.024f} * scale, .046f * scale, float(g.tx.unit) * .4f);
    r({-.055f, .103f, -.037f}, {-.055f, .103f, -.04f}, .005f, gold);
}
} // namespace dot
