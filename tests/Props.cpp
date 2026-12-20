#include "Check.h"
#include "../Stage1/Room.h"
#include "../native/Scene.h"

namespace dot::tests {
using namespace stage1;
void stage1Props() {
    Layout plan = firstRoom();
    std::reverse(plan.props.begin(), plan.props.end());
    const V delta{.6f, .15f, -.65f};
    for (auto &slot : plan.props)
        if (slot.prop->id == S1_Wire)
            slot.center = slot.center + delta;
    Room m(plan);
    auto &wire = plan.item(S1_Wire);
    m.view.look(wire.center);
    check(m.aim() == S1_Wire, "moved prop hit");
    // Substitute a test marker so artists can change the real model freely.
    Prop marker = props::wire;
    marker.draw = [](Scene &s, const Room &) {
        s.label({}, L"test-marker");
        s.tag = 1;
        s.alpha = .5f;
        s.pass = Ghost;
    };
    for (auto &slot : plan.props)
        if (slot.prop->id == marker.id)
            slot.prop = &marker;
    Scene moved;
    Room(plan).compose(moved, 0);
    auto label = std::find_if(moved.labels.begin(), moved.labels.end(),
                              [](const Label &l) { return l.text == L"test-marker"; });
    check(label != moved.labels.end() && (label->pos - wire.hit().c).length() < .0001f,
          "draw and hit box must share a center");
    check(moved.origin.length() == 0 && moved.pass == Opaque && !moved.tag && moved.alpha == 1,
          "prop transform or highlight leaked");
    m.select(S1_Tomato, false);
    m.select(S1_Wire, true);
    check(m.valid(), "pair depends on array order");
    m.finishTransfer();
    m.interact(S1_Tomato);
    check(m.state == TomatoConsumed && m.active() == S1_Frame && m.active(false) == S1_DrawerBattery,
          "prop action or pair order");
    m.commit(CardTagged);
    const size_t before = m.walls.size();
    Input in;
    for (int i = 0; i < Room::opening; i++)
        m.tick(in);
    check(m.walls.size() + 1 == before &&
              std::none_of(m.walls.begin(), m.walls.end(),
                           [](const Solid &wall) { return wall.id == exitBarrier; }),
          "only the exit barrier should open");
    in.pressed['R'] = true;
    m.tick(in);
    check(m.state == Wake && m.walls.size() == before &&
              (m.layout.item(S1_Wire).center - wire.center).length() < .0001f,
          "restart lost custom layout");
    auto broken = firstRoom();
    broken.props[1] = broken.props[0];
    rejects([&] { broken.validate(); }, "duplicate prop");
    broken = firstRoom();
    broken.props[0].prop = nullptr;
    rejects([&] { broken.validate(); }, "missing prop");
    broken = firstRoom();
    broken.walls.clear();
    rejects([&] { broken.validate(); }, "missing exit barrier");
}
} // namespace dot::tests
