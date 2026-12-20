#include "../Art.h"
namespace dot::stage1 {
namespace {

void draw(Scene &s, const Room &m) {
    bool tagged = m.state >= CardTagged;
    V lock{};
    float ice = 1 - m.progress(S1_DoorIce);
    const float selected = s.tag;
    if (ice > 0)
        s.tag = 0;
    conduit(s, {.03f, .22f, 0.f}, {.03f, 1.39f, 0.f}, .068f, alloy);
    conduit(s, {.03f, 1.39f, 0.f}, {.03f, 1.39f, 1.4f}, .068f, alloy);
    s.ball({.03f, 1.39f, 0.f}, {.158f, .158f, .158f}, trim);
    for (int i = -1; i <= 1; i++)
        s.box({.176f, .61f + i * .042f, i * .109f}, {.031f, .87f - i * .2f, .065f}, trim);
    s.box(lock + V{.11f, 0, 0}, {.17f, .63f, .42f}, dark);
    for (float sign : {-1.f, 1.f}) {
        s.box({.034f, 0, sign * .192f}, {.049f, .596f, .029f}, trim, 0, 11);
        for (float y : {-.268f, .268f}) {
            V p{.025f, y, sign * .146f};
            s.rod(p, p - V{.017f, 0, 0}, .016f, alloy);
            s.box(p - V{.019f, 0, 0}, {.004f, .004f, .02f}, dark);
        }
    }
    for (int i = 0; i < 6; ++i)
        s.box({.021f, -.202f, -.0875f + .035f * i}, {.017f, .055f, .014f}, trim);
    // Embedded contactless reader marks above the card slot.
    for (int i = 1; i <= 3; ++i) {
        auto arc = [i](float a) { return V{.019f, .078f + .03f * i * cosf(a), .03f * i * sinf(a)}; };
        for (int j = -4; j < 4; ++j)
            s.rod(arc(j * .21f), arc((j + 1) * .21f), .006f, tagged ? mint : ivory, .21f);
    }
    s.box(lock + V{.017f, .204f, 0}, {.02f, .051f, .31f}, tagged ? mint : orange, ice == 0 ? .75f : 0);
    s.box(lock + V{.015f, -.03f, 0}, {.03f, .18f, .28f}, alloy);
    s.box(lock + V{-.004f, -.005f, 0}, {.012f, .034f, .28f}, dark);
    s.tag = selected;
    if (ice > 0) {
        s.model(Crystal, lock - V{.046f * ice, 0, 0}, V{.242f, .84f, .646f} * ice, 0x4283a3, 12);
        for (int i = 0; i < 9; i++) {
            float y = .28f * cosf(i * 2.f), z = .23f * sinf(i * 2.f), h = .28f + .13f * cosf(i * 7.f);
            V p = lock + V{-.091f - .019f * sinf(i * 3.2f + 1), y, z} * ice;
            s.add(Crystal, p, {.117f * ice, 0, 0}, {0, h * ice, .073f * ice},
                  {0, -.033f * ice, .15f * ice}, i % 2 ? 0xb8e6f5 : 0x4192b8, .11f, 12);
        }
        for (int i = -3; i <= 3; i++) {
            V p = lock + V{-.088f, -.155f, i * .069f} * ice;
            float length = (.341f + .091f * cosf(i * 2.6f + 1)) * ice;
            s.model(Icicle, p - V{0, length * .5f, 0}, {.083f * ice, length, .077f * ice}, 0x86bfda, 12);
            p = p - V{0, length, 0};
            // Melt runs on the exchange clock only. Idle time never advances the ice.
            if (ice < 1) {
                float fall = fmodf(2.7f * (1 - ice) + .383f * (i + 3), 1.f);
                if (fall < .68f)
                    s.ball(p - V{0, 1.5f * fall * fall, 0}, V{.019f, .036f, .019f} * ice, 0xc0edff, .46f);
            }
        }
    }
}
void use(Room &m) {
    if (!m.ready(S1_DoorIce))
        m.say(L"얼어붙어 있다.");
    else if (!m.hasCard)
        m.say(L"인증되지 않았다.");
    else if (!m.ready(S1_Wire))
        m.say(L"전원이 꺼져 있다.");
    else
        m.commit(CardTagged);
}
} // namespace
const Prop props::lock{S1_DoorIce, L"도어록 얼음", {.38f, .89f, .72f}, draw, use};
} // namespace dot::stage1
