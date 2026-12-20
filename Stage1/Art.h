#pragma once
#include "Room.h"
#include "../native/Scene.h"

namespace dot::stage1 {
constexpr int dark = 0x18232e, trim = 0x405360, alloy = 0x889da2, ivory = 0xdbe1d7, mint = 0x52f2dc,
              orange = 0xff9650, brass = 0xd19a57, enamel = 0x286064, coal = 0x101b21;
void bolt(Scene &s, V p);
void conduit(Scene &s, V a, V b, float radius, int col);
void desk(Scene &s, V origin, float scale, float slide, float highlight);
void shell(Scene &s, float light);
void bench(Scene &s);
void workstation(Scene &s, const Room &room, float light);
void exitDoor(Scene &s, const Room &room);
inline float drawerTravel(const Room &room) {
    return .69f * ease(float(room.drawer) / Room::slide);
}
} // namespace dot::stage1
