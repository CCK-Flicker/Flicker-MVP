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
    s.tag = 0;
    if (t > .5f)
        desk(s, {.13f, -.09f, .022f}, .28f, 0, 0);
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
