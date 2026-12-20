#include "Builder.h"
namespace dot {
void Map::worksLayout() {
    Builder plan{*this};
    player.p.z = 1;
    plan.room(L"정제동", -10, -1, 10, 26);
    plan.block(0, -1, 20, .2f);
    plan.gate(-10, 10, 26, 2, 3.6f);
    plan.block(2, 25.5f, 3.6f, .28f);
    plan.block(0, 13, 8, 8, 4);
    plan.block(6.8f, 7, 2, 3, 2);
    plan.block(-8.6f, 17, 1.4f, 7, 3);
    route = {point(0, 1), point(0, 5), point(-6, 6), point(-6, 20), point(2, 21), point(2, 24.8f)};
}
void Map::worksTriggers() {
    auto &p = player.p;
    if (!complete) {
        if (!ready())
            socket(L"정제 피스톤", {-3.2f, 1.55f, 8.32f}, L"냉각 펌프", {3.2f, 1.55f, 8.32f});
        p.z = std::min(p.z, 8.f);
    }
}
} // namespace dot
