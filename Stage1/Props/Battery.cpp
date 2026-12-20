#include "../Art.h"
namespace dot::stage1 {
namespace {

void draw(Scene &s, const Room &m) {
    float t = m.progress(S1_DrawerBattery), slide = drawerTravel(m);
    s.box({-.57f, .189f + .048f * t, -.043f}, {.102f, .09f, .05f}, alloy, 0, 11);
    s.box({-.57f, .204f + .048f * t, -.071f}, {.064f, .016f, .01f}, t < 1 ? orange : trim,
          .7f * (1 - t));
    s.tag = m.state == TomatoConsumed ? 2.f : 0;
    V panel{.35f, .015f, -.09f - slide};
    s.box(panel, {.438f, .29f, .059f}, trim, 0, 11);
    s.box(panel - V{0, 0, .032f}, {.379f, .244f, .023f}, coal);
    for (float side : {-1.f, 1.f}) {
        for (float y : {-.109f, .109f})
            bolt(s, panel + V{side * .196f, y, -.031f});
        for (int i = 0; i < 4; ++i)
            s.box(panel + V{side * .157f, .081f - .033f * i, -.045f},
                  {.024f, .009f, .005f}, alloy);
    }
    for (int i = 0; i < 10; ++i) {
        // Each segment represents ten percent. The drawer starts with one left.
        float power = i == 0 ? 1 - t : 0;
        s.box(panel + V{-.144f + .032f * i, -.086f, -.046f}, {.026f, .024f, .013f},
              power > 0 ? orange : trim, power * .65f);
    }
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
