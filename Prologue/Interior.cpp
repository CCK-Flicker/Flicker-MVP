#include "Map.h"
namespace dot {
void ring(Scene &s, V c, float r, float w, int col, float light, int n) {
    for (int i = 0; i < n; i++) {
        auto p = [&](int j) {
            float a = j * 2 * pi / n;
            return c + V{sinf(a) * r, 0, cosf(a) * r};
        };
        s.rod(p(i), p(i + 1), w, col, light);
    }
}
void photo(Scene &s, V p, float w) {
    s.box(p, {w, w * .84f, .034f}, casein);
    s.box(p - V{0, 0, .023f}, {w * .91f, w * .716f, .008f}, white, 0, 2);
}
void worker(Scene &s, V p, float yaw, bool old) {
    V u{cosf(yaw), 0, -sinf(yaw)}, v{sinf(yaw), 0, cosf(yaw)}, h{0, 1, 0};
    auto pt = [&](float x, float y, float z = 0) { return p + u * x + h * y + v * z; };
    s.add(Cube, pt(0, .96f), u * .5f, h * .65f, v * .34f, old ? casein : rust);
    s.add(Cube, pt(0, 1.11f), u * .51f, h * .055f, v * .36f, casein);
    s.rod(pt(0, 1.15f), pt(0, 1.45f), .094f, 0x7d6349);
    s.add(Sphere, pt(0, 1.49f), u * (-.35f), h * .451f, v * (-.371f), old ? stone : casein, 0,
          old ? 10.f : 9.f);
    for (float k : {-1.f, 1.f}) {
        s.rod(pt(.24f * k, 1.2f), pt(.31f * k, .78f, .14f), .091f, rust);
        s.rod(pt(.13f * k, .7f), pt(.13f * k, 0), .11f, green);
        s.rod(pt(.16f * k, 1.31f, .09f), pt(.04f * k, 1.19f, .17f), .037f, coal);
        s.rod(pt(.234f * k, 1.158f, .016f), pt(.30f * k, .915f, .09f), .095f, 0x926431);
        s.add(Cube, pt(k * .123f, .987f, .174f), u * .148f, h * .106f, v * .03f, 0x7a5425);
    }
    s.rod(pt(0, 1.22f, .17f), pt(0, .67f, .17f), .014f, coal);
}
static void hallway(Scene &s, float center, float start) {
    for (int i = 0; i < 5; i++)
        for (float side : {-1.f, 1.f}) {
            V p{center + side * 1.47f, 1.25f, start + 1.7f + i * 3};
            s.box(p, {.12f, 2.5f, 1.56f}, coal);
            p.x -= side * .08f;
            s.box(p, {.08f, 2.39f, 1.42f}, green);
            s.box(p + V{0, .46f, 0}, {.09f, .33f, .58f}, coal);
            s.box(p + V{-side * .09f, -.19f, .57f}, {.15f, .06f, .19f}, steel);
            s.box(p + V{-side * .04f, .97f, -.54f}, {.047f, .074f, .16f}, i == 3 ? red : white, .86f);
            s.box(p + V{-side * .04f, .45f, 0}, {.023f, .24f, .48f}, 0x375559, .18f);
            s.box(p + V{-side * .04f, -.67f, 0}, {.029f, .026f, 1.31f}, rust);
            for (int j = 0; j < 5; j++)
                s.box(p + V{0, -.9f + j * .044f, 0}, {.095f, .022f, .59f}, coal);
            s.label(p + V{-.12f * side, .11f, 0}, num(37 + i * 2 + (side > 0)), casein, .18f);
        }
}
static void quarters(Scene &s) {
    // Articulated reading lamp, mounted at the edge of the bunk.
    V foot{-2.88f, .93f, 3.59f}, joint{-2.94f, 1.54f, 3.53f}, neck{-2.73f, 1.69f, 3.21f};
    s.rod(foot - V{0, .03f, 0}, foot, .126f, coal);
    for (float dx : {-.023f, .023f}) {
        V d{dx, 0, 0};
        s.rod(foot + d, joint + d, .012f, steel);
        s.rod(joint + d, neck + d, .012f, steel);
    }
    for (V p : {foot, joint, neck})
        s.ball(p, {.073f, .073f, .073f}, rust);
    for (int i = 0; i < 8; ++i) {
        V p = neck - V{0, i * .018f, 0};
        s.rod(p, p - V{0, .019f, 0}, .068f + i * .014f, i == 7 ? rust : green);
    }
    s.ball(neck - V{0, .145f, 0}, {.211f, .09f, .211f}, 0xffcf85, 1);
    // Window hardware, draw cords and a folded blanket.
    for (float z : {.085f, 1.49f, 2.913f})
        s.box({-4.315f, 1.85f, z}, {.047f, 1.56f, .045f}, steel);
    s.box({-4.30f, 1.065f, 1.5f}, {.24f, .061f, 3.2f}, steel);
    for (float z : {.245f, 2.71f}) {
        s.rod({-4.248f, 2.63f, z}, {-4.248f, 1.79f, z}, .006f, casein);
        s.ball({-4.248f, 1.79f, z}, {.04f, .057f, .04f}, rust);
    }
    for (int i = 0; i < 3; ++i)
        s.box({-3.67f, .94f + .066f * i, .4f}, {1.167f, .074f, .64f - i * .023f}, 0x526b64);
    for (float z : {.24f, .30f}) {
        s.box({-3.67f, 1.111f, z}, {1.135f, .008f, .031f}, casein);
        s.box({-3.085f, 1.01f, z}, {.009f, .175f, .031f}, casein);
    }
    // Coat rail, collar, reflective cuffs and breast pockets.
    s.rod({-1.74f, 2.65f, 3.77f}, {-1.08f, 2.65f, 3.77f}, .031f, steel);
    s.rod({-1.42f, 2.65f, 3.77f}, {-1.42f, 2.35f, 3.72f}, .017f, coal);
    for (float sign : {-1.f, 1.f}) {
        V collar{-1.42f + sign * .119f, 2.36f, 3.64f};
        s.rod(collar, {-1.42f, 2.21f, 3.618f}, .036f, 0x784421);
        s.box({-1.42f + sign * .135f, 2.064f, 3.643f}, {.167f, .153f, .049f}, 0x926035);
        s.box({-1.42f + sign * .135f, 2.115f, 3.615f}, {.174f, .05f, .012f}, rust);
        s.rod({-1.42f + sign * .34f, 1.62f, 3.72f}, {-1.42f + sign * .35f, 1.56f, 3.72f}, .094f, casein);
    }
    // Light the doorway without obstructing the route.
    s.box({0, 2.897f, 3.825f}, {2.05f, .18f, .235f}, coal);
    s.box({0, 2.876f, 3.698f}, {1.68f, .043f, .032f}, white, .88f);
    s.box({1.26f, 1.914f, 3.827f}, {.571f, .35f, .06f}, green);
    s.box({1.26f, 1.746f, 3.788f}, {.54f, .025f, .018f}, rust);
}
static void pipes(Scene &s, float x, float z, float end, float y) {
    for (int j = 0; j < 4; j++) {
        float dx = x + j * .32f;
        s.rod({dx, y, z}, {dx, y, end}, .141f, coal);
        for (float a = z; a < end; a += 2.6f)
            s.rod({dx, y, a}, {dx, y, a + .068f}, .162f, steel);
    }
}
void Map::geometry(Scene &s) {
    auto b = [&](V p, V d, int c, float a = 0) { s.box(p, d, c, a); };
    float t = time;
    if (train()) {
        transit(s);
        return;
    }
    if (final()) {
        film(s);
        return;
    }
    if (inYard()) {
        yard(s);
        devices(s);
        return;
    }
    bool service = place == Place::Service, works = place == Place::Works;
    for (auto &a : solids) {
        if (a.top() <= 0)
            continue;
        if ((service || works) && a.c.z == trainDoor().z)
            continue;
        if (!service && !works && a.c.z >= 34)
            continue;
        if (service && a.d.z == 19) {
            s.rod({a.c.x, .95f, 50}, {a.c.x, .95f, 69}, .055f, rust);
            for (float z = 50; z < 69; z += 1.55f)
                b({a.c.x, .45f, z}, {.078f, .9f, .078f}, steel);
            continue;
        }
        if (place == Place::Ward && a.c.x == 3.33f)
            continue;
        if (a.c.x == 9.85f || a.c.z == 29.77f)
            continue;
        b(a.c, a.d, a.d.y >= 3.9f ? stone : green);
        if (a.d.y >= 3.9f) {
            V d = {a.d.x + .042f, .92f, a.d.z + .042f};
            b({a.c.x, .48f, a.c.z}, d, green);
            d.y = .055f;
            b({a.c.x, 1.064f, a.c.z}, d, green);
            d.y = .17f;
            b({a.c.x, .09f, a.c.z}, d, coal);
        }
    }
    for (auto &r : rooms) {
        float cx = (r.x1 + r.x2) / 2, cz = (r.z1 + r.z2) / 2, w = r.x2 - r.x1, d = r.z2 - r.z1;
        if (r.z1 == 34) {
            b({4, -.09f, 42}, {18, .18f, 18}, steel);
            continue;
        }
        bool span = r.z1 == 50;
        if (span) {
            b({4, -5, 59}, {22, .5f, 19}, coal);
            for (float side : {-1.f, 1.f})
                b({4 + side * 9, 0, 59}, {1, 12, 19}, coal);
            b({4, 5, 59}, {20, 1, 19}, coal);
            for (float z = 50; z < 69; z += 2)
                for (float side : {-1.f, 1.f}) {
                    V p{4 + side * 2, -1, z};
                    s.rod(p, p + V{side * 2, 5, 0}, .15f, steel);
                    s.rod(p, p + V{side * 2, 5, 2}, .087f, steel);
                    b(p + V{0, 1.89f, 0}, {.07f, .08f, .24f}, red, 1);
                }
        } else
            b({cx, 4.12f, cz}, {w, .24f, d}, coal);
        for (float z = r.z1; z < r.z2; z += 1) {
            float gap = span && z >= 51 && z < 61 ? (segment == 6 && complete  ? 0
                                                     : segment == 6 && ready() ? pair[0].ratio()
                                                                               : 1)
                                                  : 0;
            float drop = gap * (1.1f + fabsf(sinf(z)) * 1.4f);
            b({cx, -.112f - drop, z + .5f}, {w, .22f, .986f}, span ? steel : 0x555e5d);
            if (span)
                for (float l : {-1.f, 1.f})
                    b({4 + l * 1.25f, .012f - drop, z + .5f}, {.06f, .035f, .96f}, rust);
        }
        if (!span) {
            pipes(s, r.x1 + .26f, r.z1, r.z2, 3.51f);
            for (float x = r.x1 + .53f; x < r.x2; x += 6) {
                for (float z = r.z1 + 1.74f; z < r.z2; z += 5.3f) {
                    V p{w < 4 ? cx : x + .52f, 3.5f, z};
                    b(p, {.44f, .19f, 1.8f}, coal);
                    for (float dx : {-.093f, .093f})
                        s.rod(p + V{dx, -.12f, -.78f}, p + V{dx, -.12f, .78f}, .05f, white,
                              .85f + .12f * sinf(t * 29 + z));
                }
            }
            for (float z = r.z1; z < r.z2; z += 3.1f)
                for (float side : {-1.f, 1.f})
                    b({cx + (w * .5f - .092f) * side, 1.98f, z}, {.13f, 3.96f, .18f}, steel);
        }
    }
    for (size_t i = 1; i < route.size(); i++) {
        V v = route[i] - route[i - 1];
        float dist = v.length();
        if (route[i].z >= 50 || route[i].z > 18 && place == Place::Ward)
            continue;
        for (float a = .2f; a < dist; a += .69f) {
            V dir = v.unit(), side{dir.z, 0, -dir.x};
            s.add(Cube, route[i - 1] + dir * a + V{0, .005f, 0}, side * .075f, {0, .01f, 0}, dir * .51f,
                  rust, .17f);
        }
    }
    if (service) {
        hallway(s, 0, 4);
        quarters(s);
        b({-3.7f, .698f, 1.25f}, {1.35f, .24f, 2.75f}, stone);
        b({-3.7f, .881f, 2.29f}, {1.18f, .23f, .53f}, casein);
        for (int j = 0; j < 11; j++)
            b({-3.7f, .84f, .036f + j * .172f}, {1.32f, .127f, .17f}, 0x596369);
        b({-4.46f, 1.85f, 1.5f}, {.16f, 1.72f, 3.21f}, coal);
        s.add(Cube, {-4.354f, 1.85f, 1.5f}, {0, 0, -2.98f}, {0, 1.51f, 0}, {.02f, 0, 0}, white, 0, 3);
        for (int i = 0; i < 7; i++)
            b({-4.29f, 2.54f - .063f * i, 1.5f}, {.06f, .042f, 3}, steel);
        b({-2.13f, .867f, 3.35f}, {1.79f, .075f, 1.11f}, steel);
        photo(s, {-2, 1.16f, 3.19f}, .61f);
        b({-2.23f, 1.956f, 3.834f}, {.72f, .88f, .048f}, casein);
        s.label({-2.23f, 2.18f, 3.792f}, L"지상 복귀  /  24", coal, .068f);
        for (int i = 0; i < 30; i++)
            b({-2.51f + .093f * (i % 7), 2.05f - .094f * (i / 7), 3.797f}, {.058f, .053f, .023f},
              i == 23 ? red : stone);
        b({-3.61f, 1.42f, 3.44f}, {1.04f, 2.84f, .79f}, green);
        b({-1.42f, 1.84f, 3.74f}, {.53f, 1.14f, .16f}, rust);
        for (float side : {-1.f, 1.f})
            s.rod({-1.42f + side * .26f, 2.24f, 3.73f}, {-1.42f + side * .37f, 1.38f, 3.72f}, .091f,
                  rust);
        for (int side : {-1, 1}) {
            b({side * 1.04f, 1.51f, 3.85f}, {.115f, 3.05f, .24f}, coal);
            b({-3.62f + side * .24f, 1.41f, 3.028f}, {.452f, 2.62f, .065f}, 0x52605a);
            b({-3.62f + side * .09f, 1.44f, 2.97f}, {.045f, .248f, .072f}, steel);
            for (int j = 0; j < 6; j++)
                b({-3.62f + side * .24f, 2.28f + j * .044f, 2.99f}, {.28f, .02f, .022f}, coal);
            for (int j = 0; j < 2; j++)
                s.rod({-3.7f + side * .636f, .1f, .06f + j * 2.4f},
                      {-3.7f + side * .636f, 1.03f, .06f + j * 2.4f}, .044f, steel);
        }
        b({0, 3.54f, 4}, {2.12f, 1.08f, .24f}, stone);
        b({-1.42f, 1.85f, 3.64f}, {.54f, .051f, .017f}, casein);
        b({-1.42f, 1.79f, 3.61f}, {.018f, 1.06f, .018f}, coal);
        b({-2.21f, .52f, 2.45f}, {.69f, .117f, .63f}, green);
        for (float side : {-.28f, .28f}) {
            s.rod({-2.21f + side, 0, 2.19f}, {-2.21f + side, 1.06f, 2.19f}, .027f, steel);
            s.rod({-2.21f + side, 0, 2.68f}, {-2.21f + side, .5f, 2.68f}, .027f, steel);
        }
        b({-2.21f, .91f, 2.19f}, {.66f, .35f, .108f}, green);
        s.rod({-2.71f, .92f, 3.19f}, {-2.71f, 1.14f, 3.19f}, .096f, steel);
        for (int j = 0; j < 4; j++)
            b({-2.45f, .92f + j * .039f, 3.22f}, {.25f, .036f, .31f}, j % 2 ? casein : green);
        s.label({1.24f, 1.9f, 3.76f}, L"037", white, .22f);
        b({-2.15f, .945f, 25}, {2.63f, .11f, 1.26f}, steel);
        if (!tool)
            s.instrument(Game{}, {-2.16f, 1.34f, 25}, 2.05f);
        if (!tool)
            s.label({-2.1f, 1.93f, 25}, L"T–01   /   정비 장비", white, .194f);
        s.label({4, 2.95f, 31.72f}, L"화물 운송실  ↑", white, .226f);
        if (tool && cam.eye.z < 31)
            s.label({.94f, 2.46f, 26.61f}, L"우측 통로  →", white, .21f);
        for (int i = 0; i < 6; i++) {
            float z = 33.6f + i * 2.78f;
            b({-3, 1.27f, z}, {3.3f, 2.48f, 2.53f}, green);
            for (int j = 0; j < 9; j++)
                b({-4.52f + .37f * j, 1.24f, z - 1.28f}, {.072f, 2.36f, .076f}, steel);
        }
        if (player.p.z > 30) {
            float lift = complete || segment >= 6 ? 1 : ready() ? pair[1].ratio() : 0;
            float cargoY = 2.42f + lift * .88f;
            b({.6f, cargoY, 42}, {2.18f, 1.22f, 2.1f}, rust);
            for (float side : {-1.f, 1.f}) {
                float x = .6f + side * .87f;
                s.rod({x, cargoY, 41.3f}, {x, 4.02f, 41.3f}, .041f, coal);
                b({x, cargoY, 40.932f}, {.125f, 1.23f, .065f}, steel);
                b({x, cargoY - .38f, 40.89f}, {.181f, .16f, .035f}, coal);
                for (float h : {.78f, 1.86f})
                    b({4 + side * 3.4f, h, 41}, {1.94f, .095f, .12f}, rust);
                for (int i = 0; i < 7; i++)
                    b({4 + side * 3.4f + (i - 3) * .25f, 1.26f, 41}, {.063f, 2.46f, .073f}, steel);
            }
            float gateY = 1.75f + lift * 4;
            b({4, gateY, 46.88f}, {7, 3.58f, .24f}, steel);
            for (int i = -4; i <= 4; i++)
                b({4, gateY + i * .38f, 46.736f}, {6.79f, .32f, .073f}, 0x344e53);
            for (int i = -9; i <= 9; i++)
                s.add(Cube, {4 + i * .34f, gateY - 1.55f, 46.68f}, {.16f, 0, 0}, {.17f, .28f, 0},
                      {0, 0, .052f}, rust);
            for (float side : {-1.f, 1.f}) {
                b({4 + side * 3.31f, 1.87f, 46.64f}, {.25f, 3.78f, .33f}, coal);
                b({4 + side * 3.31f, 2.87f, 46.453f}, {.088f, 1.07f, .046f}, lift == 1 ? cyan : red,
                  .9f);
            }
            b({4, gateY, 46.64f}, {2.72f, .79f, .12f}, coal);
            s.label({4, gateY, 46.55f}, L"07    /    화물 승강기", casein, .232f);
        }
        platform(s);
    } else if (works) {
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
            s.add(Cube, p + axis * .79f, side * .21f + V{0, 0, .099f}, axis * .91f, {0, 0, .033f},
                  steel);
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
    } else
        archive(s);
    devices(s);
}
void Map::devices(Scene &s) {
    if (ready()) {
        for (int i = 0; i < int(pair.size()); ++i) {
            V p = pair[i].base.c;
            float k = seat() ? .46f : 1;
            if (size_t(i) < s.cellLights.size())
                s.cellLights[i] = {p.x, p.y, p.z, (i ? 1.f : -1.f) * pair[i].ratio() * k};
            s.tag = tx.past == i ? 1.f : tx.future == i ? 2.f : 0.f;
            int col = complete ? white : i ? amber : cyan;
            s.rod(p - V{0, .79f * k, 0}, p + V{0, .79f * k, 0}, .47f * k, coal);
            s.rod({p.x, 0, p.z}, p - V{0, .77f * k, 0}, .15f * k, steel);
            ring(s, {p.x, .055f, p.z}, .29f * k, .053f, coal, 0, 16);
            for (int j = 0; j < 10; j++) {
                V q = p + V{0, (-.55f + j * .12f) * k, 0};
                s.rod(q, q + V{0, .081f * k, 0}, .48f * k, j < 10 * pair[i].ratio() ? col : steel,
                      j < 10 * pair[i].ratio() ? .81f : .08f);
            }
            for (float dy : {-.74f, .69f}) {
                ring(s, p + V{0, k * dy, 0}, .48f * k, .055f * k, inYard() ? col : steel,
                     inYard() ? .72f : 0, 16);
                ring(s, p + V{0, k * dy * .914f, 0}, .482f * k, .014f * k, col, .47f, 24);
            }
            for (int j = 0; j < 4; j++) {
                float a = pi * (.25f + .5f * j);
                V q = p + V{cosf(a), 0, sinf(a)} * (.501f * k);
                s.rod(q - V{0, .73f * k, 0}, q + V{0, .71f * k, 0}, .025f * k, steel);
                for (float y : {-.59f, .55f})
                    s.rod(q + V{0, y * k, 0}, q + V{0, (y + .07f) * k, 0}, .044f * k, rust);
            }
            s.tag = 0;
            Str name = pair[i].name;
            if (inYard())
                name += L"   " + num(pair[i].ms / 1000) +
                        (i == 1   ? L" / 2초"
                         : i == 2 ? L" / 3초"
                                  : L"초");
            s.label(p + V{0, k * 1.06f, 0}, name, col, k * .16f);
            int delta = tx.active() ? 0 : tx.limit(pair);
            if (delta && (tx.past == i || tx.future == i)) {
                s.pass = Ghost;
                s.alpha = .44f;
                float q = (pair[i].ms + (tx.past == i ? -delta : delta)) / 5000.f;
                s.rod(p - V{0, k * .58f, 0}, p + V{0, k * (1.18f * q - .562f), 0}, .537f * k, col, 1);
                s.alpha = 1;
                s.pass = Opaque;
            }
        }
        if (tx.paired()) {
            V a = pair[tx.past].base.c, bp = pair[tx.future].base.c, last = a;
            for (int j = 1; j <= 60; j++) {
                float f = j / 60.f;
                V q = mix(a, bp, f) + V{0, sinf(pi * f) * (seat() ? .24f : .77f), 0};
                s.rod(last, q, tx.active() ? .028f : .014f,
                      fmodf(f + 1 - fmodf(time, 1.f), 1.f) < .09f ? white
                      : f < .5f                                   ? cyan
                                                                  : amber,
                      1);
                last = q;
            }
        }
    }
    if (tool && !boarding && !seat() && !(place == Place::Ward && cam.eye.z > 20)) {
        s.pass = Device;
        Game state;
        state.tx = tx;
        state.t = time;
        s.instrument(state, {.328f, -.213f, .54f}, .73f);
        s.pass = Opaque;
    }
}
void Map::archive(Scene &s) {
    for (int i = 0; i < 5; i++) {
        V p{0, 0, 2 + i * 1.68f};
        for (float side : {-1.f, 1.f}) {
            V d = p + V{side * 2.84f, 1.32f, 0};
            if (side > 0 && i >= 3)
                continue;
            s.box(d, {.13f, 2.63f, 1.47f}, green);
            s.box(d + V{-side * .08f, .41f, 0}, {.066f, .32f, .68f}, coal);
            s.ball(d + V{-.11f * side, .83f, -.41f}, {.08f, .08f, .08f}, red, 1);
        }
    }
    s.label({0, 2.44f, 10.91f}, L"중앙 원자로  /  통행 중단", red, .26f);
    for (int j = 0; j < 13; j++)
        s.rod({-2.66f, 0, 10.83f - j * .023f}, {1.72f + j * .14f, 1.25f + .14f * j, 10.83f - j * .023f},
              .102f, steel);
    s.label({6.98f, 2.8f, 15.69f}, L"정비 우회로", casein, .22f);
    for (int j = 0; j < 6; j++) {
        V d{8.79f, 1.77f, 2.4f + j * 1.74f};
        s.box(d, {.23f, 2.03f, 1.6f}, coal);
        for (int k = 0; k < 6; k++)
            s.box(d + V{-.13f, (k - 3) * .177f, 0}, {.05f, .06f, 1.41f}, steel);
        s.label(d + V{-.21f, .77f, 0}, L"창면  /  0" + num(37 + j), casein, .12f);
    }
    for (int i = 0; i < 3; i++) {
        V p{3.33f, 0, 23 + i * 2.2f};
        s.rod(p, p + V{0, 3.65f, 0}, .82f, 0x18352e);
        for (float y : {.24f, .48f, 3.27f, 3.54f}) {
            s.rod(p + V{0, y, 0}, p + V{0, y + .155f, 0}, .91f, steel);
            ring(s, p + V{0, y, 0}, .89f, .052f, coal, 0, 22);
        }
        for (int j = 0; j < 7; j++) {
            float a = .94f + j * .123f;
            V x = p + V{.83f * sinf(a), 1.26f + .35f * sinf(j * 1.72f), .83f * cosf(a)};
            s.rod(x, x + V{.019f, .28f + .17f * cosf(j * 3.f), -.131f}, .006f, casein, .37f);
        }
    }
    if (cam.eye.z > 15 && cam.eye.z < 33) {
        for (int row = 0; row < 9; row++)
            for (int col = 0; col < 23; col++) {
                V p{9.71f, .334f + row * .39f, 22.32f + col * .33f};
                s.box(p, {.069f, .375f, .318f}, casein);
                s.add(Cube, p - V{.04f, 0, 0}, {0, 0, .301f}, {0, .322f, 0}, {-.008f, 0, 0}, casein, 0,
                      2);
            }
        for (int j = 0; j < 9; j++) {
            V p{5.84f + .59f * j, 1.64f, 29.41f};
            s.box(p, {.41f, 1.14f, .19f}, 0x716548);
            s.box(p + V{0, .21f, -.103f}, {.41f, .042f, .022f}, casein);
            s.rod(p + V{0, .56f, 0}, p + V{0, 1.17f, 0}, .019f, steel);
            for (float a : {-1.f, 1.f})
                s.box(p + V{a * .108f, -.961f, 0}, {.185f, .91f, .22f}, 0x716548);
            for (float a : {-1.f, 1.f})
                s.rod(p + V{a * .17f, .53f, 0}, p + V{a * .26f, -.26f, -.02f}, .082f, steel);
        }
    }
    if (cam.eye.z < 20)
        return;
    V chair{4, 0, 42};
    for (int i = 0; i < 48; i++) {
        float a = 2 * pi * i / 48;
        if (cosf(a) < -.967f)
            continue;
        V n{sinf(a), 0, cosf(a)}, u{cosf(a), 0, -sinf(a)};
        s.add(Cube, chair + n * 8.14f + V{0, 6, 0}, u * 1.13f, {0, 12, 0}, n * .18f, steel, 0, 5);
        for (int j = 0; j < 12; j++) {
            V p = chair + n * 7.9f + V{0, .5f + j * .97f, 0};
            s.add(Cube, p, u * 1.1f, {0, .067f, 0}, n * .4f, coal);
            for (int k = 0; k < 4; k++) {
                V q = p + u * (k * .245f - .37f) + V{0, .42f, 0};
                s.add(Cube, q, u * .206f, {0, .78f, 0}, n * .18f, 0x56605f);
                s.box(q - n * .13f, {.045f, .032f, .044f}, (j * 11 + i + k) % 29 ? green : red,
                      (j * 11 + i + k) % 29 ? .16f : 1.f);
            }
        }
    }
    s.rod({4, 11.82f, 42}, {4, 12, 42}, 8.3f, coal);
    s.rod(chair, chair + V{0, .143f, 0}, 1.81f, steel);
    s.rod(chair, chair + V{0, .67f, 0}, .31f, coal);
    for (float r : {1.92f, 3.1f, 6.48f})
        ring(s, chair, r, .043f, steel);
    s.box({4, .74f, 42}, {1.04f, .27f, .93f}, green);
    s.box({4, 1.33f, 42.41f}, {.94f, 1.48f, .28f}, green);
    for (float x : {3.46f, 4.54f}) {
        s.rod({x, .28f, 42}, {x, 1.02f, 42}, .076f, steel);
        s.box({x, 1.04f, 42}, {.266f, .163f, .94f}, coal);
        s.box({x, 1.06f, 41.72f}, {.28f, .19f, .107f}, rust);
    }
    for (float h : {1.07f, 1.68f}) {
        s.box({4, h, 42.231f}, {.958f, .125f, .103f}, 0x533925);
        s.box({4.168f, h, 42.17f}, {.15f, .134f, .035f}, steel);
    }
    s.box({4, 1.95f, 42.19f}, {.667f, .35f, .27f}, green);
    for (float a : {-1.f, 1.f}) {
        s.rod({4 + a * .53f, .94f, 41.53f}, {4 + a * .53f, 1.14f, 41.53f}, .126f, steel);
        s.rod({4 + a * .56f, 2.54f, 42}, {4 + a * .51f, 2.11f, 42}, .103f, coal);
        s.box({4 + a * .451f, 2.11f, 42}, {.187f, .31f, .33f}, steel);
    }
    s.box({5.78f, 1.21f, 41}, {.94f, .8f, .67f}, coal);
    s.box({5.78f, 1.24f, 40.65f}, {.8f, .6f, .05f}, 0x6a9384, .57f);
    s.rod({5.78f, 0, 41}, {5.78f, 1, 41}, .096f, steel);
    for (int i = 0; i < 18; i++) {
        float a = i * pi / 9;
        V n = {sinf(a), 0, cosf(a)};
        V q = chair + n * .76f + V{0, 2.78f, 0}, r = chair + n * 1.58f + V{0, 4.55f, 0};
        s.rod(q, r, .095f, coal);
        s.rod(q + (r - q) * .33f, q + (r - q) * .62f, .128f, steel);
        s.rod(q, q - n * .21f - V{0, .45f, 0}, .037f, casein);
        s.rod(r, chair + n * 3 + V{0, 9, 0}, .21f, coal);
        if (i % 3 == 0)
            s.rod(chair + n * 1.4f, chair + n * 7.73f, .052f, coal);
    }
    ring(s, {4, 2.78f, 42}, .76f, .125f, steel);
    ring(s, {4, 4.55f, 42}, 1.58f, .31f, coal);
    s.rod({4, 4.58f, 42}, {4, 4.67f, 42}, .62f, white, 1);
}
} // namespace dot
