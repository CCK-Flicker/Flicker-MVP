#include "../Art.h"
namespace dot::stage1 {
void shell(Scene &s, float light) {
    s.box({0, -.13f, 0}, {8, .2f, 6}, dark);
    s.box({0, 3.28f, 0}, {8, .2f, 6}, trim);
    for (int i = -4; i < 4; ++i)
        for (int k = -3; k < 3; ++k)
            s.box({i + .5f, -.046f, k + .5f}, {.994f, .092f, .994f}, 0x526470);
    for (float sign : {-1.f, 1.f}) {
        for (int i = -4; i < 4; ++i) {
            float x = i + .5f;
            s.box({x, 1.6f, sign * 3.08f}, {.991f, 3.2f, .16f}, 0xabb4ad);
            s.box({x, .64f, sign * 2.98f}, {.991f, 1.24f, .06f}, enamel);
            for (float dx : {-.43f, .43f})
                for (float y : {1.48f, 2.59f})
                    bolt(s, {x + dx, y, sign * 2.988f});
        }
        s.box({0, 1.26f, sign * 2.944f}, {8, .065f, .071f}, trim, 0, 11);
        s.box({0, 1.36f, sign * 2.989f}, {8, .032f, .024f}, enamel);
        s.box({0, .23f, sign * 2.934f}, {8, .024f, .035f}, 0x81cdda, .18f + light * .45f);
        for (float y : {2.69f, 2.805f})
            conduit(s, {-3.88f, y, sign * 2.87f}, {3.88f, y, sign * 2.87f}, .046f, alloy);
        for (float y : {.09f, 2.94f})
            s.box({0, y, sign * 2.96f}, {8, .16f, .1f}, dark);
        for (int i = -3; i < 3; ++i) {
            if (sign > 0 && (i == -1 || i == 0))
                continue;
            s.box({sign * 4.08f, 1.6f, i + .5f}, {.16f, 3.2f, .991f}, 0x718793);
            s.box({sign * 3.98f, .64f, i + .5f}, {.06f, 1.24f, .991f}, enamel);
            s.box({sign * 3.944f, 1.26f, i + .5f}, {.071f, .065f, 1}, trim);
            s.box({sign * 3.989f, 1.36f, i + .5f}, {.024f, .032f, 1}, enamel);
        }
        for (float z : {-1.45f, 1.45f}) {
            s.box({sign * 1.85f, 3.14f, z}, {.68f, .12f, 2.65f}, dark);
            for (float x : {-.14f, .14f})
                s.box({sign * 1.85f + x, 3.07f, z}, {.2f, .035f, 2.47f}, 0xc8f4ff, light);
        }
        s.box({sign * 3.93f, 1.6f, -2.9f}, {.18f, 3.2f, .18f}, trim);
        s.box({sign * 3.93f, 1.6f, 2.9f}, {.18f, 3.2f, .18f}, trim);
        // Recessed filters in the return wall, and a guide to the exit.
        float x = sign * 2.34f;
        s.box({x, 1.98f, -2.93f}, {1.67f, .93f, .14f}, trim);
        s.box({x, 1.98f, -2.85f}, {1.56f, .83f, .04f}, coal);
        for (int j = 0; j < 10; j++)
            s.box({x, 1.633f + j * .078f, -2.81f}, {1.5f, .036f, .075f}, alloy, 0, 11);
        s.box({1.97f, .002f, sign * .8f}, {4.04f, .004f, .042f}, brass);
        for (int j = 0; j < 6; j++)
            s.box({.28f + j * .63f, .003f, sign * .89f}, {.35f, .006f, .024f}, ivory);
    }
    for (int i = 0; i < 3; ++i)
        for (float sign : {-1.f, 1.f})
            s.rod({2.66f + i * .3f, .002f, sign * .26f}, {2.84f + i * .3f, .002f, 0}, .021f, brass);
}
} // namespace dot::stage1
