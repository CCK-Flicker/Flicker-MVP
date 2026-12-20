#pragma once
#include "Map.h"
#include "../Stage1/Room.h"
#include <optional>

namespace dot {
struct Campaign {
    Map map;
    std::optional<stage1::Room> room;
    explicit Campaign(bool skip = false) {
        if (skip)
            room.emplace();
        else
            map.load(Place::Service);
    }
    bool finished() const { return room && room->state == stage1::Stage1Completed; }
    bool paused() const { return room ? room->paused : map.paused; }
    bool capture() const { return !paused() && (room ? !finished() : !map.final()); }
    void loseFocus() {
        if (room)
            room->paused = !finished();
        else
            map.paused = true;
    }
    void tick(Input &in) {
        if (room) {
            if (in.pressed[VK_F2]) {
                room.reset();
                map.paused = false;
                map.load(Place::Service);
                in = {};
                return;
            }
            if (in.pressed['M'])
                map.quiet = !map.quiet;
            room->tick(in);
            return;
        }
        bool title = map.place == Place::Title && !map.paused && !in.pressed[VK_ESCAPE];
        if (in.pressed[VK_F9] || (title && (map.elapsed >= 4 || in.pressed[VK_RETURN]))) {
            room.emplace();
            in = {};
            return;
        }
        map.tick(in);
    }
    void draw(Renderer &r, const wchar_t *file = nullptr) {
        if (room)
            room->draw(r, file);
        else
            map.draw(r, file);
    }
};
} // namespace dot
