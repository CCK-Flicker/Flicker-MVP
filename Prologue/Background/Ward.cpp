#include "../Map.h"
namespace dot {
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
