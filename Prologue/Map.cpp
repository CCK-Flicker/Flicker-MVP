#include "Map.h"
namespace dot {
void Map::load(Place where) {
    place = where;
    paused = exitRequested = false;
    elapsed = 0;
    boarding = opening = 0;
    segment = 0;
    complete = false;
    terminal = false;
    cam = {};
    player = {};
    chart = false;
    fade = .46f;
    dormWakeRemaining = 0;
    tool = where != Place::Service;
    tx = {};
    pair.clear();
    cam.fov = 68;
    cam.pitch = -.085f;
    layout();
    if (train())
        cam.pitch = -.052f;
    cam.eye = player.p + V{0, 1.62f, 0};
}
void Map::beginDormWake() {
    dormWakeRemaining = dormWakeSeconds;
    fade = 0;
}
void Map::layout() {
    solids.clear();
    rooms.clear();
    route.clear();
    if (train() || final())
        return;
    if (inYard()) {
        yardLayout();
        return;
    }
    solids.push_back({{{0, -.25f, 32}, {50, .5f, 90}}, -1});
    if (place == Place::Service)
        serviceLayout();
    else if (place == Place::Works)
        worksLayout();
    else
        wardLayout();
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
    if (dormWakeRemaining > 0) {
        dormWakeRemaining = std::max(0.f, dormWakeRemaining - step);
        in.flush();
        return;
    }
    if (in.pressed[VK_TAB] && !rooms.empty() && !terminal && !seat() && !tx.active() && !boarding)
        chart = !chart;
    if (chart && !rooms.empty()) {
        in.flush();
        return;
    }
    if (in.pressed['F'] && !tx.active())
        load(place);
    if (place == Place::Title && (elapsed >= 4 || in.pressed[VK_RETURN])) {
        exitRequested = true;
        in.flush();
        return;
    }
    time += step;
    elapsed += step;
    fade = std::max(0.f, fade - step);
    if (final()) {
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
        if (boarding >= 2.3f)
            exitRequested = true;
        in.flush();
        return;
    }
    cam.turn(in.dx * in.lookScale * .002f, in.dy * in.lookScale * .002f);
    if (train()) {
        if (in.pressed[VK_SPACE]) {
            float reveal = place == Place::Rail ? 15.4f : 5.f;
            elapsed = elapsed < reveal ? reveal : std::max(elapsed, rideEnd() - 1.f);
        }
        if (elapsed >= rideEnd())
            exitRequested = true;
        in.flush();
        return;
    }
    bool use = in.pressed['E'];
    if (terminal && !seat()) {
        if (use)
            exitRequested = true;
        in.flush();
        return;
    }
    updateDevices(in);
    if (exitRequested) {
        in.flush();
        return;
    }
    if (!seat()) {
        if (inYard() && complete && opening < 1) {
            opening = std::min(1.f, opening + step * .54f);
            yardGates();
        }
        V stepDir = V{sinf(cam.yaw), 0, cosf(cam.yaw)} * float(in.held['W'] - in.held['S']) +
                    cam.right() * float(in.held['D'] - in.held['A']);
        player.advance(stepDir.unit() * (in.held[VK_SHIFT] ? 5.6f : 3.34f), solids);
        if (place == Place::Service)
            serviceTriggers(use);
        else if (place == Place::Works)
            worksTriggers();
        else if (inYard())
            exitRequested = complete && player.p.z > 36;
        else if (place == Place::Ward)
            wardTriggers(use);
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
