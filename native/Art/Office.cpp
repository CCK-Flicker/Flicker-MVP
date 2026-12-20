#include "Materials.h"
namespace dot {
void Scene::office(const Game &g) {
    bool boss = g.stage == 10, reset = (g.mode == Mode::Film || g.mode == Mode::End) && g.result == 1;
    float y = reset ? 0 : g.wall * 5;
    if (g.wall < 1 || reset) {
        box({0, 2.35f + y, 7}, {16, 4.7f, .38f}, 0xd2c9ad);
        for (int i = -7; i <= 7; i++)
            box({float(i), y + 2.38f, 6.8f}, {.009f, 4.65f, .025f}, 0x947b59);
        box({0, .71f + y, 6.76f}, {16, 1.42f, .11f}, green);
        box({0, y + 1.44f, 6.72f}, {16, .085f, .16f}, 0x623b22);
        clockFace(*this, {-3.61f, y + 2.97f, 6.65f}, .63f, fmodf(floorf(g.phase), 60.f) * pi / 30);
        box({-.84f, y + 2.58f, 6.68f}, {1.59f, 2.06f, .05f}, 0xe5d6b5);
        label({-.84f, y + 3.36f, 6.615f}, L"안 전 제 일", red, .28f);
        box({-.84f, y + 1.86f, 6.59f}, {1.57f, .46f, .071f}, green);
        clockFace(*this, {-.84f, y + 2.65f, 6.61f}, .49f, 1.13f);
        label({-3.61f, y + 2.04f, 6.62f}, L"기 록  ·  보 존  ·  정 산", green, .165f);
    }
    for (int j = 0; j < 8; j++)
        for (int i = 0; i < 6; i++)
            box({i * 2.f - 7, 4.56f, j * 1.5f - 4.22f}, {1.984f, .15f, 1.487f}, 0xcac5b0);
    for (float x : {-5.f, -1.3f, 2.4f, 5.8f}) {
        box({x, 4.36f, 2}, {2.64f, .17f, .67f}, steel);
        for (int j = -1; j < 2; j++)
            box({x, 4.24f, 2 + j * .182f}, {2.48f, .08f, .125f}, white, 1);
    }
    for (int i = 0; i < 12; i++) {
        float z = i - 4.5f;
        box({7.91f, 2.7f, z}, {.09f, 2.49f, .96f}, 0xffecc4, 1);
    }
    for (int i = 0; i < 18; i++)
        box({7.81f, 1.55f + i * .14f, 1}, {.15f, .027f, 12}, ivory);
    for (float x : {-6.65f, -5.31f, 3.2f, 4.53f, 5.86f}) {
        box({x, 1, 5.9f}, {1.31f, 2, 1.04f}, 0x53645c);
        for (int j = 0; j < 5; j++)
            for (float d : {-.315f, .315f}) {
                box({x + d, .22f + j * .39f, 5.35f}, {.608f, .36f, .083f}, 0x8d9a88);
                box({x + d, .3f + j * .39f, 5.29f}, {.26f, .091f, .04f}, ivory);
                box({x + d, .18f + j * .39f, 5.27f}, {.2f, .047f, .09f}, black);
            }
        for (int j = 0; j < 9; j++)
            box({x - .56f + j * .132f, 2.25f, 5.88f}, {.126f, .51f, .46f}, j % 3 ? green : 0xb88a55);
    }
    box({-2.45f, .84f, 3.36f}, {3.64f, .16f, 1.57f}, 0x97603b, 0, 1);
    box({-2.45f, .866f, 3.36f}, {3.65f, .019f, 1.59f}, gold);
    for (float x : {-3.72f, -1.21f}) {
        box({x, .39f, 3.36f}, {.87f, .78f, 1.42f}, 0x563522);
        for (int i = 0; i < 3; i++) {
            box({x, .16f + i * .24f, 2.61f}, {.827f, .214f, .061f}, 0x88512e);
            box({x, .19f + i * .24f, 2.56f}, {.28f, .047f, .05f}, gold);
        }
    }
    box({-2.52f, .926f, 3.28f}, {2.07f, .012f, 1.23f}, green);
    box({-2.55f, 1.049f, 3.67f}, {1.22f, .236f, .86f}, ivory);
    box({-2.22f, 1.047f, 3.227f}, {.43f, .055f, .04f}, black);
    box({-2.55f, 1.64f, 3.66f}, {1.14f, .917f, .8f}, 0xe6dcc1);
    box({-2.55f, 1.68f, 3.23f}, {1, .736f, .088f}, black);
    box({-2.55f, 1.68f, 3.177f}, {.92f, .672f, .028f}, 0x10382c, .78f);
    for (int j = 0; j < 23; j++)
        box({-2.55f, 1.38f + j * .027f, 3.16f}, {.91f, .003f, .008f}, 0x255340, .6f);
    V m{-2.55f, 1.761f, 3.134f};
    for (int i = 0; i < 28; i++) {
        auto ring = [&](int j) {
            return m + V{.144f * cosf(j * pi / 14), .144f * sinf(j * pi / 14), 0};
        };
        rod(ring(i), ring(i + 1), .009f, cyan, 1);
        if (i >= 17 && i <= 23)
            rod(m + (ring(i) - m) * .5f, m + (ring(i + 1) - m) * .5f, .006f, cyan, 1);
    }
    for (float a : {-1.f, 1.f}) {
        rod(m + V{0, .026f, 0}, m + V{a * .078f, .096f, 0}, .007f, cyan, 1);
        rod(m + V{a * .045f, -.012f, 0}, m + V{a * .045f, .011f, 0}, .008f, cyan, 1);
        rod(m + V{a * .14f, 0, 0}, m + V{a * .205f, .05f, 0}, .009f, cyan, 1);
    }
    label({-2.55f, 1.478f, 3.135f},
          reset                 ? L"최초 출근 안내 1,849회"
          : boss                ? L"정산 대기 중"
          : g.t > 6 && g.t < 11 ? L"안내 방송 1,848회"
                                : L"첫 출근을 환영합니다",
          0x80eab6, .064f);
    box({-2.54f, .964f, 2.945f}, {1.12f, .064f, .33f}, 0xaea486);
    for (int i = 0; i < 16; i++)
        for (int j = 0; j < 5; j++)
            box({-3.03f + i * .065f, 1.013f, 2.82f + j * .056f}, {.057f, .04f, .047f},
                i % 6 ? ivory : steel);
    rod({-3.38f, .935f, 3.29f}, {-3.38f, 1.196f, 3.29f}, .123f, ivory);
    rod({-3.38f, 1.196f, 3.29f}, {-3.38f, 1.201f, 3.29f}, .108f, 0x391e13);
    for (int i = 0; i < 9; i++)
        box({-3.8f, .932f + i * .016f, 3.68f}, {.51f, .013f, .68f}, i % 4 ? ivory : 0xbcac84);
    box({-3.34f, .94f, 2.81f}, {.42f, .012f, .236f}, ivory);

    // Lacquered banker's lamp, pull chain, mug handle and punched personnel card.
    V lamp{-3.94f, .93f, 3.23f};
    rod(lamp, lamp + V{0, .044f, 0}, .19f, black);
    rod(lamp + V{0, .044f, 0}, lamp + V{0, .073f, 0}, .158f, gold);
    rod(lamp, lamp + V{0, .62f, 0}, .027f, gold);
    for (float a : {-1.f, 1.f}) {
        rod(lamp + V{0, .46f, 0}, lamp + V{a * .27f, .69f, 0}, .015f, gold);
        rod(lamp + V{a * .27f, .69f, 0}, lamp + V{a * .27f, .74f, -.146f}, .016f, gold);
    }
    ball(lamp + V{0, .717f, -.137f}, {.68f, .354f, .413f}, 0x146044);
    box(lamp + V{0, .625f, -.137f}, {.63f, .139f, .373f}, 0x155a42);
    box(lamp + V{0, .552f, -.137f}, {.609f, .018f, .355f}, gold);
    box(lamp + V{0, .536f, -.137f}, {.558f, .028f, .312f}, 0xffd787, 1);
    rod(lamp + V{-.215f, .527f, -.13f}, lamp + V{-.215f, .23f, -.13f}, .004f, gold);
    ball(lamp + V{-.215f, .228f, -.13f}, {.022f, .044f, .022f}, gold);
    for (int i = 0; i < 14; i++) {
        auto ring = [](int k) {
            return V{-3.48f - .089f * sinf(k * pi / 14), 1.064f + .084f * cosf(k * pi / 14), 3.29f};
        };
        rod(ring(i), ring(i + 1), .016f, ivory);
    }
    for (int i = 0; i < 5; i++)
        box({-3.29f, .951f, 2.746f + i * .027f}, {.232f, .007f, .009f}, green);
    box({-3.49f, .951f, 2.81f}, {.085f, .006f, .138f}, 0x446450);
    for (int i = 0; i < 12; i++) {
        box({-3.13f, 1.65f, 3.391f + i * .044f}, {.02f, .42f, .014f}, 0x453e34);
        box({-2.92f + i * .069f, 2.103f, 3.77f}, {.024f, .009f, .329f}, 0x75684e);
    }
    for (int i = 0; i < 3; i++)
        rod({-2.29f + .063f * i, 1.268f, 3.257f}, {-2.29f + .063f * i, 1.268f, 3.194f}, .023f,
            i == 2 ? 0x8edf78 : steel, i == 2 ? 1.f : 0.f);
    for (int i = 0; i < 17; i++) {
        auto wire = [](int j) { return V{-2.96f - .243f * sinf(j * pi / 16), .96f, 3.05f + .048f * j}; };
        rod(wire(i), wire(i + 1), .012f, black);
    }
    // Louvred side windows continue around the back of the registration booth.
    for (int i = 0; i < 4; i++) {
        float x = .89f + i * 1.15f;
        box({x, 2.8f + y, 6.68f}, {1.11f, 2.46f, .09f}, 0xf9eac2, .89f);
        for (int j = 0; j < 19; j++)
            box({x, 1.68f + y + j * .124f, 6.57f}, {1.142f, .044f, .166f}, 0x917f60);
        box({x + .565f, 2.78f + y, 6.51f}, {.065f, 2.58f, .15f}, green);
    }

    if (boss && !reset) {
        V p{-1.52f, 1.52f, 4.87f};
        if (g.result == 2) {
            p.x += .46f * ease(g.phase - 3);
            p.y -= .83f * ease(g.phase - 3);
        }
        box(p, {.69f, .94f, .4f}, black);
        const int hair = g.result == 2 && g.phase > 1 ? steel : black;
        ball(p + V{0, .699f, 0}, {.45f, .57f, .47f}, 0xb37d57);
        ball(p + V{0, .871f, .035f}, {.48f, .32f, .48f}, hair);
        ball(p + V{0, .63f, -.236f}, {.058f, .084f, .062f}, 0x945534);
        box(p + V{0, .71f, -.24f}, {.17f, .017f, .02f}, gold);
        for (float a : {-1.f, 1.f}) {
            V lens = p + V{a * .1f, .71f, -.237f};
            rod(lens, lens - V{0, 0, .022f}, .079f, gold);
            rod(lens - V{0, 0, .023f}, lens - V{0, 0, .029f}, .067f, 0x1d3934);
            ball(p + V{a * .051f, .574f, -.214f}, {.134f, .049f, .057f}, hair);
            ball(p + V{a * .22f, .657f, 0}, {.079f, .13f, .081f}, 0xb37d57);
            ball(p + V{a * .49f, -.37f, -.09f}, {.172f, .25f, .18f}, 0xb37d57);
            box(p + V{a * .155f, -.91f, .015f}, {.25f, .93f, .28f}, black);
            box(p + V{a * .155f, -1.406f, -.061f}, {.26f, .16f, .47f}, 0x211d18);
        }
        for (float a : {-1.f, 1.f}) {
            rod(p + V{a * .35f, .34f, 0}, p + V{a * .48f, -.31f, -.08f}, .117f, black);
            rod(p + V{a * .14f, .42f, -.22f}, p + V{a * .045f, .18f, -.22f}, .059f, ivory);
        }
        box(p + V{0, .055f, -.22f}, {.071f, .65f, .03f}, red);
        label(p + V{0, .1f, -.25f}, L"000000", ivory, .093f);
    }
}
} // namespace dot
