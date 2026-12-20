#include "Builder.h"
namespace dot {
void Map::wardLayout() {
    Builder plan{*this};
    player.p.z = 1;
    if (seat()) {
        player.p = {4, 0, 42};
        cam.yaw = pi;
        socket(L"봉인된 신경 조직", {4.77f, 1.41f, 40.4f}, L"삭제 장치의 생체 수용체",
               {3.23f, 1.41f, 40.4f});
    }
    plan.room(L"거주동", -3, 0, 9, 16);
    plan.block(3, 0, 12, .2f);
    plan.gate(-3, 12, 16, 7);
    plan.block(.3f, 12, 6.4f, 2, 3.5f);
    plan.room(L"폐쇄 연구소", 2, 16, 12, 30);
    plan.gate(2, 12, 30, 4, 2.6f);
    plan.block(4, 21, 3, 1.1f, 3);
    plan.block(10, 21, 4, 1.1f, 4);
    for (int i = 0; i < 3; i++)
        plan.block(3.33f, 23 + i * 2.2f, 1.56f, 1.64f, 3.7f);
    plan.block(9.85f, 26.1f, .22f, 8.1f);
    plan.room(L"관찰 통로", 2.42f, 30, 5.58f, 34);
    plan.room(L"기억정합실", -5, 34, 13, 51);
    plan.gate(-5, 13, 34, 4);
    plan.block(4, 51, 18, .2f);
    plan.block(4, 42, 1.4f, 1.32f, 1.4f);
    plan.block(5.78f, 41, .86f, .86f, 1.4f);
    for (int i = 0; i < 40; i++) {
        float a = 2 * pi * i / 40;
        if (cosf(a) < -.97f)
            continue;
        plan.block(4 + 8.46f * sinf(a), 42 + 8.46f * cosf(a), 1.43f, 1.43f, 6);
    }
    route = {point(0, 1),     point(0, 8),     point(7, 8),  point(7, 18.2f), point(7, 24),
             point(7, 27.9f), point(4, 28.6f), point(4, 36), point(4, 40.38f)};
}
void Map::atChair() {
    segment = int(route.size()) - 2;
    player.p = route[segment] - V{0, 0, 1};
    cam.eye = player.p + V{0, 1.62f, 0};
    complete = true;
}
void Map::wardTriggers(bool use) {
    auto &p = player.p;
    if (!complete) {
        if (!ready() && p.z > 16)
            socket(L"파기된 CCTV", {5.03f, 1.44f, 20.24f}, L"기록 판독기", {8.78f, 1.44f, 20.24f});
        p.z = std::min(p.z, 20.f);
    }
    if (use && (p - point(4.8f, 41)).length() < 2.75f) {
        terminal = true;
    }
}
} // namespace dot
