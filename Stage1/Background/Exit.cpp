#include "../Art.h"
namespace dot::stage1 {
void exitDoor(Scene &s, const Room &m) {
    float open = ease(float(m.door) / Room::opening);
    bool tagged = m.state >= CardTagged;
    s.box({4.05f, 2.91f, 0}, {.3f, .58f, 2.22f}, trim);
    s.box({5.3f, -.06f, 0}, {2.6f, .12f, 2}, alloy);
    s.box({5.3f, 2.67f, 0}, {2.6f, .12f, 2}, alloy);
    s.box({6.5f, 1.3f, 0}, {.1f, 2.65f, 2}, enamel);
    s.box({6.39f, 1.3f, 0}, {.12f, 2.65f, 1.32f}, trim);
    s.box({6.28f, 1.34f, 0}, {.1f, 2.56f, 1.06f}, 0x98cacf, .56f);
    s.box({6.219f, 1.3f, 0}, {.03f, 2.62f, .02f}, dark);
    for (int i = 0; i < 3; i++) {
        float x = 4.34f + i * .82f;
        s.box({x, 2.56f, 0}, {.2f, .11f, 2}, trim, 0, 11);
        s.box({x, 2.496f, 0}, {.11f, .023f, 1.33f}, 0xffdb97, .94f);
        s.box({x, .005f, 0}, {.024f, .01f, 2}, trim);
        for (float side : {-1.f, 1.f})
            s.box({x, 1.26f, side * .955f}, {.177f, 2.51f, .09f}, trim, 0, 11);
    }
    for (float side : {-1.f, 1.f}) {
        s.box({5.34f, 1.31f, side * 1.07f}, {2.58f, 2.62f, .14f}, alloy);
        s.box({5.22f, .53f, side * .955f}, {2.54f, 1.06f, .099f}, enamel);
        s.box({5.22f, 1.07f, side * .882f}, {2.54f, .041f, .038f}, mint, .81f);
        s.box({5.18f, .005f, side * .8f}, {2.52f, .013f, .043f}, brass);
        s.box({5.18f, .13f, side * .89f}, {2.52f, .045f, .045f}, 0xb2dfea, .86f);
        s.box({6.19f, 1.36f, side * .604f}, {.052f, 2.44f, .065f}, mint, .9f);
        s.box({3.96f, 1.32f, side * 1.043f}, {.26f, 2.64f, .12f}, dark);
        float z = side * (.5f + open * 1.04f);
        s.box({4.065f, 1.31f, z}, {.11f, 2.64f, 1.005f}, trim);
        s.box({3.999f, 1.34f, z}, {.026f, 2.34f, .78f}, alloy, 0, 11);
        s.box({3.98f, 1.34f, z - side * .37f}, {.024f, 2.34f, .032f}, tagged ? mint : dark,
              tagged ? .9f : 0);
        s.box({3.975f, 1.86f, z}, {.027f, .58f, .45f}, dark);
        s.box({3.954f, 1.86f, z}, {.02f, .51f, .38f}, 0x356275, .17f);
        for (int j = 0; j < 5; ++j)
            s.box({3.968f, .32f + .052f * j, z}, {.037f, .026f, .38f}, trim);
        s.box({3.97f, 1.29f, z}, {.039f, .063f, .68f}, brass);
    }
    s.box({3.87f, 2.66f, 0}, {.07f, .057f, 1.93f}, tagged ? mint : alloy, tagged ? 1.f : 0);
}
} // namespace dot::stage1
