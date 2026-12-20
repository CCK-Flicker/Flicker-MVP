#include "Room.h"
namespace dot::stage2 {
using enum Shift;
const std::array<Item, None> items{{
    {L"흙 얼룩", {-1.86f, .028f, .42f}, {1.35f, .05f, 1.18f}, Past},
    {L"인쇄물", {-2.54f, 1.17f, 2.12f}, {1.18f, .65f, .78f}, Future},
    {L"찌그러진 캔", {-1.67f, 1.03f, 2.08f}, {.32f, .35f, .36f}, Past},
    {L"김 서린 병", {-3.32f, 1.13f, 2.29f}, {.34f, .52f, .37f}, Future},
    {L"비상 운전", {1.48f, 1.37f, 2.74f}, {.55f, .93f, .32f}},
    {L"해동실 번호키", {3.76f, 1.43f, -1.41f}, {.58f, .8f, .28f}, Fixed, 3},
    {L"하강", {0, 1.4f, 4.92f}, {.52f, .73f, .24f}},
    {L"갈고리 막대", {-10.83f, 1.32f, 2.19f}, {.51f, 1.5f, .39f}, Past},
    {L"세면대", {-9.32f, 1.02f, 2.23f}, {1.91f, 1.01f, .92f}, Future},
    {L"전원팩 보관함", {-7.43f, 1.54f, 2.44f}, {1.16f, 1.32f, .75f}},
    {L"전원팩", {-7.43f, 1.37f, 2.15f}, {.72f, .65f, .36f}, Past},
    {L"여과조", {-5.68f, 1.21f, 2.28f}, {1.8f, .779f, 1.06f}, Future},
    {L"왼쪽 고리", {-6.04f, 1.73f, 2.03f}, {.43f, .38f, .37f}},
    {L"오른쪽 고리", {-5.32f, 1.73f, 2.03f}, {.43f, .38f, .37f}},
    {L"금 간 비커", {-8.02f, 1.03f, 1.94f}, {.31f, .4f, .34f}, Past},
    {L"시료병", {-11.45f, 1.1f, 2.1f}, {.31f, .52f, .35f}, Future},
    {L"새는 물통", {5.65f, 1.04f, 2.33f}, {1.01f, .92f, .88f}, Future},
    {L"회수창 접착제", {8.12f, 1.02f, 1.84f}, {1.25f, 1.03f, .28f}, Past},
    {L"해동기", {10.33f, 1.36f, 2.29f}, {1.55f, 1.14f, 1.03f}, Future},
    {L"금 간 머그컵", {9.23f, 1.04f, 2.12f}, {.36f, .41f, .41f}, Past},
    {L"구겨진 점검표", {11.43f, .96f, 2.06f}, {.52f, .23f, .55f}, Past},
    {L"얼음 표본", {9.28f, 1.82f, 2.54f}, {.43f, .48f, .5f}, Future},
}};
Box Room::box(Target t) const {
    auto item = items[t];
    if (item.turns & 1)
        std::swap(item.size.x, item.size.z);
    if (t == Bucket)
        item.pos.y += 1.12f * progress(Bucket);
    if (t == Battery && pack == PlaceOf::Installed)
        return {{10.89f, 1.36f, 1.87f}, {.42f, .74f, .31f}};
    return {item.pos, item.size};
}
void Room::setup() {
    for (int i = 0; i < None; ++i)
        if (items[i].shift == Shift::Past)
            age[i] = duration;
    body.p = {-.38f, 0, -1.94f};
    view.eye = body.p + V{0, 1.62f, 0};
    view.fov = 62;
    view.look({-.42f, 1.27f, 2.64f});
    auto wall = [&](V c, V d, int id = -1) { walls.push_back({{c, d}, id}); };
    wall({0, -.15f, 0}, {25, .3f, 11});
    wall({0, 1.6f, -3.08f}, {24, 3.2f, .16f});
    wall({0, 1.6f, 5.19f}, {2.8f, 3.2f, .2f});
    for (float sign : {-1.f, 1.f}) {
        wall({sign * 12.08f, 1.6f, 0}, {.16f, 3.2f, 6});
        wall({sign * 6.54f, 1.6f, 3.08f}, {11, 3.2f, .16f});
        wall({sign * 1.12f, 1.6f, 4}, {.16f, 3.2f, 2.15f});
        for (float z : {-2.f, 2.f})
            wall({sign * 4, 1.6f, z}, {.22f, 3.2f, 2.04f});
    }
    wall({4, 1.5f, 0}, {.16f, 3, 2}, 1);
    wall({0, 1.5f, 2.88f}, {2.1f, 3, .16f}, 2);
    // Counters block the player, not interaction rays to props on top.
    wall({-2.5f, .45f, 2.35f}, {2.42f, .9f, 1.23f}, 3);
    for (float x : {-8.f, 8.f})
        wall({x, .48f, 2.34f}, {7.54f, .96f, 1.42f}, 3);
}
} // namespace dot::stage2
