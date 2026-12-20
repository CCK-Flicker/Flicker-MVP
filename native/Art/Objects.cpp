#include "Materials.h"
namespace dot {
void Scene::actor(const Game &g, int id, int time) {
    auto &o = g.obj[id];
    Box b = o.shape(g.stage, time);
    V c = b.c, d = b.d;
    float u = o.maxMs ? float(time) / o.maxMs : 0;
    if ((o.kind == Tool && g.tool) || (o.kind == Manage && (!g.auth || !(g.save.docs & 4))))
        return;
    switch (o.kind) {
    case Bridge: {
        for (int i = 0; i < 12; i++) {
            float len = o.base.d.z / 12;
            float a = clamp(i + 1 - b.d.z / len);
            V p = {a * .51f * sinf(i * 5.f), -.18f - a * a * (1.4f + 2 * fabsf(cosf(i * 4.f))),
                   o.base.c.z - o.base.d.z / 2 + len * (i + .5f)};
            float r = a * sinf(i * 3.1f + 1) * .67f;
            add(Cube, p, {3 * cosf(r), 3 * sinf(r), 0}, {-.36f * sinf(r), .36f * cosf(r), 0},
                {0, 0, len - .016f}, green);
            for (float x : {-1.38f, 1.38f})
                box(p + V{x * cosf(r), .185f + x * sinf(r), 0}, {.092f, .026f, len - .039f}, cyan, .94f);
            if (a == 0)
                for (int j = -5; j <= 5; j++)
                    box(p + V{j * .22f, .187f, 0}, {.033f, .018f, len - .044f}, steel);
        }
        box({0, .052f, o.base.c.z - o.base.d.z / 2}, {3.1f, .1f, .28f}, black);
        for (int j = -6; j <= 6; j++)
            box({j * .212f, .109f, o.base.c.z - o.base.d.z / 2}, {.135f, .021f, .178f},
                j % 2 ? cyan : steel, 1);
        return;
    }
    case Plant: {
        float r = d.x * .5f;
        V ground = c - V{0, d.y * .5f, 0};
        rod(ground, c + V{0, d.y * .42f, 0}, r, 0xb5633d);
        rod(c + V{0, d.y * .32f, 0}, c + V{0, d.y * .48f, 0}, r * 1.09f, 0xd77e48);
        rod(c, c + V{0, d.y * .07f, 0}, r * 1.02f, amber, .87f);
        V seed = c + V{0, d.y * .5f, 0};
        rod(seed - V{0, .02f, 0}, seed, r * .95f, 0x492e20);
        float shoot = g.tutorial ? .48f : .1f;
        for (float side : {-1.f, 1.f}) {
            ball(seed + V{side * .087f, shoot + .013f, .021f}, {.216f, .064f, .121f}, 0x69a543);
            if (g.tutorial && u < .12f) {
                V tip = seed + V{side * .24f, .31f + side * .07f, .03f};
                rod(seed + V{0, .18f, 0}, tip, .018f, 0x678832);
                ball(tip, {.31f, .105f, .19f}, 0x81af39);
            }
        }
        float l = shoot + u * (g.tutorial ? 3.2f : g.stage == 10 ? 5.f : 12.f);
        rod(seed, seed + V{0, l, 0}, .048f + .11f * u, 0x684128);
        for (int i = 0; i < 16 && u > .02f; i++) {
            V p = seed + V{0, l * (.09f + i * .056f), 0};
            V q = p + V{cosf(i * 2.4f) * 1.54f, .64f, sinf(i * 2.4f) * 1.45f} * u;
            rod(p, q, .057f * u, 0x695538);
            for (int j = 0; j < 5; j++)
                ball(q + V{.28f * sinf(j * 4.f), .32f * cosf(j * 3.f), .28f * cosf(float(j))} * u,
                     V{.65f, .46f, .64f} * u, (i + j) % 2 ? 0x5b8138 : 0x7f9c41);
        }
        break;
    }
    case Crate:
    case Belt:
    case Piston:
        box(c, d, green);
        if (o.kind == Piston)
            rod({c.x, -4, c.z}, c, .94f, steel);
        for (int i = -6; i <= 6; i++)
            box(c + V{0, d.y * .5f, i * .217f}, {2.67f, .02f, .053f}, steel);
        for (float x : {-1.4f, 1.4f})
            box(c + V{x, d.y * .5f, 0}, {.067f, .025f, 2.95f}, o.kind == Belt ? amber : cyan, 1);
        for (int i = 0; i < 10; i++)
            box(c + V{i * .286f - 1.29f, .09f, -1.52f}, {.135f, .132f, .032f}, gold);
        break;
    case Clock:
        clockFace(*this, c - V{0, 0, .17f}, 1.27f, u * 34);
        break;
    case Glass:
    case Paper:
    case Monitor:
    case Archive: {
        box({c.x, .22f, c.z}, {d.x, .44f, .67f}, green);
        for (float a : {-.5f, .5f})
            box(c + V{a * d.x, 0, 0}, {.085f, d.y, .18f}, steel);
        box(c + V{0, d.y * .5f, 0}, {d.x, .074f, .16f}, steel);
        for (int i = 0; i < 7; i++)
            for (int j = 0; j < 5; j++) {
                V p = c + V{(i - 3) * d.x / 7, (j - 2) * (d.y - .48f) / 5 + .22f, 0};
                p = mix(p, {p.x, .56f + .16f * cosf(float(i * j)), p.z + .19f * sinf(i * 1.f + j)}, u);
                box(p, {d.x / 7 - .012f, (d.y - .48f) / 5 - .011f, .09f},
                    o.kind == Monitor ? black
                    : o.kind == Glass ? 0x77b8b5
                                      : ivory);
            }
        if (!time)
            label(c - V{0, -.21f, .16f},
                  o.kind == Monitor   ? L"09:00  ● REC   000001"
                  : o.kind == Paper   ? L"000000  /  000001"
                  : o.kind == Archive ? L"1,847 × 9 = 16,623"
                                      : L"누구의 시간이었습니까?",
                  o.kind == Monitor ? cyan : green, .166f);
        break;
    }
    case Ice:
        box(c, d, 0xa2dde0, .3f);
        for (int i = -2; i <= 2; i++)
            box(c + V{i * .138f * d.x, 0, -d.z * .5f}, {.035f, d.y, .04f}, ivory);
        break;
    case Gate:
        box(c, d, green);
        for (int i = -5; i <= 5; i++)
            box(c + V{0, i * .31f, -.218f}, {3.6f, .028f, .04f}, steel);
        break;
    case Tool:
        instrument(g, c, 1.82f);
        return;
    case Stamp:
        box(c, d, green);
        rod(c + V{0, .4f, 0}, c + V{0, .52f, 0}, .126f, red);
        box(c - V{0, -.08f, .29f}, {.51f, .21f, .05f}, ivory);
        label(c - V{0, -.08f, .33f}, g.stamp ? L"확인" : L"09 : 00", green, .109f);
        return;
    case Button:
    case Keypad:
    case Auth:
    case Manage:
        box(c, d, green);
        rod(c - V{0, -.23f, .28f}, c - V{0, -.23f, .41f}, .126f,
            (o.kind == Button && !g.button) ? red : cyan, 1);
        break;
    default: {
        int color = o.kind == Bomb ? red : o.kind == Self ? cyan : amber;
        rod(c - V{0, 1.15f, 0}, c + V{0, 1.15f, 0}, .51f, black);
        rod(c - V{0, .91f, 0}, c + V{0, u * 1.78f - .88f, 0}, .527f, color, .92f);
        for (float y : {-.98f, .98f})
            rod(c + V{0, y - .156f, 0}, c + V{0, y + .156f, 0}, .647f, o.kind == Bomb ? red : green);
        for (float a : {-.482f, .482f})
            rod(c + V{a, -1, -.32f}, c + V{a, 1, -.32f}, .045f, steel);
        box(c - V{0, -.18f, .563f}, {1.18f, .69f, .128f}, black);
        label(c - V{0, -.07f, .66f},
              num(time / 1000) + L" / " + num(o.maxMs / 1000) + (o.hours() ? L" h" : L" s"), color,
              .213f);
        break;
    }
    }
    if (o.kind != Crate && o.kind != Belt && o.kind != Piston && o.kind != Plant && o.kind != Ice &&
        o.kind != Clock && o.kind != Gate)
        label(c + V{0,
                    o.control() ? .57f
                    : o.kind == Glass || o.kind == Paper || o.kind == Archive || o.kind == Monitor
                        ? -d.y * .5f + .23f
                        : .394f,
                    -d.z * .5f - .06f},
              o.name, ivory, o.kind == Glass ? .17f : .145f);
}
} // namespace dot
