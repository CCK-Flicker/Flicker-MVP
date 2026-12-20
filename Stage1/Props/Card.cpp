#include "../Art.h"
namespace dot::stage1 {
namespace {

void draw(Scene &s, const Room &m) {
    if (m.state < DrawerOpened || m.state >= CardCollected)
        return;
    s.box({0, -.15f, .03f}, {.98f, .25f, .55f}, trim);
    float gap = .089f * (1 - m.progress(S1_EmployeeCard));
    s.tag = 1;
    for (float sign : {-1.f, 1.f}) {
        V p = {sign * (.138f + gap), 0, .03f + sign * gap * .66f};
        s.box(p, {.276f, .043f, .36f}, ivory);
        s.box(p + V{0, .023f, .13f}, {.276f, .006f, .057f}, 0x297589);
        if (sign < 0) {
            s.ball(p + V{0, .03f, .02f}, {.113f, .015f, .114f}, trim);
            s.ball(p + V{0, .03f, -.079f}, {.18f, .015f, .09f}, trim);
        } else
            for (int i = 0; i < 4; i++)
                s.box(p + V{0, .027f, .044f - i * .046f}, {.19f, .008f, .018f}, trim);
    }
    s.tag = 0;
}
void use(Room &m) {
    if (m.state == DrawerOpened)
        m.say(L"부러져 있다. 먼저 복구해야겠어.");
    else if (m.state == Pair3Completed)
        m.commit(CardCollected);
}
bool canAim(const Room &m) {
    return m.state >= DrawerOpened && m.state < CardCollected;
}
} // namespace
const Prop props::card{S1_EmployeeCard, L"사원증", {1.14f, .30f, .68f}, draw, use, canAim};
} // namespace dot::stage1
