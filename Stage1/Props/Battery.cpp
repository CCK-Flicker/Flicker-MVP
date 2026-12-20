#include "../Art.h"
namespace dot::stage1 {
namespace {

void draw(Scene &s, const Room &m) {
    float t = m.progress(S1_DrawerBattery), slide = drawerTravel(m);
    s.box({-.57f, .189f + .048f * t, -.043f}, {.102f, .09f, .05f}, alloy, 0, 11);
    s.box({-.57f, .204f + .048f * t, -.071f}, {.064f, .016f, .01f}, t < 1 ? orange : trim,
          .7f * (1 - t));
    s.tag = m.state == TomatoConsumed ? 2.f : 0;
    s.box({.35f, .015f, -.09f - slide}, {.39f, .245f, .06f}, dark);
    s.box({.35f, -.071f, -.13f - slide}, {.32f, .023f, .02f}, t < 1 ? 0xf69933 : trim, t < 1 ? .6f : 0);
}
void use(Room &m) {
    if (m.state < Pair2Completed)
        m.say(L"잠겨 있다.");
    else if (m.state == Pair2Completed)
        m.drawer = 1;
}
bool canAim(const Room &m) {
    return !m.drawer;
}
} // namespace
const Prop props::battery{S1_DrawerBattery, L"잠금장치 배터리", {1.28f, .58f, .3f}, draw, use, canAim};
} // namespace dot::stage1
