#include "Room.h"
#include "../../native/Renderer.h"
namespace dot::checkpoint {
void Room::tick(Input &input) {
    if (input.pressed[VK_ESCAPE])
        paused = !paused;
    else if (!paused && !done) {
        elapsed += step;
        done = input.pressed['E'];
    }
    input.flush();
}
void Room::draw(Renderer &r, const wchar_t *file) const {
    auto &scene = r.scene;
    scene.clear();
    Camera camera;
    camera.eye = {0, 1.6f, 0};
    scene.box({0, 1.6f, 3}, {8, 6, .2f}, 0x182326);
    for (int i = -6; i <= 6; ++i) {
        float x = i * .43f;
        scene.box({x, 1.6f, 2.86f}, {.4f, 5, .06f}, 0x344247);
        scene.box({x, 2.12f, 2.8f}, {.38f, .03f, .025f}, 0x81fae3, .5f + .35f * cosf(i - 4 * elapsed));
    }
    r.renderScene(
        camera, {0, 1.6f, 3}, 0, elapsed,
        [&] {
            r.panel(390, 290, 500, 140, 6, 0x08171d, .93f);
            r.text(640, 315, 28, paused ? L"일시 정지" : L"중간 검문소", 0xf5f4e9, true, true);
            r.text(640, 375, 18, paused ? L"Esc   계속하기" : L"E   통과하기", 0x81fae3, true, true);
        },
        file);
}
} // namespace dot::checkpoint
