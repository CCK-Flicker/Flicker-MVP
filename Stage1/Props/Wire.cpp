#include "../Art.h"
namespace dot::stage1 {
namespace {
// The live needle tracks the repair, including a brief overshoot at power-on.
void meter(Scene &s, float power, float elapsed) {
    V c{0.f, .232f, -.035f};
    s.rod(c, c + V{0, 0, .063f}, .151f, brass, 0, finish::brass);
    s.rod(c, c - V{0, 0, .01f}, .138f, dark);
    c.z -= .015f;
    s.rod(c, c + V{0, 0, .008f}, .122f, 0xe5dbbb, .065f);
    for (int i = -24; i <= 24; ++i) {
        if (i % 5 == 0)
            continue;
        V dir{sinf(i * .056f), cosf(i * .056f), 0};
        s.rod(c + dir * .101f, c + dir * .111f, .0014f, i > 15 ? 0x99291c : dark);
    }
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
    s.rod(c - V{0, 0, .016f}, c - V{0, 0, .014f}, .01f, brass, 0, finish::brass);
    for (int i = -1; i <= 1; ++i)
        s.box(c + V{0, -.064f + .012f * i, .005f}, {.061f - .019f * abs(i), .004f, .004f}, trim);
}
void powerBox(Scene &s, const Room &m, float t) {
    for (float x : {-.39f, -.27f})
        conduit(s, {x, .42f, .30f}, {x, 1.25f, .30f}, .043f, trim);
    for (float x : {-.35f, .35f})
        conduit(s, {x, -.72f, .24f}, {x, -.39f, .24f}, .034f, brass);
    s.box({0.f, 0, .27f}, {1.23f, .94f, .46f}, enamel, 0, 11);
    s.box({0.f, 0, .03f}, {1.155f, .855f, .041f}, 0x314550, 0, 11);
    s.box({0.f, -.147f, .006f}, {.91f, .43f, .022f}, dark);
    // Recessed ribbed insulator behind the live cable.
    for (int i = -5; i <= 5; ++i)
        s.box({.077f * i, -.146f, -.008f}, {.027f, .367f, .013f}, 0x273442);
    for (float side : {-1.f, 1.f}) {
        V plate{.331f * side, -.281f, -.023f};
        s.box(plate, {.148f, .092f, .018f}, coal);
        s.box(plate - V{0, 0, .012f}, {.076f, .012f, .006f}, ivory);
        if (side > 0)
            s.box(plate - V{0, 0, .012f}, {.012f, .066f, .007f}, ivory);
    }
    meter(s, t, m.since);
    for (float side : {-1.f, 1.f}) {
        float x = side * .525f;
        for (float y : {-.375f, .374f})
            bolt(s, {x, y, .008f});
        for (int i = 0; i < 6; i++)
            s.box({side * (.21f + i * .04f), .316f, .007f}, {.018f, .1f, .017f}, coal);
    }
    for (int i = 0; i < 5; i++) {
        bool on = t * 5 > i;
        s.box({-.18f + i * .09f, -.382f, -.003f}, {.073f, .019f, .03f},
              on  ? mint
              : i ? trim
                  : orange,
              on  ? .95f
              : i ? 0
                  : .78f);
    }
}
void draw(Scene &s, const Room &m) {
    float t = m.progress(S1_Wire);
    powerBox(s, m, t);
    // A single broken cable bows down on either side of the gap.
    for (float sign : {-1.f, 1.f}) {
        float x = sign * .53f;
        s.box({x, .08f, -.05f}, {.129f, .309f, .139f}, 0x727976, 0, 11);
        for (float dy : {-.117f, .117f})
            bolt(s, {x, .08f + dy, -.119f});
        s.rod({x, .08f, -.106f}, {x - sign * .144f, .08f, -.106f}, .069f, 0x171f21, 0, finish::rubber);
        for (int i = 0; i < 5; i++) {
            V p{x - sign * (.053f + i * .022f), .08f, -.106f};
            s.rod(p, p - V{sign * .013f, 0, 0}, .084f - .006f * i, i == 0 ? brass : 0x2e3534, 0,
                  i == 0 ? finish::brass : finish::rubber);
        }
        s.tag = m.state == Wake ? 1.f : 0;
        V prev{x - sign * .143f, .08f, -.106f};
        for (int i = 1; i <= 20; i++) {
            float u = i / 20.f;
            V p = {sign * (.387f - .388f * u + .112f * (1 - t) * u * u),
                   .08f - .114f * sinf(u * pi / 2) * t - (.35f - sign * .072f) * (1 - t) * u * u,
                   -.106f - .046f * sinf(u * pi * .5f)};
            s.rod(prev, p, .032f, 0xc58a2d, 0, finish::rubber);
            s.model(Sphere, p, {.064f, .064f, .064f}, 0xc58a2d, finish::rubber);
            if (i == 5 || i == 7 || i == 19)
                s.rod(prev, p, .034f, i == 19 ? 0x673c20 : 0x303433, 0, finish::rubber);
            prev = p;
        }
        if (t < 1) {
            for (int j = 0; j < 7; ++j) {
                float a = j * 2 * pi / 7;
                V bend = prev + V{-.044f * sign + .022f * cosf(a), -.068f, .025f * sinf(a)} * (1 - t);
                V tip = bend +
                        V{-.035f * sign + .039f * cosf(a), -.052f + .024f * sinf(a), .013f * sinf(a)} *
                            (1 - t);
                s.rod(prev, bend, .009f, 0xca682e, .16f);
                s.rod(bend, tip, .006f, j % 2 ? 0xffac55 : 0xd97231, .31f);
            }
        }
        s.tag = 0;
    }
}
} // namespace
const Prop props::wire{S1_Wire, L"전선", {1.24f, .96f, .36f}, draw};
} // namespace dot::stage1
