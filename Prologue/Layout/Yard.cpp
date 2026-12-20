#include "Yard.h"
namespace dot {
using namespace yardArt;
void Map::yardLayout() {
    player.p.z = 1;
    cam.pitch = .06f;
    auto block = [&](int id, float x, float z, float w, float d, float h) {
        solids.push_back({{{x, h * .5f, z}, {w, h, d}}, id});
    };
    rooms = {{L"하부 집하장", -16, 0, 16, 32}, {L"거주동 반입구", 2, 32, 6, 38}};
    solids.push_back({{{0, -.25f, 19}, {33, .5f, 39}}, -1});
    block(Wall, 0, 0, 32, .32f, 5);
    for (float a : {-1.f, 1.f}) {
        block(Wall, a * 16, 16, .4f, 32, 3.6f);
        block(Column, a * 11, 8.45f, 1.52f, 2.87f, 8.42f);
        block(Wall, 4 + a * 2, 35, .32f, 6, 5.6f);
        block(Column, 4 + a * 2.35f, 30, .69f, .9f, 8.42f);
    }
    block(Wall, -7, 32, 18, .56f, 7);
    block(Wall, 11, 32, 10, .56f, 7);
    block(Wall, 4, 38, 4, .31f, 5);
    block(Carriage, -2, 13, 7.6f, 3.02f, 2.88f);
    block(Cargo, -12, 23, 6, 2.82f, 4.5f);
    block(Cargo, -5, 26, 5.4f, 2.82f, 2.4f);
    block(Cargo, 11.9f, 15.3f, 6.2f, 2.82f, 3.1f);
    block(Cargo, 12, 28, 5.9f, 3, 4.8f);
    block(Bin, -6, 5, 2.55f, 1.44f, 1.32f);
    block(Bin, 6, 8, 2.55f, 1.44f, 1.32f);
    block(Bin, 1.5f, 20.9f, 2.55f, 1.44f, 1.32f);
    block(Bin, -13, 13.4f, 2.55f, 1.44f, 1.32f);
    for (V p : drumRows)
        block(Drums, p.x + .69f, p.z, 2.06f, 1.12f, 1);
    socket(L"폐객차 기록계", {-1, 1.39f, 10.68f}, L"인양기", {-9, 1.39f, 18});
    pair.push_back({Receiver, L"방화문", {{8, 1.39f, 23}, {1.24f, 1.65f, 1.1f}}, 0, 5000});
    for (auto &o : pair)
        block(Base, o.base.c.x, o.base.c.z, 1, 1, 2.18f);
    block(Load, 4, 30, 3.96f, 1.64f, 2.71f);
    block(Shutter, 4, 32, 4, .28f, 4.4f);
    route = {point(0, 1),     point(-1, 8), point(-8, 10), point(-8, 16),
             point(4, 17.8f), point(6, 21), point(4, 27),  point(4, 37)};
}
void Map::yardGates() {
    for (auto &b : solids) {
        if (b.id == Load)
            b.c.y = b.d.y * .5f + 3.87f * ease(opening * 1.4f);
        if (b.id == Shutter)
            b.c.y = b.d.y * .5f + 3.51f * ease((opening - .26f) * 1.38f);
    }
}
} // namespace dot
