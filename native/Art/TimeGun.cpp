#include "../Scene.h"
namespace dot {
namespace {
constexpr int blue = 0x258cff, fire = 0xff701c, gunmetal = 0x26343e, rubber = 0x101721;
constexpr int porcelain = 0xc9c5ab, bronze = 0xbe8548;
constexpr int enamel = 0x286064, trim = 0x405360, ivory = 0xdbe1d7;
void drawGun(Scene &s, const Camera &view, const BeamShot &shot, bool past, bool future, float progress) {
    s.pass = Device;
    const float flash = float(shot.ticks) / BeamShot::duration;
    const float recoil = .013f * flash * flash;
    const V breech{.223f, -.136f, .474f - recoil};
    const V barrel{-.057f, .006f, .298f};
    auto axis = [&](float t) { return breech + barrel * t; };
    auto band = [&](float t, float length, float radius, int color, float light = 0.f) {
        s.rod(axis(t), axis(t + length), radius, color, light,
              color == bronze ? finish::brass : color == rubber ? finish::rubber : finish::painted);
    };
    // Rubber grip, glove and jacket cuff below the receiver.
    V grip = breech - V{0, .073f, -.045f};
    s.rod(grip, grip + V{.034f, -.087f, -.055f}, .04f, rubber);
    s.ball(grip + V{.019f, -.008f, .002f}, {.125f, .125f, .113f}, gunmetal);
    for (int i = 0; i < 3; ++i)
        s.rod(grip + V{-.037f, -.019f * i, .04f}, grip + V{-.035f, -.019f * i, -.018f},
              .012f, 0x423e37);
    s.rod(grip + V{.03f, -.015f, -.015f}, {.30f, -.27f, .22f}, .068f, enamel);
    s.box(breech + V{0, -.042f, .095f}, {.119f, .05f, .232f}, rubber);
    band(-.12f, .56f, .068f, gunmetal);
    band(-.04f, .135f, .075f, porcelain);
    band(.10f, .05f, .074f, bronze);
    band(.17f, .18f, .07f, porcelain);
    band(.36f, .58f, .047f, rubber);
    for (int i = 0; i < 7; ++i)
        band(.4f + i * .055f, .031f, .052f, i == 3 ? bronze : trim);
    band(.8f, .15f, .062f, porcelain);
    band(.91f, .068f, .064f, gunmetal);
    band(.98f, .046f, .051f, bronze);
    // The support hand wraps under the forward grip.
    V palm = axis(.5f) + V{-.023f, -.063f, 0};
    s.rod(palm, palm + V{-.055f, -.12f, -.12f}, .046f, enamel);
    s.rod(palm, palm + V{-.019f, -.041f, -.041f}, .05f, rubber);
    for (int i = 0; i < 4; ++i) {
        V finger = palm + V{-.027f, 0, -.033f + i * .024f};
        V knuckle = finger + V{-.014f, .032f, 0};
        s.rod(finger, knuckle, .013f, gunmetal);
        s.ball(knuckle, {.027f, .027f, .027f}, gunmetal);
        s.rod(knuckle, knuckle + V{.014f, .027f, 0}, .012f, rubber);
    }
    // Independent conduits run from the pressure dial to the two emitters.
    for (int side : {-1, 1}) {
        int color = side < 0 ? blue : fire;
        bool loaded = side < 0 ? past : future;
        float power = loaded ? .93f : .43f;
        V offset{side * .048f, .043f, 0};
        s.rod(axis(.02f) + offset, axis(.93f) + offset, .014f, gunmetal);
        offset.y += .009f;
        s.rod(axis(.045f) + offset, axis(.882f) + offset, .006f, color, power);
        for (float k : {.13f, .34f, .77f})
            s.rod(axis(k) + offset, axis(k + .024f) + offset, .012f, bronze);
        V emitter = axis(.97f) + offset;
        s.rod(emitter - barrel * .1f, emitter, .017f, trim);
        s.rod(emitter, emitter + barrel * .05f, .014f, color, power);
    }
    // Inset mechanical dial and a split charge scale on the rear cap.
    V dial = axis(-.13f);
    auto disk = [&](float z, float radius, int col) {
        s.rod(dial + V{0, 0, z}, dial + V{0, 0, z - .007f}, radius, col);
    };
    disk(0, .064f, bronze);
    disk(-.007f, .058f, rubber);
    disk(-.014f, .049f, gunmetal);
    for (int i = -9; i <= 9; ++i) {
        float a = .251f * i;
        V d{sinf(a), cosf(a), 0}, p = dial - V{0, 0, .022f};
        bool loaded = i < 0 ? past : future;
        s.rod(p + d * (i % 3 ? .039f : .034f), p + d * .046f, .0022f,
              i == 0 ? ivory : i < 0 ? blue : fire, loaded ? 1.f : .52f);
    }
    float theta = progress > 0 ? 2 * pi * progress : past == future ? 0 : past ? -1.1f : 1.1f;
    V pin = dial - V{0, 0, .025f};
    s.rod(pin, pin + V{sinf(theta), cosf(theta), 0} * .033f, .0022f, ivory, .44f);
    s.ball(pin, {.013f, .013f, .013f}, bronze);
    if (!shot.ticks)
        return;

    // The weapon uses the renderer's separate .96 rad view. Reproject the world hit
    // into it so that moving the mouse during a short pulse cannot drag the impact.
    V d = shot.impact - view.eye;
    float depth = scalar(d, view.forward());
    if (depth < .035f)
        return;
    float k = tanf(.48f) / tanf(view.fov * pi / 360);
    V end{scalar(d, view.right()) * k / depth, scalar(d, view.up()) * k / depth, 1};
    V start = axis(1.02f) + V{shot.rewind ? -.048f : .048f, .052f, 0};
    int color = shot.rewind ? blue : fire;
    float w = .0035f * flash;
    s.rod(start, end, w, color, 1.f);
    s.ball(start, V{.039f, .039f, .039f} * flash, color, 1.f);
    s.ball(end, V{.027f, .027f, .027f} * flash, color, 1.f);
}
} // namespace
void Scene::timeGun(const Camera &view, const BeamShot &shot, bool past, bool future, float progress) {
    at({}, [&](Scene &local) { drawGun(local, view, shot, past, future, progress); });
    const auto p = shot.impact;
    const float strength = float(shot.ticks) / BeamShot::duration;
    cellLights[2] = {p.x, p.y, p.z, shot.rewind ? -strength : strength};
}
} // namespace dot
