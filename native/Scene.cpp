#include "Scene.h"
namespace dot {
void Scene::clear() {
    for (auto &passList : data)
        for (auto &list : passList)
            list.clear();
    labels.clear();
    pass = Opaque;
    alpha = 1;
    tint = 0;
    origin = {};
    turns = 0;
    tag = 0;
    cellLights = {};
    workLight = {};
    deskLight = {};
    vision = {1, 0, 0, 0};
}
static F4 f4(V p, float w = 0) {
    return {p.x, p.y, p.z, w};
}
void Scene::add(Mesh shape, V center, V x, V y, V z, int col, float light, float style) {
    if (turns) {
        center = turnY(center, turns);
        x = turnY(x, turns);
        y = turnY(y, turns);
        z = turnY(z, turns);
    }
    if (tint)
        col = tint;
    F4 color = {((col >> 16) & 255) / 255.f, ((col >> 8) & 255) / 255.f, (col & 255) / 255.f, alpha};
    float bevel =
        shape == Cube ? std::min(.048f, .16f * std::min({x.length(), y.length(), z.length()})) : 0;
    data[pass][shape].push_back(
        {f4(origin + center, light), f4(x, style), f4(y, bevel), f4(z, tag), color});
}
void Scene::box(V p, V d, int col, float light, float style) {
    if (d.x <= 0 || d.y <= 0 || d.z <= 0)
        return;
    add(Cube, p, {d.x, 0, 0}, {0, d.y, 0}, {0, 0, d.z}, col, light, style);
}
void Scene::ball(V c, V d, int col, float glow) {
    add(Sphere, c, {d.x, 0, 0}, {0, d.y, 0}, {0, 0, d.z}, col, glow);
}
void Scene::model(Mesh shape, V c, V d, int col, float style) {
    add(shape, c, {d.x, 0, 0}, {0, d.y, 0}, {0, 0, d.z}, col, 0, style);
}
void Scene::rod(V a, V b, float radius, int col, float glow, float style) {
    V y = b - a;
    if (y.length() < .0001f)
        return;
    V x = cross(y, fabsf(y.unit().y) > .95f ? V{1, 0, 0} : V{0, 1, 0}).unit(), z = cross(x, y).unit();
    add(Cylinder, (a + b) * .5f, x * (radius * 2), y, z * (radius * 2), col, glow, style);
}
void Scene::label(V p, Str s, int col, float size) {
    if (pass == Opaque)
        labels.push_back({origin + turnY(p, turns), std::move(s), col, size});
}
} // namespace dot
