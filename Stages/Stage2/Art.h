#pragma once
#include "Room.h"
namespace dot::stage2 {
constexpr int dark = 0x18232e, trim = 0x405360, alloy = 0x889da2, ivory = 0xdbe1d7, mint = 0x52f2dc,
              orange = 0xff9650, brass = 0xd19a57, enamel = 0x286064, coal = 0x101b21, paper = 0xeee4c4;
void shell(Scene &, const Room &);
void hall(Scene &, const Room &, Target);
void wash(Scene &, const Room &, Target);
void thaw(Scene &, const Room &, Target);
void keyModel(Scene &, V, float, bool);
void ring(Scene &, V, float, int, float = .009f);
void snow(Scene &, V, float, int);
void bolts(Scene &, float, float, float);
void lamp(Scene &, V);
void panel(Scene &, V, V, int);
void vessel(Scene &, float, bool);
} // namespace dot::stage2
