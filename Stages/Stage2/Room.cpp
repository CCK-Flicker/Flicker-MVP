#include "Room.h"

namespace dot::stage2 {
Room::Room() {
    setup();
}
void Room::enterFrom(const std::string &id) {
    intro = id == "stage1" ? fadeTicks : 0;
}
int Room::sound() const {
    if (intro || finished())
        return -1;
    if (descent)
        return 7;
    if (transfer)
        return 5;
    if (noticeTime > 2.05f)
        return 1;
    return 0;
}
Target Room::aim(float distance, float *hit) const {
    V ray = view.forward();
    for (const auto &wall : walls)
        if (wall.id != 3)
            distance = std::min(distance, wall.intersect(view.eye, ray));
    Target best = None;
    for (int i = 0; i < None; ++i) {
        Target t = Target(i);
        if (!present(t))
            continue;
        float d = box(t).intersect(view.eye, ray);
        if (d < distance) {
            best = t;
            distance = d;
        }
    }
    if (hit)
        *hit = distance;
    return best;
}
void Room::fire(bool rewind) {
    float d;
    Target t = aim(12.f, &d);
    shot = {view.eye + view.forward() * d, rewind, BeamShot::duration};
    if (t == None)
        return;
    if (!canShift(t)) {
        say(t == Heater && !heating ? L"먼저 해동기를 가동해야 한다."
                                    : L"가까이에서 E로 조사할 수 있다.");
        return;
    }
    Target &slot = rewind ? past : future;
    Target &other = rewind ? future : past;
    if (other == t)
        other = None;
    slot = t;
    noticeTime = 0;
}
void Room::clearSelection() {
    past = future = None;
    shot = {};
}
void Room::say(Str text) {
    notice = std::move(text);
    noticeTime = 2.3f;
}
void Room::tick(Input &in) {
    Input k = in;
    in.flush();
    if (k.pressed['R']) {
        *this = Room{};
        return;
    }
    if (finished())
        return;
    if (k.pressed[VK_ESCAPE]) {
        if (paused)
            paused = false;
        else if (page != Page::Game)
            page = Page::Game;
        else if (!transfer && (past != None || future != None))
            clearSelection();
        else
            paused = true;
        return;
    }
    if (paused)
        return;
    if (intro) {
        --intro;
        return;
    }
    if (descent) {
        ++descent;
        return;
    }
    if (page != Page::Game) {
        if (page == Page::Keypad)
            type(k);
        else if (k.pressed['E'])
            page = Page::Game;
        return;
    }
    if (shot.ticks)
        --shot.ticks;
    time += step;
    noticeTime -= step;
    if (unlocked)
        drawer = clamp(drawer + step * 2);
    if (open)
        window = clamp(window + step * 2);
    auto moveDoor = [&](float &p, int id) {
        if (p >= 1)
            return;
        p = clamp(p + step * 1.4f);
        if (p >= 1)
            std::erase_if(walls, [id](const Solid &w) { return w.id == id; });
    };
    if (access)
        moveDoor(slide, 1);
    if (inside)
        moveDoor(lift, 2);

    view.turn(k.dx * .002f, k.dy * .002f);
    V wish = view.right() * float(k.held['D'] - k.held['A']) +
             cross(view.right(), {0, 1, 0}) * float(k.held['W'] - k.held['S']);
    body.advance(wish.unit() * 2.75f, walls);
    view.eye = body.p + V{0, 1.62f, 0};

    if (transfer) {
        if (++transfer == duration) {
            // Commit both sides on this tick. No physical interactions during the animation.
            changed[past] = !changed[past];
            changed[future] = !changed[future];
            if (changed[Heater])
                heating = false;
            transfer = 0;
            clearSelection();
        }
        return;
    }
    if (k.left != k.right)
        fire(k.left);
    if (k.pressed['F']) {
        if (valid()) {
            transfer = 1;
            noticeTime = 0;
        } else if (past != None || future != None)
            say(past == None || future == None ? L"서로 다른 두 대상을 선택해야 한다."
                                               : L"이 방향으로는 더 이동할 수 없다.");
    } else if (k.pressed['E']) {
        Target t = aim();
        if (t != None)
            interact(t);
        else if (aim(12.f) != None)
            say(L"거리가 너무 멀다.");
        if (!canShift(past))
            past = None;
        if (!canShift(future))
            future = None;
    }
}
} // namespace dot::stage2
