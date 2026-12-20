#include "../Art.h"
namespace dot::stage1 {
namespace {

void draw(Scene &s, const Room &m) {
    if (m.state < DrawerOpened || m.state >= CardCollected)
        return;
    s.box({0, -.15f, .03f}, {.98f, .25f, .55f}, trim);
    s.box({0, -.028f, .03f}, {.917f, .011f, .503f}, 0x263939);
    float gap = .089f * (1 - m.progress(S1_EmployeeCard));
    s.tag = 1;
    for (float sign : {-1.f, 1.f}) {
        V p = {sign * (.138f + gap), 0, .03f + sign * gap * .66f};
        // Complementary broken edges close flush as the two halves rewind.
        for (int i = 0; i < 9; ++i) {
            float split = .019f * sinf(i * 4.28f);
            s.box(p + V{split * .5f, 0, (i - 4) * .04f},
                  {.276f - sign * split, .043f, .04f}, ivory);
        }
        s.box(p + V{0, .023f, .13f}, {.276f, .006f, .057f}, 0x297589);
        if (sign < 0) {
            s.box(p + V{0, .024f, -.031f}, {.199f, .006f, .221f}, 0x86b5b4);
            for (float y : {-.10f, .038f})
                s.box(p + V{0, .03f, y}, {.14f, .009f, .014f}, trim);
            for (float side : {-1.f, 1.f})
                s.rod(p + V{side * .058f, .03f, -.094f}, p + V{-side * .058f, .03f, .032f},
                      .008f, trim);
        } else {
            s.box(p + V{-.062f, .027f, .038f}, {.081f, .01f, .077f}, brass);
            for (int i = 0; i < 3; i++) {
                s.box(p + V{-.062f, .033f, .017f + i * .02f}, {.073f, .003f, .005f}, 0x885828);
                s.box(p + V{.061f, .027f, .063f - i * .032f}, {.089f, .007f, .01f}, trim);
            }
            for (int i = 0; i < 18; ++i)
                s.box(p + V{-.103f + .012f * i, .026f, -.092f},
                      {i % 3 ? .005f : .01f, .006f, .088f}, coal);
        }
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
