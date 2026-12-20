#include "../Art.h"
namespace dot::stage2 {
namespace {
void ice(Scene &s, V p, float u) {
    s.at(p, [&](Scene &l) {
        float k = 1 - u;
        if (k > .01f) {
            l.model(Crystal, {0, -.157f * u, 0}, V{.612f, .484f, .422f} * k, 0x6095b9, 12);
            for (int i = -3; i <= 3; ++i) {
                float f = cosf(i * 5.32f);
                l.model(Crystal, V{i * .081f, .11f * f, -.146f} * k,
                        V{.14f, .221f + .064f * f, .175f} * k, 0x86c3db, 12);
            }
        }
        keyModel(l, {0, .07f - .096f * u, -.233f}, .87f, true);
    });
}
void balance(Scene &s, const Room &m) {
    const float mark = s.tag;
    s.tag = 0;
    // Pivot, two suspension pins and a rigid beam of constant length.
    float y = .56f * (2 * m.progress(Bucket) - 1);
    float x = sqrtf(1.235f * 1.235f + .56f * .56f - y * y);
    V center{6.885f, 1.60f, 2.33f}, v{x, -y, 0};
    V left = center - v, right = center + v;
    s.at(center, [&](Scene &l) {
        panel(l, {0, -.79f, .256f}, {.21f, 1.63f, .25f}, enamel);
        panel(l, {0, -1.504f, 0}, {.97f, .17f, .96f}, trim);
        for (float dx : {-.44f, .44f})
            l.rod({dx, -1.5f, .24f}, {0, -.42f, .24f}, .057f, alloy, 0, 11);
        l.rod(V{} - v, v, .077f, brass, 0, finish::brass);
        l.rod({0, 0, .31f}, {0, 0, -.23f}, .162f, trim, 0, finish::painted);
        l.rod({0, 0, -.241f}, {0, 0, -.277f}, .092f, brass, 0, finish::brass);
        ring(l, {0, 0, -.246f}, .129f, ivory);
    });
    for (V p : {left, right})
        for (float sign : {-1.f, 1.f})
            s.rod(p, p + V{sign * .386f, -.39f, .024f}, .019f, alloy, 0, 11);
    s.at(right, [&](Scene &l) {
        panel(l, {0, -.377f, .014f}, {.94f, .1f, .744f}, enamel);
        for (float a : {-.43f, .43f})
            panel(l, {a, -.183f, 0}, {.044f, .356f, .69f}, alloy);
        if (m.block == PlaceOf::Origin)
            ice(l, {0, -.086f, 0}, 0);
    });
    s.tag = mark;
    s.at(left, [&](Scene &l) {
        float u = m.progress(Bucket);
        l.rod({0, -.397f, 0}, {0, -.361f, 0}, .403f, trim);
        l.rod({0, -.36f, 0}, {0, .204f - .54f * u, 0}, .356f, 0x347a93, 0, 11);
        for (int i = 0; i < 24; ++i) {
            auto pt = [](int n) {
                return V{.376f * cosf(n * pi / 12), .229f, .376f * sinf(n * pi / 12)};
            };
            l.rod(pt(i), pt(i + 1), .023f, brass, 0, finish::brass);
        }
        for (float a : {-.38f, .38f})
            panel(l, {a, -.075f, 0}, {.047f, .603f, .049f}, trim);
        l.pass = Shell;
        l.alpha = .28f;
        l.rod({0, -.36f, 0}, {0, .217f, 0}, .373f, 0x92c2cb);
    });
    // The drops hang below the original leak, including while the tank rises.
    if (!m.ready(Bucket)) {
        const V leak = center + V{-1.235f, -.96f, -.185f};
        for (float gap : {.025f, .084f, .19f, .347f, .516f})
            s.ball(leak - V{0, gap, 0}, {.032f, .058f, .032f}, 0x83daee, .42f);
    }
    s.tag = 0;
    panel(s, {5.65f, .027f, 2.17f}, {1.18f, .053f, .86f}, coal);
    for (int i = -5; i <= 5; ++i)
        s.box({5.65f + i * .093f, .058f, 2.17f}, {.042f, .028f, .82f}, alloy, 0, 11);
}
} // namespace
void thaw(Scene &s, const Room &m, Target id) {
    float u = m.progress(id);
    if (id == Bucket) {
        // Bucket center moves with the hinge. The support lives in world coordinates.
        s.at(V{} - m.box(id).c, [&](Scene &world) { balance(world, m); });
    } else if (id == Hatch) {
        for (float x : {-.587f, .587f})
            panel(s, {x, .53f, 0}, {.081f, 3.1f, .124f}, trim);
        for (float y : {-.466f, .466f, 1.69f})
            panel(s, {0, y, 0}, {1.2f, .091f, .135f}, trim);
        panel(s, {0, -.752f, 0}, {1.17f, .492f, .137f}, enamel);
        for (int i = -4; i <= 4; ++i)
            s.box({i * .116f, -.744f, -.075f}, {.052f, .273f, .037f}, dark);
        s.at({0, ease(m.window) * .943f, 0}, [&](Scene &l) {
            for (float x : {-.491f, .491f})
                panel(l, {x, 0, -.051f}, {.051f, .826f, .069f}, brass);
            for (float y : {-.393f, .393f})
                panel(l, {0, y, -.051f}, {.99f, .041f, .069f}, brass);
            l.rod({-.19f, -.34f, -.125f}, {.19f, -.34f, -.125f}, .027f, trim);
            for (float x : {-.18f, .18f})
                l.rod({x, -.34f, -.125f}, {x, -.39f, -.057f}, .023f, alloy);
            l.pass = Shell;
            l.alpha = .16f;
            l.box({0, 0, -.042f}, {.95f, .78f, .019f}, 0xa6dee9);
        });
        if (u < 1)
            for (int i = -6; i <= 6; ++i)
                s.ball({i * .06f, -.419f, -.098f},
                       V{.105f, .105f + .029f * cosf(i * 7.f), .044f} * (1 - u), 0xefac43, .15f);
    } else if (id == Heater) {
        panel(s, {0, 0, .216f}, {1.53f, 1.037f, .49f}, dark);
        panel(s, {0, .45f, 0}, {1.57f, .129f, .94f}, enamel);
        panel(s, {0, -.42f, 0}, {1.57f, .184f, .94f}, enamel);
        for (float x : {-.731f, .329f, .742f})
            panel(s, {x, 0, -.144f}, {.061f, .898f, .604f}, trim);
        panel(s, {.538f, 0, -.237f}, {.393f, .853f, .11f}, coal);
        bool power = m.pack == PlaceOf::Installed && m.ready(Battery);
        const bool warm = m.heating && !m.ready(Heater);
        s.box({.529f, .39f, -.471f}, {.32f, .053f, .022f}, power ? mint : orange, .91f);
        for (int i = 0; i < 7; ++i) {
            float x = -.594f + .133f * i;
            s.rod({x, -.31f, -.076f}, {x, .38f, -.076f}, .026f, warm ? 0xff6d24 : 0x773b2e,
                  warm ? 1.43f : 0);
            s.rod({x, -.288f, -.435f}, {x, -.288f, -.066f}, .018f, alloy, 0, 11);
        }
        for (int i = -5; i <= 5; ++i)
            s.box({i * .103f, -.426f, -.479f}, {.065f, .055f, .028f}, coal);
        if (m.block == PlaceOf::Installed && !m.key) {
            s.tag = 0;
            ice(s, {-.207f, -.032f, -.228f}, u);
            if (u > .1f) {
                s.box({-.207f, -.197f, -.194f}, {.053f, .188f, .081f}, trim);
                s.rod({-.207f, -.069f, -.255f}, {-.207f, -.069f, -.115f}, .019f, brass);
            }
            if (warm) {
                constexpr V suspendedDrops[] = {
                    {-.393f, -.270f, -.473f}, {-.301f, -.185f, -.473f}, {-.214f, -.330f, -.473f},
                    {-.129f, -.235f, -.473f}, {-.041f, -.282f, -.473f},
                };
                for (V p : suspendedDrops)
                    s.ball(p, {.021f, .046f, .021f}, 0xabe3ff, .5f);
            }
        }
    } else if (id == Mug)
        vessel(s, u, true);
    else if (id == Note) {
        for (int i = -4; i <= 4; ++i) {
            float fold = (1 - u) * sinf(i * 2.3f) * .06f;
            s.add(Cube, {i * .057f, -.094f + fabsf(fold), 0}, {.064f, fold, 0}, {0, .011f, 0},
                  {0, 0, .36f}, paper, 0, finish::paper);
        }
    } else {
        s.box({0, -.21f, .096f}, {.531f, .049f, .574f}, trim);
        s.model(Crystal, {0, -.055f - .11f * u, 0}, V{.341f, .3f, .32f} * (1 - u), 0x78c2db, 12);
        s.ball({0, -.184f, 0}, {.41f, .013f, .33f}, 0x398d99);
    }
}
} // namespace dot::stage2
