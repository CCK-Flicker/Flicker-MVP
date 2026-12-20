#include "Builder.h"
namespace dot {
void Map::serviceLayout() {
    Builder plan{*this};
    player.p = {-1.3f, 0, -1};
    cam.yaw = -.17f;
    plan.room(L"숙소 037", -4.6f, -2, 1.6f, 4);
    plan.block(-1.5f, -2, 6.2f, .2f);
    plan.gate(-4.6f, 1.6f, 4, 0, 2);
    plan.block(-3.7f, 1.25f, 1.35f, 2.8f, .62f);
    plan.block(-2.13f, 3.35f, 1.65f, 1, .84f);
    plan.room(L"생활 복도", -1.6f, 4, 1.6f, 20);
    plan.gate(-6, 6, 20, 0);
    plan.room(L"비상 정비실", -6, 20, 6, 32);
    plan.gate(-6, 10, 32, 4);
    plan.block(-2.15f, 25, 2.5f, 1.2f, .92f);
    plan.block(1.22f, 28, 2.6f, 2.6f, 3.7f);
    plan.room(L"화물 운송실", -6, 32, 10, 50);
    plan.gate(-6, 10, 50, 4, 3.2f);
    plan.block(.6f, 42, 2, 2, 1.7f);
    plan.block(7.4f, 42, 2, 2, 2.2f);
    plan.room(L"철교  /  승강장", 2.35f, 50, 5.65f, 69);
    plan.block(4, 67.25f, 3.3f, .28f);
    for (auto &b : solids)
        if (b.d.z == 19) {
            b.c.y = .48f;
            b.d.y = .96f;
        }
    route = {point(-1.3f, -1), point(0, 3),  point(0, 21.5f), point(-1, 23.6f),
             point(4, 25),     point(4, 38), point(4, 48),    point(4, 67)};
}
void Map::serviceTriggers(bool use) {
    auto &p = player.p;
    if (!tool) {
        p.z = std::min(p.z, 31.f);
        if (use && (p - point(-2.15f, 25)).length() < 3.65f)
            tool = true;
    } else if (!complete && segment < 6) {
        if (!ready() && p.z > 32)
            socket(L"낙하 화물", {.6f, 1.58f, 40.87f}, L"승강기 구동축", {7.4f, 1.58f, 40.87f});
        p.z = std::min(p.z, 46.f);
    } else if (segment < 6 && p.z > 46) {
        complete = false;
        segment = 6;
        socket(L"철교 인장기", {2.75f, 1.24f, 51}, L"열차 시동기", {5.25f, 1.24f, 51});
    }
    if (segment == 6 && !complete)
        p.z = std::min(p.z, 50.f);
    if (place == Place::Service && p.z > 34 && segment < 5)
        segment = 5;
}
} // namespace dot
