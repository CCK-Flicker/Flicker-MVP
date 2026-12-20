#pragma once
#include "../Map.h"
namespace dot::yardArt {
enum Fixture { Wall, Bin, Cargo, Carriage, Column, Base, Load, Shutter, Drums };
inline const V drumRows[] = {point(-13, 10), point(-12, 19), point(12, 12.9f),
                             point(12, 19),  point(12, 24),  point(-9, 28)};
} // namespace dot::yardArt
