#include "Materials.h"
namespace dot {
void Scene::build(const Game &g) {
    clear();
    bool film = g.mode == Mode::Film || g.mode == Mode::End;
    if (film && g.result == 3) {
        box({0, -.14f, 10}, {80, .24f, 100}, 0x789146);
        for (int i = 0; i < 30; i++)
            box({0, -.055f, i * 1.45f}, {4.51f, .111f, 1.42f}, 0xd0a472, 0, 1);
        ball({.6f, 5.7f, 31}, {4, 4, 4}, white, 1);
        for (int i = -12; i <= 12; i++) {
            V x{float(i) * 4, -2.61f, 38 + cosf(float(i)) * 4};
            ball(x, {13, 7 + fabsf(i * .81f), 11}, 0x85634e);
        }
        for (float x : {-5.f, 5.f})
            for (int i = 0; i < 120; i++) {
                V p{x * .55f + sinf(i * 27.f) * .42f, 0, i * .22f};
                rod(p, p + V{.14f * sinf(i * 3.7f), .16f + .12f * cosf(i * 6.7f), .09f}, .014f,
                    0x898331);
            }
        for (float a : {-1.f, 1.f})
            for (int i = 0; i < 12; i++) {
                V c = {a * (5 + cosf(i * 4.f)), 0, i * 3.5f};
                rod(c, c + V{0, 4.35f, 0}, .239f, 0x573826);
                for (int j = 0; j < 24; j++) {
                    V q =
                        c + V{sinf(j * 2.4f) * 1.51f, 4.74f + sinf(i * 1.f + j), cosf(j * 2.4f) * 1.5f};
                    if (j < 7)
                        rod(c + V{0, 2, 0}, q, .071f, 0x6d4836);
                    ball(q, {1.84f, 1.9f, 1.69f}, j % 3 == 0 ? 0xd88b36 : 0x788433);
                }
            }
        for (int i = 0; i < 100; i++)
            ball({sinf(i + g.phase * .47f) * 3, 5 - fmodf(i * .74f + g.phase * .7f, 5.f), i * .29f},
                 {.081f, .027f, .131f}, gold);
        return;
    }
    lab(g);
    if (g.stage == 0 || g.stage == 10)
        office(g);
    for (int i = 0; i < int(g.obj.size()); i++) {
        int t = g.obj[i].ms;
        tag = g.tx.past == i ? 1.f : g.tx.future == i ? 2.f : 0.f;
        actor(g, i, t);
        tag = 0;
    }
    if (g.mode == Mode::Death) {
        float f = clamp(std::min(g.phase, 2.87f - g.phase) * 2);
        V point = g.cam.eye + g.cam.forward() * 2;
        for (int i = 0; i < 64; i++)
            box(point + V{2 * sinf(i * 3.4f), 3.1f * cosf(i * 1.34f) - f, 1.6f * sinf(i * 7.2f)} * f,
                {.129f, .173f, .092f}, i % 3 ? black : amber);
    }
    if (g.mode != Mode::Play)
        return;
    auto &tx = g.tx;
    const int pastColor = g.tutorial ? 0x258cff : cyan;
    int dt = g.tutorial ? 0 : g.available();
    V ends[2]{};
    for (int j = 0; j < 2; j++) {
        int i = j ? tx.future : tx.past;
        if (i < 0)
            continue;
        const auto &o = g.obj[i];
        int col = j ? amber : pastColor;
        Box b = o.shape(g.stage);
        if (o.kind == Bridge)
            b = o.base;
        if (o.kind == Lift && g.player.p.y < 2)
            b.c = g.player.p.z < 10 ? V{-2.64f, 1.15f, 3} : V{5.83f, 1.15f, 22.8f};
        if (o.kind == Piston && i == 1 && g.player.p.z < 4)
            b = {{2.48f, 1, 3.55f}, {1, 2, .6f}};
        ends[j] = b.c + V{0, b.d.y * .54f, 0};
        if (g.tutorial) {
            V p = ends[j];
            cellLights[j] = {p.x, p.y, p.z, j ? 1.f : -1.f};
        }
        pass = Shell;
        if (dt) {
            pass = Ghost;
            tint = col;
            alpha = .32f;
            actor(g, i, o.ms + (j ? dt : -dt));
            tint = 0;
            alpha = 1;
        }
    }
    if (tx.paired()) {
        pass = Shell;
        V last = ends[0];
        for (int i = 1; i <= 54; i++) {
            float f = i / 54.f;
            V p = mix(ends[0], ends[1], f) + V{0, .77f * sinf(f * pi), 0};
            float u = fmodf(1 + f - fmodf(g.t * (tx.active() ? 1.65f : .53f), 1.f), 1.f);
            rod(last, p, tx.active() ? .036f : .017f, u < .11f ? white : f < .5f ? pastColor : amber, 1);
            if (i % 4 == 0)
                ball(p, {.075f, .075f, .075f}, white, 1);
            last = p;
        }
    }
    if (g.tool && g.tutorial) {
        timeGun(g.cam, g.shot, tx.past >= 0, tx.future >= 0,
                tx.active() ? float(tx.ticks) / tx.duration : 0.f);
    } else if (g.tool) {
        pass = Device;
        V c{.285f, -.187f + .004f * sinf(g.t * (g.player.v.length() > 1 ? 11.f : 2.f)),
            .522f - (tx.active() ? .019f : 0)};
        instrument(g, c, .838f);
        auto rotate = [](F4 &a) {
            float x = a.x;
            a.x = x * .964f - a.z * .266f;
            a.z = x * .266f + a.z * .964f;
        };
        for (auto &batch : data[Device])
            for (auto &m : batch) {
                m.pos.x -= c.x;
                m.pos.z -= c.z;
                rotate(m.pos);
                m.pos.x += c.x;
                m.pos.z += c.z;
                rotate(m.x);
                rotate(m.y);
                rotate(m.z);
            }
    }
}
} // namespace dot
