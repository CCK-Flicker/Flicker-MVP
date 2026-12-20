#include "Room.h"
namespace dot::stage1 {
namespace {
constexpr int dark = 0x18232e, trim = 0x405360, alloy = 0x889da2, ivory = 0xdbe1d7, mint = 0x52f2dc,
              orange = 0xff9650, brass = 0xd19a57, enamel = 0x286064, coal = 0x101b21;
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
void shell(Scene &s, float light) {
    s.box({0, -.13f, 0}, {8, .2f, 6}, dark);
    s.box({0, 3.28f, 0}, {8, .2f, 6}, trim);
    for (int i = -4; i < 4; ++i)
        for (int k = -3; k < 3; ++k)
            s.box({i + .5f, -.046f, k + .5f}, {.994f, .092f, .994f}, 0x526470);
    for (float sign : {-1.f, 1.f}) {
        for (int i = -4; i < 4; ++i) {
            float x = i + .5f;
            s.box({x, 1.6f, sign * 3.08f}, {.991f, 3.2f, .16f}, 0xabb4ad);
            s.box({x, .64f, sign * 2.98f}, {.991f, 1.24f, .06f}, enamel);
            for (float dx : {-.43f, .43f})
                for (float y : {1.48f, 2.59f})
                    bolt(s, {x + dx, y, sign * 2.988f});
        }
        s.box({0, 1.26f, sign * 2.944f}, {8, .065f, .071f}, trim, 0, 11);
        s.box({0, 1.36f, sign * 2.989f}, {8, .032f, .024f}, enamel);
        s.box({0, .23f, sign * 2.934f}, {8, .024f, .035f}, 0x81cdda, .18f + light * .45f);
        for (float y : {2.69f, 2.805f})
            conduit(s, {-3.88f, y, sign * 2.87f}, {3.88f, y, sign * 2.87f}, .046f, alloy);
        for (float y : {.09f, 2.94f})
            s.box({0, y, sign * 2.96f}, {8, .16f, .1f}, dark);
        for (int i = -3; i < 3; ++i) {
            if (sign > 0 && (i == -1 || i == 0))
                continue;
            s.box({sign * 4.08f, 1.6f, i + .5f}, {.16f, 3.2f, .991f}, 0x718793);
            s.box({sign * 3.98f, .64f, i + .5f}, {.06f, 1.24f, .991f}, enamel);
            s.box({sign * 3.944f, 1.26f, i + .5f}, {.071f, .065f, 1}, trim);
            s.box({sign * 3.989f, 1.36f, i + .5f}, {.024f, .032f, 1}, enamel);
        }
        for (float z : {-1.45f, 1.45f}) {
            s.box({sign * 1.85f, 3.14f, z}, {.68f, .12f, 2.65f}, dark);
            for (float x : {-.14f, .14f})
                s.box({sign * 1.85f + x, 3.07f, z}, {.2f, .035f, 2.47f}, 0xc8f4ff, light);
        }
        s.box({sign * 3.93f, 1.6f, -2.9f}, {.18f, 3.2f, .18f}, trim);
        s.box({sign * 3.93f, 1.6f, 2.9f}, {.18f, 3.2f, .18f}, trim);
        // Recessed filters in the return wall, and a guide to the exit.
        float x = sign * 2.34f;
        s.box({x, 1.98f, -2.93f}, {1.67f, .93f, .14f}, trim);
        s.box({x, 1.98f, -2.85f}, {1.56f, .83f, .04f}, coal);
        for (int j = 0; j < 10; j++)
            s.box({x, 1.633f + j * .078f, -2.81f}, {1.5f, .036f, .075f}, alloy, 0, 11);
        s.box({1.97f, .002f, sign * .8f}, {4.04f, .004f, .042f}, brass);
        for (int j = 0; j < 6; j++)
            s.box({.28f + j * .63f, .003f, sign * .89f}, {.35f, .006f, .024f}, ivory);
    }
    for (int i = 0; i < 3; ++i)
        for (float sign : {-1.f, 1.f})
            s.rod({2.66f + i * .3f, .002f, sign * .26f}, {2.84f + i * .3f, .002f, 0}, .021f, brass);
}
// The live needle tracks the repair, including a brief overshoot at power-on.
void meter(Scene &s, float power, float elapsed) {
    V c{-2.35f, 1.692f, 2.445f};
    s.rod(c, c + V{0, 0, .063f}, .151f, brass);
    s.rod(c, c - V{0, 0, .01f}, .138f, dark);
    c.z -= .015f;
    s.rod(c, c + V{0, 0, .008f}, .122f, 0xffedb7, .19f);
    for (int i = -5; i <= 5; ++i) {
        V dir{sinf(i * .28f), cosf(i * .28f), 0};
        s.rod(c + dir * (i % 2 ? .087f : .078f), c + dir * .11f, .004f, i > 3 ? 0xba3e27 : dark);
    }
    float a = -1.19f + 2.18f * power;
    if (power == 1)
        a += .32f * expf(-5 * elapsed) * sinf(29 * elapsed);
    c.z -= .009f;
    s.rod(c, c + V{sinf(a), cosf(a), 0} * .102f, .006f, 0xdf3021);
    s.rod(c, c - V{0, 0, .014f}, .019f, dark);
}
void powerBox(Scene &s, const Room &m, float t) {
    for (float x : {-2.74f, -2.62f})
        conduit(s, {x, 1.88f, 2.78f}, {x, 2.71f, 2.78f}, .043f, trim);
    for (float x : {-2.7f, -2.0f})
        conduit(s, {x, .74f, 2.72f}, {x, 1.07f, 2.72f}, .034f, brass);
    s.box({-2.35f, 1.46f, 2.75f}, {1.23f, .94f, .46f}, enamel, 0, 11);
    s.box({-2.35f, 1.46f, 2.51f}, {1.155f, .855f, .041f}, 0x314550, 0, 11);
    s.box({-2.35f, 1.313f, 2.486f}, {.91f, .43f, .022f}, dark);
    meter(s, t, m.since);
    for (float side : {-1.f, 1.f}) {
        float x = -2.35f + side * .525f;
        for (float y : {1.085f, 1.834f})
            bolt(s, {x, y, 2.488f});
        for (int i = 0; i < 6; i++)
            s.box({-2.35f + side * (.21f + i * .04f), 1.776f, 2.487f}, {.018f, .1f, .017f}, coal);
    }
    for (int i = 0; i < 5; i++) {
        bool on = t * 5 > i;
        s.box({-2.53f + i * .09f, 1.078f, 2.477f}, {.073f, .019f, .03f},
              on ? mint : i ? trim : orange, on ? .95f : i ? 0 : .78f);
    }
}
void bench(Scene &s, const Room &m) {
    float t = m.progress(S1_Wire);
    s.box({-1.87f, .33f, 2.52f}, {3.14f, .66f, .93f}, trim);
    s.box({-1.87f, .69f, 2.47f}, {3.27f, .09f, 1.06f}, alloy, 0, 11);
    s.box({-1.87f, .68f, 1.936f}, {3.18f, .029f, .018f}, brass);
    s.box({-1.87f, .39f, 2.043f}, {3, .4f, .05f}, dark);
    for (int i = 0; i < 38; i++)
        s.box({-3.24f + i * .074f, .39f, 2.015f}, {.037f, .36f, .025f}, trim);
    s.box({-1.65f, 2.46f, 2.54f}, {1.04f, .16f, .92f}, enamel, 0, 11);
    s.box({-1.65f, 2.38f, 2.54f}, {1.02f, .032f, .93f}, brass);
    for (float x : {-2.08f, -1.22f}) {
        s.rod({x, 2.51f, 2.16f}, {x, 3.2f, 2.16f}, .018f, trim);
        s.box({x, 2.345f, 2.16f}, {.087f, .143f, .16f}, dark);
        bolt(s, {x, 2.45f, 2.075f});
    }
    s.rod({-2.05f, 2.337f, 2.16f}, {-1.25f, 2.337f, 2.16f}, .046f, 0xffcb79, .98f);
    powerBox(s, m, t);
    // A single broken cable bows down on either side of the gap.
    for (float sign : {-1.f, 1.f}) {
        float x = -2.35f + sign * .53f;
        s.box({x, 1.54f, 2.43f}, {.14f, .34f, .18f}, alloy);
        s.rod({x, 1.54f, 2.41f}, {x - sign * .14f, 1.54f, 2.41f}, .1f, 0x1d2933);
        for (int i = 0; i < 3; i++) {
            V p{x - sign * (.075f + i * .03f), 1.54f, 2.41f};
            s.rod(p, p - V{sign * .017f, 0, 0}, .103f - .008f * i, i == 2 ? brass : trim);
        }
        s.tag = m.state == Wake ? 1.f : 0;
        V prev{x - sign * .12f, 1.54f, 2.41f};
        for (int i = 1; i <= 12; i++) {
            float u = i / 12.f;
            V p = {x - sign * u * (.395f + .137f * t),
                   1.54f - .088f * sinf(u * pi / 2) - (.27f - sign * .08f) * (1 - t) * u * u,
                   2.41f - .03f * u};
            s.rod(prev, p, .049f, 0xf4b244, .1f);
            s.ball(p, {.098f, .098f, .098f}, 0xf4b244, .1f);
            prev = p;
        }
        if (t < 1)
            for (float k : {-.032f, 0.f, .032f})
                s.rod(prev, prev + V{-.059f * sign, -.115f + k, k} * (1 - t), .012f, 0xf88434, .45f);
        s.tag = 0;
    }
    // Enamel plate on the unlit end of the worktop.
    s.rod({-3.2f, .736f, 2.27f}, {-3.2f, .75f, 2.27f}, .222f, enamel);
    s.rod({-3.2f, .75f, 2.27f}, {-3.2f, .757f, 2.27f}, .205f, ivory);
    s.ball({-3.2f, .803f, 2.27f}, {.32f, .145f, .22f}, 0x996f46);
    for (int i = 0; i < 3; ++i)
        s.ball({-3.26f + .05f * i, .857f, 2.235f}, {.068f, .039f, .073f}, 0x596442);
    V root = {-.95f, 1.04f, 2.37f};
    s.rod(root - V{0, .305f, 0}, root - V{0, .274f, 0}, .269f, 0x8b432c);
    s.tag = m.state <= Pair1Completed ? 2.f : 0;
    for (int i = 0; i < 14; i++) {
        V p = root - V{0, .28f - .02f * i, 0};
        s.rod(p, p + V{0, .021f, 0}, .195f + .0045f * i, i == 5 || i == 7 ? 0xffbf75 : 0xd57648);
    }
    s.rod(root - V{0, .059f, 0}, root, .277f, 0xf69960);
    s.rod(root, root + V{0, .014f, 0}, .234f, 0x422c25);
    for (int i = 0; i < 19; i++) {
        float r = .07f + .025f * (i % 6);
        s.ball(root + V{r * cosf(i * 2.4f), .014f, r * sinf(i * 2.4f)}, {.032f, .023f, .03f},
               i % 3 ? 0x785238 : 0xac8251);
    }
    float h = .58f + .33f * t;
    auto stem = [&](float u) {
        return root + V{.041f * sinf(7 * u), h * u, .036f * u};
    };
    for (int i = 0; i < 9; i++)
        s.rod(stem(i / 9.f), stem((i + 1) / 9.f), .021f - i * .0014f, 0x75a544);
    for (int i = 0; i < 8; i++) {
        float sign = i % 2 ? 1.f : -1.f;
        V p = stem(.18f + i * .115f);
        float size = (.31f + .055f * t) * (i > 5 ? .72f : 1);
        V dir{sign * size, .1f + .066f * sinf(i * 3.73f), .15f * cosf(i * 2.f)};
        s.rod(p, p + dir * .73f, .009f, 0x8fc447);
        for (int j : {-1, 0, 1}) {
            V leaf = dir * (j ? .46f : .67f) + V{0, j ? -.08f : -.038f, j * .102f};
            V base = p + dir * (j ? .39f : .58f);
            s.add(Sphere, base + leaf * .5f, leaf, {0, .042f, -.035f}, {0, .056f, .123f},
                  j ? 0x479541 : 0x7abf3d, .075f);
            s.rod(base, base + leaf * .82f + V{0, .018f, -.014f}, .003f, 0xa2cb56);
        }
    }
    if (m.state <= Pair1Completed)
        for (int i = 0; i < 3; i++) {
            V p = root + V{(i - 1) * .167f, h * (i == 1 ? .36f : .61f), -.185f};
            float d = .112f + .105f * t;
            s.rod(stem(.84f), p, .009f, 0x8fc447);
            int color = ((105 + int(144 * t)) << 16) | ((172 - int(122 * t)) << 8) | 29;
            s.ball(p, {d, .91f * d, d}, color, .19f);
            for (int k = 0; k < 5; k++) {
                float a = 2 * pi * k / 5;
                V leaf{cosf(a) * d * .31f, -.11f * d, sinf(a) * d * .31f};
                s.add(Sphere, p + V{0, d * .48f, 0} + leaf * .5f, leaf, {0, .023f, 0},
                      {-sinf(a) * .026f, 0, cosf(a) * .026f}, 0x498235);
            }
        }
    s.tag = 0;
}
// Model the same desktop, marked drawer and legs at full size and in the photograph.
void desk(Scene &s, V origin, float scale, float slide, float highlight) {
    auto part = [&](V p, V d, int color) {
        if (scale < 1) {
            p.z = (p.z - 3) * .04f;
            d.z *= .04f;
        }
        s.box(origin + p * scale, d * scale, color);
    };
    for (float x : {.34f, 2.74f})
        part({x, .535f, 2.5f}, {.13f, 1.07f, .92f}, trim);
    part({1.54f, 1.07f, 2.5f}, {2.62f, .1f, 1}, ivory);
    part({2.08f, .62f, 2.47f - slide}, {1.32f, .07f, .93f}, dark);
    for (float x : {1.46f, 2.7f})
        part({x, .76f, 2.47f - slide}, {.055f, .3f, .93f}, alloy);
    s.tag = highlight;
    part({2.08f, .81f, 2.03f - slide}, {1.33f, .39f, .08f}, 0x54707b);
    for (float x : {1.744f, 2.115f})
        part({x, .84f, 1.955f - slide}, {.063f, .081f, .09f}, dark);
    part({1.93f, .84f, 1.91f - slide}, {.43f, .046f, .04f}, brass);
    for (float x : {1.57f, 1.65f})
        part({x, .81f, 1.984f - slide}, {.05f, .35f, .02f}, 0xffb646);
    s.tag = 0;
}
void stationery(Scene &s) {
    // Papers, cloth-bound ledgers and pencil cup, clear of the photo and latch.
    for (int i = 0; i < 3; ++i) {
        float yaw = .12f * (i - 1);
        V u{cosf(yaw), 0, sinf(yaw)}, v{-sinf(yaw), 0, cosf(yaw)};
        V p{2.361f, 1.168f + i * .09f, 2.64f};
        int col = i == 0 ? enamel : i == 1 ? 0x884737 : trim;
        s.add(Cube, p, u * .52f, {0, .083f, 0}, v * .413f, col);
        s.add(Cube, p + u * .015f, u * .506f, {0, .056f, 0}, v * .39f, 0xdbd0b2);
        for (float x : {-.18f, -.147f, .18f})
            s.add(Cube, p + u * x - v * .208f, u * .014f, {0, .079f, 0}, v * .009f, brass);
    }
    V cup{1.872f, 1.122f, 2.68f};
    s.rod(cup, cup + V{0, .21f, 0}, .103f, enamel);
    s.rod(cup + V{0, .2f, 0}, cup + V{0, .216f, 0}, .106f, brass);
    s.rod(cup + V{0, .216f, 0}, cup + V{0, .218f, 0}, .093f, coal);
    for (int i = -2; i <= 2; i++) {
        V p = cup + V{.027f * i, .18f, .04f * sinf(i * 4.f)};
        V dir{.035f * i, .218f - .043f * cosf(i * 4.f), p.z - cup.z};
        s.rod(p, p + dir, .012f, i % 2 ? brass : 0xc25432);
        s.rod(p + dir, p + dir * 1.11f, .008f, ivory);
    }
    for (int i = 0; i < 3; ++i)
        s.add(Cube, {1.821f, 1.125f + .005f * i, 2.279f}, {.467f, 0, i * .036f}, {0, .005f, 0},
              {-.021f * i, 0, .31f}, i == 2 ? 0xd7ceb3 : 0xac9676);
    for (int i = 0; i < 6; ++i)
        s.box({1.807f, 1.141f, 2.194f + i * .029f}, {.314f, .003f, .006f}, trim);
    s.rod({1.95f, 1.151f, 2.13f}, {2.072f, 1.151f, 2.412f}, .011f, dark);
}
void workstation(Scene &s, const Room &m) {
    float t = m.progress(S1_Frame), slide = .69f * ease(float(m.drawer) / Room::slide);
    desk(s, {}, 1, slide, m.state == Pair2Completed ? 1.f : 0);
    stationery(s);
    s.box({1.54f, 1.061f, 1.996f}, {2.59f, .029f, .018f}, brass);
    s.box({2.086f, .607f, 2.018f}, {1.31f, .032f, .056f}, dark);
    s.box({1.51f, .999f + .048f * t, 1.997f}, {.102f, .09f, .05f}, alloy, 0, 11);
    s.box({1.51f, 1.014f + .048f * t, 1.969f}, {.064f, .016f, .01f}, t < 1 ? orange : trim, .7f * (1 - t));
    s.tag = m.state == TomatoConsumed ? 2.f : 0;
    s.box({2.43f, .825f, 1.95f - slide}, {.39f, .245f, .06f}, dark);
    s.box({2.43f, .739f, 1.91f - slide}, {.32f, .023f, .02f}, t < 1 ? 0xf69933 : trim, t < 1 ? .6f : 0);
    s.tag = 0;
    s.box({.9f, 1.145f, 2.46f}, {.72f, .05f, .35f}, dark);
    s.tag = m.state == TomatoConsumed ? 1.f : 0;
    s.box({.9f, 1.49f, 2.46f}, {.954f, .706f, .095f}, 0x784328, 0, 1);
    s.box({.9f, 1.49f, 2.409f}, {.902f, .648f, .02f}, brass);
    s.box({.9f, 1.49f, 2.398f}, {.884f, .63f, .012f}, ivory);
    s.box({.9f, 1.53f, 2.39f}, {.835f, .47f, .012f}, 0x91a5ae);
    s.tag = 0;
    if (t > .5f)
        desk(s, {.47f, 1.38f, 2.382f}, .28f, 0, 0);
    if (t < 1) {
        if (t > .5f) {
            s.pass = Shell;
            s.alpha = (1 - t) * .68f;
        }
        s.box({.9f, 1.53f, 2.378f}, {.82f, .46f, .01f}, 0xb2b5ac);
        s.pass = Opaque;
        s.alpha = 1;
        V p = {.83f, 1.53f, 2.366f};
        for (int i = 0; i < 8; ++i) {
            float a = i * pi / 4 + .17f * cosf(i * 5.f);
            V v{cosf(a) * .329f, sinf(a) * .217f, 0};
            V mid = p + (v * (.52f + .2f * sinf(i * 2.f)) + V{.018f, -.027f, 0}) * (1 - t);
            V end = p + v * (1 - t);
            s.rod(p, mid, .005f, dark);
            s.rod(mid, end, .003f, dark);
            s.rod(mid, mid + V{v.x - v.y, v.x + v.y, 0} * (.182f * (1 - t)), .002f, trim);
            s.rod(mid + V{.004f, .003f, 0}, end, .002f, ivory, .35f);
        }
    }
    if (m.state < DrawerOpened || m.state >= CardCollected)
        return;
    s.box({2.08f, .78f, 1.67f}, {.98f, .25f, .55f}, trim);
    float gap = .089f * (1 - m.progress(S1_EmployeeCard));
    s.tag = 1;
    for (float sign : {-1.f, 1.f}) {
        V p = {2.08f + sign * (.138f + gap), .93f, 1.67f + sign * gap * .66f};
        s.box(p, {.276f, .043f, .36f}, ivory);
        s.box(p + V{0, .023f, .13f}, {.276f, .006f, .057f}, 0x297589);
        if (sign < 0) {
            s.ball(p + V{0, .03f, .02f}, {.113f, .015f, .114f}, trim);
            s.ball(p + V{0, .03f, -.079f}, {.18f, .015f, .09f}, trim);
        } else
            for (int i = 0; i < 4; i++)
                s.box(p + V{0, .027f, .044f - i * .046f}, {.19f, .008f, .018f}, trim);
    }
    s.tag = 0;
}

void exitDoor(Scene &s, const Room &m) {
    float open = ease(float(m.door) / Room::opening);
    bool tagged = m.state >= CardTagged;
    s.box({4.05f, 2.91f, 0}, {.3f, .58f, 2.22f}, trim);
    s.box({5.3f, -.06f, 0}, {2.6f, .12f, 2}, alloy);
    s.box({5.3f, 2.67f, 0}, {2.6f, .12f, 2}, alloy);
    s.box({6.5f, 1.3f, 0}, {.1f, 2.65f, 2}, enamel);
    s.box({6.39f, 1.3f, 0}, {.12f, 2.65f, 1.32f}, trim);
    s.box({6.28f, 1.34f, 0}, {.1f, 2.56f, 1.06f}, 0x98cacf, .56f);
    s.box({6.219f, 1.3f, 0}, {.03f, 2.62f, .02f}, dark);
    for (int i = 0; i < 3; i++) {
        float x = 4.34f + i * .82f;
        s.box({x, 2.56f, 0}, {.2f, .11f, 2}, trim, 0, 11);
        s.box({x, 2.496f, 0}, {.11f, .023f, 1.33f}, 0xffdb97, .94f);
        s.box({x, .005f, 0}, {.024f, .01f, 2}, trim);
        for (float side : {-1.f, 1.f})
            s.box({x, 1.26f, side * .955f}, {.177f, 2.51f, .09f}, trim, 0, 11);
    }
    for (float side : {-1.f, 1.f}) {
        s.box({5.34f, 1.31f, side * 1.07f}, {2.58f, 2.62f, .14f}, alloy);
        s.box({5.22f, .53f, side * .955f}, {2.54f, 1.06f, .099f}, enamel);
        s.box({5.22f, 1.07f, side * .882f}, {2.54f, .041f, .038f}, mint, .81f);
        s.box({5.18f, .005f, side * .8f}, {2.52f, .013f, .043f}, brass);
        s.box({5.18f, .13f, side * .89f}, {2.52f, .045f, .045f}, 0xb2dfea, .86f);
        s.box({6.19f, 1.36f, side * .604f}, {.052f, 2.44f, .065f}, mint, .9f);
        s.box({3.96f, 1.32f, side * 1.043f}, {.26f, 2.64f, .12f}, dark);
        float z = side * (.5f + open * 1.04f);
        s.box({4.065f, 1.31f, z}, {.11f, 2.64f, 1.005f}, trim);
        s.box({3.999f, 1.34f, z}, {.026f, 2.34f, .78f}, alloy, 0, 11);
        s.box({3.98f, 1.34f, z - side * .37f}, {.024f, 2.34f, .032f}, tagged ? mint : dark,
              tagged ? .9f : 0);
        s.box({3.975f, 1.86f, z}, {.027f, .58f, .45f}, dark);
        s.box({3.954f, 1.86f, z}, {.02f, .51f, .38f}, 0x356275, .17f);
        for (int j = 0; j < 5; ++j)
            s.box({3.968f, .32f + .052f * j, z}, {.037f, .026f, .38f}, trim);
        s.box({3.97f, 1.29f, z}, {.039f, .063f, .68f}, brass);
    }
    s.box({3.87f, 2.66f, 0}, {.07f, .057f, 1.93f}, tagged ? mint : alloy, tagged ? 1.f : 0);
    V lock = items[S1_DoorIce].hit.c;
    float ice = 1 - m.progress(S1_DoorIce);
    conduit(s, {3.84f, 1.61f, 1.49f}, {3.84f, 2.78f, 1.49f}, .068f, alloy);
    conduit(s, {3.84f, 2.78f, 1.49f}, {3.84f, 2.78f, 2.89f}, .068f, alloy);
    s.ball({3.84f, 2.78f, 1.49f}, {.158f, .158f, .158f}, trim);
    for (int i = -1; i <= 1; i++)
        s.box({3.986f, 2.f + i * .042f, 1.49f + i * .109f}, {.031f, .87f - i * .2f, .065f}, trim);
    s.tag = m.state == CardCollected ? 1.f : 0;
    s.box(lock + V{.11f, 0, 0}, {.17f, .63f, .42f}, dark);
    s.box(lock + V{.017f, .204f, 0}, {.02f, .051f, .31f}, tagged ? mint : orange, ice == 0 ? .75f : 0);
    s.box(lock + V{.015f, -.03f, 0}, {.03f, .18f, .28f}, alloy);
    s.box(lock + V{-.004f, -.005f, 0}, {.012f, .034f, .28f}, dark);
    s.tag = m.state == DrawerOpened ? 2.f : 0;
    if (ice > 0) {
        s.box(lock - V{.053f, 0, 0}, {.134f, .76f * ice, .55f * ice}, 0x4189aa, .1f, 12);
        for (int i = 0; i < 9; i++) {
            float y = .28f * cosf(i * 2.f), z = .23f * sinf(i * 2.f), h = .28f + .13f * cosf(i * 7.f);
            V p = lock + V{-.107f - .019f * sinf(i * 3.2f + 1), y * ice, z * ice};
            s.add(Cube, p, {.087f * ice, 0, 0}, {0, h * ice, .073f * ice}, {0, -.033f * ice, .15f * ice},
                  i % 2 ? 0xb8e6f5 : 0x4192b8, .11f, 12);
        }
        for (int i = -3; i <= 3; i++) {
            V p = lock + V{-.128f, -.3f * ice, i * .069f * ice};
            float length = (.20f + .088f * cosf(i * 2.6f + 1)) * ice;
            for (int j = 0; j < 6; j++) {
                V next = p - V{0, length / 6, 0};
                s.rod(p, next, .005f * (6 - j) * ice, 0xbcf2ff, .28f);
                p = next;
            }
            float fall = fmodf(m.time * 1.24f + .383f * (i + 3), 1.f);
            if (fall < .68f)
                s.ball(p - V{0, 1.5f * fall * fall, 0}, V{.019f, .036f, .019f} * ice, 0xc0edff, .46f);
        }
    }
    s.tag = 0;
}
} // namespace
void Room::draw(Renderer &r, const wchar_t *file) const {
    auto &s = r.scene;
    for (auto &pass : s.data)
        for (auto &list : pass)
            list.clear();
    s.labels.clear();
    s.cellLights = {};
    float light = state == Wake ? 0.f : 1.f;
    if (state == Pair1Completed && since < .48f)
        light = since < .09f || (since > .21f && since < .39f) ? 1.f : .12f;
    shell(s, light);
    bench(s, *this);
    workstation(s, *this);
    exitDoor(s, *this);
    Camera camera = view;
    if (photo) {
        camera.eye = {.9f, 1.49f, 1.45f};
        camera.pitch = camera.yaw = 0;
        camera.fov = 54;
    }
    r.renderScene(camera, {0, 1, 0}, 8 + light, time, [&] { overlay(r); }, file);
}
} // namespace dot::stage1
