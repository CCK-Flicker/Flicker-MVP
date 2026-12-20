#include "../Art.h"
namespace dot::stage1 {
namespace {

void draw(Scene &s, const Room &m) {
    float t = m.progress(S1_Frame);
    s.box({0, -.325f, .1f}, {.72f, .05f, .35f}, dark);
    s.tag = m.state == TomatoConsumed ? 1.f : 0;
    s.box({0, .02f, .1f}, {.954f, .706f, .095f}, 0x784328, 0, 1);
    s.box({0, .02f, .049f}, {.902f, .648f, .02f}, brass);
    s.box({0, .02f, .038f}, {.884f, .63f, .012f}, ivory);
    s.box({0, .06f, .03f}, {.835f, .47f, .012f}, 0x91a5ae);
    // Mitred brass corner guards and recessed fasteners.
    for (float x : {-1.f, 1.f})
        for (float y : {-1.f, 1.f}) {
            V c{.45f * x, .02f + .326f * y, .025f};
            s.box(c - V{.041f * x, 0, 0}, {.132f, .042f, .037f}, brass, 0, 11);
            s.box(c - V{0, .063f * y, 0}, {.047f, .084f, .037f}, brass, 0, 11);
            bolt(s, c - V{0, 0, .018f});
        }
    for (int i = 0; i < 3; ++i)
        s.box({-.311f, -.212f - .021f * i, .029f}, {.161f - .029f * i, .006f, .012f}, 0xa09884);
    s.tag = 0;
    if (t > .5f) {
        desk(s, {.13f, -.09f, .022f}, .28f, 0, 0);
        for (int i = 0; i < 3; ++i)
            s.box({.207f, .235f + i * .018f, .012f}, {.116f, .017f, .008f},
                  i == 1 ? 0x89422d : enamel);
        s.box({.23f, .13f, -.003f}, {.097f, .061f, .006f}, dark);
        s.box({.23f, .111f, -.008f}, {.082f, .005f, .005f}, orange, .4f);
    }
    if (t < 1) {
        if (t > .5f) {
            s.pass = Shell;
            s.alpha = (1 - t) * .68f;
        }
        s.box({0, .06f, .018f}, {.82f, .46f, .01f}, 0xb2b5ac);
        s.pass = Opaque;
        s.alpha = 1;
        V p = {-.07f, .06f, .006f};
        for (int i = 0; i < 8; ++i) {
            float a = i * pi / 4 + .17f * cosf(i * 5.f);
            V v{cosf(a) * .329f, sinf(a) * .217f, 0};
            V mid = p + (v * (.52f + .2f * sinf(i * 2.f)) + V{.018f, -.027f, 0}) * (1 - t);
            V end = p + v * (1 - t);
            s.rod(p, mid, .005f, dark);
            s.rod(mid, end, .003f, dark);
            s.rod(mid, mid + V{v.x - v.y, v.x + v.y, 0} * (.182f * (1 - t)), .002f, trim);
            s.rod(mid + V{.004f, .003f, 0}, end, .002f, ivory, .35f);
        }
    }
}
void use(Room &m) {
    if (m.state >= Pair2Completed)
        m.photo = true;
}
} // namespace
const Prop props::frame{S1_Frame, L"액자", {1.02f, .82f, .32f}, draw, use};
} // namespace dot::stage1
