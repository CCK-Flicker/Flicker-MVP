#include "Check.h"
#include "../Stage1/Room.h"
#include "../native/Scene.h"

namespace dot::tests {
using namespace stage1;
namespace {
void freeOrder() {
    Room m;
    Input in;
    m.wakeTicks = Room::rise;
    auto send = [&](Target a, Target b, int ticks = Room::duration) {
        m.select(b, false);
        m.select(a, true);
        check(m.valid(), "unavailable free transfer");
        in.held['F'] = true;
        for (int i = 0; i < ticks; ++i) {
            m.tick(in);
            int total = 0;
            for (int i = 0; i < None; ++i) {
                const int value = m.age[i];
                check(value >= 0 && value <= Room::capacity(Target(i)), "timeline overflow");
                total += value;
            }
            check(total == 4 * Room::duration, "lost time");
        }
        in.held['F'] = false;
    };
    m.select(S1_EmployeeCard, true);
    check(m.past == None, "marked card inside closed drawer");
    send(S1_Frame, S1_DoorIce, 1);
    auto ages = m.age;
    for (int i = 0; i < 200; ++i)
        m.tick(in);
    check(ages == m.age && m.valid() && !m.flowing, "tap did not pause");
    send(S1_Wire, S1_Tomato, 17);
    send(S1_Frame, S1_DoorIce, Room::duration - 1);
    check(m.ready(S1_Frame) && !m.ready(S1_Wire) && !m.eaten, "frame first");
    send(S1_Wire, S1_Tomato, Room::duration - 17);
    m.interact(S1_Tomato);
    check(m.hint().find(L"얼음") != Str::npos, "help missed recovery after spending both sources");
    send(S1_DoorIce, S1_DrawerBattery);
    m.interact(S1_DrawerBattery);
    for (int i = 0; i < Room::slide; ++i)
        m.tick(in);
    send(S1_EmployeeCard, S1_DoorIce);
    m.interact(S1_EmployeeCard);
    m.interact(S1_DoorIce);
    check(m.state == CardTagged, "cross-pair route blocked");
    in.pressed['R'] = true;
    m.tick(in);
    check(!m.eaten && !m.hasCard && !m.awake() && !m.drawer && m.age == Room{}.age, "restart");
    m.wakeTicks = Room::rise;
    send(S1_Wire, S1_DrawerBattery);
    m.interact(S1_DrawerBattery);
    for (int i = 0; i < Room::slide; ++i)
        m.tick(in);
    send(S1_EmployeeCard, S1_Tomato);
    m.interact(S1_EmployeeCard);
    send(S1_Frame, S1_DoorIce);
    check(m.hasCard && !m.eaten && m.ready(S1_Wire), "pickup lost on later exchange");
    m.interact(S1_DoorIce);
    check(m.state == CardTagged, "hunger blocked free order");
}
void clockTransfers() {
    Room m;
    m.wakeTicks = Room::rise;
    Input in;
    auto send = [&](Target from, Target to) {
        m.select(from, true);
        m.select(to, false);
        check(m.valid(), "clock transfer unexpectedly blocked");
        in.held['F'] = true;
        for (int i = 0; i < Room::duration; ++i)
            m.tick(in);
        in.held['F'] = false;
    };
    const auto initial = m.age;
    send(S1_Wire, S1_Clock);
    check(m.ready(S1_Wire) && !m.ready(S1_Tomato) && m.age[S1_Clock] == Room::capacity(S1_Clock),
          "clock should absorb a full timeline without ripening the tomato");
    m.select(S1_Frame, true);
    m.select(S1_Clock, false);
    check(!m.valid(), "full clock accepted more time");
    send(S1_Clock, S1_DrawerBattery);
    check(m.ready(S1_DrawerBattery) && !m.ready(S1_Frame), "clock should drain the battery on its own");
    send(S1_Clock, S1_DoorIce);
    check(m.ready(S1_DoorIce) && m.age[S1_Clock] == 0, "clock should melt the ice without the card");
    m.select(S1_Clock, true);
    m.select(S1_Tomato, false);
    check(!m.valid(), "empty clock supplied time");
    send(S1_DoorIce, S1_Clock);
    check(!m.ready(S1_DoorIce) && m.age[S1_Clock] == Room::duration, "clock should recover time from the ice");
    in.pressed['R'] = true;
    m.tick(in);
    check(m.age == initial, "clock balance did not reset");
}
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
    Input in;
    m.compose(s, 0);
    check(s.data[Device][Cylinder].empty() && !m.dialogue(), "gun or speech before waking");
    in.left = in.held['F'] = true;
    for (int i = 0; i < Room::rise; ++i)
        m.tick(in);
    in.held['F'] = false;
    check(!m.shot.ticks && m.dialogue() && Str(m.dialogue()) == L"으.. 여기가 어디지? 배고파..", "wake line");
    m.compose(s, 0);
    check(s.vision.y > 0, "no hunger effect");
    check(!marked(1) && !marked(2), "puzzle directions visible before a shot");
    check(!s.data[Device][Cylinder].empty(), "missing first-person gun");
    const V lamp = m.layout.desk + turnY({.36f, 1.702f, .287f}, m.layout.deskTurns);
    check((s.deskLight - lamp).length() < .0001f, "desk light did not turn with the lamp");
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
    in.held['F'] = in.pressed['F'] = true;
    m.tick(in);
    in.held['F'] = false;
    check(m.state == Wake && !m.flowing, "wrong pair changed room");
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
    m.drawer = Room::slide;
    m.commit(DrawerOpened);
    m.select(S1_EmployeeCard, true);
    m.select(S1_DoorIce, false);
    in.held['F'] = in.pressed['F'] = true;
    m.tick(in);
    check(frozen() != before, "ice did not respond to transfer");
    in.held['F'] = false;
    const auto stopped = frozen();
    for (int i = 0; i < 90; ++i)
        m.tick(in);
    check(frozen() == stopped, "melt continued after release");
}
} // namespace

void stage1Props() {
    freeOrder();
    clockTransfers();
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
    Input in;
    m.wakeTicks = Room::rise;
    in.held['F'] = true;
    for (int i = 0; i < Room::duration; ++i)
        m.tick(in);
    in.held['F'] = false;
    m.interact(S1_Tomato);
    m.compose(moved, 1);
    check(m.eaten && !moved.vision.y && !moved.vision.z && !m.dialogue(), "hunger after eating");
    m.commit(CardTagged);
    const size_t before = m.walls.size();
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
