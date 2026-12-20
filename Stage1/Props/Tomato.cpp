#include "../Art.h"
namespace dot::stage1 {
namespace {

void draw(Scene &s, const Room &m) {
    float t = m.progress(S1_Tomato);
    V root = {0, -.28f, .03f};
    s.model(Saucer, root - V{0, .273f, 0}, {.559f, .064f, .559f}, 0x84402e, finish::clay);
    // Bamboo stake with a pair of garden ties, behind the fruit.
    V stake = root + V{.112f, 0, .111f};
    s.rod(stake, stake + V{0, 1.012f, 0}, .017f, 0xb2814a);
    for (float y : {.223f, .471f}) {
        V node = stake + V{0, y, 0};
        s.rod(node, node + V{0, .022f, 0}, .022f, 0x77512e);
    }
    s.tag = m.state <= Pair1Completed ? 2.f : 0;
    s.model(Planter, root - V{0, .127f, 0}, {.521f, .301f, .521f}, 0xbc633e, finish::clay);
    s.rod(root - V{0, .036f, 0}, root + V{0, .007f, 0}, .225f, 0x37231b, 0, finish::earth);
    for (int i = 0; i < 19; i++) {
        float r = .07f + .025f * (i % 6);
        s.ball(root + V{r * cosf(i * 2.4f), .014f, r * sinf(i * 2.4f)}, {.032f, .023f, .03f},
               i % 3 ? 0x785238 : 0xac8251);
    }
    float h = .58f + .33f * t;
    auto stem = [&](float u) { return root + V{.041f * sinf(7 * u), h * u, .036f * u}; };
    for (float y : {.237f, .485f}) {
        V node = stake + V{0, y, 0}, branch = stem(y / h);
        for (float dx : {-.016f, .016f})
            s.rod(node + V{dx, 0, 0}, branch - V{dx, 0, 0}, .006f, 0xe0c497);
    }
    // A slanted wooden plant label, planted in the soil instead of floating on the pot.
    V marker = root + V{-.147f, .049f, -.065f};
    s.add(Cube, marker, {.068f, .013f, 0}, {-.041f, .19f, .01f}, {0, 0, .009f}, 0xdab27e, 0, 1);
    for (int i = 0; i < 3; ++i)
        s.add(Cube, marker + V{-.014f + .003f * i, .066f - .014f * i, -.004f},
              {.042f - .005f * i, .008f, 0}, {0, .004f, 0}, {0, 0, .003f}, 0x55432b);
    for (int i = 0; i < 9; i++)
        s.rod(stem(i / 9.f), stem((i + 1) / 9.f), .021f - i * .0014f, 0x75a544);
    for (int i = 0; i < 8; i++) {
        float sign = i % 2 ? 1.f : -1.f;
        V p = stem(.18f + i * .115f);
        float size = (.31f + .055f * t) * (i > 5 ? .72f : 1);
        V dir{sign * size, .105f + .055f * sinf(i * 3.73f), .176f * cosf(i * 2.f)};
        s.rod(p, p + dir * .69f, .006f, 0x738635);
        for (int j = -2; j <= 2; ++j) {
            float f = j == 0 ? .65f : abs(j) == 1 ? .49f : .29f;
            V leaf = dir * (j ? .365f : .596f) + V{0, -.113f + i * .012f, j * .087f};
            V base = p + dir * f;
            V across = cross(leaf, V{0, 1, -.39f + .31f * sinf(i + j * 2.f)}).unit();
            V up = cross(across, leaf).unit();
            s.add(Leaf, base + leaf * .5f, leaf, up * .108f, across * (j ? .093f : .14f),
                  j ? 0x477333 : 0x628532, 0, finish::foliage);
        }
    }
    if (m.state <= Pair1Completed)
        for (int i = 0; i < 3; i++) {
            V p = root + V{(i - 1) * .167f, h * (i == 1 ? .36f : .58f + i * .038f), -.185f};
            float d = (.112f + .105f * t) * (1.f - .048f * i);
            V joint = p + V{(i - 1) * -.029f, .65f * d, .026f};
            s.rod(stem(.84f), joint, .009f, 0x628430);
            s.rod(joint, p, .01f, 0x7ea237);
            int color = ((98 + int(136 * t)) << 16) | ((145 - int(104 * t)) << 8) | 19;
            s.model(Fruit, p, {d, .97f * d, d}, color, finish::skin);
            for (int k = 0; k < 5; k++) {
                float a = 2 * pi * k / 5;
                V radial{cosf(a), 0, sinf(a)};
                V leaf = (radial * .36f - V{0, .067f, 0}) * d;
                s.add(Leaf, p + V{0, d * .47f, 0} + leaf * .5f, leaf, {0, .027f, 0},
                      {-sinf(a) * .029f, 0, cosf(a) * .029f}, 0x4d6929, 0, finish::foliage);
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
