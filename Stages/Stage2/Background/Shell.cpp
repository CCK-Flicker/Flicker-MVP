#include "../Art.h"

namespace dot::stage2 {
void panel(Scene &s, V p, V d, int color) {
    s.box(p, d, color, 0, finish::painted);
}
void bolts(Scene &s, float x, float y, float z) {
    for (float a : {-x, x})
        for (float b : {-y, y}) {
            s.rod({a, b, z}, {a, b, z - .014f}, .018f, alloy, 0, 11);
            s.box({a, b, z - .015f}, {.021f, .004f, .003f}, dark);
        }
}
void ring(Scene &s, V p, float r, int color, float width) {
    auto pt = [&](int i) { return p + V{r * cosf(i * pi / 10), r * sinf(i * pi / 10), 0}; };
    for (int i = 0; i < 20; ++i)
        s.rod(pt(i), pt(i + 1), width, color, 0, finish::brass);
}
void snow(Scene &s, V p, float r, int col) {
    for (int i = 0; i < 6; ++i) {
        V dir{cosf(pi * i / 3), sinf(pi * i / 3), 0};
        s.rod(p, p + dir * r, r * .064f, col, .32f);
        for (float side : {-1.f, 1.f})
            s.rod(p + dir * (r * .55f), p + dir * (r * .8f) + V{-dir.y, dir.x, 0} * (side * r * .21f),
                  r * .048f, col, .32f);
    }
}
void keyModel(Scene &s, V p, float u, bool wings) {
    ring(s, p, .068f * u, brass, .016f * u);
    s.rod(p - V{0, .068f * u, 0}, p - V{0, .256f * u, 0}, .018f * u, brass, .1f, finish::brass);
    for (int i = 0; i < 2; ++i)
        s.box(p + V{.024f, -.236f + .04f * i, 0} * u, V{.077f, .025f, .03f} * u, brass, .07f,
              finish::brass);
    if (wings)
        for (float a : {-1.f, 1.f})
            for (int i = 0; i < 3; ++i)
                s.rod(p + V{a * .064f, .03f - i * .024f, 0} * u,
                      p + V{a * (.176f - i * .023f), .09f - i * .04f, 0} * u, .013f * u, brass, .18f,
                      finish::brass);
}
void lamp(Scene &s, V p) {
    s.at(p, [](Scene &l) {
        panel(l, {0, .08f, 0}, {1.21f, .16f, .44f}, enamel);
        bolts(l, .52f, .046f, -.224f);
        l.box({0, -.028f, 0}, {1.13f, .06f, .39f}, brass, 0, finish::brass);
        l.box({0, -.077f, 0}, {1.02f, .066f, .31f}, 0xffdb89, 1.5f);
        for (float x : {-.52f, .52f})
            l.box({x, .11f, .22f}, {.058f, .24f, .54f}, trim);
    });
}
namespace {
void counter(Scene &s, float x, float w, float y) {
    panel(s, {x, y * .5f, 2.43f}, {w - .06f, y, .99f}, trim);
    s.box({x, y - .035f, 2.37f}, {w, .072f, 1.22f}, 0x97a9a8, 0, 11);
    s.box({x, y - .058f, 1.756f}, {w - .08f, .019f, .014f}, brass, 0, finish::brass);
    int count = int(w / .79f);
    float d = (w - .12f) / count;
    for (int i = 0; i < count; ++i) {
        float cx = x + (i - (count - 1) * .5f) * d;
        panel(s, {cx, y * .48f, 1.914f}, {d - .018f, y - .21f, .054f}, 0x304951);
        if (i % 3 == 0)
            for (int j = 0; j < 11; ++j)
                s.box({cx + (j - 5) * .046f, y * .48f, 1.883f}, {.023f, y - .36f, .016f}, coal);
        else {
            s.box({cx, y - .22f, 1.86f}, {.29f, .064f, .061f}, dark);
            s.rod({cx - .14f, y - .22f, 1.818f}, {cx + .14f, y - .22f, 1.818f}, .017f, brass, 0,
                  finish::brass);
        }
    }
}
void perforated(Scene &s) {
    panel(s, {0, 1.82f, 0}, {1.75f, .9f, .14f}, trim);
    s.box({0, 1.82f, -.08f}, {1.64f, .8f, .04f}, coal);
    for (int j = 0; j < 9; ++j)
        s.box({0, 1.49f + j * .082f, -.12f}, {1.55f, .038f, .07f}, alloy, 0, 11);
}
void gateway(Scene &s, float slide, bool elevator) {
    float opening = ease(slide);
    for (float side : {-1.f, 1.f}) {
        panel(s, {side * 1.116f, 1.31f, 0}, {.226f, 2.62f, .34f}, dark);
        panel(s, {side * 1.114f, 1.33f, -.18f}, {.135f, 2.56f, .056f}, trim);
        s.box({side * 1.044f, 1.31f, -.217f}, {.021f, 2.35f, .024f}, slide > 0 ? mint : orange, .75f);
        if (opening >= 1)
            continue;
        s.at({side * (.5f + opening * 1.03f), 1.25f, 0}, [&](Scene &l) {
            if (elevator) {
                panel(l, {}, {1, 2.5f, .122f}, 0x647883);
                panel(l, {0, 0, -.068f}, {.86f, 2.27f, .022f}, 0x405561);
            } else {
                // The raised ice basket can be seen from the hall before opening the door.
                panel(l, {0, -.5f, 0}, {1, 1.5f, .122f}, enamel);
                panel(l, {0, 1.08f, 0}, {1, .34f, .122f}, enamel);
                for (float x : {-.445f, .445f}) {
                    panel(l, {x, .58f, 0}, {.11f, .66f, .122f}, enamel);
                    panel(l, {x * .91f, .58f, -.07f}, {.047f, .68f, .072f}, trim);
                }
                for (float y : {.25f, .91f})
                    panel(l, {0, y, -.069f}, {.82f, .045f, .075f}, alloy);
                l.at({0, .58f, -.017f}, [](Scene &pane) {
                    pane.pass = Shell;
                    pane.alpha = .13f;
                    pane.box({}, {.777f, .631f, .025f}, 0x9bbdc5);
                });
            }
            for (float u : {-.39f, .39f})
                l.box({u, elevator ? 0.f : -.476f, -.087f}, {.017f, elevator ? 2.13f : 1.3f, .015f},
                      brass, 0, finish::brass);
            for (int i = -2; i <= 2; ++i)
                l.box({0, -.81f + i * .047f, -.091f}, {.49f, .018f, .021f}, dark);
            if (elevator)
                for (int j = 0; j < 3; ++j)
                    l.rod({-side * .5f, .04f + j * .13f, -.105f}, {side * .18f, .36f + j * .13f, -.105f},
                          .024f, brass, .17f, finish::brass);
            else
                snow(l, {0, -.247f, -.103f}, .198f, ivory);
            bolts(l, .34f, .99f, -.089f);
        });
    }
    panel(s, {0, 2.83f, 0}, {2.45f, .68f, .33f}, trim);
    panel(s, {0, 2.755f, -.179f}, {1.79f, .323f, .042f}, dark);
    s.box({0, 2.537f, -.153f}, {1.96f, .042f, .175f}, 0xffedbb, 1.2f);
}
} // namespace
void shell(Scene &s, const Room &m) {
    s.box({0, -.13f, 0}, {24, .2f, 6}, dark);
    s.box({0, 3.3f, 0}, {24, .22f, 6}, trim);
    for (int x = -12; x < 12; ++x) {
        float u = x + .5f;
        for (int z = -3; z < 3; ++z)
            s.box({u, -.046f, z + .5f}, {.994f, .092f, .994f}, 0x526470);
        for (float sign : {-1.f, 1.f}) {
            if (sign > 0 && fabsf(u) < 1)
                continue;
            s.at(
                {u, 0, sign * 3.08f},
                [](Scene &l) {
                    l.box({0, 1.6f, 0}, {.992f, 3.2f, .16f}, 0xabb4ad);
                    panel(l, {0, .64f, -.104f}, {.992f, 1.24f, .061f}, enamel);
                    l.box({0, 1.26f, -.14f}, {1, .07f, .072f}, trim, 0, 11);
                    l.box({0, 1.36f, -.094f}, {1, .028f, .034f}, enamel);
                    l.box({0, .21f, -.139f}, {1, .026f, .026f}, 0x81cdda, .51f);
                    l.box({0, .083f, -.114f}, {1, .16f, .11f}, dark);
                    l.at({0, 2.04f, -.08f}, [](Scene &p) { bolts(p, .43f, .55f, 0); });
                },
                sign > 0 ? 0 : 2);
        }
    }
    for (float x : {-8.f, 0.f, 8.f}) {
        for (float a : {-1.f, 1.f}) {
            for (float y : {2.72f, 2.85f}) {
                s.rod({x - 4, y, a * 2.85f}, {x + 4, y, a * 2.85f}, .045f, alloy, 0, 11);
                for (int i = -3; i <= 3; i += 2)
                    s.rod({x + i - .032f, y, a * 2.85f}, {x + i + .032f, y, a * 2.85f}, .062f, brass, 0,
                          finish::brass);
            }
            s.at({x + a * 2.38f, 0, -2.9f}, perforated, 2);
            for (float b : {-1.f, 1.f}) {
                s.box({x + a * 1.86f, 3.13f, b * 1.45f}, {.69f, .115f, 2.68f}, dark);
                for (float dx : {-.14f, .14f})
                    s.box({x + a * 1.86f + dx, 3.062f, b * 1.45f}, {.21f, .035f, 2.49f}, 0xc8f4ff, 1);
            }
        }
        for (int i = -3; i < 4; ++i)
            for (float z : {-.78f, .78f})
                s.box({x + i, .003f, z}, {.61f, .005f, .031f}, 0xd3a45d);
    }
    for (float sign : {-1.f, 1.f}) {
        s.box({12 * sign, 1.6f, 0}, {.16f, 3.2f, 6}, trim);
        for (float z : {-2.f, 2.f}) {
            panel(s, {4 * sign, 1.6f, z}, {.24f, 3.2f, 2}, 0x617783);
            panel(s, {4 * sign, .66f, z}, {.31f, 1.32f, 2}, enamel);
            s.box({4 * sign, 1.34f, z}, {.34f, .05f, 2}, alloy, 0, 11);
        }
        s.at(
            {4 * sign, 0, 0}, [&](Scene &l) { gateway(l, sign < 0 ? 1.f : m.slide, false); },
            sign < 0 ? 1 : 3);
        panel(s, {sign * 1.125f, 1.45f, 4.05f}, {.18f, 3.04f, 2.29f}, trim);
        s.rod({sign * .98f, .94f, 3.13f}, {sign * .98f, .94f, 4.97f}, .035f, brass, 0, finish::brass);
    }
    panel(s, {0, 1.54f, 5.18f}, {2.37f, 3.08f, .2f}, enamel);
    s.box({0, -.05f, 4}, {2.22f, .1f, 2.22f}, trim, 0, 11);
    s.box({0, 2.64f, 4}, {2.2f, .11f, 2.24f}, ivory, .94f);
    s.at({0, 0, 2.9f},
         [&](Scene &l) { gateway(l, m.descent ? clamp(1 - m.descent / 36.f) : m.lift, true); });
    counter(s, -2.5f, 2.4f, .87f);
    counter(s, -8, 7.55f, .83f);
    counter(s, 10.31f, 2.96f, .84f);
    lamp(s, {-2.53f, 2.35f, 2.49f});
    lamp(s, {-9.28f, 2.39f, 2.49f});
    lamp(s, {-5.72f, 2.32f, 2.49f});
    lamp(s, {10.35f, 2.36f, 2.49f});
    // A wall-mounted tool rack supports both broken halves independently.
    panel(s, {-10.9f, 1.48f, 2.69f}, {.71f, 1.22f, .13f}, trim);
    for (int j = 0; j < 6; ++j) {
        float y = 1.03f + j * .176f;
        for (int i = -2; i <= 2; ++i)
            s.rod({-10.9f + i * .116f, y, 2.62f}, {-10.9f + i * .116f, y, 2.59f}, .019f, coal);
    }
    for (float y : {1.11f, 1.61f}) {
        panel(s, {-10.915f, y, 2.383f}, {.42f, .051f, .48f}, enamel);
        s.rod({-11.132f, y, 2.132f}, {-10.697f, y, 2.132f}, .021f, brass, 0, finish::brass);
    }
    // Cooling pipe above the empty key station.
    for (int i = 0; i < 2; ++i) {
        float x = 1.63f + .154f * i;
        s.rod({x, 1.78f, 2.84f}, {x, 2.76f, 2.84f}, .052f, alloy, 0, 11);
        for (float y : {1.86f, 2.38f, 2.62f})
            s.rod({x, y, 2.84f}, {x, y + .052f, 2.84f}, .071f, trim);
    }
    for (int i = 0; i < 7; ++i) {
        float h = .21f + .118f * sinf(i * 7.7f);
        s.model(Icicle, {1.64f + .092f * i, 2.69f - h * .48f, 2.811f}, {.095f, h, .101f}, 0x91cfe4, 12);
    }
    s.workLight = {-9.3f, 2.27f, 2.32f};
    s.deskLight = {10.35f, 2.21f, 2.31f};
}
} // namespace dot::stage2
