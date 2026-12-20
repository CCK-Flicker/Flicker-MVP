#include "../Art.h"
namespace dot::stage2 {
namespace {
void boltMark(Scene &s, V p) {
    s.rod(p + V{.047f, .099f, 0}, p - V{.038f, 0, 0}, .015f, orange, .45f);
    s.rod(p - V{.038f, 0, 0}, p + V{.041f, 0, 0}, .015f, orange, .45f);
    s.rod(p + V{.041f, 0, 0}, p - V{.037f, .108f, 0}, .015f, orange, .45f);
}
void sink(Scene &s, const Room &m, float u) {
    panel(s, {0, -.142f, 0}, {1.94f, .14f, 1.01f}, ivory);
    for (float x : {-.91f, .91f}) {
        panel(s, {x, .145f, 0}, {.081f, .611f, .99f}, ivory);
        s.rod({x, .47f, -.45f}, {x, .47f, .48f}, .033f, alloy, 0, 11);
    }
    panel(s, {0, .146f, .436f}, {1.8f, .6f, .068f}, enamel);
    s.box({0, .094f, -.469f}, {1.88f, .032f, .049f}, alloy, 0, 11);
    for (int i = -10; i <= 10; ++i)
        s.rod({i * .085f, .092f, -.46f}, {i * .085f, .316f, -.46f}, .005f, alloy);
    for (float y : {.202f, .324f, .537f})
        s.rod({-.94f, y, -.46f}, {.94f, y, -.46f}, .013f, alloy, 0, 11);
    float level = .027f + .362f * u;
    s.box({0, (level - .074f) / 2, 0}, {1.774f, level + .074f, .863f}, 0x327d8a, 0, 11);
    s.rod({-.55f, .14f, .38f}, {-.55f, .91f, .38f}, .043f, alloy, 0, 11);
    s.rod({-.55f, .91f, .38f}, {-.55f, .91f, 0}, .043f, alloy, 0, 11);
    s.ball({-.55f, .91f, .38f}, {.091f, .091f, .091f}, alloy);
    s.rod({-.55f, .92f, 0}, {-.55f, .816f, 0}, .051f, brass, 0, finish::brass);
    s.rod({-.55f, .816f, 0}, {-.55f, level, 0}, .014f, 0x8ecdd7, .41f);
    for (int i = 0; i < 3; ++i) {
        float r = .047f + .19f * fmodf(m.time * .93f + i / 3.f, 1);
        for (int j = 0; j < 16; ++j) {
            auto p = [&](int k) {
                return V{-.55f + r * cosf(k * pi / 8), level + .003f, r * sinf(k * pi / 8)};
            };
            s.rod(p(j), p(j + 1), .003f, 0x91ced3);
        }
    }
    if (!m.smallKey) {
        V p{.223f, level + .013f + .006f * sinf(m.time * 3), -.09f};
        s.rod(p, p + V{0, .077f, 0}, .144f, 0xd38e4c, 0, finish::clay);
        ring(s, p + V{0, .127f, 0}, .058f, brass);
        s.box(p + V{0, .061f, -.141f}, {.158f, .212f, .02f}, dark);
        boltMark(s, p + V{0, .061f, -.157f});
    }
}
} // namespace
void wash(Scene &s, const Room &m, Target id) {
    float u = m.progress(id);
    if (id == Hook) {
        s.rod({0, -.49f, 0}, {0, -.21f, 0}, .05f, 0x914829, 0, finish::leather);
        s.rod({0, -.23f, 0}, {0, .008f, 0}, .029f, brass);
        V p{-.18f * (1 - u), .137f * (1 - u), 0};
        s.rod(p, p + V{0, .48f, 0}, .028f, brass, 0, finish::brass);
        auto arc = [&](int i) {
            return p + V{.106f - .106f * cosf(i * pi / 12), .48f + .106f * sinf(i * pi / 12), 0};
        };
        for (int i = 0; i < 14; ++i)
            s.rod(arc(i), arc(i + 1), .024f, alloy, 0, 11);
        s.rod(p + V{0, .28f, 0}, p + V{0, .313f, 0}, .043f, trim);
        for (float y : {-.23f, -.187f})
            s.rod({0, y, 0}, {0, y + .024f, 0}, .043f, trim);
    } else if (id == Sink)
        sink(s, m, u);
    else if (id == Locker) {
        panel(s, {0, 0, .247f}, {1.15f, 1.31f, .146f}, dark);
        for (float side : {-1.f, 1.f}) {
            panel(s, {side * .542f, 0, 0}, {.066f, 1.32f, .61f}, trim);
            panel(s, {0, side * .633f, 0}, {1.13f, .074f, .61f}, trim);
        }
        snow(s, {0, .379f, .151f}, .123f, ivory);
        s.box({0, -.44f, -.019f}, {1.05f, .056f, .659f}, trim);
        s.rod({.24f, .456f, .13f}, {.46f, .209f, -.03f}, .017f, 0x4d98ff);
        s.at({-.905f * ease(m.drawer), 0, -.34f}, [](Scene &l) {
            panel(l, {}, {1.09f, 1.24f, .06f}, enamel);
            bolts(l, .46f, .55f, -.035f);
            for (int j = 0; j < 5; ++j)
                l.box({0, .32f + j * .047f, -.038f}, {.53f, .019f, .034f}, coal);
            boltMark(l, {0, .074f, -.054f});
            l.rod({0, -.15f, -.04f}, {0, -.15f, -.081f}, .094f, brass, 0, finish::brass);
            l.box({0, -.15f, -.087f}, {.027f, .11f, .018f}, coal);
        });
    } else if (id == Battery) {
        bool small = m.pack == PlaceOf::Installed;
        float w = small ? .32f : .52f;
        panel(s, {0, 0, .065f}, {w, .511f, .26f}, dark);
        for (float x : {-.097f, .097f}) {
            s.rod({x, .251f, .076f}, {x, .319f, .076f}, .045f, brass);
            s.box({x, .176f, -.071f}, {.073f, .018f, .024f}, ivory);
        }
        s.box({.097f, .176f, -.071f}, {.018f, .073f, .024f}, ivory);
        boltMark(s, {0, .01f, -.084f});
        for (int i = -2; i <= 2; ++i)
            s.box({i * .049f, -.169f, -.074f}, {.04f, .057f, .016f}, (i + 2) < u * 5 ? mint : 0x562820,
                  .45f * u);
    } else if (id == Filter) {
        panel(s, {0, -.326f, 0}, {1.79f, .126f, .91f}, enamel);
        panel(s, {0, .386f, .287f}, {1.8f, .093f, .3f}, trim);
        for (float x : {-.837f, .837f})
            panel(s, {x, .04f, 0}, {.077f, .68f, .88f}, alloy);
        int water = ((115 - int(79 * u)) << 16) | ((82 + int(30 * u)) << 8) | (51 + int(76 * u));
        s.box({0, .02f, .025f}, {1.62f, .56f, .72f}, water, 0, 11);
        for (float x : {-.79f, .79f})
            s.rod({x, -.265f, -.42f}, {x, .323f, -.42f}, .022f, alloy, 0, 11);
        s.rod({-.81f, .315f, -.42f}, {.81f, .315f, -.42f}, .014f, alloy, 0, 11);
        s.at({0, .015f, -.426f}, [](Scene &l) {
            l.pass = Shell;
            l.alpha = .155f;
            l.box({}, {1.575f, .6f, .013f}, 0xa9e6eb);
        });
        for (int i = 0; i < 72; ++i) {
            float y = -.227f + fmodf(.33f * i + m.time * .072f, .49f) * (1 - u);
            s.ball({.754f * sinf(i * 2.45f), y, -.357f}, {.038f, .024f, .019f}, 0xb9874a);
        }
        s.rod({.727f, .308f, .23f}, {.727f, .771f, .23f}, .12f, ivory);
        for (int j = 0; j < 12; ++j) {
            float y = .386f + .026f * j;
            s.rod({.727f, y, .23f}, {.727f, y + .02f, .23f}, .125f, j < 12 * u ? 0x694523 : enamel);
        }
        s.rod({.727f, .77f, .23f}, {.727f, .77f, .644f}, .068f, alloy);
    } else if (id == Number || id == Sample) {
        bool real = id == Number;
        ring(s, {}, .086f, brass, .014f);
        s.rod({0, -.078f, 0}, {0, -.24f, -.144f}, .013f, real ? 0x438afa : paper);
        if (m.progress(Filter) > .05f) {
            s.pass = Shell;
            s.alpha = ease(m.progress(Filter));
            s.box({0, -.468f, -.144f}, {.28f, .48f, .019f}, real ? 0x194b8d : dark);
            if (real)
                snow(s, {0, -.456f, -.169f}, .106f, ivory);
            else
                s.ball({0, -.46f, -.157f}, {.126f, .197f, .044f}, 0x67baff);
        }
    } else
        vessel(s, u, id == Beaker);
}
} // namespace dot::stage2
