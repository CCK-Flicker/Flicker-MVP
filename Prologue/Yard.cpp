#include "Map.h"
namespace dot {
namespace {
enum Fixture { Wall, Bin, Cargo, Carriage, Column, Base, Load, Shutter, Drums };
const V drumRows[] = {point(-13, 10), point(-12, 19), point(12, 12.9f),
                      point(12, 19),  point(12, 24),  point(-9, 28)};
constexpr int ochre = 0xc47d34, tar = 0x202a30, slate = 0x47555b;
void cable(Scene &s, V a, V b, float sag, float radius, int col) {
    V prev = a;
    for (int i = 1; i <= 16; ++i) {
        float u = i / 16.f;
        V p = mix(a, b, u) - V{0, 4 * sag * u * (1 - u), 0};
        s.rod(prev, p, radius, col);
        prev = p;
    }
}
void skyline(Scene &s, float time) {
    for (float a : {-1.f, 1.f}) {
        s.box({0, 11, 18 + a * 64}, {145, 85, .3f}, white, 0, 4);
        s.add(Cube, {a * 60, 11, 18}, {0, 0, -a * 132}, {0, 84, 0}, {a * .3f, 0, 0}, white, 0, 4);
        for (int i = 0; i < 8; i++) {
            float z = -12 + 9.6f * i, x = a * (22 + 3 * (i % 3)),
                  h = 13 + 5.f * ((i * 3 + (a > 0 ? 2 : 0)) % 5);
            s.box({x, h * .5f - 1, z}, {10, h + 2, 9.5f}, i % 2 ? slate : green);
            s.box({x, h + 1, z}, {7, 2, 6}, coal);
            for (int k = 0; k < 3; k++) {
                float dx = x - a * (5.1f + .15f * k);
                s.rod({dx, 0, z + 3.9f - k * .53f}, {dx, h + 2, z + 3.9f - k * .53f}, .23f,
                      k ? steel : rust);
            }
            for (int j = 0; j * 2.8f < h - 2; j++) {
                V p{x - a * 5.04f, 2.6f + j * 2.8f, z};
                s.box(p, {.18f, 1.51f, 7.5f}, coal);
                s.box(p - V{0, .91f, 0}, {1.03f, .23f, 9.5f}, steel);
                for (int k = 0; k < 6; k++) {
                    bool lit = (j * 7 + k * 3 + i) % 11 < 3;
                    s.box(p + V{-a * .12f, 0, k * 1.2f - 3}, {.13f, 1.14f, .92f},
                          lit ? 0xf3b668 : 0x284043, lit ? .58f : 0);
                }
            }
            s.ball({x, h + 2, z}, {.26f, .35f, .26f}, red, .88f);
        }
    }
    // Service bridge and the passing commuter line above the sorting floor.
    for (float z : {7.f, 9.9f}) {
        s.box({0, 8.3f, z}, {55, .75f, .48f}, coal);
        for (int i = -9; i <= 9; ++i) {
            float x = i * 2.5f;
            s.rod({x, 7.96f, z}, {x + 1.25f, 7.06f, z}, .09f, steel);
            s.rod({x + 1.25f, 7.06f, z}, {x + 2.5f, 7.96f, z}, .09f, steel);
            s.box({x, 7.33f, z}, {.43f, .12f, .25f}, i % 4 ? white : amber, .78f);
        }
        s.box({0, 7.04f, z}, {55, .21f, .31f}, steel);
    }
    s.box({0, 8.58f, 8.45f}, {55, .37f, 3.24f}, steel);
    for (int i = 0; i < 6; i++) {
        V p{fmodf(time * 5 + 23, 110.f) - 35 - i * 7.5f, 10.23f, 8.45f};
        if (fabsf(p.x) > 32)
            continue;
        s.box(p, {7.2f, 2.83f, 2.83f}, green);
        s.box(p - V{0, .56f, 0}, {7.22f, .14f, 2.87f}, ochre, .39f);
        for (int k = 0; k < 5; k++)
            s.box(p + V{k * 1.34f - 2.68f, .29f, 0}, {1.07f, .97f, 2.91f}, k == 2 ? coal : 0xcce6d5,
                  .46f);
    }
    for (int i = 0; i < 4; ++i) {
        float x = -17 + i * 10.f, h = 12 + float((i * 7) % 9);
        s.box({x, h * .5f, 45}, {8, h, 8}, slate);
        for (int j = 0; j < 6; ++j) {
            s.box({x, 1.5f + 2.5f * j, 40.93f}, {7.91f, .93f, .2f}, coal);
            for (int k = 0; k < 6; k++)
                if ((i + j * 5 + k * 3) % 7 < 3)
                    s.box({x - 3.f + 1.2f * k, 1.5f + 2.5f * j, 40.78f}, {.84f, .78f, .12f},
                          (i + j) % 2 ? white : 0xeab268, .58f);
        }
    }
    for (int i = 0; i < 5; i++) {
        float z = 13 + i * 4.f;
        cable(s, {-18, 9 + float(i % 2) * 4, z}, {17, 13, z + 6}, 3 + i * .37f, .043f, coal);
        cable(s, {-18, 9.4f + float(i % 2) * 4, z}, {17, 13.4f, z + 6}, 2.85f + i * .37f, .022f, steel);
    }
}
void salvage(Scene &s, V p, int count) {
    // Open cartons with bent flaps and discarded player records.
    for (int j = 0; j < count; ++j) {
        V c = p + V{.72f * j, 0, .29f * sinf(j * 4.f)};
        float a = .58f * cosf(j * 3.f + p.x);
        V x{cosf(a), 0, -sinf(a)}, z{sinf(a), 0, cosf(a)}, y{0, 1, 0};
        for (float k : {-1.f, 1.f}) {
            s.add(Cube, c + x * (k * .315f) + y * .21f, x * .018f, y * .42f, z * .45f, 0x815838);
            s.add(Cube, c + z * (k * .22f) + y * .21f, x * .64f, y * .42f, z * .018f, 0x936740);
            V flap = z * (k * .17f) + y * (k * .12f);
            s.add(Cube, c + z * (k * .22f) + y * .42f + flap * .5f, x * .64f, (y - z) * .012f, flap * k,
                  0xae8353);
        }
        s.add(Cube, c + y * .23f - z * .232f, x * .23f, y * .12f, z * .009f, casein);
        s.add(Cube, c + y * .25f, x * .51f, y * .35f, z * .35f, stone);
        s.add(Cube, c + y * .43f, x * .48f, y * .013f, z * .34f, white, 0, 2);
    }
}
void rubbish(Scene &s, V c, int seed) {
    // Stable scatter so scraps keep their place when looking away or restarting.
    uint32_t rng = seed + 19;
    auto random = [&]() {
        rng = 1664525u * rng + 1013904223u;
        return float(rng >> 8) / 16777216;
    };
    for (int i = 0; i < 5; i++) {
        float r = .21f + .28f * random();
        V p = c + V{(random() - .5f) * 1.83f, r * .49f, (random() - .5f) * 1.52f};
        int color = i % 3 ? 0x141c21 : 0x3e4640;
        s.ball(p, {1.37f * r, r * 1.16f, 1.29f * r}, color);
        s.ball(p + V{r * .16f, r * .13f, -r * .17f}, {1.06f * r, r * .94f, 1.17f * r}, color);
        s.ball(p + V{.04f, .54f * r, 0}, {.27f * r, .38f * r, .22f * r}, color);
        s.rod(p + V{.04f, .49f * r, 0}, p + V{.04f, .56f * r, 0}, .062f, rust);
    }
    for (int j = 0; j < 23; ++j) {
        V p = c + V{(random() - .5f) * 4, 0, (random() - .5f) * 4.2f};
        float theta = random() * 2 * pi;
        V d{cosf(theta), 0, sinf(theta)}, right{d.z, 0, -d.x};
        if (j % 4 == 0) {
            p.y = .059f;
            s.rod(p, p + d * .21f, .057f, j % 8 ? 0x8c4934 : steel);
            s.rod(p + d * .026f, p + d * .044f, .06f, casein);
        } else {
            p.y = .011f + random() * .012f;
            float w = .1f + .24f * random();
            s.add(Cube, p, right * w, {0, .007f, 0}, d * (w * 1.41f), j % 3 ? 0x948c72 : casein);
            if (j % 3 == 0)
                s.add(Cube, p + V{0, .005f, 0}, right * (w * .87f), {0, .002f, 0}, d * w, white, 0, 2);
        }
    }
}
} // namespace
void Map::yardLayout() {
    auto block = [&](int id, float x, float z, float w, float d, float h) {
        solids.push_back({{{x, h * .5f, z}, {w, h, d}}, id});
    };
    rooms = {{L"하부 집하장", -16, 0, 16, 32}, {L"거주동 반입구", 2, 32, 6, 38}};
    solids.push_back({{{0, -.25f, 19}, {33, .5f, 39}}, -1});
    block(Wall, 0, 0, 32, .32f, 5);
    for (float a : {-1.f, 1.f}) {
        block(Wall, a * 16, 16, .4f, 32, 3.6f);
        block(Column, a * 11, 8.45f, 1.52f, 2.87f, 8.42f);
        block(Wall, 4 + a * 2, 35, .32f, 6, 5.6f);
        block(Column, 4 + a * 2.35f, 30, .69f, .9f, 8.42f);
    }
    block(Wall, -7, 32, 18, .56f, 7);
    block(Wall, 11, 32, 10, .56f, 7);
    block(Wall, 4, 38, 4, .31f, 5);
    block(Carriage, -2, 13, 7.6f, 3.02f, 2.88f);
    block(Cargo, -12, 23, 6, 2.82f, 4.5f);
    block(Cargo, -5, 26, 5.4f, 2.82f, 2.4f);
    block(Cargo, 11.9f, 15.3f, 6.2f, 2.82f, 3.1f);
    block(Cargo, 12, 28, 5.9f, 3, 4.8f);
    block(Bin, -6, 5, 2.55f, 1.44f, 1.32f);
    block(Bin, 6, 8, 2.55f, 1.44f, 1.32f);
    block(Bin, 1.5f, 20.9f, 2.55f, 1.44f, 1.32f);
    block(Bin, -13, 13.4f, 2.55f, 1.44f, 1.32f);
    for (V p : drumRows)
        block(Drums, p.x + .69f, p.z, 2.06f, 1.12f, 1);
    socket(L"폐객차 기록계", {-1, 1.39f, 10.68f}, L"인양기", {-9, 1.39f, 18});
    pair.push_back({Receiver, L"방화문", {{8, 1.39f, 23}, {1.24f, 1.65f, 1.1f}}, 0, 5000});
    for (auto &o : pair)
        block(Base, o.base.c.x, o.base.c.z, 1, 1, 2.18f);
    block(Load, 4, 30, 3.96f, 1.64f, 2.71f);
    block(Shutter, 4, 32, 4, .28f, 4.4f);
    route = {point(0, 1),     point(-1, 8), point(-8, 10), point(-8, 16),
             point(4, 17.8f), point(6, 21), point(4, 27),  point(4, 37)};
}
void Map::yardGates() {
    for (auto &b : solids) {
        if (b.id == Load)
            b.c.y = b.d.y * .5f + 3.87f * ease(opening * 1.4f);
        if (b.id == Shutter)
            b.c.y = b.d.y * .5f + 3.51f * ease((opening - .26f) * 1.38f);
    }
}
void Map::yard(Scene &s) {
    skyline(s, time);
    s.box({0, -.15f, 19}, {33, .28f, 39}, tar);
    for (int j = 0; j < 10; j++)
        for (int k = -4; k < 4; k++)
            s.box({2.f + k * 4, -.061f, 2.f + j * 4}, {3.978f, .12f, 3.97f},
                  (k + j) % 3 ? 0x39474b : 0x424d50);
    for (float x : {-3.6f, 3.6f, 5.6f})
        for (int i = 0; i < 16; i++)
            s.box({x, .004f, 1.f + 2 * i}, {.12f, .009f, 1.47f}, i % 4 ? rust : stone);
    for (auto &b : solids) {
        if (b.id < 0 || b.id == Drums)
            continue;
        V p = b.c, d = b.d;
        if (b.id == Base) {
            s.box({p.x, .16f, p.z}, {1.14f, .32f, 1.14f}, steel);
            continue;
        }
        if (b.id == Wall || b.id == Column) {
            s.box(p, d, b.id == Wall ? slate : steel);
            s.box({p.x, .56f, p.z}, d + V{.04f, 1.12f - d.y, .04f}, green);
            s.box({p.x, 1.29f, p.z}, d + V{.06f, .09f - d.y, .06f}, ochre);
            if (b.id == Column)
                for (float y : {.21f, 2.91f, 6.86f, 8.f})
                    s.box({p.x, y, p.z}, {d.x + .21f, .28f, d.z + .21f}, coal);
        } else if (b.id == Bin) {
            s.box(p, d, green);
            s.box(p + V{0, .65f, 0}, {2.7f, .11f, 1.53f}, steel);
            s.box(p + V{0, .73f, 0}, {2.52f, .09f, 1.36f}, coal);
            for (int i = -2; i <= 2; i++) {
                s.box(p + V{i * .53f, 0, 0}, {.07f, 1.22f, 1.49f}, steel);
                s.ball(p + V{i * .45f, .74f, .18f * sinf(i * 4.f)},
                       {.56f, .69f + .26f * cosf(i * 3.f), .66f}, tar);
            }
            s.box(p - V{0, -.33f, .76f}, {1.55f, .14f, .04f}, rust);
        } else if (b.id == Carriage) {
            s.box(p, d, 0x425c53);
            s.box(p + V{0, 1.46f, 0}, {7.76f, .21f, 3.14f}, steel);
            s.box(p - V{0, .43f, 0}, {7.67f, .19f, 3.12f}, ochre);
            for (int i = -2; i <= 2; i++) {
                V q = p + V{1.42f * i, .36f, 0};
                s.box(q, {1.3f, 1.28f, 3.12f}, coal);
                s.box(q, {1.13f, 1.09f, 3.14f}, 0x233338);
                if (i == -2 || i == 1)
                    s.rod(q + V{-.56f, -.54f, -1.6f}, q + V{.56f, .54f, -1.6f}, .065f, rust);
                s.box(q - V{0, 1.39f, 0}, {1.23f, .38f, 3.11f}, tar);
            }
            s.label({-4.6f, 1.03f, 11.36f}, L"폐차    037", white, .18f);
        } else {
            bool door = b.id == Shutter;
            s.box(p, d, b.id == Load ? ochre : door ? steel : p.x < 0 ? 0x794332 : green);
            if (door) {
                for (int j = -6; j <= 6; j++)
                    s.box(p + V{0, j * .33f, -.16f}, {4, .043f, .07f}, coal);
            } else {
                for (float x = -d.x * .5f + .19f; x < d.x * .5f; x += .34f)
                    s.box(p + V{x, 0, 0}, {.09f, d.y - .21f, d.z + .1f}, coal);
                for (float a : {-1.f, 1.f})
                    s.box(p + V{0, a * (d.y * .5f - .07f), 0}, {d.x + .11f, .16f, d.z + .14f}, steel);
            }
            if (b.id == Load) {
                for (float a : {-1.f, 1.f}) {
                    V q = p + V{a * 1.52f, 1.36f, 0};
                    s.rod(q, {q.x, 8.19f, q.z}, .068f, coal);
                    s.box(q, {.38f, .25f, 1.79f}, coal);
                }
                s.box(p - V{0, 0, .91f}, {2.65f, .78f, .09f}, tar);
                s.label(p - V{0, 0, 1.01f}, L"회수 대상   /   037", casein, .21f);
            }
        }
    }
    s.box({4, 8.28f, 30}, {6.9f, .69f, 1.38f}, ochre);
    s.box({4, 5.59f, 35}, {4, .36f, 6}, coal);
    s.box({4, 5.04f, 31.71f}, {4.38f, 1.26f, .45f}, tar);
    s.label({4, 5.02f, 31.37f}, L"거주동    ↑", white, .36f);
    for (float a : {-1.f, 1.f}) {
        s.box({4 + a * 2.35f, 2.13f, 29.49f}, {.13f, 1.48f, .14f}, complete ? cyan : red, .91f);
        s.box({4 + a * 1.71f, 2.22f, 36}, {.14f, 3.83f, .14f}, white, .83f);
        for (int i = 0; i < 8; i++) {
            V p{a * 15.34f, 0, 2.f + 4 * i};
            s.box(p + V{0, 2.1f, 0}, {.64f, 4.2f, .49f}, coal);
            s.box(p + V{-a * .31f, 3.23f, 0}, {.24f, .15f, 1.33f}, i % 3 ? white : amber, .76f);
        }
        for (float y : {2.38f, 2.9f})
            s.rod({a * 15.55f, y, 0}, {a * 15.55f, y, 32}, .17f, rust);
    }
    for (int i = 1; i <= 2; ++i) {
        V p = pair[i].base.c;
        V q = {p.x, .07f, p.z};
        V end = {i == 1 ? 1.65f : 6.35f, .07f, 30};
        V bend = {p.x, .07f, i == 1 ? 22.96f : 29.4f};
        for (auto [a, b] : {std::pair{q, bend}, std::pair{bend, end}}) {
            s.rod(a, b, .071f, coal);
            s.rod(a + V{0, .053f, 0}, b + V{0, .053f, 0}, .029f, amber, .43f);
        }
        s.box({p.x, 2.99f, p.z}, {2.18f, .51f, .27f}, coal);
        for (int j = 0; j < i + 1; ++j)
            s.box({p.x + (j - i * .5f) * .54f, 2.99f, p.z}, {.43f, .28f, .32f},
                  pair[i].ms >= (j + 1) * 1000 ? white : amber, .86f);
    }
    int n = 0;
    for (V p : {point(-6.7f, 3.5f), point(5.8f, 6.38f), point(-5.6f, 10.4f), point(-4.9f, 15.23f),
                point(9.6f, 18.23f), point(-5.6f, 23.6f), point(10.3f, 25.5f)})
        salvage(s, p, 3);
    for (V p : drumRows) {
        for (int j = 0; j < 3; j++) {
            V q = p + V{j * .69f, 0, .43f * sinf(j * 4.f)};
            s.rod(q, q + V{0, .96f, 0}, .335f, j == 1 ? green : 0x804230);
            for (float y : {.03f, .31f, .64f, .94f})
                s.rod(q + V{0, y, 0}, q + V{0, y + .042f, 0}, .35f, steel);
            s.rod(q + V{.19f, .97f, 0}, q + V{.19f, 1, 0}, .054f, coal);
        }
    }
    for (V p : {point(-4.4f, 4), point(5, 6.8f), point(7.8f, 8.1f), point(-10, 7), point(-5, 10.9f),
                point(-12, 14.8f), point(-6.2f, 14.5f), point(2.3f, 13.8f), point(10.4f, 13),
                point(11, 17.5f), point(2, 19.7f), point(.2f, 21.7f), point(-10.7f, 20.7f),
                point(-4.6f, 24), point(9, 26.6f), point(-.3f, 29), point(13, 23)})
        rubbish(s, p, n++);
    for (int i = 0; i < 56; i++) {
        float x = sinf(i * 34.7f) * 14, z = 2 + fmodf(i * 7.6f, 29.f);
        float phase = time * .63f + i;
        V p{x + sinf(phase), .21f + fmodf(i * 8.27f + time * .21f, 7.f), z + .73f * cosf(phase)};
        s.add(Cube, p, {.078f * cosf(phase), .041f, .078f * sinf(phase)}, {0, .005f, 0},
              {-.12f * sinf(phase), 0, .12f * cosf(phase)}, casein, .29f);
    }
}
} // namespace dot
