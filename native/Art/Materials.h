#pragma once
#include "../Scene.h"
namespace dot {
constexpr int ivory = 0xe8e4d8, green = 0x25463d, black = 0x192321, cyan = 0x25ead6, amber = 0xff983d,
              red = 0xce4533, steel = 0x839398, gold = 0xdca557, white = 0xfff9d9;
void clockFace(Scene &scene, V c, float radius, float time);
} // namespace dot
