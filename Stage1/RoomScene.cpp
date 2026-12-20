#include "Art.h"
#include "../native/Renderer.h"

namespace dot::stage1 {
void Room::compose(Scene &s, float light) const {
    s.clear();
    shell(s, light);
    s.at(layout.bench, bench);
    s.at(layout.desk, [&](Scene &local) { workstation(local, *this); }, layout.deskTurns);
    exitDoor(s, *this);
    for (auto &slot : layout.props) {
        Target id = slot.prop->id;
        int tag = id == past ? 1 : id == future ? 2 : 0;
        s.at(slot.center, [&](Scene &local) {
            local.tag = float(tag);
            slot.prop->draw(local, *this);
        }, slot.turns);
        if (tag) {
            V p = slot.center;
            if (id == S1_DrawerBattery)
                p = slot.point({.35f, 0, -.13f});
            s.cellLights[tag - 1] = {p.x, p.y, p.z, tag == 1 ? -1.f : 1.f};
        }
    }
    if (!inspecting) {
        timeGun(s, *this);
        auto p = shot.impact;
        float strength = float(shot.ticks) / flashTicks;
        s.cellLights[2] = {p.x, p.y, p.z, shot.rewind ? -strength : strength};
    }
}

void Room::draw(Renderer &r, const wchar_t *file) const {
    float light = state == Wake ? 0.f : 1.f;
    if (state == Pair1Completed && since < .48f)
        light = since < .09f || (since > .21f && since < .39f) ? 1.f : .12f;
    compose(r.scene, light);
    Camera camera = view;
    if (inspecting) {
        const auto &frame = layout.item(S1_Frame);
        camera.eye = frame.point({0, 0, -.93f});
        camera.look(frame.center);
        camera.fov = 54;
    }
    r.renderScene(camera, {0, 1, 0}, 8 + light, time, [&] { overlay(r); }, file);
}
} // namespace dot::stage1
