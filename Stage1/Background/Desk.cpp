#include "../Art.h"
namespace dot::stage1 {
static void noticeBoard(Scene &s) {
    s.box({-.08f, 2, .95f}, {1.61f, .986f, .062f}, 0x6b3d2c, 0, 1);
    s.box({-.08f, 2, .914f}, {1.54f, .914f, .021f}, 0x956341);
    s.box({-.54f, 2.014f, .894f}, {.522f, .777f, .012f}, ivory, 0, finish::orbitPrint);
    for (int i = 0; i < 4; ++i) {
        float a = .14f * sinf(i * 4.f + 1);
        V x{cosf(a), sinf(a), 0}, y{-sinf(a), cosf(a), 0};
        V p{-.013f + (i % 2) * .401f, 2.182f - (i / 2) * .355f, .889f - .008f * i};
        auto slip = [&](float u, float v, float width, float height, float depth, int col) {
            s.add(Cube, p + x * u + y * v - V{0, 0, depth}, x * width, y * height, {0, 0, .004f}, col, 0,
                  depth == 0 ? finish::paper : 0);
        };
        slip(0, 0, .334f, .305f, 0, i == 1 ? 0xe8aa52 : 0xe4d7ba);
        slip(-.044f, .087f, .179f, .012f, .005f, i == 2 ? 0x9a4526 : enamel);
        slip(0, .063f, .264f, .003f, .005f, 0x87664b);
        s.ball(p + y * .128f - V{0, 0, .016f}, {.031f, .031f, .039f}, i % 2 ? enamel : 0xa53520);
    }
}
static void readingLamp(Scene &s, float light) {
    V base{.676f, 1.121f, .236f}, arm{.854f, 1.644f, .345f}, head{.36f, 1.89f, .287f};
    s.model(Knob, base + V{0, .026f, 0}, {.293f, .052f, .293f}, dark, finish::painted);
    s.rod(base + V{0, .011f, 0}, base + V{0, .016f, 0}, .145f, brass, 0, finish::brass);
    for (float dz : {-.025f, .025f}) {
        V d{0, 0, dz};
        s.rod(base + d, arm + d, .014f, trim);
        s.rod(arm + d, head + d, .014f, trim);
    }
    for (V joint : {arm, head, base + V{.016f, .05f, 0}}) {
        s.rod(joint - V{0, 0, .044f}, joint + V{0, 0, .044f}, .036f, brass, 0, finish::brass);
        bolt(s, joint - V{0, 0, .044f});
    }
    // Counterbalance spring and a slack electrical lead alongside the lower arm.
    auto coil = [&](float t) {
        return mix(base, arm, .29f + .58f * t) +
               V{-.039f + .012f * cosf(20 * pi * t), 0, .013f * sinf(20 * pi * t)};
    };
    for (int i = 0; i < 80; ++i)
        s.rod(coil(i / 80.f), coil((i + 1) / 80.f), .0033f, alloy);
    s.rod(coil(0), base + V{0, .048f, 0}, .004f, alloy);
    s.rod(coil(1), arm, .004f, alloy);
    s.model(Shade, head - V{0, .093f, 0}, {.377f, .192f, .377f}, 0x1b4541, finish::painted);
    s.rod(head - V{0, .184f, 0}, head - V{0, .192f, 0}, .188f, brass, 0, finish::brass);
    V bulb = head - V{0, .188f, 0};
    s.ball(bulb, {.308f, .066f, .308f}, 0xffd592, light);
    // In the lab the first auxiliary light follows the desk instead of a transfer cell.
    bulb = bulb + s.origin;
    s.cellLights[0] = {bulb.x, bulb.y, bulb.z, 1};
}
static void archives(Scene &s) {
    s.box({-1.108f, .108f, .539f}, {.948f, .08f, .74f}, trim);
    for (int i = 0; i < 5; ++i) {
        float x = -1.465f + i * .135f, h = i == 2 ? .463f : .568f;
        int binding = i == 2 ? 0x723723 : i == 3 ? 0x394845 : 0x234545;
        s.box({x, .148f + h * .5f, .556f}, {.127f, h, .513f}, binding, 0, finish::leather);
        s.box({x, h - .019f, .294f}, {.092f, .188f, .014f}, 0xd3bc91);
        s.box({x, h + .027f, .285f}, {.069f, .022f, .009f}, dark);
        s.rod({x, .247f, .3f}, {x, .247f, .277f}, .032f, brass);
        s.rod({x, .247f, .277f}, {x, .247f, .274f}, .024f, coal);
    }
}
static void stationery(Scene &s) {
    // Papers, cloth-bound ledgers and pencil cup, clear of the photo and latch.
    for (int i = 0; i < 3; ++i) {
        float yaw = .12f * (i - 1);
        V u{cosf(yaw), 0, sinf(yaw)}, v{-sinf(yaw), 0, cosf(yaw)};
        V p{.361f, 1.168f + i * .09f, .64f};
        int col = i == 0 ? enamel : i == 1 ? 0x884737 : trim;
        for (float side : {-1.f, 1.f})
            s.add(Cube, p + V{0, .037f * side, 0}, u * .52f, {0, .011f, 0}, v * .413f, col, 0,
                  finish::leather);
        s.add(Cube, p, u * .498f, {0, .064f, 0}, v * .382f, 0xcdbf9a);
        for (int j = -2; j <= 2; ++j)
            s.add(Cube, p - u * .249f + V{0, .011f * j, 0}, u * .001f, {0, .002f, 0},
                  v * .376f, 0xa79a79);
        s.add(Cylinder, p - v * .185f, v * .058f, u * .515f, {0, .088f, 0}, col, 0, finish::leather);
        for (float x : {-.18f, -.147f, .18f})
            s.add(Cylinder, p + u * x - v * .185f, v * .06f, u * .006f, {0, .089f, 0}, brass, 0,
                  finish::brass);
        for (int j = 0; j < 3; ++j)
            s.add(Cube, p - v * .215f + V{0, .012f * (j - 1), 0}, u * (.112f - .021f * j), {0, .004f, 0},
                  v * .002f, 0xb89a62);
    }
    V cup{-.128f, 1.122f, .68f};
    s.model(Cup, cup + V{0, .11f, 0}, {.192f, .22f, .192f}, 0x1e3c37, finish::glaze);
    s.rod(cup + V{0, .196f, 0}, cup + V{0, .201f, 0}, .094f, brass, 0, finish::brass);
    for (int i = -2; i <= 2; i++) {
        V p = cup + V{.027f * i, .18f, .04f * sinf(i * 4.f)};
        V dir{.035f * i, .218f - .043f * cosf(i * 4.f), p.z - cup.z};
        s.rod(p, p + dir, .009f, i % 2 ? 0xab7730 : 0x933020);
        s.rod(p + dir, p + dir * 1.079f, .006f, 0xeac591);
        s.rod(p + dir * 1.079f, p + dir * 1.11f, .003f, coal);
    }
    for (int i = 0; i < 3; ++i)
        s.add(Cube, {-.179f, 1.125f + .005f * i, .279f}, {.467f, 0, i * .036f}, {0, .005f, 0},
              {-.021f * i, 0, .31f}, i == 2 ? 0xd7ceb3 : 0xac9676, 0, finish::paper);
    s.rod({-.05f, 1.151f, .13f}, {.072f, 1.151f, .412f}, .011f, dark);
    s.rod({.04f, 1.151f, .34f}, {.045f, 1.151f, .35f}, .012f, brass, 0, finish::brass);
    s.rod({.072f, 1.151f, .412f}, {.08f, 1.151f, .43f}, .005f, alloy);
}
void workstation(Scene &s, const Room &m, float light) {
    desk(s, {}, 1, drawerTravel(m), m.state == Pair2Completed ? 1.f : 0);
    noticeBoard(s);
    readingLamp(s, light);
    archives(s);
    stationery(s);
    s.box({-.46f, 1.045f, -.004f}, {2.59f, .009f, .018f}, brass, 0, finish::brass);
    s.box({.086f, .607f, .018f}, {1.31f, .032f, .056f}, dark);
}
} // namespace dot::stage1
