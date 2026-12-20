#include "Check.h"
#include "../Stage1/Room.h"
#include "../native/Scene.h"

namespace dot::tests {
using namespace stage1;
namespace {
void timeGunAndIce() {
    Room m;
    Scene s;
    auto marked = [&](float id) {
        for (auto &mesh : s.data[Opaque])
            for (auto &instance : mesh)
                if (instance.z.w == id)
                    return true;
        return false;
    };
    m.compose(s, 0);
    check(!marked(1) && !marked(2), "puzzle directions visible before a shot");
    check(!s.data[Device][Cylinder].empty(), "missing first-person gun");
    const V lamp = m.layout.desk + turnY({.36f, 1.702f, .287f}, m.layout.deskTurns);
    check((s.deskLight - lamp).length() < .0001f, "desk light did not turn with the lamp");
    Input in;
    auto shoot = [&](V point, bool past) {
        m.view.look(point);
        in.left = past;
        in.right = !past;
        m.tick(in);
        m.compose(s, 0);
    };
    shoot({0, 3, 0}, false);
    check(m.future == None && m.shot.ticks && s.cellLights[2].w > 0, "miss selected an object");
    shoot(m.layout.item(S1_Frame).center, true);
    check(m.past == S1_Frame && marked(1) && !marked(2), "first shot filtered by puzzle answer");
    shoot(m.layout.item(S1_Wire).center, false);
    check(m.future == S1_Wire && marked(2) && marked(1), "wrong pair must still be visible");
    check((s.deskLight - lamp).length() < .0001f && s.cellLights[0].w < 0 && s.cellLights[1].w > 0,
          "selection overwrote the reading lamp");
    in.pressed['F'] = true;
    m.tick(in);
    check(m.state == Wake && !m.transfer, "wrong pair changed room");
    in.pressed[VK_ESCAPE] = true;
    m.tick(in);
    m.compose(s, 0);
    check(!marked(1) && !marked(2) && !m.shot.ticks && !s.cellLights[0].w && !s.cellLights[1].w,
          "cancel left a glow");
    // Compare all ice geometry across idle time, including any stray falling droplets.
    auto frozen = [&] {
        Scene model;
        props::lock.draw(model, m);
        std::vector<float> signature;
        for (auto &mesh : model.data[Opaque])
            for (const auto &part : mesh)
                for (auto axis : {part.pos, part.x, part.y, part.z})
                    signature.insert(signature.end(), {axis.x, axis.y, axis.z});
        return signature;
    };
    const auto before = frozen();
    for (int frame = 0; frame < 97; ++frame)
        m.tick(in);
    check(frozen() == before, "idle time moved frozen water");
    m.commit(DrawerOpened);
    m.select(S1_EmployeeCard, true);
    m.select(S1_DoorIce, false);
    in.pressed['F'] = true;
    m.tick(in);
    check(frozen() != before, "ice did not respond to transfer");
}
} // namespace

void stage1Props() {
    timeGunAndIce();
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
    check(moved.origin.length() == 0 && !moved.turns && moved.pass == Opaque && !moved.tag && moved.alpha == 1,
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
