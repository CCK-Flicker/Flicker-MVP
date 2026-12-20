#include "Room.h"
namespace dot::stage1 {
Room::Room(Layout plan) : layout(std::move(plan)), walls(layout.walls) {
    layout.validate();
    body.p = layout.spawn;
    view.eye = body.p + V{0, 1.62f, 0};
    view.fov = 62;
    view.look(layout.lookAt);
}
Target Room::aim(float closest) const {
    Target result = None;
    for (auto &slot : layout.props) {
        if (slot.prop->canAim && !slot.prop->canAim(*this))
            continue;
        float d = slot.hit().intersect(view.eye, view.forward());
        if (d < closest) {
            closest = d;
            result = slot.prop->id;
        }
    }
    return result;
}
void Room::say(Str s) {
    notice = std::move(s);
    noticeTime = 2.3f;
}
void Room::commit(Event event) {
    state = event;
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
        else if (photo)
            photo = false;
        else if (!transfer && (past != None || future != None)) {
            past = future = None;
            noticeTime = 0;
        } else
            paused = true;
        return;
    }
    if (paused || photo)
        return;
    time += step;
    since += step;
    noticeTime -= step;
    view.turn(key.dx * .002f, key.dy * .002f);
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
    Target target = aim();
    if (target == None && (key.left || key.right || key.pressed['E']) && aim(10) != None)
        say(L"조금 더 가까이 다가가세요.");
    if (key.left != key.right)
        select(target, key.left);
    if (key.pressed['F'] && valid()) {
        transfer = 1;
        noticeTime = 0;
    } else if (key.pressed['E'])
        interact(target);
}
} // namespace dot::stage1
