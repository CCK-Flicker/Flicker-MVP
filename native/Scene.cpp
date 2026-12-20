#include "Renderer.h"
namespace dot {
constexpr int ivory = 0xe8e4d8, green = 0x25463d, black = 0x192321, cyan = 0x25ead6, amber = 0xff983d,
              red = 0xce4533, steel = 0x839398, gold = 0xdca557, white = 0xfff9d9;
static F4 f4(V p, float w = 0) {
    return {p.x, p.y, p.z, w};
}
void Scene::add(Mesh shape, V center, V x, V y, V z, int col, float light, float style) {
    if (tint)
        col = tint;
    F4 color = {((col >> 16) & 255) / 255.f, ((col >> 8) & 255) / 255.f, (col & 255) / 255.f, alpha};
    float bevel =
        shape == Cube ? std::min(.048f, .16f * std::min({x.length(), y.length(), z.length()})) : 0;
    data[pass][shape].push_back({f4(center, light), f4(x, style), f4(y, bevel), f4(z, tag), color});
}
void Scene::box(V p, V d, int col, float light, float style) {
    if (d.x <= 0 || d.y <= 0 || d.z <= 0)
        return;
    add(Cube, p, {d.x, 0, 0}, {0, d.y, 0}, {0, 0, d.z}, col, light, style);
}
void Scene::ball(V c, V d, int col, float glow) {
    add(Sphere, c, {d.x, 0, 0}, {0, d.y, 0}, {0, 0, d.z}, col, glow);
}
void Scene::rod(V a, V b, float radius, int col, float glow) {
    V y = b - a;
    if (y.length() < .0001f)
        return;
    V x = cross(y, fabsf(y.unit().y) > .95f ? V{1, 0, 0} : V{0, 1, 0}).unit(), z = cross(x, y).unit();
    add(Cylinder, (a + b) * .5f, x * (radius * 2), y, z * (radius * 2), col, glow);
}
void Scene::label(V p, Str s, int col, float size) {
    if (pass == Opaque)
        labels.push_back({p, std::move(s), col, size});
}
static void clockFace(Scene &m, V c, float r, float t) {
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
static void rails(Scene &m, float x, float a, float b, float y) {
    for (float z = a; z <= b; z += 1.5f)
        m.rod({x, y, z}, {x, y + 1, z}, .043f, steel);
    for (float h : {.55f, 1.f})
        m.rod({x, y + h, a}, {x, y + h, b}, .046f, h == 1 ? gold : steel);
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
}
void Scene::office(const Game &g) {
    bool boss = g.stage == 10, reset = (g.mode == Mode::Film || g.mode == Mode::End) && g.result == 1;
    float y = reset ? 0 : g.wall * 5;
    if (g.wall < 1 || reset) {
        box({0, 2.35f + y, 7}, {16, 4.7f, .38f}, 0xd2c9ad);
        for (int i = -7; i <= 7; i++)
            box({float(i), y + 2.38f, 6.8f}, {.009f, 4.65f, .025f}, 0x947b59);
        box({0, .71f + y, 6.76f}, {16, 1.42f, .11f}, green);
        box({0, y + 1.44f, 6.72f}, {16, .085f, .16f}, 0x623b22);
        clockFace(*this, {-3.61f, y + 2.97f, 6.65f}, .63f,
                  fmodf(floorf(g.phase), 60.f) * pi / 30);
        box({-.84f, y + 2.58f, 6.68f}, {1.59f, 2.06f, .05f}, 0xe5d6b5);
        label({-.84f, y + 3.36f, 6.615f}, L"안 전 제 일", red, .28f);
        box({-.84f, y + 1.86f, 6.59f}, {1.57f, .46f, .071f}, green);
        clockFace(*this, {-.84f, y + 2.65f, 6.61f}, .49f, 1.13f);
        label({-3.61f, y + 2.04f, 6.62f}, L"기 록  ·  보 존  ·  정 산", green, .165f);
    }
    for (int j = 0; j < 8; j++)
        for (int i = 0; i < 6; i++)
            box({i * 2.f - 7, 4.56f, j * 1.5f - 4.22f}, {1.984f, .15f, 1.487f}, 0xcac5b0);
    for (float x : {-5.f, -1.3f, 2.4f, 5.8f}) {
        box({x, 4.36f, 2}, {2.64f, .17f, .67f}, steel);
        for (int j = -1; j < 2; j++)
            box({x, 4.24f, 2 + j * .182f}, {2.48f, .08f, .125f}, white, 1);
    }
    for (int i = 0; i < 12; i++) {
        float z = i - 4.5f;
        box({7.91f, 2.7f, z}, {.09f, 2.49f, .96f}, 0xffecc4, 1);
    }
    for (int i = 0; i < 18; i++)
        box({7.81f, 1.55f + i * .14f, 1}, {.15f, .027f, 12}, ivory);
    for (float x : {-6.65f, -5.31f, 3.2f, 4.53f, 5.86f}) {
        box({x, 1, 5.9f}, {1.31f, 2, 1.04f}, 0x53645c);
        for (int j = 0; j < 5; j++)
            for (float d : {-.315f, .315f}) {
                box({x + d, .22f + j * .39f, 5.35f}, {.608f, .36f, .083f}, 0x8d9a88);
                box({x + d, .3f + j * .39f, 5.29f}, {.26f, .091f, .04f}, ivory);
                box({x + d, .18f + j * .39f, 5.27f}, {.2f, .047f, .09f}, black);
            }
        for (int j = 0; j < 9; j++)
            box({x - .56f + j * .132f, 2.25f, 5.88f}, {.126f, .51f, .46f}, j % 3 ? green : 0xb88a55);
    }
    box({-2.45f, .84f, 3.36f}, {3.64f, .16f, 1.57f}, 0x97603b, 0, 1);
    box({-2.45f, .866f, 3.36f}, {3.65f, .019f, 1.59f}, gold);
    for (float x : {-3.72f, -1.21f}) {
        box({x, .39f, 3.36f}, {.87f, .78f, 1.42f}, 0x563522);
        for (int i = 0; i < 3; i++) {
            box({x, .16f + i * .24f, 2.61f}, {.827f, .214f, .061f}, 0x88512e);
            box({x, .19f + i * .24f, 2.56f}, {.28f, .047f, .05f}, gold);
        }
    }
    box({-2.52f, .926f, 3.28f}, {2.07f, .012f, 1.23f}, green);
    box({-2.55f, 1.049f, 3.67f}, {1.22f, .236f, .86f}, ivory);
    box({-2.22f, 1.047f, 3.227f}, {.43f, .055f, .04f}, black);
    box({-2.55f, 1.64f, 3.66f}, {1.14f, .917f, .8f}, 0xe6dcc1);
    box({-2.55f, 1.68f, 3.23f}, {1, .736f, .088f}, black);
    box({-2.55f, 1.68f, 3.177f}, {.92f, .672f, .028f}, 0x10382c, .78f);
    for (int j = 0; j < 23; j++)
        box({-2.55f, 1.38f + j * .027f, 3.16f}, {.91f, .003f, .008f}, 0x255340, .6f);
    V m{-2.55f, 1.761f, 3.134f};
    for (int i = 0; i < 28; i++) {
        auto ring = [&](int j) {
            return m + V{.144f * cosf(j * pi / 14), .144f * sinf(j * pi / 14), 0};
        };
        rod(ring(i), ring(i + 1), .009f, cyan, 1);
        if (i >= 17 && i <= 23)
            rod(m + (ring(i) - m) * .5f, m + (ring(i + 1) - m) * .5f, .006f, cyan, 1);
    }
    for (float a : {-1.f, 1.f}) {
        rod(m + V{0, .026f, 0}, m + V{a * .078f, .096f, 0}, .007f, cyan, 1);
        rod(m + V{a * .045f, -.012f, 0}, m + V{a * .045f, .011f, 0}, .008f, cyan, 1);
        rod(m + V{a * .14f, 0, 0}, m + V{a * .205f, .05f, 0}, .009f, cyan, 1);
    }
    label({-2.55f, 1.478f, 3.135f},
          reset                 ? L"최초 출근 안내 1,849회"
          : boss                ? L"정산 대기 중"
          : g.t > 6 && g.t < 11 ? L"안내 방송 1,848회"
                                : L"첫 출근을 환영합니다",
          0x80eab6, .064f);
    box({-2.54f, .964f, 2.945f}, {1.12f, .064f, .33f}, 0xaea486);
    for (int i = 0; i < 16; i++)
        for (int j = 0; j < 5; j++)
            box({-3.03f + i * .065f, 1.013f, 2.82f + j * .056f}, {.057f, .04f, .047f},
                i % 6 ? ivory : steel);
    rod({-3.38f, .935f, 3.29f}, {-3.38f, 1.196f, 3.29f}, .123f, ivory);
    rod({-3.38f, 1.196f, 3.29f}, {-3.38f, 1.201f, 3.29f}, .108f, 0x391e13);
    for (int i = 0; i < 9; i++)
        box({-3.8f, .932f + i * .016f, 3.68f}, {.51f, .013f, .68f}, i % 4 ? ivory : 0xbcac84);
    box({-3.34f, .94f, 2.81f}, {.42f, .012f, .236f}, ivory);

    // Lacquered banker's lamp, pull chain, mug handle and punched personnel card.
    V lamp{-3.94f, .93f, 3.23f};
    rod(lamp, lamp + V{0, .044f, 0}, .19f, black);
    rod(lamp + V{0, .044f, 0}, lamp + V{0, .073f, 0}, .158f, gold);
    rod(lamp, lamp + V{0, .62f, 0}, .027f, gold);
    for (float a : {-1.f, 1.f}) {
        rod(lamp + V{0, .46f, 0}, lamp + V{a * .27f, .69f, 0}, .015f, gold);
        rod(lamp + V{a * .27f, .69f, 0}, lamp + V{a * .27f, .74f, -.146f}, .016f, gold);
    }
    ball(lamp + V{0, .717f, -.137f}, {.68f, .354f, .413f}, 0x146044);
    box(lamp + V{0, .625f, -.137f}, {.63f, .139f, .373f}, 0x155a42);
    box(lamp + V{0, .552f, -.137f}, {.609f, .018f, .355f}, gold);
    box(lamp + V{0, .536f, -.137f}, {.558f, .028f, .312f}, 0xffd787, 1);
    rod(lamp + V{-.215f, .527f, -.13f}, lamp + V{-.215f, .23f, -.13f}, .004f, gold);
    ball(lamp + V{-.215f, .228f, -.13f}, {.022f, .044f, .022f}, gold);
    for (int i = 0; i < 14; i++) {
        auto ring = [](int k) {
            return V{-3.48f - .089f * sinf(k * pi / 14), 1.064f + .084f * cosf(k * pi / 14), 3.29f};
        };
        rod(ring(i), ring(i + 1), .016f, ivory);
    }
    for (int i = 0; i < 5; i++)
        box({-3.29f, .951f, 2.746f + i * .027f}, {.232f, .007f, .009f}, green);
    box({-3.49f, .951f, 2.81f}, {.085f, .006f, .138f}, 0x446450);
    for (int i = 0; i < 12; i++) {
        box({-3.13f, 1.65f, 3.391f + i * .044f}, {.02f, .42f, .014f}, 0x453e34);
        box({-2.92f + i * .069f, 2.103f, 3.77f}, {.024f, .009f, .329f}, 0x75684e);
    }
    for (int i = 0; i < 3; i++)
        rod({-2.29f + .063f * i, 1.268f, 3.257f}, {-2.29f + .063f * i, 1.268f, 3.194f}, .023f,
            i == 2 ? 0x8edf78 : steel, i == 2 ? 1.f : 0.f);
    for (int i = 0; i < 17; i++) {
        auto wire = [](int j) { return V{-2.96f - .243f * sinf(j * pi / 16), .96f, 3.05f + .048f * j}; };
        rod(wire(i), wire(i + 1), .012f, black);
    }
    // Louvred side windows continue around the back of the registration booth.
    for (int i = 0; i < 4; i++) {
        float x = .89f + i * 1.15f;
        box({x, 2.8f + y, 6.68f}, {1.11f, 2.46f, .09f}, 0xf9eac2, .89f);
        for (int j = 0; j < 19; j++)
            box({x, 1.68f + y + j * .124f, 6.57f}, {1.142f, .044f, .166f}, 0x917f60);
        box({x + .565f, 2.78f + y, 6.51f}, {.065f, 2.58f, .15f}, green);
    }

    if (boss && !reset) {
        V p{-1.52f, 1.52f, 4.87f};
        if (g.result == 2) {
            p.x += .46f * ease(g.phase - 3);
            p.y -= .83f * ease(g.phase - 3);
        }
        box(p, {.69f, .94f, .4f}, black);
        const int hair = g.result == 2 && g.phase > 1 ? steel : black;
        ball(p + V{0, .699f, 0}, {.45f, .57f, .47f}, 0xb37d57);
        ball(p + V{0, .871f, .035f}, {.48f, .32f, .48f}, hair);
        ball(p + V{0, .63f, -.236f}, {.058f, .084f, .062f}, 0x945534);
        box(p + V{0, .71f, -.24f}, {.17f, .017f, .02f}, gold);
        for (float a : {-1.f, 1.f}) {
            V lens = p + V{a * .1f, .71f, -.237f};
            rod(lens, lens - V{0, 0, .022f}, .079f, gold);
            rod(lens - V{0, 0, .023f}, lens - V{0, 0, .029f}, .067f, 0x1d3934);
            ball(p + V{a * .051f, .574f, -.214f}, {.134f, .049f, .057f}, hair);
            ball(p + V{a * .22f, .657f, 0}, {.079f, .13f, .081f}, 0xb37d57);
            ball(p + V{a * .49f, -.37f, -.09f}, {.172f, .25f, .18f}, 0xb37d57);
            box(p + V{a * .155f, -.91f, .015f}, {.25f, .93f, .28f}, black);
            box(p + V{a * .155f, -1.406f, -.061f}, {.26f, .16f, .47f}, 0x211d18);
        }
        for (float a : {-1.f, 1.f}) {
            rod(p + V{a * .35f, .34f, 0}, p + V{a * .48f, -.31f, -.08f}, .117f, black);
            rod(p + V{a * .14f, .42f, -.22f}, p + V{a * .045f, .18f, -.22f}, .059f, ivory);
        }
        box(p + V{0, .055f, -.22f}, {.071f, .65f, .03f}, red);
        label(p + V{0, .1f, -.25f}, L"000000", ivory, .093f);
    }
}
void Scene::lab(const Game &g) {
    int s = g.stage;
    bool officeLevel = s == 0 || s == 10;
    float e = g.depart, h = s == 6 ? 3.1f : s == 2 || s == 8 || s == 9 ? 4.f : 0;
    for (auto b : g.floor) {
        if (b.d.y > .81f) {
            if (b.d.y > 1)
                box(b.c, b.d, green);
            continue;
        }
        box(b.c - V{0, .075f, 0}, b.d, black);
        int nx = int(ceilf(b.d.x / 2)), nz = int(ceilf(b.d.z / 2));
        for (int i = 0; i < nx; i++)
            for (int j = 0; j < nz; j++) {
                float x = b.c.x + b.d.x * ((i + .5f) / nx - .5f),
                      z = b.c.z + b.d.z * ((j + .5f) / nz - .5f);
                box({x, b.top() - .053f, z}, {b.d.x / nx - .012f, .106f, b.d.z / nz - .012f},
                    officeLevel && z < 7 ? 0x4d6655
                    : (i + j) % 3        ? 0x9c9e94
                                         : 0xb3b4a8);
            }
        if (!officeLevel && b.d.x >= 8)
            for (float a : {-1.71f, 1.71f})
                box({a, b.top() + .004f, b.c.z}, {.082f, .008f, b.d.z}, gold);
    }
    box({0, 4, -5.05f}, {16, 16, .1f}, green);
    box({0, -8, e * .5f}, {40, .3f, e + 12}, black);
    for (float a : {-1.f, 1.f}) {
        box({a * 4.9f, h + 3, e}, {6.2f, 17, .64f}, 0xbcc0b6);
        box({a * 4.9f, h + 1.41f, e - .36f}, {6.2f, 2.82f, .09f}, green);
        box({1.89f * a, h + 2, e - .36f}, {.29f, 4, .58f}, steel);
        box({1.89f * a, h + 2, e - .68f}, {.086f, 3.66f, .064f}, white, 1);
        if (s != 9) {
            for (float z = -3.5f; z < e + 2; z += 3) {
                for (int j = -2; j < 4; j++) {
                    box({8.09f * a, j * 3.f + 1.5f, z}, {.22f, 2.976f, 2.98f},
                        j == 0 ? green : 0xc4c6ba);
                    for (float dz : {-1.23f, 1.23f})
                        for (float dy : {.24f, 2.76f})
                            rod({a * 8, j * 3.f + dy, z + dz}, {a * 7.96f, j * 3.f + dy, z + dz}, .043f,
                                steel);
                }
            }
            for (int i = 0; i < 3; i++) {
                rod({a * 7.49f, 7.9f + i * .73f, -5}, {a * 7.49f, 7.9f + i * .73f, e}, .246f,
                    i == 1 ? green : steel);
                for (float z = 0; z < e; z += 3)
                    rod({a * 7.49f, 7.9f + i * .73f, z}, {a * 7.49f, 7.9f + i * .73f, z + .157f}, .317f,
                        black);
            }
            for (float z : {e - 3, e - 2.3f})
                rod({a * 7.64f, 0, z}, {a * 7.64f, 9, z}, .05f, gold);
            for (float y = .18f; y < 9; y += .37f)
                rod({a * 7.64f, y, e - 3}, {a * 7.64f, y, e - 2.3f}, .043f, gold);
        }
        if (!officeLevel)
            rails(*this, a * 6.75f, -2, 3.9f, 0);
        for (int i = 0; i < 3; i++)
            rod({a * (4.8f + i * .73f), -2.5f - i, -4}, {a * (4.8f + i * .73f), -2.5f - i, e}, .32f,
                steel);
    }
    if (!officeLevel) {
        for (float side : {-1.f, 1.f}) {
            for (float z = 1; z < e; z += 5.f) {
                V p{side * 7.78f, 3.3f, z};
                box(p, {.24f, .23f, 4.88f}, steel);
                box(p + V{-side * .122f, 0, 0}, {.07f, .082f, 3.09f}, 0xf0f7ec, .83f);
                for (float dy : {.9f, 1.21f})
                    rod({side * 7.57f, dy, z - 2.5f}, {side * 7.57f, dy, z + 2.5f}, .068f, green);
            }
            if (s != 9) {
                V strut{side * 6.7f, h, e - 1.09f};
                rod(strut - V{0, 6, 0}, strut + V{0, 9, 0}, .315f, steel);
                for (int j = -2; j < 6; j++)
                    rod(strut + V{0, j * 1.4f, 0}, strut + V{0, j * 1.4f + .16f, 0}, .42f, green);
                for (float z = 2; z < e; z += 5) {
                    V start{side * 7.42f, 9.31f, z};
                    V prev = start;
                    for (int j = 1; j <= 12; j++) {
                        float f = j / 12.f;
                        V p = start +
                              V{-side * f * 6.12f, -sinf(pi * f) * 1.1f + f * .38f, .41f * sinf(pi * f)};
                        rod(prev, p, .041f, black);
                        prev = p;
                    }
                }
            }
            for (float z = 0; z < e; z += 4.f) {
                V st{side * 1.72f, -4, z};
                rod(st, st + V{0, 0, 3.8f}, .122f, red, .89f);
            }
        }
        for (auto &b : g.floor) {
            if (b.d.y > .81f || b.d.x < 5)
                continue;
            float z = b.c.z + b.d.z * .5f - .109f;
            for (float x = -6.29f; x < 6.4f; x += .43f) {
                if (fabsf(x - b.c.x) > b.d.x / 2 - .22f || fabsf(x) < 1.57f)
                    continue;
                add(Cube, {x, b.top() + .007f, z}, {.216f, 0, 0}, {0, .012f, 0}, {.158f, 0, .18f}, gold);
            }
        }
    }
    if (s == 4)
        for (int i = 0; i < 2; i++) {
            float z = i ? 10.58f : 6.58f, x = i ? 4.65f : -4.65f;
            label({x, 2.75f, z - .16f}, i ? L"C" : L"B", ivory, 1.36f);
            for (int j = -7; j <= 7; j++)
                add(Cube, {x + j * .37f, 1.17f, z - .146f}, {.187f, 0, 0}, {.121f, .19f, 0},
                    {0, 0, .033f}, gold);
        }
    if (s == 7) {
        for (float x : {-7.f, 7.f})
            for (int i = 0; i < 4; i++) {
                float z = 1 + i * 4.75f;
                for (int j = 0; j < 6; j++) {
                    box({x, j * .67f, z}, {1.3f, .091f, 4.45f}, steel);
                    for (int q = -2; q <= 2; q++) {
                        box({x, j * .67f + .34f, z + q * .852f}, {1, .53f, .79f},
                            (q + j) % 2 ? 0xb8936a : 0x8f8262);
                        box({x * .927f, j * .67f + .387f, z + q * .852f}, {.028f, .146f, .37f}, ivory);
                    }
                }
                for (float a : {-2.14f, 2.14f})
                    box({x * .91f, 2, z + a}, {.084f, 4, .116f}, green);
            }
    }
    if (s == 8) {
        for (float z : {2.f, 2.35f, 2.7f}) {
            for (float x : {-2.f, 1.89f})
                box({x, 5.6f, z}, {.075f, 3.24f, .177f}, steel);
            box({0, 7.22f, z}, {3.93f, .085f, .17f}, green);
            if (g.t < 8)
                box({0, 5.53f + sinf(g.t * 2 + z) * 1.4f, z}, {3.82f, .012f, .016f}, cyan, 1);
        }
    }
    if (s == 6) {
        for (int i = 0; i < 12; i++)
            for (int j = 0; j < 8; j++) {
                V tile{7.65f, 3.67f + j * .62f, 13.1f + i * .62f};
                box(tile, {.44f, .57f, .57f}, black);
                box(tile - V{.235f, -.18f, 0}, {.031f, .03f, .45f}, white, .75f);
                if (fabsf(g.player.p.z - tile.z) < 1.41f)
                    label(tile - V{.26f, 0, 0}, L"000001", cyan, .075f);
            }
    }

    if (s == 9) {
        for (int i = 0; i < 54; i++) {
            float t = i * pi / 27, x = 17 * sinf(t), z = 14 + 17 * cosf(t);
            if (fabsf(x) < 6)
                continue;
            for (int j = -1; j < 5; j++) {
                float v = j * 6.f;
                rod({x, v, z}, {x, v + 5.7f, z}, .69f, i % 3 ? 0x38bca8 : 0x1c7066, .6f);
                rod({x, v - .3f, z}, {x, v + .41f, z}, .89f, steel);
                rod({x - .58f, v, z - .5f}, {x - .58f, v + 6, z - .5f}, .079f, green);
            }
        }
        label({0, 11.07f, e - .76f}, L"16,623 HOURS", cyan, 1.86f);
    } else {
        for (float z = 0; z < e; z += 5) {
            for (float y : {9.8f, 10.86f})
                box({0, y, z}, {16, .14f, .18f}, steel);
            for (int j = 0; j < 16; j++)
                rod({j - 8.f, j % 2 ? 9.8f : 10.86f, z}, {j - 7.f, j % 2 ? 10.86f : 9.8f, z}, .061f,
                    steel);
            box({0, 9.61f, z}, {5, .27f, .86f}, green);
            for (int j = -1; j < 2; j++)
                box({0, 9.45f, z + j * .23f}, {4.83f, .082f, .16f}, white, 1);
        }
        box({0, 12.17f, 9}, {17, .32f, 30}, 0x4d5855);
        V f = {-7.59f, 5.47f, 10};
        rod(f - V{.1f, 0, 0}, f, .0f + 1.87f, black);
        for (int i = 0; i < 10; i++) {
            float u = i * pi / 5 + g.phase * .54f;
            V d = {0, sinf(u), cosf(u)};
            add(Cube, f + d * .97f + V{.1f, 0, 0}, {.17f, 0, 0}, d * 1.47f, {0, .44f * d.z, -.44f * d.y},
                steel);
        }
        rod(f, f + V{.21f, 0, 0}, .38f, green);
        box({7.34f, 5.51f, 9.5f}, {1.43f, 3.28f, 7.3f}, green);
        box({6.57f, 5.52f, 9.5f}, {.11f, 2.42f, 6.56f}, 0x518987, .53f);
        for (int i = 0; i < 7; i++)
            box({6.46f, 5.52f, 6.5f + i}, {.17f, 2.58f, .113f}, black);
    }
    box({0, h + 7.8f, e}, {3.6f, 8, .56f}, 0xbcc0b6);
    box({0, h + 3.94f, e - .36f}, {4.09f, .59f, .73f}, black);
    box({0, h + 3.63f, e - .77f}, {3.34f, .083f, .07f}, g.solved() ? cyan : red, 1);
    label({0, h + 3.97f, e - .79f},
          s == 10  ? L"퇴 근 게 이 트"
          : s == 9 ? L"중 앙 승 강 기"
                   : L"↑  출 구",
          white, .34f);
    if (s != 9)
        label({-4.5f, h + 5.63f, e - .49f}, two(s ? s : 1), green, 3.29f);
    if (s != 9)
        label({4.39f, h + 4.64f, e - .5f}, g.department(), green, .77f);
    label({-4.54f, h + 1.64f, e - .55f}, L"시 간 관 리 국", ivory, .5f);
    box({0, h + 2, e + 2}, {4, 4, .1f}, white, 1);
    if (s != 10) {
        float y = h + 1.85f + g.door * 4;
        box({0, y, e}, {3.6f, 3.7f, .4f}, green);
        for (int i = -5; i <= 5; i++)
            box({0, y + i * .32f, e - .216f}, {3.59f, .034f, .045f}, black);
        for (int j = 0; j < 12; j++)
            box({j * .3f - 1.64f, y - 1.65f, e - .263f}, {.19f, .18f, .03f}, gold);
    }
    if (s == 6) {
        if (!g.crossed && (g.obj[0].ms != 3000 || g.obj[1].ms != 6000 || g.tx.active()))
            box({0, 3.25f, 8.5f}, {3.2f, 6.5f, .4f}, 0x54736c);
        tag = g.tx.past == 1 ? 1.f : g.tx.future == 1 ? 2.f : 0.f;
        box({2.48f, 1, 3.55f}, {1, 2, .6f}, green);
        tag = 0;
        label({2.48f, 1.5f, 3.2f}, L"B · 연결", cyan, .18f);
        for (float x : {-1.69f, 1.69f})
            for (int i = 0; i < 3; i++)
                box({x, i == 0 ? .96f : i == 1 ? 1.6f : 2.46f, 5.5f + i * 3}, {.11f, .07f, 3}, amber, 1);
    }
    if (s == 8 || s == 9)
        label({4.02f, 2.64f, s == 8 ? 6.f : 21.f}, L"↓ 하층 제어실", white, .43f);
    if (s == 9) {
        for (V p : {V{-2.64f, 1.15f, 3}, V{5.83f, 1.15f, 22.8f}}) {
            tag = g.tx.past == 3 ? 1.f : g.tx.future == 3 ? 2.f : 0.f;
            box(p, {1.24f, 2.3f, 1.24f}, green);
            tag = 0;
            label(p - V{0, 0, .67f}, L"승강기 연결", amber, .19f);
        }
    }
}
void Scene::actor(const Game &g, int id, int time) {
    auto &o = g.obj[id];
    Box b = o.shape(g.stage, time);
    V c = b.c, d = b.d;
    float u = o.maxMs ? float(time) / o.maxMs : 0;
    if ((o.kind == Tool && g.tool) || (o.kind == Manage && (!g.auth || !(g.save.docs & 4))))
        return;
    switch (o.kind) {
    case Bridge: {
        for (int i = 0; i < 12; i++) {
            float len = o.base.d.z / 12;
            float a = clamp(i + 1 - b.d.z / len);
            V p = {a * .51f * sinf(i * 5.f), -.18f - a * a * (1.4f + 2 * fabsf(cosf(i * 4.f))),
                   o.base.c.z - o.base.d.z / 2 + len * (i + .5f)};
            float r = a * sinf(i * 3.1f + 1) * .67f;
            add(Cube, p, {3 * cosf(r), 3 * sinf(r), 0}, {-.36f * sinf(r), .36f * cosf(r), 0},
                {0, 0, len - .016f}, green);
            for (float x : {-1.38f, 1.38f})
                box(p + V{x * cosf(r), .185f + x * sinf(r), 0}, {.092f, .026f, len - .039f}, cyan, .94f);
            if (a == 0)
                for (int j = -5; j <= 5; j++)
                    box(p + V{j * .22f, .187f, 0}, {.033f, .018f, len - .044f}, steel);
        }
        box({0, .052f, o.base.c.z - o.base.d.z / 2}, {3.1f, .1f, .28f}, black);
        for (int j = -6; j <= 6; j++)
            box({j * .212f, .109f, o.base.c.z - o.base.d.z / 2}, {.135f, .021f, .178f},
                j % 2 ? cyan : steel, 1);
        return;
    }
    case Plant: {
        float r = d.x * .5f;
        V ground = c - V{0, d.y * .5f, 0};
        rod(ground, c + V{0, d.y * .42f, 0}, r, 0xb5633d);
        rod(c + V{0, d.y * .32f, 0}, c + V{0, d.y * .48f, 0}, r * 1.09f, 0xd77e48);
        rod(c, c + V{0, d.y * .07f, 0}, r * 1.02f, amber, .87f);
        V seed = c + V{0, d.y * .5f, 0};
        rod(seed - V{0, .02f, 0}, seed, r * .95f, 0x492e20);
        for (float side : {-1.f, 1.f})
            ball(seed + V{side * .087f, .113f, .021f}, {.216f, .064f, .121f}, 0x69a543);
        float l = .1f + u * (g.stage == 10 ? 5.f : 12.f);
        rod(seed, seed + V{0, l, 0}, .048f + .11f * u, 0x684128);
        for (int i = 0; i < 16 && u > .02f; i++) {
            V p = seed + V{0, l * (.09f + i * .056f), 0};
            V q = p + V{cosf(i * 2.4f) * 1.54f, .64f, sinf(i * 2.4f) * 1.45f} * u;
            rod(p, q, .057f * u, 0x695538);
            for (int j = 0; j < 5; j++)
                ball(q + V{.28f * sinf(j * 4.f), .32f * cosf(j * 3.f), .28f * cosf(float(j))} * u,
                     V{.65f, .46f, .64f} * u, (i + j) % 2 ? 0x5b8138 : 0x7f9c41);
        }
        break;
    }
    case Crate:
    case Belt:
    case Piston:
        box(c, d, green);
        if (o.kind == Piston)
            rod({c.x, -4, c.z}, c, .94f, steel);
        for (int i = -6; i <= 6; i++)
            box(c + V{0, d.y * .5f, i * .217f}, {2.67f, .02f, .053f}, steel);
        for (float x : {-1.4f, 1.4f})
            box(c + V{x, d.y * .5f, 0}, {.067f, .025f, 2.95f}, o.kind == Belt ? amber : cyan, 1);
        for (int i = 0; i < 10; i++)
            box(c + V{i * .286f - 1.29f, .09f, -1.52f}, {.135f, .132f, .032f}, gold);
        break;
    case Clock:
        clockFace(*this, c - V{0, 0, .17f}, 1.27f, u * 34);
        break;
    case Glass:
    case Paper:
    case Monitor:
    case Archive: {
        box({c.x, .22f, c.z}, {d.x, .44f, .67f}, green);
        for (float a : {-.5f, .5f})
            box(c + V{a * d.x, 0, 0}, {.085f, d.y, .18f}, steel);
        box(c + V{0, d.y * .5f, 0}, {d.x, .074f, .16f}, steel);
        for (int i = 0; i < 7; i++)
            for (int j = 0; j < 5; j++) {
                V p = c + V{(i - 3) * d.x / 7, (j - 2) * (d.y - .48f) / 5 + .22f, 0};
                p = mix(p, {p.x, .56f + .16f * cosf(float(i * j)), p.z + .19f * sinf(i * 1.f + j)}, u);
                box(p, {d.x / 7 - .012f, (d.y - .48f) / 5 - .011f, .09f},
                    o.kind == Monitor ? black
                    : o.kind == Glass ? 0x77b8b5
                                      : ivory);
            }
        if (!time)
            label(c - V{0, -.21f, .16f},
                  o.kind == Monitor   ? L"09:00  ● REC   000001"
                  : o.kind == Paper   ? L"000000  /  000001"
                  : o.kind == Archive ? L"1,847 × 9 = 16,623"
                                      : L"누구의 시간이었습니까?",
                  o.kind == Monitor ? cyan : green, .166f);
        break;
    }
    case Ice:
        box(c, d, 0xa2dde0, .3f);
        for (int i = -2; i <= 2; i++)
            box(c + V{i * .138f * d.x, 0, -d.z * .5f}, {.035f, d.y, .04f}, ivory);
        break;
    case Gate:
        box(c, d, green);
        for (int i = -5; i <= 5; i++)
            box(c + V{0, i * .31f, -.218f}, {3.6f, .028f, .04f}, steel);
        break;
    case Tool:
        instrument(g, c, 1.82f);
        return;
    case Stamp:
        box(c, d, green);
        rod(c + V{0, .4f, 0}, c + V{0, .52f, 0}, .126f, red);
        box(c - V{0, -.08f, .29f}, {.51f, .21f, .05f}, ivory);
        label(c - V{0, -.08f, .33f}, g.stamp ? L"확인" : L"09 : 00", green, .109f);
        return;
    case Button:
    case Keypad:
    case Auth:
    case Manage:
        box(c, d, green);
        rod(c - V{0, -.23f, .28f}, c - V{0, -.23f, .41f}, .126f,
            (o.kind == Button && !g.button) ? red : cyan, 1);
        break;
    default: {
        int color = o.kind == Bomb ? red : o.kind == Self ? cyan : amber;
        rod(c - V{0, 1.15f, 0}, c + V{0, 1.15f, 0}, .51f, black);
        rod(c - V{0, .91f, 0}, c + V{0, u * 1.78f - .88f, 0}, .527f, color, .92f);
        for (float y : {-.98f, .98f})
            rod(c + V{0, y - .156f, 0}, c + V{0, y + .156f, 0}, .647f, o.kind == Bomb ? red : green);
        for (float a : {-.482f, .482f})
            rod(c + V{a, -1, -.32f}, c + V{a, 1, -.32f}, .045f, steel);
        box(c - V{0, -.18f, .563f}, {1.18f, .69f, .128f}, black);
        label(c - V{0, -.07f, .66f},
              num(time / 1000) + L" / " + num(o.maxMs / 1000) + (o.hours() ? L" h" : L" s"), color,
              .213f);
        break;
    }
    }
    if (o.kind != Crate && o.kind != Belt && o.kind != Piston && o.kind != Plant && o.kind != Ice &&
        o.kind != Clock && o.kind != Gate)
        label(c + V{0,
                    o.control() ? .57f
                    : o.kind == Glass || o.kind == Paper || o.kind == Archive || o.kind == Monitor
                        ? -d.y * .5f + .23f
                        : .394f,
                    -d.z * .5f - .06f},
              o.name, ivory, o.kind == Glass ? .17f : .145f);
}
void Scene::build(const Game &g) {
    for (auto &passList : data)
        for (auto &list : passList)
            list.clear();
    labels.clear();
    pass = Opaque;
    alpha = 1;
    tint = 0;
    bool film = g.mode == Mode::Film || g.mode == Mode::End;
    if (film && g.result == 3) {
        box({0, -.14f, 10}, {80, .24f, 100}, 0x789146);
        for (int i = 0; i < 30; i++)
            box({0, -.055f, i * 1.45f}, {4.51f, .111f, 1.42f}, 0xd0a472, 0, 1);
        ball({.6f, 5.7f, 31}, {4, 4, 4}, white, 1);
        for (int i = -12; i <= 12; i++) {
            V x{float(i) * 4, -2.61f, 38 + cosf(float(i)) * 4};
            ball(x, {13, 7 + fabsf(i * .81f), 11}, 0x85634e);
        }
        for (float x : {-5.f, 5.f})
            for (int i = 0; i < 120; i++) {
                V p{x * .55f + sinf(i * 27.f) * .42f, 0, i * .22f};
                rod(p, p + V{.14f * sinf(i * 3.7f), .16f + .12f * cosf(i * 6.7f), .09f}, .014f,
                    0x898331);
            }
        for (float a : {-1.f, 1.f})
            for (int i = 0; i < 12; i++) {
                V c = {a * (5 + cosf(i * 4.f)), 0, i * 3.5f};
                rod(c, c + V{0, 4.35f, 0}, .239f, 0x573826);
                for (int j = 0; j < 24; j++) {
                    V q =
                        c + V{sinf(j * 2.4f) * 1.51f, 4.74f + sinf(i * 1.f + j), cosf(j * 2.4f) * 1.5f};
                    if (j < 7)
                        rod(c + V{0, 2, 0}, q, .071f, 0x6d4836);
                    ball(q, {1.84f, 1.9f, 1.69f}, j % 3 == 0 ? 0xd88b36 : 0x788433);
                }
            }
        for (int i = 0; i < 100; i++)
            ball({sinf(i + g.phase * .47f) * 3, 5 - fmodf(i * .74f + g.phase * .7f, 5.f), i * .29f},
                 {.081f, .027f, .131f}, gold);
        return;
    }
    lab(g);
    if (g.stage == 0 || g.stage == 10)
        office(g);
    for (int i = 0; i < int(g.obj.size()); i++) {
        int t = g.obj[i].ms;
        tag = g.tx.past == i ? 1.f : g.tx.future == i ? 2.f : 0.f;
        actor(g, i, t);
        tag = 0;
    }
    if (g.mode == Mode::Death) {
        float f = clamp(std::min(g.phase, 2.87f - g.phase) * 2);
        V point = g.cam.eye + g.cam.forward() * 2;
        for (int i = 0; i < 64; i++)
            box(point + V{2 * sinf(i * 3.4f), 3.1f * cosf(i * 1.34f) - f, 1.6f * sinf(i * 7.2f)} * f,
                {.129f, .173f, .092f}, i % 3 ? black : amber);
    }
    if (g.mode != Mode::Play)
        return;
    auto &tx = g.tx;
    int dt = g.available();
    V ends[2]{};
    for (int j = 0; j < 2; j++) {
        int i = j ? tx.future : tx.past;
        if (i < 0)
            continue;
        const auto &o = g.obj[i];
        int col = j ? amber : cyan;
        Box b = o.shape(g.stage);
        if (o.kind == Bridge)
            b = o.base;
        if (o.kind == Lift && g.player.p.y < 2)
            b.c = g.player.p.z < 10 ? V{-2.64f, 1.15f, 3} : V{5.83f, 1.15f, 22.8f};
        if (o.kind == Piston && i == 1 && g.player.p.z < 4)
            b = {{2.48f, 1, 3.55f}, {1, 2, .6f}};
        ends[j] = b.c + V{0, b.d.y * .54f, 0};
        pass = Shell;
        if (dt) {
            pass = Ghost;
            tint = col;
            alpha = .32f;
            actor(g, i, o.ms + (j ? dt : -dt));
            tint = 0;
            alpha = 1;
        }
    }
    if (tx.paired()) {
        pass = Shell;
        V last = ends[0];
        for (int i = 1; i <= 54; i++) {
            float f = i / 54.f;
            V p = mix(ends[0], ends[1], f) + V{0, .77f * sinf(f * pi), 0};
            float u = fmodf(1 + f - fmodf(g.t * (tx.active() ? 1.65f : .53f), 1.f), 1.f);
            rod(last, p, tx.active() ? .036f : .017f, u < .11f ? white : f < .5f ? cyan : amber, 1);
            if (i % 4 == 0)
                ball(p, {.075f, .075f, .075f}, white, 1);
            last = p;
        }
    }
    if (g.tool) {
        pass = Device;
        V c{.285f, -.187f + .004f * sinf(g.t * (g.player.v.length() > 1 ? 11.f : 2.f)),
            .522f - (tx.active() ? .019f : 0)};
        instrument(g, c, .838f);
        auto rotate = [](F4 &a) {
            float x = a.x;
            a.x = x * .964f - a.z * .266f;
            a.z = x * .266f + a.z * .964f;
        };
        for (auto &batch : data[Device])
            for (auto &m : batch) {
                m.pos.x -= c.x;
                m.pos.z -= c.z;
                rotate(m.pos);
                m.pos.x += c.x;
                m.pos.z += c.z;
                rotate(m.x);
                rotate(m.y);
                rotate(m.z);
            }
    }
}
} // namespace dot
