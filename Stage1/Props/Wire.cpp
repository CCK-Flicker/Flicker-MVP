#include "../Art.h"
namespace dot::stage1 {
namespace {
// The live needle tracks the repair, including a brief overshoot at power-on.
void meter(Scene &s, float power, float elapsed) {
    V c{0.f, .232f, -.035f};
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
    for (float x : {-.39f, -.27f})
        conduit(s, {x, .42f, .30f}, {x, 1.25f, .30f}, .043f, trim);
    for (float x : {-.35f, .35f})
        conduit(s, {x, -.72f, .24f}, {x, -.39f, .24f}, .034f, brass);
    s.box({0.f, 0, .27f}, {1.23f, .94f, .46f}, enamel, 0, 11);
    s.box({0.f, 0, .03f}, {1.155f, .855f, .041f}, 0x314550, 0, 11);
    s.box({0.f, -.147f, .006f}, {.91f, .43f, .022f}, dark);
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
        s.box({x, .08f, -.05f}, {.14f, .34f, .18f}, alloy);
        s.rod({x, .08f, -.07f}, {x - sign * .14f, .08f, -.07f}, .1f, 0x1d2933);
        for (int i = 0; i < 3; i++) {
            V p{x - sign * (.075f + i * .03f), .08f, -.07f};
            s.rod(p, p - V{sign * .017f, 0, 0}, .103f - .008f * i, i == 2 ? brass : trim);
        }
        s.tag = m.state == Wake ? 1.f : 0;
        V prev{x - sign * .12f, .08f, -.07f};
        for (int i = 1; i <= 12; i++) {
            float u = i / 12.f;
            V p = {x - sign * u * (.395f + .137f * t),
                   .08f - .088f * sinf(u * pi / 2) - (.27f - sign * .08f) * (1 - t) * u * u,
                   -.07f - .03f * u};
            s.rod(prev, p, .049f, 0xf4b244, .1f);
            s.ball(p, {.098f, .098f, .098f}, 0xf4b244, .1f);
            prev = p;
        }
        if (t < 1)
            for (float k : {-.032f, 0.f, .032f})
                s.rod(prev, prev + V{-.059f * sign, -.115f + k, k} * (1 - t), .012f, 0xf88434, .45f);
        s.tag = 0;
    }
}
} // namespace
const Prop props::wire{S1_Wire, L"전선", {1.24f, .96f, .36f}, draw};
} // namespace dot::stage1
