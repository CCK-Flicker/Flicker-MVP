#include "Room.h"
namespace dot::stage1 {
Room::Room(Layout plan) : layout(std::move(plan)), walls(layout.walls) {
    layout.validate();
    body.p = layout.spawn;
    view.eye = body.p + V{0, 1.62f, 0};
    view.fov = 62;
    view.look(layout.lookAt);
}
Target Room::aim(float closest, float *distance) const {
    const V ray = view.forward();
    for (const auto &wall : walls)
        if (wall.id != drawerClearance)
            closest = std::min(closest, wall.intersect(view.eye, ray));
    Target result = None;
    for (auto &slot : layout.props) {
        if (slot.prop->canAim && !slot.prop->canAim(*this))
            continue;
        float d = slot.hit().intersect(view.eye, ray);
        if (d < closest) {
            closest = d;
            result = slot.prop->id;
        }
    }
    if (distance)
        *distance = closest;
    return result;
}
void Room::fire(bool rewind) {
    float distance;
    Target hit = aim(12.f, &distance);
    shot = {view.eye + view.forward() * distance, rewind, BeamShot::duration};
    if (hit != None)
        select(hit, rewind);
}
void Room::say(Str s) {
    notice = std::move(s);
    noticeTime = 2.3f;
}
void Room::commit(Event event) {
    state = event;
    shot = {};
    since = 0;
    past = future = None;
    noticeTime = 0;
}
void Room::interact(Target id) {
    if (id != None)
        if (auto use = layout.item(id).prop->use)
            use(*this);
}
void Room::tick(Input &in) {
    Input key = in;
    in.flush();
    if (key.pressed['R']) {
        *this = Room{layout};
        return;
    }
    if (state == Stage1Completed)
        return;
    if (key.pressed[VK_ESCAPE]) {
        if (paused)
            paused = false;
        else if (inspecting)
            inspecting = false;
        else if (!transfer && (past != None || future != None)) {
            past = future = None;
            shot = {};
            noticeTime = 0;
        } else
            paused = true;
        return;
    }
    if (paused || inspecting)
        return;
    if (shot.ticks > 0)
        --shot.ticks;
    time += step;
    since += step;
    noticeTime -= step;
    view.turn(key.dx * key.lookScale * .002f, key.dy * key.lookScale * .002f);
    V side = view.right();
    V wish = side * float(key.held['D'] - key.held['A']) +
             cross(side, {0, 1, 0}) * float(key.held['W'] - key.held['S']);
    body.advance(wish.unit() * 2.75f, walls);
    view.eye = body.p + V{0, 1.62f, 0};
    if (state == CardTagged) {
        if (door < opening && ++door == opening)
            std::erase_if(walls, [](const Solid &wall) { return wall.id == exitBarrier; });
        if (door == opening && layout.exit.covers(body.p, 0))
            commit(Stage1Completed);
        return;
    }
    if (transfer) {
        if (++transfer == duration)
            finishTransfer();
        return;
    }
    if (drawer && drawer < slide) {
        if (++drawer == slide)
            commit(DrawerOpened);
        return;
    }
    if (key.left != key.right)
        fire(key.left);
    if (key.pressed['F']) {
        if (valid()) {
            transfer = 1;
            noticeTime = 0;
        } else if (past != None || future != None)
            say(L"전송 불가");
    } else if (key.pressed['E']) {
        Target target = aim();
        if (target != None)
            interact(target);
        else if (aim(12.f) != None)
            say(L"거리가 너무 멀다.");
    }
}
} // namespace dot::stage1
