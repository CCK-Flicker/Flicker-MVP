#include "Map.h"
namespace dot {
static void reactor(Scene &s, V c, float t) {
    s.rod(c - V{0, 56, 0}, c + V{0, 61, 0}, 14, 0x273134);
    for (int j = -1; j <= 1; j++) {
        V p = c + V{0, j * 15.f, 0};
        s.rod(p - V{0, 2.22f, 0}, p + V{0, 2.22f, 0}, 16.37f, coal);
        for (float d : {-2.33f, 2.33f}) {
            ring(s, p + V{0, d, 0}, 16.45f, .31f, steel);
            ring(s, p + V{0, d * .8f, 0}, 16.41f, .076f, white, .88f);
        }
        for (int k = 0; k < 72; k++) {
            float a = k * pi / 36 + t * (j ? .094f : -.113f);
            V r{16.49f * sinf(a), 0, 16.49f * cosf(a)};
            s.rod(p + r - V{0, 1.82f, 0}, p + r + V{.57f * cosf(a), 1.82f, -.57f * sinf(a)}, .34f,
                  steel);
            if (!(k % 9))
                s.ball(p + r * 1.048f, {.25f, .25f, .25f}, red, 1);
        }
    }
}
// Integral of the ramp up, cruise and brake phases, in seconds at cruising speed.
float Map::travel(float t) const {
    constexpr float ramp = 2.4f;
    auto start = [](float u) {
        u = std::max(0.f, u);
        return u < ramp ? u * u / (2 * ramp) : u - ramp * .5f;
    };
    return start(t - .9f) - start(t - (rideEnd() - 1.3f - ramp));
}

static void cabin(Scene &s, V c, float open, bool local) {
    auto box = [&](float x, float y, float z, V d, int col, float e = 0) {
        s.box(c + V{x, y, z}, d, col, e);
    };
    int stripe = local ? 0x56b3ad : 0xe89a40;
    box(0, -.12f, 0, {3.64f, .24f, 5.42f}, coal);
    box(0, 3.16f, 0, {3.64f, .25f, 5.42f}, green);
    box(0, 2.83f, -2.6f, {3.65f, .78f, .22f}, green);
    box(0, 2.78f, -2.74f, {2.93f, .5f, .12f}, coal);
    box(0, 2.52f, -2.81f, {2.92f, .038f, .03f}, stripe, .62f);
    box(0, .38f, 2.58f, {3.6f, .78f, .2f}, green);
    box(0, 2.93f, 2.58f, {3.6f, .4f, .2f}, green);
    box(0, .78f, 2.45f, {3.56f, .07f, .34f}, coal);
    for (int i = 0; i < 14; ++i)
        box(0, .002f, -2.54f + i * .386f, {3.44f, .008f, .016f}, steel);
    for (float a : {-1.f, 1.f}) {
        box(1.34f * a, 1.23f, -2.59f, {.94f, 2.46f, .22f}, green);
        box(1.34f * a, 1.35f, -2.71f, {.85f, .13f, .042f}, stripe, .42f);
        box(1.49f * a, 2.76f, -2.75f, {.14f, .14f, .18f}, open > 0 ? cyan : amber, 1);
        float x = a * (.44f + .88f * open);
        box(x, 1.21f, -2.56f, {.874f, 2.43f, .1f}, 0x67746d);
        box(x, 1.68f, -2.56f, {.61f, .94f, .13f}, coal);
        box(x, 1.68f, -2.56f, {.53f, .86f, .14f}, 0x375657, .18f);
        box(x - a * .39f, 1.2f, -2.56f, {.032f, 2.38f, .15f}, stripe, .45f);
        for (int i = 0; i < 5; ++i)
            box(x, .24f + .052f * i, -2.56f, {.51f, .024f, .14f}, coal);
        box(1.76f * a, .34f, 0, {.17f, .72f, 5.4f}, green);
        box(1.76f * a, 2.91f, 0, {.17f, .41f, 5.4f}, green);
        box(1.4f * a, .43f, -.68f, {.63f, .17f, 2.87f}, coal);
        for (int i = 0; i < 3; ++i) {
            float z = -1.61f + .94f * i;
            box(1.37f * a, .56f, z, {.59f, .11f, .91f}, 0x6f5035);
            box(1.62f * a, .81f, z, {.1f, .48f, .91f}, 0x6f5035);
        }
        for (float z : {-2.51f, 1.21f, 2.56f})
            box(1.74f * a, 1.56f, z, {.19f, 3.1f, .13f}, coal);
        for (float z : {-2.18f, .94f})
            s.rod(c + V{1.08f * a, 0, z}, c + V{1.08f * a, 3.12f, z}, .041f, rust);
        box(.87f * a, 3.01f, 0, {.32f, .08f, 4.77f}, coal);
        box(.87f * a, 2.96f, 0, {.17f, .028f, 4.58f}, white, .93f);
        box(1.38f * a, .017f, 2.32f, {.76f, .018f, .09f}, stripe, .41f);
        box(1.61f * a, 1.03f, 0, {.06f, .06f, 5.16f}, steel);
    }
    s.rod(c + V{-1.7f, .98f, 2.25f}, c + V{1.7f, .98f, 2.25f}, .036f, steel);
}
// Kept in both coordinate systems while the camera crosses the threshold.
static void departureGate(Scene &s, V cabinCenter, float t) {
    V p = cabinCenter + V{0, 1.62f + 5.4f * ease((t - .16f) / .89f), 5.8f};
    s.box(p, {5.6f, 5, .18f}, green);
    for (int i = -6; i <= 6; ++i)
        s.box(p + V{0, i * .39f, -.1f}, {5.6f, .046f, .05f}, coal);
    s.box(p - V{0, 0, .14f}, {3.52f, .75f, .1f}, coal);
    for (float a : {-1.f, 1.f})
        s.box(p + V{a * 1.46f, 0, -.22f}, {.34f, .086f, .05f}, t < .15f ? amber : cyan, .94f);
    s.label(p - V{0, 0, .24f}, L"A T L A S    /    037", white, .26f);
}
void Map::platform(Scene &s) {
    V p = trainDoor();
    bool local = place == Place::Works;
    cabin(s, p + V{0, 0, 2.6f}, ease((boarding - .15f) / .78f), local);
    s.label(p + V{0, 2.78f, -.24f}, local ? L"02    거주동 순환선" : L"01    정제동 급행", white, .19f);
    s.box(p + V{0, .014f, -.51f}, {3.3f, .02f, .13f}, rust, .45f);
    for (float a : {-1.f, 1.f})
        s.box(p + V{a * 2.98f, 1, 5}, {.4f, 7, 12}, coal);
    departureGate(s, p + V{0, 0, 2.6f}, 0);
    s.box(p + V{0, 4, 6}, {8, .5f, 15}, coal);
    for (int i = 0; i < 4; i++)
        for (float a : {-1.f, 1.f})
            s.box(p + V{a * 2.5f, 1, 4.f + i * 3}, {.13f, .09f, 1}, white, .8f);
}
void Map::transit(Scene &s) {
    float t = elapsed;
    bool twin = place == Place::Parallel;
    float dist = travel(t), m = twin ? dist : dist - travel(15);
    cabin(s, {}, 1 - ease(t / .78f), twin);
    if (t < 1.1f)
        departureGate(s, {}, t);
    // The tunnel mouth passes the windows, exposing the city progressively.
    float end = twin ? 12 - dist * 12 : -m * 12;
    if (end > -75) {
        float farZ = std::min(73.f, end);
        for (float a : {-1.f, 1.f}) {
            s.box({a * 3, 1, (farZ - 78) / 2}, {.48f, 7, farZ + 78}, coal);
            s.rod({a, -.32f, -78}, {a, -.32f, farZ}, .07f, steel);
        }
        s.box({0, 4.3f, (farZ - 78) / 2}, {7, .5f, farZ + 78}, coal);
        s.box({0, -.61f, (farZ - 78) / 2}, {7, .3f, farZ + 78}, coal);
        for (int i = 0; i < 65; i++) {
            float z = end - i * 4;
            if (z > 72 || z < -74)
                continue;
            for (float a : {-1.f, 1.f}) {
                s.box({a * 2.68f, 1.58f, z}, {.17f, 5.4f, .34f}, steel);
                s.box({a * 2.5f, 1, z}, {.1f, .092f, .98f}, i % 4 ? white : red, .79f);
            }
            s.box({0, 3.83f, z}, {5.7f, .23f, .25f}, steel);
        }
    }
    float stop = (travel(rideEnd()) - dist) * 12;
    if (stop < 88) {
        for (float a : {-1.f, 1.f}) {
            s.box({a * 5, 1, stop + 3}, {.6f, 8, 17}, green);
            s.box({a * 3.6f, -.3f, stop + 3}, {2.8f, .6f, 17}, steel);
            for (int i = 0; i < 6; i++) {
                float z = stop - 5 + i * 3;
                s.box({a * 3, 1.96f, z}, {.32f, 4, .34f}, coal);
                s.box({a * 2.81f, 2.21f, z}, {.065f, 1.56f, .16f}, white, .8f);
            }
        }
        s.box({0, 4.1f, stop + 3}, {11, .5f, 17}, coal);
        s.box({0, 1, stop + 10}, {10, 7, .5f}, steel);
        s.box({0, 1.9f, stop + 9.7f}, {7, 1.2f, .16f}, coal);
        s.label({0, 1.9f, stop + 9.5f}, twin ? L"하부 집하장   /   037" : L"정제동   /   R-07", white,
                .48f);
        s.box({0, 1.22f, stop + 9.57f}, {7, .06f, .04f}, twin ? cyan : amber, 1);
    }
    auto track = [=](float z) {
        float bend = std::max(0.f, z - std::max(0.f, end));
        float curve = ease((stop - 10) / 40);
        return V{.005f * bend * bend * curve, -.64f - .042f * bend * curve, z};
    };
    for (int j = 0; j < 59; j++) {
        float z = 2 + j * 1.4f - fmodf(dist * 12, 1.4f);
        V p = track(z), q = track(z + 1.4f);
        V f = (q - p).unit(), side = cross({0, 1, 0}, f).unit();
        s.add(Cube, p, side * 4.3f, {0, .42f, 0}, f * 2.34f, 0x303c3b);
        s.add(Cube, p + V{0, .25f, 0}, side * 2.65f, {0, .115f, 0}, f * .21f, steel);
        for (float a : {-1.f, 1.f}) {
            V r = side * a + V{0, .37f, 0};
            s.rod(p + r, q + r, .061f, steel);
            s.rod(p + side * (2 * a), q + side * (2 * a), .07f, rust);
            if ((j + int(dist * 12 / 1.4f)) % 3 == 0)
                s.ball(p + side * (1.85f * a) + V{0, .35f, 0}, {.15f, .115f, .18f}, white, 1);
        }
    }
    s.box({0, 1, 81}, {179, 88, .3f}, white, 0, 4);
    s.box({0, 1, -79}, {179, 88, .3f}, white, 0, 4);
    for (float a : {-1.f, 1.f})
        s.add(Cube, {a * 69, 1, 0}, {0, 0, -a * 164}, {0, 85, 0}, {a * .3f, 0, 0}, white, 0, 4);
    s.box({0, 34, 24}, {143, 1, 115}, coal);
    s.box({0, -36, 24}, {146, 1, 114}, coal);
    for (float side : {-1.f, 1.f}) {
        for (int i = -7; i < 15; i++) {
            float z = 9.7f * i - 13 - m * 3;
            if (fabsf(z) > 80)
                continue;
            float x = side * (36 + 5 * cosf(i * 2.68f));
            s.box({x, -4, z}, {9, 59, 9.57f}, 0x343e42);
            for (int k = 0; k < 4; k++)
                s.box({x - side * 4.74f, -4, z + k * 2.37f - 3.9f}, {.61f, 59, .27f}, steel);
            for (int j = 0; j < 21; j++)
                for (int k = 0; k < 6; k++) {
                    s.box({x - side * 4.53f, j * 2.2f - 20, z + k * 1.42f - 3.84f}, {.19f, .76f, 1.06f},
                          (i + j + k) % 7 ? 0x172625 : casein, (i + j + k) % 7 ? 0 : .49f);
                }
        }
    }
    reactor(s, {-25, 0, 36 - m * 4.73f}, t);
    for (int j = 0; j < 6; j++) {
        float y = -5 - j * 4.2f;
        s.box({0, y, 16 + j * 7.f}, {89, .65f, 3}, steel);
        for (int i = 0; i < 36; i++) {
            float x = fmodf(i * 2.52f + t * 3.8f, 91.f) - 45.f;
            s.box({x, y + .72f, 16 + j * 7.f}, {1.9f, .9f, 1.17f}, green);
            s.box({x + .97f, y + .83f, 15.4f + j * 7.f}, {.138f, .13f, .13f}, white, 1);
        }
    }
    s.box({0, 3.94f, 53 - m * 2}, {108, .38f, 3.11f}, coal);
    for (int i = 0; i < 13; i++) {
        V p{31 - i * 4.2f - m * 2.6f, 5.4f, 53 - m * 2};
        s.box(p, {4.03f, 2.5f, 2.7f}, i ? green : rust);
        s.box(p - V{0, 0, 1.41f}, {2.8f, .44f, .16f}, white, .52f);
    }
    V l{18 - m * 2.1f, 7, 26};
    s.box(l, {4.2f, 1.45f, 2.33f}, steel);
    for (float a : {-1.f, 1.f})
        s.rod(l + V{a * 1.63f, 0, 0}, l + V{a * 1.63f, 27, 0}, .042f, coal);
    if (twin) {
        float d = std::max(0.f, fabsf(t - 6) - 2);
        float z = (t < 6 ? 1.f : -1.f) * d * d * 1.21f;
        V p{4.65f, .05f, z};
        for (float h : {.68f, 2.65f})
            s.box(p + V{-1.67f, h, 0}, {.14f, .49f, 8}, green);
        for (float a : {-1.f, 1.f}) {
            s.box(p + V{-1.67f, 1.51f, a * 1.47f}, {.19f, 2.41f, .2f}, steel);
            s.rod(p + V{.13f, .3f, a * 1.44f}, p + V{.13f, 3.f, a * 1.44f}, .045f, casein);
        }
        s.box(p + V{.49f, 2.78f, 0}, {.31f, .05f, 2.1f}, white, 1);
        s.box(p + V{.51f, 1.38f, 0}, {.136f, 1.33f, 2.4f}, green);
        s.box(p, {3.4f, 1, 8}, green);
        s.box(p + V{0, 3.1f, 0}, {3.44f, .43f, 8}, green);
        s.box(p + V{1.6f, 1.5f, 0}, {.23f, 3, 8}, steel);
        for (float a : {-1.f, 1.f})
            s.box(p + V{0, 1.5f, a * 3.9f}, {3.44f, 3, .15f}, coal);
        worker(s, p + V{-.94f, 0, 0}, -pi * .5f + .8f * (1 - ease((t - 3) / 2)));
        s.box(p + V{0, .5f, 0}, {.65f, .97f, 1.17f}, green);
    }
}
void Map::film(Scene &s) {
    if (place == Place::Title)
        return;
    float t = elapsed;
    cam = {};
    cam.eye = {0, 1.6f, 0};
    if (t < 10 || t >= 50) {
        cam.eye = {4.18f, t < 10 ? 1.61f : .38f + ease((t - 50) / 5) * .76f, 38.4f};
        cam.look({4, t < 10 ? 1.81f : .15f + ease((t - 50) / 5) * 1.38f, 42});
        cam.fov = 66 + (t < 10 ? 11 * sinf(t * 4) * ease(t / 5) : 0);
        archive(s);
        s.box({4, -.1f, 42}, {18, .2f, 18}, steel);
        if (t > 50) {
            photo(s, {4, .17f + 1.4f * (1 - ease(t - 50)), 39.6f}, .39f);
            if (t > 54) {
                s.box({4, 1.49f, 41}, {1.38f, 1.38f, .14f}, coal);
                s.box({4, 1.49f, 40.91f}, {1.22f, 1.22f, .05f}, stone, 0, 7);
            }
        }
    } else if (t < 20) {
        cam.pitch = .28f;
        s.box({0, 2.1f, 4.02f}, {11, 8, .36f}, green);
        s.box({0, 4, 1.9f}, {11, .45f, 9}, coal);
        for (int j = -1; j < 2; j++) {
            V p{j * .98f, 1, 2.89f};
            s.box(p + V{0, .83f, 0}, {.64f, 1.13f, .41f}, steel);
            s.ball(p + V{0, 1.57f, 0}, {.41f, .513f, .434f}, coal);
            s.box(p + V{0, 1.58f, -.225f}, {.38f, .13f, .035f}, 0x5d898c, .35f);
            s.box({j * 1.47f, 3.68f, 2.67f}, {1.21f, .082f, .39f}, white, 1);
        }
        for (float x : {-.86f, .86f})
            s.rod({x, -1, 1.38f}, {x, 4, 1.38f}, .086f, steel);
        ring(s, {0, 2.84f, 0}, 1.57f, .068f, coal);
        for (float a : {-1.f, 1.f}) {
            V p{a * .34f, 1.61f + .07f * sinf(t * 2), 1};
            s.ball(p, {.19f, .25f, .08f}, 0x916f57);
            s.rod(p, p + V{a * .16f, -.58f, -.36f}, .084f, 0x937567);
            s.rod(p, p + V{-a * .162f, .08f, 0}, .032f, 0x93654a);
            for (int j = 0; j < 4; j++) {
                V tip = p + V{j * .041f - .062f, .069f, 0};
                s.rod(tip, tip + V{(j - 2) * .019f, .17f - .017f * abs(j - 2), 0}, .018f, 0x99775b);
            }
        }
        for (int i = 0; i < 110; i++)
            s.ball({sinf(i * 77.f), fmodf(i * 8.47f + t * .43f, 4.f), 1.41f + .42f * cosf(i * 3.f)},
                   {.024f, .024f, .024f}, white, .64f);
    } else if (t < 30) {
        cam.eye = {.52f, 3.74f, 1 + (t - 20) * .57f};
        cam.pitch = -.64f;
        s.box({0, 0, 17}, {19, .12f, 40}, green);
        for (float x : {-9.f, 9.f})
            s.box({x, 2.76f, 17}, {.36f, 6, 40}, steel);
        s.box({0, 2.76f, 37}, {19, 6, .5f}, coal);
        for (int i = 0; i < 10; i++)
            for (int j = -3; j <= 3; j++) {
                V p{j * 2.41f, 0, 4 + i * 3.4f};
                s.box(p + V{0, .68f, 0}, {1.34f, 1.31f, 2.9f}, steel);

                s.ball(p + V{0, 1.55f, 0}, {.74f, .476f, 1.78f}, casein);
                s.add(Sphere, p + V{0, 1.63f, -.87f}, {-.39f, 0, 0}, {0, 0, -.47f}, {0, -.434f, 0},
                      casein, 0, 9);
                s.box(p + V{0, 1.39f, -.92f}, {.79f, .12f, .71f}, green);
                for (float a : {-1.f, 1.f}) {
                    s.rod(p + V{a * .29f, 1.59f, -.51f}, p + V{a * .37f, 1.57f, .32f}, .079f, stone);
                    s.box(p + V{a * .19f, 1.5f, .82f}, {.31f, .26f, .89f}, casein);
                    s.box(p + V{a * .644f, 1.45f, 0}, {.055f, .22f, 2.73f}, coal);
                }
                s.box(p + V{0, 1.78f, .07f}, {.813f, .053f, .13f}, coal);
                s.box(p + V{.43f, 1.38f, -1.26f}, {.15f, .053f, .076f}, cyan, .94f);
            }
    } else if (t < 40) {
        cam.eye = {0, 2.11f + ease((t - 35) / 5) * 3.61f, -1};
        reactor(s, {0, 9, 31}, -t);
        s.box({0, -.132f, 17}, {60, .21f, 63}, coal);
        for (int j = 0; j < 30; j++)
            s.rod({-20, 4.38f, 3 + j * 1.48f}, {20, 4.38f, 3 + j * 1.48f}, .105f, coal);
        for (int i = 0; i < 36; i++)
            for (int j = 0; j < 30; j++) {
                V q{(i - 17.5f) * 1.08f, 0, 3 + j * 1.48f};
                if (j < 3)
                    worker(s, q, pi, t > 34);
                else {
                    s.box(q + V{0, 1, 0}, {.49f, 1.3f, .4f}, green);
                    s.box(q + V{0, 1.81f, 0}, {.36f, .49f, .38f}, t > 34 ? stone : rust);
                }
                s.rod(q + V{0, 1.43f, 0}, q + V{0, 4.38f, 0}, .032f, steel);
                float progress = ease((t - 31) / 6);
                s.rod(q + V{0, 1.92f, 0}, q + V{0, 1.921f + 2.46f * progress, 0}, .034f, amber, .58f);
                s.rod(q + V{0, 1.925f + 2.46f * progress, 0}, q + V{0, 4.39f, 0}, .034f, cyan, .38f);
            }
    } else {
        cam.eye = {4, 1.56f, 39.67f};
        cam.look({4, 1.49f, 42});
        archive(s);
        worker(s, {4, 0, 41.7f}, pi);
        for (float y : {1.02f, 1.19f})
            s.box({4, y, 41.46f}, {.67f, .096f, .027f}, coal);
    }
}
} // namespace dot
