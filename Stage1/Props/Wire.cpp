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
    meter(s, t, m.state == Pair1Completed ? m.since : 0.f);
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
    const float selected = s.tag;
    s.tag = 0;
    powerBox(s, m, t);
    s.tag = selected;
    constexpr int jackets[] = {0x2082fa, 0xf13627, 0xf2efe0};
    float broken = 1 - t;
    for (float side : {-1.f, 1.f}) {
        // Rubber strain relief, brass compression nut and three exposed cores.
        V plug{side * .527f, .057f, -.12f}, axis{-side, 0, 0};
        s.box({plug.x, .057f, -.05f}, {.148f, .308f, .19f}, alloy, 0, 11);
        for (float y : {-.116f, .116f})
            bolt(s, {plug.x, plug.y + y, -.145f});
        s.rod(plug, plug + axis * .152f, .096f, coal, 0, finish::rubber);
        for (int i = 0; i < 4; ++i) {
            V p = plug + axis * (.037f + i * .029f);
            s.rod(p, p + axis * .018f, .114f - i * .004f, i ? trim : brass, 0,
                  i ? finish::rubber : finish::brass);
        }
        for (int k = 0; k < 3; ++k) {
            // The two helices share phase at the repaired seam. Loose ends splay apart.
            auto path = [&](float u) {
                float x = side * (.39f * (1 - u) + (.107f + .019f * k) * broken * u * u);
                float phase = k * (2 * pi / 3) + 24.f * x;
                float split = ease((u - .43f) * 1.76f) * broken;
                float bend = (1 - x * x / (.39f * .39f));
                float y = .057f - .103f * bend - (.096f + .025f * side) * split;
                float z = -.12f - .061f * bend;
                return V{x, y + .034f * (1 - split) * cosf(phase) + .098f * (k - 1) * split,
                         z + .034f * sinf(phase) - .019f * k * split};
            };
            V p = path(0);
            for (int j = 1; j <= 24; ++j) {
                V q = path(float(j) / 24);
                s.rod(p, q, .025f, jackets[k], 0, finish::rubber);
                s.model(Sphere, q, {.05f, .05f, .05f}, jackets[k], finish::rubber);
                p = q;
            }
            if (broken < .003f)
                continue;
            V tip = p + V{-side * (.052f + .009f * k), -.029f, -.009f} * broken;
            s.rod(p, tip, .013f * broken, 0xcb682e, .09f);
            for (int j = -3; j <= 3; ++j) {
                float a = j * 2.4f + k;
                V edge{0, .011f * cosf(a), .011f * sinf(a)};
                V end = tip + (V{-side * (.021f + .009f * sinf(a)), -.024f, -.011f} + edge * 2.7f) * broken;
                V strand = tip + edge * broken;
                s.rod(p + edge * broken, strand, .0038f * broken, 0xffae65, .17f);
                s.rod(strand, end, .0035f * broken, j % 2 ? 0xe58443 : 0xffbe77, .16f);
            }
        }
    }
}
} // namespace
const Prop props::wire{S1_Wire, L"전선", {1.24f, .96f, .52f}, draw};
} // namespace dot::stage1
