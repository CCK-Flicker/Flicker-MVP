#include "Art.h"
#include "../native/Renderer.h"

namespace dot::stage1 {
void Room::compose(Scene &s, float light) const {
    s.clear();
    shell(s, light);
    s.at(layout.bench, bench);
    s.at(layout.desk, [&](Scene &local) { workstation(local, *this, light); }, layout.deskTurns);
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
    if (awake() && !inspecting) {
        float dial = future != None ? float(age[future]) / duration : 0;
        s.timeGun(view, shot, past != None, future != None, dial);
    }
    if (!eaten && !inspecting) {
        s.vision.y = 1;
        s.vision.z = .007f * sinf(1.45f * time) + .003f * sinf(2.19f * time);
    }
}

void Room::draw(Renderer &r, const wchar_t *file) const {
    float light = ready(S1_Wire) ? 1.f : 0.f;
    if (light && state == PowerRestored && since < .48f)
        light = since < .09f || (since > .21f && since < .39f) ? 1.f : .12f;
    // Stage 2 reuses the last scene for its opening fade. Leave a black
    // frame there so the corridor cannot flash back after the overlay fades.
    if (state == Stage1Completed && clearTicks >= clearHold + fadeOut)
        r.scene.clear();
    else
        compose(r.scene, light);
    Camera camera = view;
    if (!awake()) {
        const float t = float(wakeTicks) / rise;
        const float blink = ease((t - .24f) / .08f) - ease((t - .32f) / .18f);
        r.scene.vision.x = .36f * ease((t - .04f) / .22f) - .29f * blink + .64f * ease((t - .34f) / .43f);
        float lift = ease((t - .28f) / .72f);
        r.scene.vision.z = .96f * (1 - ease((t - .20f) / .73f));
        camera.eye = camera.eye + V{-.24f, -1.39f, -.12f} * (1 - lift);
        camera.look(layout.lookAt);
    } else if (inspecting) {
        const auto &frame = layout.item(S1_Frame);
        camera.eye = frame.point({0, 0, -.93f});
        camera.look(frame.center);
        camera.fov = 54;
    }
    r.renderScene(camera, {0, 1, 0}, 8 + light, time, [&] { overlay(r); }, file);
}
} // namespace dot::stage1
