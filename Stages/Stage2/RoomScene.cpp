#include "Art.h"
#include "../../native/Renderer.h"
namespace dot::stage2 {
// Palette 9 has a lit corridor at x > 4. Keep the three rooms on the
// indoor side of that light, including the right-hand thaw station.
constexpr V renderOffset{-8, 0, 0};
void Room::compose(Scene &s) const {
    s.clear();
    s.origin = renderOffset;
    shell(s, *this);
    for (int i = 0; i < None; ++i) {
        Target t = Target(i);
        if (!present(t))
            continue;
        V p = box(t).c;
        int mark = t == past ? 1 : t == future ? 2 : 0;
        s.at(
            p,
            [&](Scene &local) {
                local.tag = float(mark);
                if (t <= Down)
                    hall(local, *this, t);
                else if (t <= Bottle)
                    wash(local, *this, t);
                else
                    thaw(local, *this, t);
            },
            items[t].turns);
        p = p + renderOffset;
        if (mark)
            s.cellLights[mark - 1] = {p.x, p.y, p.z, mark == 1 ? -1.f : 1.f};
    }
    s.origin = {};
    s.workLight = s.workLight + renderOffset;
    s.deskLight = s.deskLight + renderOffset;
    Camera eye = view;
    eye.eye = eye.eye + renderOffset;
    BeamShot pulse = shot;
    pulse.impact = pulse.impact + renderOffset;
    if (page == Page::Game && !descent)
        s.timeGun(eye, pulse, past != None, future != None,
                  future != None ? float(age[future]) / duration : 0);
}
void Room::draw(Renderer &r, const wchar_t *file) const {
    // Retain the exit camera and the renderer's last complete 3D scene until
    // fully covered. No reference to the previous stage survives the handoff.
    bool exitView = intro > fadeTicks - 45;
    if (!exitView)
        compose(r.scene);
    Camera eye = view;
    eye.eye = eye.eye + renderOffset;
    V focus{exitView ? 0.f : eye.eye.x, 1, 0};
    r.renderScene(exitView ? r.camera : eye, focus, 9, time, [&] { overlay(r); }, file);
}
} // namespace dot::stage2
