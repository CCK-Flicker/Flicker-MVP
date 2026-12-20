#include "Layout.h"
#include <stdexcept>

namespace dot::stage1 {
Layout firstRoom() {
    Layout l{};
    l.spawn = {-1.65f, 0, 0};
    l.lookAt = {-1.65f, 1.41f, 2.4f};
    // Furniture anchors carry decorations, mounted props and collision boxes together.
    l.bench = {-2, 0, 2};
    l.desk = {2, 0, 2};
    l.props = {{{&props::wire, l.bench + V{-.35f, 1.46f, .48f}},
                {&props::tomato, l.bench + V{1.05f, 1.32f, .34f}},
                {&props::battery, l.desk + V{.08f, .81f, .04f}},
                {&props::frame, l.desk + V{-1.1f, 1.47f, .36f}},
                {&props::card, l.desk + V{.08f, .93f, -.36f}},
                {&props::lock, {3.81f, 1.39f, 1.49f}}}};
    l.walls = {{{{1, -.1f, 0}, {11, .2f, 6.4f}}},
               {{{0, 1.6f, 3.1f}, {8, 3.2f, .2f}}},
               {{{0, 1.6f, -3.1f}, {8, 3.2f, .2f}}},
               {{{-4.1f, 1.6f, 0}, {.2f, 3.2f, 6}}},
               {{{5.3f, 1.6f, 2}, {2.6f, 3.2f, 2}}},
               {{{5.3f, 1.6f, -2}, {2.6f, 3.2f, 2}}},
               {{{4.1f, 1.35f, 0}, {.28f, 2.7f, 2}}, exitBarrier},
               {{l.bench + V{.13f, .36f, .47f}, {3.27f, .72f, 1.06f}}},
               {{l.desk + V{-.46f, .56f, .5f}, {2.62f, 1.12f, 1}}},
               // Reserve clearance even when opening the drawer at point-blank range.
               {{l.desk + V{.08f, .5f, -.35f}, {1.32f, 1, .7f}}}};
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
