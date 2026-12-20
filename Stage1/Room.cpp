#include "Room.h"
namespace dot::stage1 {
Room::Room() {
    body.p = {-1.65f, 0, 0};
    view.eye = body.p + V{0, 1.62f, 0};
    view.fov = 62;
    view.look({-1.65f, 1.41f, 2.4f});
    walls = {{{{1, -.1f, 0}, {11, .2f, 6.4f}}},
             {{{0, 1.6f, 3.1f}, {8, 3.2f, .2f}}},
             {{{0, 1.6f, -3.1f}, {8, 3.2f, .2f}}},
             {{{-4.1f, 1.6f, 0}, {.2f, 3.2f, 6}}},
             {{{5.3f, 1.6f, 2}, {2.6f, 3.2f, 2}}},
             {{{5.3f, 1.6f, -2}, {2.6f, 3.2f, 2}}},
             {{{-1.87f, .36f, 2.47f}, {3.27f, .72f, 1.06f}}},
             {{{1.54f, .56f, 2.5f}, {2.62f, 1.12f, 1}}},
             // Leave clearance for the drawer even if opened at point blank range.
             {{{2.08f, .5f, 1.65f}, {1.32f, 1, .7f}}},
             {{{4.1f, 1.35f, 0}, {.28f, 2.7f, 2}}}};
}
Target Room::active() const {
    switch (state) {
    case Wake:
        return S1_Wire;
    case TomatoConsumed:
        return S1_Frame;
    case DrawerOpened:
        return S1_EmployeeCard;
    default:
        return None;
    }
}
bool Room::valid() const {
    return active() != None && past == active() && future == past + 1;
}
float Room::progress(Target id) const {
    int start = (id / 2) * 2;
    if (state > start)
        return 1;
    return state == start ? ease(float(transfer) / duration) : 0;
}
Target Room::aim(float closest) const {
    Target result = None;
    for (int i = 0; i < None; ++i) {
        if (i == S1_EmployeeCard && (state < DrawerOpened || state >= CardCollected))
            continue;
        if (i == S1_DrawerBattery && drawer)
            continue;
        float d = items[i].hit.intersect(view.eye, view.forward());
        if (d < closest) {
            closest = d;
            result = Target(i);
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
    switch (event) {
    case Pair1Completed:
        say(L"전선 연결 완료   ·   토마토가 익었다.");
        break;
    case Pair2Completed:
        say(L"사진 복구 완료   ·   서랍 잠금 해제");
        break;
    case Pair3Completed:
        say(L"사원증 복구 완료   ·   얼음이 녹았다.");
        break;
    default:
        break;
    }
}
void Room::select(Target id, bool rewind) {
    if (active() == None || (id != active() && id != active() + 1))
        return;
    Target &slot = rewind ? past : future, &other = rewind ? future : past;
    if (other == id)
        other = None;
    slot = id;
    noticeTime = 0;
}
void Room::interact(Target id) {
    if (id == S1_Tomato && state == Pair1Completed)
        commit(TomatoConsumed);
    if (id == S1_Frame && state >= Pair2Completed)
        photo = true;
    if (id == S1_DrawerBattery) {
        if (state < Pair2Completed)
            say(L"잠겨 있다.");
        else if (state == Pair2Completed)
            drawer = 1;
    }
    if (id == S1_EmployeeCard) {
        if (state == DrawerOpened)
            say(L"부러져 있다. 먼저 복구해야겠어.");
        else if (state == Pair3Completed)
            commit(CardCollected);
    }
    if (id == S1_DoorIce) {
        if (state < Pair3Completed)
            say(L"얼음 때문에 태그할 수 없다.");
        else if (state == Pair3Completed)
            say(L"사원증이 필요하다.");
        else if (state == CardCollected)
            commit(CardTagged);
    }
}
void Room::tick(Input &in) {
    Input key = in;
    in.flush();
    if (key.pressed['R']) {
        *this = Room{};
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
            walls.pop_back();
        if (door == opening && body.p.x > 4.48f && fabsf(body.p.z) < 1)
            commit(Stage1Completed);
        return;
    }
    if (transfer) {
        if (++transfer == duration) {
            transfer = 0;
            commit(Event(state + 1));
        }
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
