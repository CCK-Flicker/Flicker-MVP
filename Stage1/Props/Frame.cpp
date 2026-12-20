#include "../Art.h"
#include <initializer_list>

namespace dot::stage1 {
namespace {
// Hand-letter the clue directly on the paper. Local strokes stay attached at oblique angles.
void message(Scene &s, float reveal) {
    struct Point { float x, y; };
    float x = -.391f, y = .112f;
    int stroke = 0;
    auto ink = [&](Point q) { return V{x + .0134f * q.x, y - .017f * q.y, .0195f}; };
    auto brush = [&](std::initializer_list<Point> points) {
        V p = ink(*points.begin());
        for (auto it = points.begin() + 1; it != points.end(); ++it) {
            V end = ink(*it);
            for (int i = 1; i <= 4; ++i) {
                V q = mix(ink(*(it - 1)), end, .25f * i);
                float w = .0064f + .0017f * sinf(++stroke * 1.83f);
                q.x += .0016f * sinf(stroke * .82f);
                if (q.x < reveal) {
                    s.rod(p, q, w, 0x821811);
                    s.ball(q, {2 * w, 2 * w, .003f}, 0x821811);
                    s.rod(p - V{.002f, 0, .004f}, q - V{.002f, 0, .004f}, .0022f, 0x5c100c);
                }
                p = q;
            }
        }
    };
    auto drip = [&](Point p, float length) {
        V a = ink(p);
        if (a.x >= reveal)
            return;
        V b = a - V{.001f, length, 0};
        s.rod(a, b, .0023f, 0x982019);
        s.ball(b, {.008f, .014f, .005f}, 0x711410);
    };
    // 책
    brush({{2,0},{2.4f,1}});
    brush({{0,1.8f},{4.8f,1.5f}});
    brush({{2.8f,1.9f},{2,3.9f},{0,5.4f}});
    brush({{2.5f,3},{4.7f,5.1f}});
    brush({{6,0},{5.8f,6}});
    brush({{6,3},{8.5f,2.7f}});
    brush({{8.7f,-.4f},{8.6f,6.1f}});
    brush({{1.6f,7.1f},{8.5f,6.8f},{8,10.5f}});
    drip({8,10.5f}, .055f);
    // 상
    x += .149f;
    y -= .008f;
    brush({{3,0},{2.2f,2.7f},{-.2f,5.2f}});
    brush({{2.9f,1.6f},{5.5f,4.7f}});
    brush({{7,-.4f},{6.7f,5.6f}});
    brush({{7,2.2f},{9.7f,2}});
    brush({{4.5f,6},{2.2f,6.6f},{1.7f,8.5f},{3.1f,9.7f},{6,9.9f},{7.5f,8.5f},
           {7,6.6f},{4.3f,6.1f}});
    drip({3.1f,9.7f}, .024f);
    // 을
    x += .152f;
    y += .013f;
    brush({{4,0},{2.1f,.6f},{1.9f,2},{3.7f,3.1f},{6.7f,2.7f},{7.2f,1},{5.9f,0},{4,0}});
    brush({{-.1f,4.3f},{4.1f,4.2f},{9.4f,4}});
    brush({{1,5.9f},{7.8f,5.7f},{7.5f,7.6f},{1.7f,7.9f},{1.9f,10},{8.7f,9.8f}});
    drip({1.9f,10}, .081f);
    // 열
    x += .181f;
    y -= .014f;
    brush({{2.4f,0},{.6f,1},{.2f,3},{1.6f,4.4f},{3.8f,4},{4.7f,2.3f},{4,.5f},{2.3f,0}});
    brush({{5.8f,1},{8.4f,.9f}});
    brush({{5.7f,3.5f},{8.1f,3.1f}});
    brush({{8.6f,-.7f},{8,4.7f}});
    brush({{1.3f,5.9f},{8.3f,5.6f},{8,7.5f},{1.7f,7.9f},{1.8f,10},{8.6f,9.6f}});
    // 어..
    x += .146f;
    y += .012f;
    brush({{2.4f,1.2f},{.5f,2},{0,5.3f},{.8f,7.2f},{2.8f,7.8f},{4.3f,6.4f},{4.8f,3.6f},
           {4.1f,1.9f},{2.2f,1.2f}});
    brush({{5,4.6f},{8.5f,4.2f}});
    brush({{8.8f,-.2f},{8.4f,5},{8.1f,10.3f}});
    drip({8.1f,10.3f}, .048f);
    for (float u : {10.4f, 12.4f})
        if (ink({u, 9.4f}).x < reveal)
            s.ball(ink({u, 9.4f}), {.016f, .019f, .005f}, 0x81100d);
}
void draw(Scene &s, const Room &m) {
    float t = m.progress(S1_Frame);
    s.box({0, 0, .149f}, {.81f, .54f, .161f}, dark);
    s.box({0, 0, .1f}, {.99f, .726f, .095f}, 0x59301f, 0, 1);
    s.box({0, 0, .049f}, {.93f, .661f, .02f}, brass);
    s.box({0, 0, .031f}, {.897f, .626f, .022f}, 0xe8d5b2);
    // Mitred brass corner guards and recessed fasteners.
    for (float x : {-1.f, 1.f})
        for (float y : {-1.f, 1.f}) {
            V c{.466f * x, .337f * y, .024f};
            s.box(c - V{.041f * x, 0, 0}, {.132f, .042f, .037f}, brass, 0, finish::brass);
            s.box(c - V{0, .063f * y, 0}, {.047f, .084f, .037f}, brass, 0, finish::brass);
            bolt(s, c - V{0, 0, .018f});
        }
    if (t > .14f)
        message(s, -.44f + .90f * ease((t - .14f) / .86f));
    if (t < 1) {
        V p = {-.07f, .06f, -.008f};
        for (int i = 0; i < 10; ++i) {
            float a = i * pi / 5 + .15f * cosf(i * 5.f);
            V v{cosf(a) * .36f, sinf(a) * .244f, 0};
            V mid = p + (v * (.52f + .2f * sinf(i * 2.f)) + V{.018f, -.027f, 0}) * (1 - t);
            V end = p + v * (1 - t);
            s.rod(p, mid, .005f, dark);
            s.rod(mid, end, .003f, dark);
            s.rod(mid, mid + V{v.x - v.y, v.x + v.y, 0} * (.182f * (1 - t)), .002f, trim);
            s.rod(mid + V{.004f, .003f, 0}, end, .002f, ivory, .35f);
        }
    }
}
void use(Room &m) {
    if (m.state >= Pair2Completed)
        m.inspecting = true;
}
} // namespace
const Prop props::frame{S1_Frame, L"액자", {1.02f, .82f, .32f}, draw, use};
} // namespace dot::stage1
