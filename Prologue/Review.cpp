#include "Map.h"
#include <fstream>
#include <stdexcept>
namespace dot {
void verifyMap(HWND window) {
    Renderer r;
    r.init(window, true);
    loadArt(r);
    std::ofstream log("walk.txt");
    Map g;
    Input in;
    g.load(Place::Service);
    auto check = [&](bool pass, const char *msg) {
        if (pass)
            return;
        log << "FAIL " << msg << " " << int(g.place) << " " << g.player.p.x << " " << g.player.p.z
            << std::endl;
        throw std::runtime_error(msg);
    };
    auto tick = [&](int n = 1) {
        for (int i = 0; i < n; i++)
            g.tick(in);
    };
    auto key = [&](int k) {
        in.pressed[k] = true;
        tick();
    };
    auto shot = [&](const wchar_t *p) {
        g.draw(r, p);
        log << "PASS frame " << int(g.place) << " " << g.elapsed << std::endl;
    };
    auto walk = [&](float x, float z) {
        in.held['W'] = true;
        int n = 0;
        while (n++ < 480) {
            auto d = point(x, z) - g.player.p;
            if (d.length() < .17f)
                break;
            g.cam.yaw = atan2f(d.x, d.z);
            tick();
        }
        in.held['W'] = false;
        tick(10);
        check(n <= 480, "navigation");
    };
    auto send = [&] {
        check(g.ready(), "pair available");
        for (int id : {1, 0}) {
            g.cam.look(g.pair[id].base.c);
            check(g.aim() == id, "sightline");
            if (id)
                in.right = true;
            else
                in.left = true;
            tick();
        }
        check(g.tx.limit(g.pair) == 5000, "time limit");
        g.cam.yaw = g.seat() ? pi : 0;
        if (g.seat())
            shot(L"warning.png");
        key('E');
        check(g.tx.active(), "start");
        while (g.tx.active()) {
            check(g.pair[0].ms + g.pair[1].ms == 5000, "conservation");
            tick();
        }
    };
    tick(60);
    shot(L"dorm.png");
    key(VK_TAB);
    shot(L"map-a.png");
    key(VK_TAB);
    walk(0, 3);
    walk(0, 21.5f);
    walk(-1, 23.6f);
    key('E');
    check(g.tool, "equip");
    walk(4, 25);
    walk(4, 37);
    shot(L"cargo.png");
    send();
    walk(4, 48);
    send();
    walk(4, 67);
    key('E');
    check(g.train(), "board");
    tick(480);
    shot(L"bore.png");
    tick(462);
    shot(L"city.png");
    tick(790);
    check(g.place == Place::Works, "city exit");
    shot(L"works.png");
    key(VK_TAB);
    shot(L"map-b.png");
    key(VK_TAB);
    walk(0, 5);
    send();
    walk(-6, 6);
    walk(-6, 20);
    walk(2, 21);
    walk(2, 24.8f);
    key('E');
    tick(360);
    shot(L"parallel.png");
    tick(680);
    check(g.place == Place::Ward, "ward");
    key(VK_TAB);
    shot(L"map-c.png");
    key(VK_TAB);
    walk(0, 8);
    walk(7, 8);
    walk(7, 17.76f);
    send();
    walk(7, 24);
    g.cam.yaw = .35f;
    shot(L"lab.png");
    walk(7, 27.9f);
    walk(4, 28.6f);
    walk(4, 36);
    shot(L"chamber.png");
    walk(4, 40.36f);
    key('E');
    check(g.terminal, "console");
    key('E');
    tick(60);
    check(g.seat(), "seat");
    send();
    check(g.place == Place::Recall, "recall");
    for (int i = 0; i < 6; i++) {
        tick(i ? 600 : 300);
        shot((L"recall" + num(i) + L".png").c_str());
    }
    tick(550);
    check(g.place == Place::Title, "title");
    shot(L"title.png");
    key(VK_F7);
    check(g.place == Place::Ward && g.player.p.z >= 34 && g.complete, "chair shortcut");
    log << "PASS travel, two rail journeys, five transfers, manual consent, recall, title" << std::endl;
}
} // namespace dot
