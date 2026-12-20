#include "Layout.h"
#include <stdexcept>

namespace dot::stage1 {
Layout firstRoom() {
    Layout l{};
    l.spawn = {-1.65f, 0, 0};
    l.bench = {-1.65f, 0, 2};
    l.desk = {.85f, 0, -2};
    auto onDesk = [&](const Prop &prop, V offset) {
        return Placement{&prop, l.desk + turnY(offset, l.deskTurns), l.deskTurns};
    };
    l.props = {{{&props::wire, l.bench + V{0, 1.46f, .48f}},
                {&props::tomato, {-3.43f, .585f, 2.32f}},
                onDesk(props::battery, {.08f, .81f, .04f}),
                {&props::frame, {-3.77f, 1.52f, -.97f}, 1},
                onDesk(props::card, {.08f, .972f, -.36f}),
                {&props::lock, {3.81f, 1.39f, 1.49f}},
                {&props::clock, {-.12f, 1.73f, 2.71f}}}};
    l.lookAt = l.item(S1_Wire).point({0, -.11f, -.14f});
    l.walls = {{{{1, -.1f, 0}, {11, .2f, 6.4f}}},
               {{{0, 1.6f, 3.1f}, {8, 3.2f, .2f}}},
               {{{0, 1.6f, -3.1f}, {8, 3.2f, .2f}}},
               {{{-4.1f, 1.6f, 0}, {.2f, 3.2f, 6}}},
               {{{5.3f, 1.6f, 2}, {2.6f, 3.2f, 2}}},
               {{{5.3f, 1.6f, -2}, {2.6f, 3.2f, 2}}},
               {{{4.1f, 1.35f, 0}, {.28f, 2.7f, 2}}, exitBarrier},
               {{l.bench + V{0, .36f, .47f}, {1.72f, .72f, 1.06f}}},
               {{l.item(S1_Tomato).point({0, -.43f, .03f}), {.53f, .31f, .53f}}},
               {{l.desk + turnY({-.46f, .56f, .5f}, l.deskTurns), {2.62f, 1.12f, 1}}},
               // Keep a clear path for the opening drawer.
               {{l.item(S1_EmployeeCard).point({0, -.472f, .01f}), {1.32f, 1, .7f}}, drawerClearance}};
    l.exit = {{5.48f, 0, 0}, {2, 2, 2}};
    return l;
}

const Placement &Layout::item(Target id) const {
    for (auto &slot : props)
        if (slot.prop && slot.prop->id == id)
            return slot;
    throw std::logic_error("Missing Stage 1 prop");
}
void Layout::validate() const {
    auto finite = [](V v) { return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); };
    auto validBox = [&](const Box &b) {
        return finite(b.c) && finite(b.d) && b.d.x > 0 && b.d.y > 0 && b.d.z > 0;
    };
    if (!finite(spawn) || !finite(lookAt) || !finite(bench) || !finite(desk) || !validBox(exit) ||
        !std::all_of(walls.begin(), walls.end(), validBox))
        throw std::logic_error("Invalid Stage 1 layout");
    std::array<bool, None> seen{};
    for (auto &slot : props) {
        const auto *p = slot.prop;
        if (!p || size_t(p->id) >= seen.size() || seen[p->id] || !p->draw || !p->name || !*p->name)
            throw std::logic_error("Invalid or duplicate Stage 1 prop");
        if (!validBox(slot.hit()))
            throw std::logic_error("Invalid Stage 1 hit volume");
        seen[p->id] = true;
    }
    if (std::count_if(walls.begin(), walls.end(),
                      [](const Solid &wall) { return wall.id == exitBarrier; }) != 1)
        throw std::logic_error("Stage 1 requires exactly one exit barrier");
}
} // namespace dot::stage1
