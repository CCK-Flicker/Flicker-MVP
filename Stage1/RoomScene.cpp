#include "Art.h"
#include "../native/Renderer.h"

namespace dot::stage1 {
void Room::compose(Scene &s, float light) const {
    s.clear();
    shell(s, light);
    s.at(layout.bench, bench);
    s.at(layout.desk, [&](Scene &local) { workstation(local, *this, light); });
    exitDoor(s, *this);
    for (auto &slot : layout.props)
        s.at(slot.center, [&](Scene &local) { slot.prop->draw(local, *this); });
}

void Room::draw(Renderer &r, const wchar_t *file) const {
    float light = state == Wake ? 0.f : 1.f;
    if (state == Pair1Completed && since < .48f)
        light = since < .09f || (since > .21f && since < .39f) ? 1.f : .12f;
    compose(r.scene, light);
    Camera camera = view;
    if (photo) {
        camera.eye = layout.item(S1_Frame).center + V{0, .02f, -.91f};
        camera.pitch = camera.yaw = 0;
        camera.fov = 54;
    }
    r.renderScene(camera, {0, 1, 0}, 8 + light, time, [&] { overlay(r); }, file);
}
} // namespace dot::stage1
