#include "Title.h"
#include "../Prologue/Map.h"

namespace dot {
namespace {
constexpr int enamel = 0x216262, cream = 0xf4d79e, iron = 0x18242b, gold = 0xd38b39;

// A cutaway of the express line. Keep the lead cab in view while the
// camera tracks alongside it. Ties and guide lamps pass beneath the wheels.
void express(Scene &s, float time) {
    const V f = V{1.24f, 0, 1}.unit(), up{0, 1, 0}, right = cross(up, f);
    const V nose{.3f, -3.62f, 11.8f};
    auto p = [&](float x, float y, float z) { return nose + right * x + up * y + f * z; };
    auto box = [&](float x, float y, float z, float w, float h, float d, int color, float glow = 0,
                   float style = 0) {
        s.add(Cube, p(x, y, z), right * w, up * h, f * d, color, glow, style);
    };
    auto axle = [&](float x, float y, float z, float length, float radius, int color, float glow = 0) {
        s.rod(p(x, y, z), p(x, y, z - length), radius, color, glow);
    };
    // The track continues through a reinforced opening in the shaft wall.
    box(0, -.83f, 20, 4.9f, .82f, 73, iron);
    box(0, 2, 46, 7, 6, .5f, 0x030a0c);
    box(0, 5.3f, 42, 8, .8f, 9, steel);
    for (float side : {-1.f, 1.f}) {
        box(side * 3.52f, 1, 42, 1.12f, 8, 9, iron);
        box(side * 3.52f, -10, 38, 1.14f, 25, 1.2f, steel);
        for (int i = 0; i < 4; ++i) {
            float entrance = 37.5f + 2 * i;
            box(side * 3, 2, entrance, .52f, 6, .43f, steel);
            box(side * 2.92f, 3, entrance - .24f, .15f, 2.86f, .08f, amber, .89f);
            box(side * 1.5f, 4.9f, entrance, 3, .38f, .44f, steel);
        }
    }
    box(0, -1.6f, 38, 7.3f, 1, 1.3f, steel);
    for (int i = -13; i < 38; ++i) {
        float z = i * 1.23f + fmodf(time * 3.1f, 1.23f);
        box(0, -.36f, z, 3.46f, .14f, .29f, steel);
        if ((i - int(time * 3.1f / 1.23f)) % 3 == 0)
            for (float side : {-1.f, 1.f}) {
                box(side * 2.24f, -.28f, z, .28f, .25f, .68f, iron);
                box(side * 2.24f, -.14f, z, .15f, .04f, .49f, amber, 1);
            }
    }
    for (float side : {-1.f, 1.f}) {
        box(side * 1.18f, -.18f, 20, .13f, .24f, 73, steel);
        box(side * 1.18f, -.075f, 20, .21f, .09f, 73, 0x9aa7a4);
        box(side * 2.44f, -.63f, 20, .16f, .26f, 73, gold);
        box(side * 2.3f, -1.4f, 20, .23f, .54f, 73, steel);
    }
    for (int i = 0; i < 4; ++i) {
        float z = i * 8.6f + 4;
        box(0, 1.04f, z, 3.3f, .65f, 7.92f, iron);
        box(0, 2.5f, z, 3.62f, 2.92f, 8, enamel, 0, finish::painted);
        box(0, 3.99f, z, 3.36f, .26f, 7.98f, steel);
        box(0, 4.2f, z, 2, .24f, 4.4f, iron);
        for (int vent = -6; vent <= 6; ++vent)
            box(0, 4.34f, z + .28f * vent, 1.83f, .055f, .12f, steel);
        if (i) {
            box(0, 2.4f, z - 4.3f, 2.85f, 2.75f, .67f, iron);
            for (int k = 0; k < 5; k++)
                box(0, 2.4f, z - 4.06f - .12f * k, 3.05f, 2.87f, .06f, steel);
        }
        box(0, 2.91f, z, 3.67f, 1.54f, 8.015f, cream, .09f, finish::painted);
        box(0, 1.88f, z, 3.68f, .14f, 8.03f, gold, .28f);
        for (float a : {-1.f, 1.f}) {
            axle(1.59f * a, 3.89f, z + 4, 8, .23f, steel);
            box(1.8f * a, 1.13f, z, .13f, .11f, 7.9f, steel);
            for (float offset : {-3.f, -1.93f, 1.93f, 3.f}) {
                V wheel = p(a * 1.18f, .39f, z + offset);
                s.rod(wheel - right * .14f, wheel + right * .14f, .43f, iron);
                s.rod(wheel - right * .18f, wheel + right * .18f, .29f, steel);
                s.rod(wheel - right * .21f, wheel + right * .21f, .12f, iron);
            }
            axle(a * 1.32f, .69f, z + 1.39f, 2.78f, .31f, steel);
            for (float dz : {-1.1f, 1.1f})
                axle(a * 1.32f, .69f, z + dz, .12f, .327f, iron);
            for (float dz : {-2.48f, 2.48f}) {
                box(a * 1.43f, .54f, z + dz, .12f, .22f, 1.33f, steel);
                for (float pin : {-.53f, .53f}) {
                    V q = p(a * 1.43f, .54f, z + dz + pin);
                    s.rod(q, q + right * (a * .12f), .085f, gold);
                }
            }
            for (int v = 0; v < 3; v++)
                box(a * 1.83f, 1.38f + v * .108f, z - .76f, .068f, .049f, 5.76f, steel);
            // Sliding vestibule doors with recessed panes and tread plates.
            for (float side : {-1.f, 1.f}) {
                float door = z + 2.98f + .39f * side;
                box(a * 1.86f, 2.38f, door, .083f, 2.47f, .778f, iron);
                box(a * 1.92f, 2.38f, door, .046f, 2.39f, .71f, enamel);
                box(a * 1.96f, 2.92f, door, .06f, 1.16f, .55f, iron);
                box(a * 2.f, 2.92f, door, .042f, 1.01f, .434f, cream, .36f);
                box(a * 1.97f, 1.88f, door, .03f, .14f, .71f, gold);
                float hand = door + side * .255f;
                s.rod(p(a * 2.04f, 1.59f, hand), p(a * 2.04f, 2.18f, hand), .028f, cream);
                for (float y : {1.59f, 2.18f})
                    s.rod(p(a * 1.93f, y, hand), p(a * 2.04f, y, hand), .035f, steel);
            }
            box(a * 1.9f, 1.09f, z + 2.98f, .39f, .105f, 1.74f, steel);
            box(a * 2.09f, 1.09f, z + 2.98f, .033f, .07f, 1.74f, gold, .38f);
            for (int k = -2; k < 2; ++k) {
                float window = z + 1.49f * k;
                box(a * 1.85f, 2.89f, window, .11f, 1.21f, 1.34f, iron);
                box(a * 1.91f, 2.89f, window, .023f, 1.03f, 1.16f, 0xffbc64, (k + i) % 4 ? .62f : .23f);
                box(a * 1.94f, 3.14f, window, .042f, .056f, 1.18f, iron);
                box(a * 1.94f, 2.87f, window, .04f, 1.1f, .055f, iron);
                box(a * 1.95f, 2.29f, window, .11f, .07f, 1.36f, steel);
            }
        }
    }
    // Driver's glazing, rain visor, twin headlamps, coupler and pilot.
    box(0, 2.97f, -.056f, 3.31f, 1.35f, .15f, iron);
    for (float a : {-1.f, 1.f}) {
        box(a * .78f, 2.91f, -.14f, 1.39f, .98f, .05f, 0x40646a, .15f);
        box(a * .78f, 3.34f, -.18f, 1.35f, .08f, .05f, cream, .79f);
        s.rod(p(.42f * a, 2.43f, -.196f), p(1.09f * a, 3.09f, -.196f), .03f, iron);
        axle(a * 1.22f, 1.78f, 0, .22f, .32f, iron);
        axle(a * 1.22f, 1.78f, -.2f, .07f, .26f, gold);
        axle(a * 1.22f, 1.78f, -.26f, .04f, .205f, 0xffe3a3, 1);
        box(a * 1.36f, .94f, -.19f, .67f, .26f, .44f, steel);
        box(a * 1.36f, .96f, -.42f, .54f, .16f, .04f, iron);
        box(a * 1.53f, 3.85f, -.05f, .18f, .11f, .15f, red, .94f);
    }
    box(0, 3.69f, -.14f, 3.5f, .082f, .36f, enamel);
    box(0, 3.91f, -.056f, 1.88f, .38f, .14f, iron);
    for (int i = -6; i <= 6; ++i)
        box(i * .12f, 3.91f, -.14f, .066f, .16f, .03f, amber, .86f);
    for (int i = 0; i < 5; ++i)
        box(0, 1.33f + i * .12f, -.057f, 1.3f, .054f, .08f, iron);
    box(0, .71f, -.16f, 2.92f, .39f, .36f, enamel);
    for (int j = -4; j <= 4; ++j)
        box(j * .28f, .66f, -.35f, .15f, .1f, .035f, gold, .18f);
    for (float a : {-1.f, 1.f}) {
        for (int j = 0; j < 3; j++)
            axle(a * .88f, 1.43f + j * .27f, 0, .07f, .046f, gold, .34f);
        s.rod(p(a * 1.72f, 1.28f, -.073f), p(a * 1.72f, 2.54f, -.073f), .029f, cream);
        for (float y : {1.28f, 2.54f})
            axle(a * 1.72f, y, 0, .082f, .047f, gold);
    }
    axle(0, .86f, -.2f, .43f, .145f, iron);
    box(0, .86f, -.61f, .61f, .28f, .16f, steel);
}

void core(Scene &s, float t) {
    const V axis{13.5f, 6, 34};
    const V up{0, 1, 0};
    s.rod(axis - up * 41, axis + up * 32, 5.2f, iron);
    for (int level = -2; level <= 1; ++level) {
        V c = axis + up * (level * 11.f);
        s.rod(c - up * 2.85f, c + up * 2.85f, 5.61f, 0x17757a, .44f);
        for (float sign : {-1.f, 1.f}) {
            V rim = c + up * (sign * 3.4f);
            s.rod(rim - up * .83f, rim + up * .83f, 7, iron);
            ring(s, rim, 7, .28f, steel);
            ring(s, rim - up * (sign * .59f), 7, .083f, cyan, 1);
            ring(s, rim + up * (sign * .72f), 7, .1f, gold, .36f);
        }
        for (float height : {-1.96f, 0.f, 1.96f})
            ring(s, c + up * height, 5.98f, .057f, white, .78f);
        for (int j = 0; j < 60; ++j) {
            float a = pi * j / 30 + t * (level % 2 ? .072f : -.09f);
            V r{sinf(a), 0, cosf(a)}, side = cross(up, r);
            V q = c + r * 5.74f;
            s.add(Cube, q, side * .3f, up * 5.36f, r * .37f, cyan, .88f);
            if (j % 3 == 0) {
                s.add(Cube, c + r * 6.25f, side * .64f, up * 5.6f, r * .76f, steel);
                for (float sign : {-1.f, 1.f}) {
                    V cap = c + r * 6.3f + up * (sign * 2.35f);
                    s.add(Cube, cap, side * .95f, up * .54f, r * 1.2f, gold);
                    s.add(Cube, cap + r * .62f, side * .45f, up * .14f, r * .12f, amber, 1);
                }
            }
        }
        for (int j = 0; j < 32; ++j) {
            float a = pi * j / 16;
            V r{sinf(a), 0, cosf(a)};
            s.rod(c + r * 5.57f + up * 4.13f, c + r * 5.57f + up * 6.87f, .29f, steel);
            if (!(j % 4))
                s.ball(c + r * 7.31f + up * 3.4f, {.21f, .21f, .21f}, red, 1);
        }
    }
}
} // namespace

void terminal(Renderer &, const Title &, const Camera &);
void lettering(Renderer &, const Title &);
void Title::draw(Renderer &r, const wchar_t *file) const {
    r.resize();
    Scene &s = r.scene;
    s.clear();
    Camera cam;
    // Preserve the full train on narrower windows.
    cam.fov = 2 * atanf(360.f / 672 * std::max(1.f, r.sy / r.sx)) * 180 / pi;
    cam.eye = {.45f * sinf(time * .27f), .17f * sinf(time * .36f), .9f * sinf(time * .21f)};
    s.box({0, 0, 76}, {195, 94, .5f}, white, 0, 4);
    core(s, time);
    express(s, time);
    for (float x : {-21.f, 42.f}) {
        for (int i = 0; i < 5; ++i) {
            float z = 20 + i * 10.f;
            float center = x + 3 * cosf(4.f * i);
            s.box({center, 0, z}, {8, 72, 9.8f}, coal);
            for (int k = 0; k < 6; k++) {
                float panelZ = z - 4 + k * 1.57f;
                float edge = center + (x > 0 ? -4.f : 4.f);
                s.box({edge, 0, panelZ}, {.6f, 72, .24f}, steel);
                for (int j = -11; j < 12; ++j)
                    s.box({edge, j * 2.35f, panelZ + .71f}, {.14f, .82f, 1.03f},
                          (k * 7 + j * 13 + i) % 5 ? iron : cream, (k * 7 + j * 13 + i) % 5 ? 0 : .48f);
            }
        }
    }
    for (int i = 0; i < 3; ++i) {
        float y = -11 - i * 5.f, z = 19 + i * 6.f;
        s.box({0, y, z}, {78, .58f, 2.7f}, steel);
        for (int j = 0; j < 28; ++j) {
            float x = fmodf(j * 2.71f + time * (2 + i), 76) - 38;
            s.box({x, y + .83f, z}, {2.58f, 1.18f, 2.35f}, enamel);
            s.box({x, y + 1, z - 1.19f}, {2.12f, .4f, .05f}, white, .57f);
        }
    }
    terminal(r, *this, cam);
    r.renderScene(cam, {0, 0, 10}, 4.25f, time, [&] { lettering(r, *this); }, file);
}
} // namespace dot
