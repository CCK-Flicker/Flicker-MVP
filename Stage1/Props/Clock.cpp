#include "../Art.h"

namespace dot::stage1 {
namespace {
void draw(Scene &s, const Room &room) {
    const float charge = room.progress(S1_Clock);
    s.box({0, 0, .234f}, {.86f, .98f, .11f}, trim, 0, finish::painted);
    s.box({0, 0, .18f}, {.69f, .85f, .08f}, coal);
    for (float x : {-.365f, .365f})
        for (float y : {-.426f, .426f})
            bolt(s, {x, y, .171f});

    // Rounded enamel housing, beveled metal bezel and recessed instrument face.
    const V axis{0, .064f, 0};
    auto disk = [&](float back, float front, float radius, int color, float style = 0) {
        s.rod(axis + V{0, 0, back}, axis + V{0, 0, front}, radius, color, 0, style);
    };
    disk(.205f, -.086f, .374f, enamel, finish::painted);
    disk(-.069f, -.121f, .386f, alloy);
    disk(-.108f, -.145f, .355f, brass, finish::brass);
    disk(-.139f, -.157f, .335f, coal);
    disk(-.152f, -.166f, .311f, ivory, finish::paper);
    for (int i = 0; i <= 20; ++i) {
        float angle = (i / 20.f - .5f) * pi * 1.5f;
        V radial{sinf(angle), cosf(angle), 0};
        V face = axis - V{0, 0, .169f};
        s.rod(face + radial * (i % 5 ? .273f : .251f), face + radial * .291f,
              i % 5 ? .004f : .0065f, dark);
    }
    float angle = (charge - .5f) * pi * 1.5f;
    V radial{sinf(angle), cosf(angle), 0};
    V pin = axis - V{0, 0, .185f};
    s.rod(pin - radial * .042f, pin + radial * .235f, .009f, 0xab402c);
    s.rod(pin + V{0, 0, .007f}, pin - V{0, 0, .019f}, .026f, brass, 0, finish::brass);

    const V meter{0, -.385f, .041f};
    s.box(meter, {.57f, .122f, .188f}, enamel, 0, finish::painted);
    s.box(meter - V{0, 0, .098f}, {.487f, .078f, .020f}, coal);
    for (int i = 0; i < 8; ++i) {
        float cell = clamp(charge * 8 - i);
        s.box(meter + V{(i - 3.5f) * .053f, 0, -.111f}, {.039f, .034f, .012f},
              cell > 0 ? mint : trim, .59f * cell);
    }
}
} // namespace

const Prop props::clock{S1_Clock, L"시간 저장 시계", {.86f, .98f, .43f}, draw};
} // namespace dot::stage1
