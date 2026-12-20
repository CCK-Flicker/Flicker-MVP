#include "Materials.h"
namespace dot {
static void rails(Scene &m, float x, float a, float b, float y) {
    for (float z = a; z <= b; z += 1.5f)
        m.rod({x, y, z}, {x, y + 1, z}, .043f, steel);
    for (float h : {.55f, 1.f})
        m.rod({x, y + h, a}, {x, y + h, b}, .046f, h == 1 ? gold : steel);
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
} // namespace dot
