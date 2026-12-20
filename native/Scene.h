#pragma once
#include "Game.h"
#include <DirectXMath.h>

namespace dot {
using F4 = DirectX::XMFLOAT4;
struct Instance {
    F4 pos, x, y, z, color;
};
enum Pass { Opaque, Shell, Ghost, Device };
enum Mesh {
    Cube,
    Cylinder,
    Sphere,
    Planter,
    Saucer,
    Cup,
    Shade,
    Knob,
    Grip,
    Fruit,
    Leaf,
    Pillow,
    Quilt,
    Drape,
    Roll,
    Crystal,
    Icicle,
    Coat,
    MeshCount
};
// Material indices shared with Shader.hlsl.inc.
namespace finish {
constexpr float plaid = 13, mountainPrint = 14, orbitPrint = 15, rug = 16;
constexpr float clay = 17, glaze = 18, skin = 19, foliage = 20, cloth = 21, leather = 22, painted = 23,
                paper = 24, earth = 25, brass = 26, crust = 27, rubber = 28;
} // namespace finish
struct Label {
    V pos;
    Str text;
    int color;
    float size;
};
struct Scene {
    std::vector<Instance> data[4][MeshCount];
    std::vector<Label> labels;
    // xyz = world position, w = signed charge (past / future).
    std::array<F4, 3> cellLights{};
    V workLight{}, deskLight{};
    F4 vision{1, 0, 0, 0}; // lid aperture, hunger, camera roll (radians), reserved
    Pass pass = Opaque;
    int tint = 0;
    float alpha = 1, tag = 0;
    V origin{};
    int turns = 0;
    void clear();

    // Models issue local-space commands. No transform, highlight or alpha
    // from one prop may affect the next prop.
    template <typename Draw> void at(V position, Draw draw, int quarters = 0) {
        const V previous = origin;
        const Pass oldPass = pass;
        const float oldAlpha = alpha, oldTag = tag;
        const int oldTint = tint;
        const int previousTurns = turns;
        origin = origin + turnY(position, turns);
        turns = (turns + quarters) & 3;
        draw(*this);
        origin = previous;
        turns = previousTurns;
        pass = oldPass;
        alpha = oldAlpha;
        tag = oldTag;
        tint = oldTint;
    }
    void add(Mesh shape, V center, V x, V y, V z, int col, float light = 0, float style = 0);
    void box(V p, V size, int col, float glow = 0, float style = 0);
    void model(Mesh shape, V center, V size, int col, float style = 0);
    void rod(V a, V b, float radius, int col, float glow = 0, float style = 0);
    void ball(V c, V size, int col, float glow = 0);
    void label(V p, Str s, int col = 0xe8e4d8, float size = .28f);
    void office(const Game &g);
    void lab(const Game &g);
    void actor(const Game &g, int id, int time);
    void timeGun(const Camera &view, const BeamShot &shot, bool past, bool future, float progress);
    void instrument(const Game &g, V c, float scale);
    void build(const Game &g);
};
} // namespace dot
