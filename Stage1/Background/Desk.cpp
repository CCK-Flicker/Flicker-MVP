#include "../Art.h"
namespace dot::stage1 {
static void stationery(Scene &s) {
    // Papers, cloth-bound ledgers and pencil cup, clear of the photo and latch.
    for (int i = 0; i < 3; ++i) {
        float yaw = .12f * (i - 1);
        V u{cosf(yaw), 0, sinf(yaw)}, v{-sinf(yaw), 0, cosf(yaw)};
        V p{.361f, 1.168f + i * .09f, .64f};
        int col = i == 0 ? enamel : i == 1 ? 0x884737 : trim;
        s.add(Cube, p, u * .52f, {0, .083f, 0}, v * .413f, col);
        s.add(Cube, p + u * .015f, u * .506f, {0, .056f, 0}, v * .39f, 0xdbd0b2);
        for (float x : {-.18f, -.147f, .18f})
            s.add(Cube, p + u * x - v * .208f, u * .014f, {0, .079f, 0}, v * .009f, brass);
    }
    V cup{-.128f, 1.122f, .68f};
    s.rod(cup, cup + V{0, .21f, 0}, .103f, enamel);
    s.rod(cup + V{0, .2f, 0}, cup + V{0, .216f, 0}, .106f, brass);
    s.rod(cup + V{0, .216f, 0}, cup + V{0, .218f, 0}, .093f, coal);
    for (int i = -2; i <= 2; i++) {
        V p = cup + V{.027f * i, .18f, .04f * sinf(i * 4.f)};
        V dir{.035f * i, .218f - .043f * cosf(i * 4.f), p.z - cup.z};
        s.rod(p, p + dir, .012f, i % 2 ? brass : 0xc25432);
        s.rod(p + dir, p + dir * 1.11f, .008f, ivory);
    }
    for (int i = 0; i < 3; ++i)
        s.add(Cube, {-.179f, 1.125f + .005f * i, .279f}, {.467f, 0, i * .036f}, {0, .005f, 0},
              {-.021f * i, 0, .31f}, i == 2 ? 0xd7ceb3 : 0xac9676);
    for (int i = 0; i < 6; ++i)
        s.box({-.193f, 1.141f, .194f + i * .029f}, {.314f, .003f, .006f}, trim);
    s.rod({-.05f, 1.151f, .13f}, {.072f, 1.151f, .412f}, .011f, dark);
}
void workstation(Scene &s, const Room &m) {
    desk(s, {}, 1, drawerTravel(m), m.state == Pair2Completed ? 1.f : 0);
    stationery(s);
    s.box({-.46f, 1.061f, -.004f}, {2.59f, .029f, .018f}, brass);
    s.box({.086f, .607f, .018f}, {1.31f, .032f, .056f}, dark);
}
} // namespace dot::stage1
