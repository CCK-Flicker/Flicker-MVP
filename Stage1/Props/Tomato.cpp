#include "../Art.h"
namespace dot::stage1 {
namespace {

void draw(Scene &s, const Room &m) {
    float t = m.progress(S1_Tomato);
    V root = {0, -.28f, .03f};
    s.rod(root - V{0, .305f, 0}, root - V{0, .274f, 0}, .269f, 0x8b432c);
    s.tag = m.state <= Pair1Completed ? 2.f : 0;
    for (int i = 0; i < 14; i++) {
        V p = root - V{0, .28f - .02f * i, 0};
        s.rod(p, p + V{0, .021f, 0}, .195f + .0045f * i, i == 5 || i == 7 ? 0xffbf75 : 0xd57648);
    }
    s.rod(root - V{0, .059f, 0}, root, .277f, 0xf69960);
    s.rod(root, root + V{0, .014f, 0}, .234f, 0x422c25);
    for (int i = 0; i < 19; i++) {
        float r = .07f + .025f * (i % 6);
        s.ball(root + V{r * cosf(i * 2.4f), .014f, r * sinf(i * 2.4f)}, {.032f, .023f, .03f},
               i % 3 ? 0x785238 : 0xac8251);
    }
    float h = .58f + .33f * t;
    auto stem = [&](float u) { return root + V{.041f * sinf(7 * u), h * u, .036f * u}; };
    for (int i = 0; i < 9; i++)
        s.rod(stem(i / 9.f), stem((i + 1) / 9.f), .021f - i * .0014f, 0x75a544);
    for (int i = 0; i < 8; i++) {
        float sign = i % 2 ? 1.f : -1.f;
        V p = stem(.18f + i * .115f);
        float size = (.31f + .055f * t) * (i > 5 ? .72f : 1);
        V dir{sign * size, .1f + .066f * sinf(i * 3.73f), .15f * cosf(i * 2.f)};
        s.rod(p, p + dir * .73f, .009f, 0x8fc447);
        for (int j : {-1, 0, 1}) {
            V leaf = dir * (j ? .46f : .67f) + V{0, j ? -.08f : -.038f, j * .102f};
            V base = p + dir * (j ? .39f : .58f);
            s.add(Sphere, base + leaf * .5f, leaf, {0, .042f, -.035f}, {0, .056f, .123f},
                  j ? 0x479541 : 0x7abf3d, .075f);
            s.rod(base, base + leaf * .82f + V{0, .018f, -.014f}, .003f, 0xa2cb56);
        }
    }
    if (m.state <= Pair1Completed)
        for (int i = 0; i < 3; i++) {
            V p = root + V{(i - 1) * .167f, h * (i == 1 ? .36f : .61f), -.185f};
            float d = .112f + .105f * t;
            s.rod(stem(.84f), p, .009f, 0x8fc447);
            int color = ((105 + int(144 * t)) << 16) | ((172 - int(122 * t)) << 8) | 29;
            s.ball(p, {d, .91f * d, d}, color, .19f);
            for (int k = 0; k < 5; k++) {
                float a = 2 * pi * k / 5;
                V leaf{cosf(a) * d * .31f, -.11f * d, sinf(a) * d * .31f};
                s.add(Sphere, p + V{0, d * .48f, 0} + leaf * .5f, leaf, {0, .023f, 0},
                      {-sinf(a) * .026f, 0, cosf(a) * .026f}, 0x498235);
            }
        }
    s.tag = 0;
}
void use(Room &m) {
    if (m.state == Pair1Completed)
        m.commit(TomatoConsumed);
}
} // namespace
const Prop props::tomato{S1_Tomato, L"토마토", {.94f, 1.28f, .8f}, draw, use};
} // namespace dot::stage1
