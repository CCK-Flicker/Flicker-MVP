#include "Map.h"
namespace dot {
void Map::load(Place where) {
    place = where;
    elapsed = 0;
    boarding = opening = 0;
    segment = 0;
    complete = false;
    terminal = false;
    cam = {};
    player = {};
    chart = false;
    fade = .46f;
    tool = where != Place::Service;
    tx = {};
    pair.clear();
    layout();
    cam.fov = 68;
    cam.pitch = -.085f;
    if (where == Place::Service) {
        player.p = {-1.3f, 0, -1};
        cam.yaw = -.17f;
    }
    if (inYard()) {
        player.p.z = 1;
        cam.pitch = .06f;
    }
    if (where == Place::Ward)
        player.p.z = 1;
    if (where == Place::Works)
        player.p.z = 1;
    if (seat()) {
        player.p = {4, 0, 42};
        cam.yaw = pi;
        socket(L"봉인된 신경 조직", {4.77f, 1.41f, 40.4f}, L"삭제 장치의 생체 수용체",
               {3.23f, 1.41f, 40.4f});
    }
    if (train())
        cam.pitch = -.052f;
    cam.eye = player.p + V{0, 1.62f, 0};
}
void Map::layout() {
    solids.clear();
    rooms.clear();
    route.clear();
    auto block = [&](float x, float z, float w, float d, float h = 4.f) {
        solids.push_back({{{x, h * .5f, z}, {w, h, d}}, -1});
    };
    auto room = [&](const wchar_t *name, float l, float a, float r, float b) {
        rooms.push_back({name, l, a, r, b});
        block(l, (a + b) * .5f, .18f, b - a);
        block(r, (a + b) * .5f, .18f, b - a);
    };
    auto gate = [&](float l, float r, float z, float x, float width = 2.4f) {
        float a = x - width * .5f, b = x + width * .5f;
        if (a > l)
            block((l + a) * .5f, z, a - l, .24f);
        if (r > b)
            block((b + r) * .5f, z, r - b, .24f);
    };
    if (train() || final())
        return;
    if (inYard()) {
        yardLayout();
        return;
    }
    solids.push_back({{{0, -.25f, 32}, {50, .5f, 90}}, -1});
    if (place == Place::Service) {
        room(L"숙소 037", -4.6f, -2, 1.6f, 4);
        block(-1.5f, -2, 6.2f, .2f);
        gate(-4.6f, 1.6f, 4, 0, 2);
        block(-3.7f, 1.25f, 1.35f, 2.8f, .62f);
        block(-2.13f, 3.35f, 1.65f, 1, .84f);
        room(L"생활 복도", -1.6f, 4, 1.6f, 20);
        gate(-6, 6, 20, 0);
        room(L"비상 정비실", -6, 20, 6, 32);
        gate(-6, 10, 32, 4);
        block(-2.15f, 25, 2.5f, 1.2f, .92f);
        block(1.22f, 28, 2.6f, 2.6f, 3.7f);
        room(L"화물 운송실", -6, 32, 10, 50);
        gate(-6, 10, 50, 4, 3.2f);
        block(.6f, 42, 2, 2, 1.7f);
        block(7.4f, 42, 2, 2, 2.2f);
        room(L"철교  /  승강장", 2.35f, 50, 5.65f, 69);
        block(4, 67.25f, 3.3f, .28f);
        for (auto &b : solids)
            if (b.d.z == 19) {
                b.c.y = .48f;
                b.d.y = .96f;
            }
        route = {point(-1.3f, -1), point(0, 3),  point(0, 21.5f), point(-1, 23.6f),
                 point(4, 25),     point(4, 38), point(4, 48),    point(4, 67)};
    } else if (place == Place::Works) {
        room(L"정제동", -10, -1, 10, 26);
        block(0, -1, 20, .2f);
        gate(-10, 10, 26, 2, 3.6f);
        block(2, 25.5f, 3.6f, .28f);
        block(0, 13, 8, 8, 4);
        block(6.8f, 7, 2, 3, 2);
        block(-8.6f, 17, 1.4f, 7, 3);
        route = {point(0, 1), point(0, 5), point(-6, 6), point(-6, 20), point(2, 21), point(2, 24.8f)};
    } else {
        room(L"거주동", -3, 0, 9, 16);
        block(3, 0, 12, .2f);
        gate(-3, 12, 16, 7);
        block(.3f, 12, 6.4f, 2, 3.5f);
        room(L"폐쇄 연구소", 2, 16, 12, 30);
        gate(2, 12, 30, 4, 2.6f);
        block(4, 21, 3, 1.1f, 3);
        block(10, 21, 4, 1.1f, 4);
        for (int i = 0; i < 3; i++)
            block(3.33f, 23 + i * 2.2f, 1.56f, 1.64f, 3.7f);
        block(9.85f, 26.1f, .22f, 8.1f);
        room(L"관찰 통로", 2.42f, 30, 5.58f, 34);
        room(L"기억정합실", -5, 34, 13, 51);
        gate(-5, 13, 34, 4);
        block(4, 51, 18, .2f);
        block(4, 42, 1.4f, 1.32f, 1.4f);
        block(5.78f, 41, .86f, .86f, 1.4f);
        for (int i = 0; i < 40; i++) {
            float a = 2 * pi * i / 40;
            if (cosf(a) < -.97f)
                continue;
            block(4 + 8.46f * sinf(a), 42 + 8.46f * cosf(a), 1.43f, 1.43f, 6);
        }
        route = {point(0, 1),     point(0, 8),     point(7, 8),  point(7, 18.2f), point(7, 24),
                 point(7, 27.9f), point(4, 28.6f), point(4, 36), point(4, 40.38f)};
    }
}
void Map::socket(Str a, V p, Str b, V q) {
    tx = {};
    pair = {{Self, a, {p, {1.24f, 1.65f, 1.1f}}, 5000, 5000},
            {Receiver, b, {q, {1.24f, 1.65f, 1.1f}}, 0, 5000}};
}
int Map::aim() const {
    if (!ready() || complete)
        return -1;
    float limit = 11;
    for (auto &b : solids)
        limit = std::min(limit, b.intersect(cam.eye, cam.forward()) + .96f);
    int id = -1;
    for (int i = 0; i < int(pair.size()); ++i) {
        Box b = pair[i].base;
        if (seat())
            b.d = {.64f, .93f, .52f};
        float d = b.intersect(cam.eye, cam.forward());
        if (d < limit) {
            limit = d;
            id = i;
        }
    }
    return id;
}
V Map::next() const {
    if (route.empty())
        return {};
    return route[std::min(size_t(segment + 1), route.size() - 1)];
}
void Map::tick(Input &in) {
    if (in.pressed[VK_ESCAPE])
        paused = !paused;
    if (paused) {
        in.flush();
        return;
    }
    if (in.pressed['M'])
        quiet = !quiet;
    if (in.pressed[VK_TAB] && !rooms.empty() && !terminal && !seat() && !tx.active() && !boarding)
        chart = !chart;
    if (chart && !rooms.empty() && !in.pressed[VK_F2] && !in.pressed[VK_F3] && !in.pressed[VK_F4] &&
        !in.pressed[VK_F5] && !in.pressed[VK_F6] && !in.pressed[VK_F7] && !in.pressed[VK_F8]) {
        in.flush();
        return;
    }
    if (in.pressed['F'] && !tx.active())
        load(place);
    if (in.pressed[VK_F2])
        load(Place::Service);
    if (in.pressed[VK_F3])
        load(Place::Rail);
    if (in.pressed[VK_F4])
        load(Place::Works);
    if (in.pressed[VK_F5])
        load(Place::Parallel);
    if (in.pressed[VK_F6])
        load(Place::Ward);
    if (in.pressed[VK_F8])
        load(Place::Yard);
    if (in.pressed[VK_F7]) {
        load(Place::Ward);
        player.p = {4, 0, 35};
        segment = 7;
        complete = true;
    }
    time += step;
    elapsed += step;
    fade = std::max(0.f, fade - step);
    if (final()) {
        if (place == Place::Recall && elapsed >= 63)
            load(Place::Title);
        in.flush();
        return;
    }
    if (boarding > 0) {
        boarding += step;
        float align = ease(boarding / .84f);
        float walk = ease((boarding - .68f) / 1.62f);
        V threshold = trainDoor() + V{0, 1.62f, 0};
        cam.eye = mix(approach.eye, threshold - V{0, 0, 1.2f}, align) +
                  V{0, .027f * sinf(walk * 4 * pi), 3.8f * walk};
        cam.yaw = remainderf(approach.yaw, 2 * pi) * (1 - align);
        cam.pitch = approach.pitch * (1 - align) - .052f * align;
        if (boarding >= 2.3f) {
            load(place == Place::Service ? Place::Rail : Place::Parallel);
            fade = 0;
        }
        in.flush();
        return;
    }
    cam.turn(in.dx * .002f, in.dy * .002f);
    if (train()) {
        if (in.pressed[VK_SPACE]) {
            float reveal = place == Place::Rail ? 15.4f : 5.f;
            elapsed = elapsed < reveal ? reveal : std::max(elapsed, rideEnd() - 1.f);
        }
        if (elapsed >= rideEnd())
            load(place == Place::Rail ? Place::Works : Place::Yard);
        in.flush();
        return;
    }
    bool use = in.pressed['E'];
    if (terminal && !seat()) {
        if (use)
            load(Place::Chamber);
        in.flush();
        return;
    }
    if (ready() && !complete && !tx.active()) {
        tx.wheel(in.wheel);
        if (in.pressed['R'])
            tx.cancel();
        else {
            if (in.left)
                tx.select(aim(), true, pair);
            if (in.right)
                tx.select(aim(), false, pair);
            if (use && tx.limit(pair) > 0)
                tx.begin(pair, tx.limit(pair));
        }
    }
    if (tx.active() && tx.advance(pair)) {
        tx.cancel();
        if (inYard()) {
            complete = pair[1].ms == 2000 && pair[2].ms == 3000;
        } else if (pair[1].ms == 5000) {
            if (seat()) {
                load(Place::Recall);
                in.flush();
                return;
            }
            complete = true;
            pair.clear();
        }
    }
    if (!seat()) {
        if (inYard() && complete && opening < 1) {
            opening = std::min(1.f, opening + step * .54f);
            yardGates();
        }
        V stepDir = V{sinf(cam.yaw), 0, cosf(cam.yaw)} * float(in.held['W'] - in.held['S']) +
                    cam.right() * float(in.held['D'] - in.held['A']);
        player.advance(stepDir.unit() * (in.held[VK_SHIFT] ? 5.6f : 3.34f), solids);
        auto &p = player.p;
        if (place == Place::Service) {
            if (!tool) {
                p.z = std::min(p.z, 31.f);
                if (use && (p - point(-2.15f, 25)).length() < 3.65f)
                    tool = true;
            } else if (!complete && segment < 6) {
                if (!ready() && p.z > 32)
                    socket(L"낙하 화물", {.6f, 1.58f, 40.87f}, L"승강기 구동축", {7.4f, 1.58f, 40.87f});
                p.z = std::min(p.z, 46.f);
            } else if (segment < 6 && p.z > 46) {
                complete = false;
                segment = 6;
                socket(L"철교 인장기", {2.75f, 1.24f, 51}, L"열차 시동기", {5.25f, 1.24f, 51});
            }
            if (segment == 6 && !complete)
                p.z = std::min(p.z, 50.f);
        } else if (place == Place::Works) {
            if (!complete) {
                if (!ready())
                    socket(L"정제 피스톤", {-3.2f, 1.55f, 8.32f}, L"냉각 펌프", {3.2f, 1.55f, 8.32f});
                p.z = std::min(p.z, 8.f);
            }
        } else if (inYard()) {
            if (complete && p.z > 36)
                load(Place::Ward);
        } else if (place == Place::Ward) {
            if (!complete) {
                if (!ready() && p.z > 16)
                    socket(L"파기된 CCTV", {5.03f, 1.44f, 20.24f}, L"기록 판독기",
                           {8.78f, 1.44f, 20.24f});
                p.z = std::min(p.z, 20.f);
            }
            if (use && (p - point(4.8f, 41)).length() < 2.75f) {
                terminal = true;
            }
        }
        if (place == Place::Service && p.z > 34 && segment < 5)
            segment = 5;
        if (!route.empty() && segment + 2 < int(route.size()) && (player.p - next()).length() < 1.8f &&
            !(place == Place::Service && segment == 5))
            ++segment;
        cam.eye = player.p + V{0, 1.62f, 0};
        if ((place == Place::Works || place == Place::Service) && use && canBoard()) {
            approach = cam;
            boarding = step;
        }
    }
    in.flush();
}
} // namespace dot
