#include "../Art.h"
namespace dot::stage1 {
namespace {

void draw(Scene &s, const Room &m) {
    bool tagged = m.state >= CardTagged;
    V lock{};
    float ice = 1 - m.progress(S1_DoorIce);
    float selected = s.tag;
    s.tag = 0;
    conduit(s, {.03f, .22f, 0.f}, {.03f, 1.39f, 0.f}, .068f, alloy);
    conduit(s, {.03f, 1.39f, 0.f}, {.03f, 1.39f, 1.4f}, .068f, alloy);
    s.ball({.03f, 1.39f, 0.f}, {.158f, .158f, .158f}, trim);
    for (int i = -1; i <= 1; i++)
        s.box({.176f, .61f + i * .042f, i * .109f}, {.031f, .87f - i * .2f, .065f}, trim);
    s.box(lock + V{.11f, 0, 0}, {.17f, .63f, .42f}, dark);
    s.box(lock + V{.017f, .204f, 0}, {.02f, .051f, .31f}, tagged ? mint : orange, ice == 0 ? .75f : 0);
    s.box(lock + V{.015f, -.03f, 0}, {.03f, .18f, .28f}, alloy);
    s.box(lock + V{-.004f, -.005f, 0}, {.012f, .034f, .28f}, dark);
    if (ice > 0) {
        s.tag = selected;
        s.box(lock - V{.053f, 0, 0}, {.134f, .76f * ice, .55f * ice}, 0x4189aa, .1f, 12);
        for (int i = 0; i < 9; i++) {
            float y = .28f * cosf(i * 2.f), z = .23f * sinf(i * 2.f), h = .28f + .13f * cosf(i * 7.f);
            V p = lock + V{-.107f - .019f * sinf(i * 3.2f + 1), y * ice, z * ice};
            s.add(Cube, p, {.087f * ice, 0, 0}, {0, h * ice, .073f * ice}, {0, -.033f * ice, .15f * ice},
                  i % 2 ? 0xb8e6f5 : 0x4192b8, .11f, 12);
        }
        for (int i = -3; i <= 3; i++) {
            V p = lock + V{-.128f, -.3f * ice, i * .069f * ice};
            float length = (.20f + .088f * cosf(i * 2.6f + 1)) * ice;
            for (int j = 0; j < 6; j++) {
                V next = p - V{0, length / 6, 0};
                s.rod(p, next, .005f * (6 - j) * ice, 0xbcf2ff, .28f);
                p = next;
            }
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
    if (m.state < Pair3Completed)
        m.say(L"얼어붙어 있다.");
    else if (m.state == Pair3Completed)
        m.say(L"인증되지 않았다.");
    else if (m.state == CardCollected)
        m.commit(CardTagged);
}
} // namespace
const Prop props::lock{S1_DoorIce, L"도어록 얼음", {.38f, .89f, .72f}, draw, use};
} // namespace dot::stage1
