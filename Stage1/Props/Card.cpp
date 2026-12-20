#include "../Art.h"
namespace dot::stage1 {
namespace {

void draw(Scene &s, const Room &m) {
    if (m.state < DrawerOpened || m.state >= CardCollected)
        return;
    // Dark felt under the badge keeps the torn edges legible from above.
    float selected = s.tag;
    s.tag = 0;
    s.box({0, -.17f, .03f}, {1.12f, .29f, .61f}, coal, 0, finish::leather);
    s.tag = selected;
    const float split = 1 - m.progress(S1_EmployeeCard);
    constexpr float seam[] = {-.045f, .028f, -.012f, .065f, -.042f, .008f, -.058f, .032f, -.01f};
    for (float side : {-1.f, 1.f}) {
        float a = side * .21f * split;
        V x{cosf(a), 0, sinf(a)}, z{-sinf(a), 0, cosf(a)};
        auto point = [&](float u, float v, float h = 0.f) {
            return V{side * (.144f + .116f * split), h, .03f + side * .053f * split} +
                   x * (u - side * .144f) + z * v;
        };
        auto print = [&](float u, float v, float w, float depth, int col) {
            s.add(Cube, point(u, v, .024f), x * w, {0, .004f, 0}, z * depth, col);
        };
        if (split == 0) {
            if (side < 0) {
                s.box({0, 0, .03f}, {.604f, .044f, .36f}, ivory);
                s.box({0, .024f, .162f}, {.604f, .004f, .056f}, enamel);
            }
        } else {
            // The sloped face of each prism follows one edge of the same fracture.
            s.add(Cube, point(.191f * side, 0), x * .222f, {0, .044f, 0}, z * .36f, ivory);
            print(.191f * side, .132f, .222f, .056f, enamel);
            for (int i = 0; i < 8; ++i) {
                float z0 = -.18f + i * .045f, z1 = z0 + .045f;
                float slope = (seam[i + 1] - seam[i]) / .045f;
                auto shard = [&](float from, float to, float h, float thickness, int color) {
                    if (from >= to)
                        return;
                    float v = (from + to) * .5f;
                    float mid = seam[i] + slope * (v - z0) + side * .086f;
                    s.add(Cube, point(mid, v, h), x * .172f, {0, thickness, 0},
                          (z + x * slope) * (to - from), color);
                };
                shard(z0, z1, 0, .043f, ivory);
                shard(std::max(.104f, z0), std::min(.16f, z1), .023f, .004f, enamel);
                s.rod(point(seam[i], z0, .023f), point(seam[i + 1], z1, .023f), .0042f * split, 0x965d38);
            }
            V tip = point(seam[3], -.045f, .024f);
            V elbow = point(.064f * side, -.087f, .024f);
            s.rod(tip, elbow, .004f * split, dark);
            s.rod(elbow, point(.104f * side, -.089f, .024f), .003f * split, dark);
        }
        if (side < 0) {
            // Abstract staff mark and a contact chip, with no portrait.
            s.add(Cube, point(-.184f, -.013f, .026f), x * .172f, {0, .006f, 0}, z * .18f, 0x86b5b4);
            for (float sign : {-1.f, 1.f})
                s.rod(point(-.184f + sign * .056f, -.069f, .032f),
                      point(-.184f - sign * .056f, .043f, .032f), .008f, trim);
            for (float v : {-.078f, .052f})
                s.rod(point(-.25f, v, .032f), point(-.118f, v, .032f), .007f, trim);
        } else {
            s.add(Cube, point(.135f, .02f, .028f), x * .078f, {0, .01f, 0}, z * .079f,
                  brass, 0, finish::brass);
            for (int i = 0; i < 3; ++i) {
                print(.229f, .057f - .034f * i, .081f, .011f, trim);
                s.rod(point(.104f, i * .02f, .034f), point(.166f, i * .02f, .034f), .002f, 0x885828);
            }
            for (int i = 0; i < 14; ++i)
                print(.091f + i * .013f, -.115f, i % 3 ? .005f : .01f, .047f, dark);
        }
    }
}
void use(Room &m) {
    if (m.state == DrawerOpened)
        m.say(L"두 조각으로 부러져 있다.");
    else if (m.state == Pair3Completed)
        m.commit(CardCollected);
}
bool canAim(const Room &m) {
    return m.state >= DrawerOpened && m.state < CardCollected;
}
} // namespace
const Prop props::card{S1_EmployeeCard, L"사원증", {1.14f, .30f, .68f}, draw, use, canAim};
} // namespace dot::stage1
