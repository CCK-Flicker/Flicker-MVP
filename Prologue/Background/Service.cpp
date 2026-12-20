#include "../Map.h"
namespace dot {
static void hallway(Scene &s, float center, float start) {
    for (int i = 0; i < 5; i++)
        for (float side : {-1.f, 1.f}) {
            V p{center + side * 1.47f, 1.25f, start + 1.7f + i * 3};
            s.box(p, {.12f, 2.5f, 1.56f}, coal);
            p.x -= side * .08f;
            s.box(p, {.08f, 2.39f, 1.42f}, green);
            s.box(p + V{0, .46f, 0}, {.09f, .33f, .58f}, coal);
            s.box(p + V{-side * .09f, -.19f, .57f}, {.15f, .06f, .19f}, steel);
            s.box(p + V{-side * .04f, .97f, -.54f}, {.047f, .074f, .16f}, i == 3 ? red : white, .86f);
            s.box(p + V{-side * .04f, .45f, 0}, {.023f, .24f, .48f}, 0x375559, .18f);
            s.box(p + V{-side * .04f, -.67f, 0}, {.029f, .026f, 1.31f}, rust);
            for (int j = 0; j < 5; j++)
                s.box(p + V{0, -.9f + j * .044f, 0}, {.095f, .022f, .59f}, coal);
            s.label(p + V{-.12f * side, .11f, 0}, num(37 + i * 2 + (side > 0)), casein, .18f);
        }
}
static void quarters(Scene &s) {
    // Articulated reading lamp, mounted at the edge of the bunk.
    V foot{-2.88f, .93f, 3.59f}, joint{-2.94f, 1.54f, 3.53f}, neck{-2.73f, 1.69f, 3.21f};
    s.rod(foot - V{0, .03f, 0}, foot, .126f, coal);
    for (float dx : {-.023f, .023f}) {
        V d{dx, 0, 0};
        s.rod(foot + d, joint + d, .012f, steel);
        s.rod(joint + d, neck + d, .012f, steel);
    }
    for (V p : {foot, joint, neck})
        s.ball(p, {.073f, .073f, .073f}, rust);
    for (int i = 0; i < 8; ++i) {
        V p = neck - V{0, i * .018f, 0};
        s.rod(p, p - V{0, .019f, 0}, .068f + i * .014f, i == 7 ? rust : green);
    }
    s.ball(neck - V{0, .145f, 0}, {.211f, .09f, .211f}, 0xffcf85, 1);
    // Window hardware, draw cords and a folded blanket.
    for (float z : {.085f, 1.49f, 2.913f})
        s.box({-4.315f, 1.85f, z}, {.047f, 1.56f, .045f}, steel);
    s.box({-4.30f, 1.065f, 1.5f}, {.24f, .061f, 3.2f}, steel);
    for (float z : {.245f, 2.71f}) {
        s.rod({-4.248f, 2.63f, z}, {-4.248f, 1.79f, z}, .006f, casein);
        s.ball({-4.248f, 1.79f, z}, {.04f, .057f, .04f}, rust);
    }
    for (int i = 0; i < 3; ++i)
        s.box({-3.67f, .94f + .066f * i, .4f}, {1.167f, .074f, .64f - i * .023f}, 0x526b64);
    for (float z : {.24f, .30f}) {
        s.box({-3.67f, 1.111f, z}, {1.135f, .008f, .031f}, casein);
        s.box({-3.085f, 1.01f, z}, {.009f, .175f, .031f}, casein);
    }
    // Coat rail, collar, reflective cuffs and breast pockets.
    s.rod({-1.74f, 2.65f, 3.77f}, {-1.08f, 2.65f, 3.77f}, .031f, steel);
    s.rod({-1.42f, 2.65f, 3.77f}, {-1.42f, 2.35f, 3.72f}, .017f, coal);
    for (float sign : {-1.f, 1.f}) {
        V collar{-1.42f + sign * .119f, 2.36f, 3.64f};
        s.rod(collar, {-1.42f, 2.21f, 3.618f}, .036f, 0x784421);
        s.box({-1.42f + sign * .135f, 2.064f, 3.643f}, {.167f, .153f, .049f}, 0x926035);
        s.box({-1.42f + sign * .135f, 2.115f, 3.615f}, {.174f, .05f, .012f}, rust);
        s.rod({-1.42f + sign * .34f, 1.62f, 3.72f}, {-1.42f + sign * .35f, 1.56f, 3.72f}, .094f, casein);
    }
    // Light the doorway without obstructing the route.
    s.box({0, 2.897f, 3.825f}, {2.05f, .18f, .235f}, coal);
    s.box({0, 2.876f, 3.698f}, {1.68f, .043f, .032f}, white, .88f);
    s.box({1.26f, 1.914f, 3.827f}, {.571f, .35f, .06f}, green);
    s.box({1.26f, 1.746f, 3.788f}, {.54f, .025f, .018f}, rust);
}
void Map::serviceArt(Scene &s) {
    auto b = [&](V p, V d, int c, float a = 0) { s.box(p, d, c, a); };
    hallway(s, 0, 4);
    quarters(s);
    b({-3.7f, .698f, 1.25f}, {1.35f, .24f, 2.75f}, stone);
    b({-3.7f, .881f, 2.29f}, {1.18f, .23f, .53f}, casein);
    for (int j = 0; j < 11; j++)
        b({-3.7f, .84f, .036f + j * .172f}, {1.32f, .127f, .17f}, 0x596369);
    b({-4.46f, 1.85f, 1.5f}, {.16f, 1.72f, 3.21f}, coal);
    s.add(Cube, {-4.354f, 1.85f, 1.5f}, {0, 0, -2.98f}, {0, 1.51f, 0}, {.02f, 0, 0}, white, 0, 3);
    for (int i = 0; i < 7; i++)
        b({-4.29f, 2.54f - .063f * i, 1.5f}, {.06f, .042f, 3}, steel);
    b({-2.13f, .867f, 3.35f}, {1.79f, .075f, 1.11f}, steel);
    photo(s, {-2, 1.16f, 3.19f}, .61f);
    b({-2.23f, 1.956f, 3.834f}, {.72f, .88f, .048f}, casein);
    s.label({-2.23f, 2.18f, 3.792f}, L"지상 복귀  /  24", coal, .068f);
    for (int i = 0; i < 30; i++)
        b({-2.51f + .093f * (i % 7), 2.05f - .094f * (i / 7), 3.797f}, {.058f, .053f, .023f},
          i == 23 ? red : stone);
    b({-3.61f, 1.42f, 3.44f}, {1.04f, 2.84f, .79f}, green);
    b({-1.42f, 1.84f, 3.74f}, {.53f, 1.14f, .16f}, rust);
    for (float side : {-1.f, 1.f})
        s.rod({-1.42f + side * .26f, 2.24f, 3.73f}, {-1.42f + side * .37f, 1.38f, 3.72f}, .091f, rust);
    for (int side : {-1, 1}) {
        b({side * 1.04f, 1.51f, 3.85f}, {.115f, 3.05f, .24f}, coal);
        b({-3.62f + side * .24f, 1.41f, 3.028f}, {.452f, 2.62f, .065f}, 0x52605a);
        b({-3.62f + side * .09f, 1.44f, 2.97f}, {.045f, .248f, .072f}, steel);
        for (int j = 0; j < 6; j++)
            b({-3.62f + side * .24f, 2.28f + j * .044f, 2.99f}, {.28f, .02f, .022f}, coal);
        for (int j = 0; j < 2; j++)
            s.rod({-3.7f + side * .636f, .1f, .06f + j * 2.4f},
                  {-3.7f + side * .636f, 1.03f, .06f + j * 2.4f}, .044f, steel);
    }
    b({0, 3.54f, 4}, {2.12f, 1.08f, .24f}, stone);
    b({-1.42f, 1.85f, 3.64f}, {.54f, .051f, .017f}, casein);
    b({-1.42f, 1.79f, 3.61f}, {.018f, 1.06f, .018f}, coal);
    b({-2.21f, .52f, 2.45f}, {.69f, .117f, .63f}, green);
    for (float side : {-.28f, .28f}) {
        s.rod({-2.21f + side, 0, 2.19f}, {-2.21f + side, 1.06f, 2.19f}, .027f, steel);
        s.rod({-2.21f + side, 0, 2.68f}, {-2.21f + side, .5f, 2.68f}, .027f, steel);
    }
    b({-2.21f, .91f, 2.19f}, {.66f, .35f, .108f}, green);
    s.rod({-2.71f, .92f, 3.19f}, {-2.71f, 1.14f, 3.19f}, .096f, steel);
    for (int j = 0; j < 4; j++)
        b({-2.45f, .92f + j * .039f, 3.22f}, {.25f, .036f, .31f}, j % 2 ? casein : green);
    s.label({1.24f, 1.9f, 3.76f}, L"037", white, .22f);
    b({-2.15f, .945f, 25}, {2.63f, .11f, 1.26f}, steel);
    if (!tool)
        s.instrument(Game{}, {-2.16f, 1.34f, 25}, 2.05f);
    if (!tool)
        s.label({-2.1f, 1.93f, 25}, L"T–01   /   정비 장비", white, .194f);
    s.label({4, 2.95f, 31.72f}, L"화물 운송실  ↑", white, .226f);
    if (tool && cam.eye.z < 31)
        s.label({.94f, 2.46f, 26.61f}, L"우측 통로  →", white, .21f);
    for (int i = 0; i < 6; i++) {
        float z = 33.6f + i * 2.78f;
        b({-3, 1.27f, z}, {3.3f, 2.48f, 2.53f}, green);
        for (int j = 0; j < 9; j++)
            b({-4.52f + .37f * j, 1.24f, z - 1.28f}, {.072f, 2.36f, .076f}, steel);
    }
    if (player.p.z > 30) {
        float lift = complete || segment >= 6 ? 1 : ready() ? pair[1].ratio() : 0;
        float cargoY = 2.42f + lift * .88f;
        b({.6f, cargoY, 42}, {2.18f, 1.22f, 2.1f}, rust);
        for (float side : {-1.f, 1.f}) {
            float x = .6f + side * .87f;
            s.rod({x, cargoY, 41.3f}, {x, 4.02f, 41.3f}, .041f, coal);
            b({x, cargoY, 40.932f}, {.125f, 1.23f, .065f}, steel);
            b({x, cargoY - .38f, 40.89f}, {.181f, .16f, .035f}, coal);
            for (float h : {.78f, 1.86f})
                b({4 + side * 3.4f, h, 41}, {1.94f, .095f, .12f}, rust);
            for (int i = 0; i < 7; i++)
                b({4 + side * 3.4f + (i - 3) * .25f, 1.26f, 41}, {.063f, 2.46f, .073f}, steel);
        }
        float gateY = 1.75f + lift * 4;
        b({4, gateY, 46.88f}, {7, 3.58f, .24f}, steel);
        for (int i = -4; i <= 4; i++)
            b({4, gateY + i * .38f, 46.736f}, {6.79f, .32f, .073f}, 0x344e53);
        for (int i = -9; i <= 9; i++)
            s.add(Cube, {4 + i * .34f, gateY - 1.55f, 46.68f}, {.16f, 0, 0}, {.17f, .28f, 0},
                  {0, 0, .052f}, rust);
        for (float side : {-1.f, 1.f}) {
            b({4 + side * 3.31f, 1.87f, 46.64f}, {.25f, 3.78f, .33f}, coal);
            b({4 + side * 3.31f, 2.87f, 46.453f}, {.088f, 1.07f, .046f}, lift == 1 ? cyan : red, .9f);
        }
        b({4, gateY, 46.64f}, {2.72f, .79f, .12f}, coal);
        s.label({4, gateY, 46.55f}, L"07    /    화물 승강기", casein, .232f);
    }
    platform(s);
}
} // namespace dot
