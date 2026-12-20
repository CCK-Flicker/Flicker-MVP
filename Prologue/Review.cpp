#include "../tests/Walk.h"
#include <fstream>
#include <stdexcept>
namespace dot {
void verifyMap(HWND window) {
    Renderer r;
    r.init(window, true);
    loadArt(r);
    std::ofstream log("walk.txt");
    Campaign game(tests::walk(
        {"service", "rail", "works", "parallel", "yard", "ward", "chamber", "recall", "title"}));
    auto &g = game.map;
    Input in;
    auto check = [&](bool pass, const char *msg) {
        if (pass)
            return;
        log << "FAIL " << msg << " " << int(g.place) << " " << g.player.p.x << " " << g.player.p.z
            << std::endl;
        throw std::runtime_error(msg);
    };
    auto tick = [&](int n = 1) {
        for (int i = 0; i < n; i++)
            game.tick(in);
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
    // Exercise look through the same held-key and relative/legacy paths as play.
    WindowInput mouse;
    mouse.window = window;
    mouse.testing = true;
    mouse.event(WM_SETFOCUS, 0, 0);
    mouse.capture(true);
    RECT rect{};
    GetClientRect(window, &rect);
    for (int keyCode : {'W', 'A', 'S', 'D'}) {
        game.load("service");
        V start = g.player.p;
        Camera before = g.cam;
        mouse.event(WM_KEYDOWN, keyCode, 0);
        for (int i = 0; i < 8; i++) {
            if (i % 2)
                mouse.motion(8, -4);
            mouse.event(WM_MOUSEMOVE, 0, MAKELPARAM(rect.right / 2 + 4, rect.bottom / 2 - 2));
            mouse.sampleMouse();
            game.tick(mouse.state);
        }
        check((g.player.p - start).length() > .15f && fabsf(g.cam.yaw - before.yaw - .096f) < .0001f &&
                  fabsf(g.cam.pitch - before.pitch - .048f) < .0001f,
              "movement and look");
        mouse.event(WM_KEYUP, keyCode, 0);
    }
    game.load("service");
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
    walk(4, 65);
    key('E');
    tick(53);
    check(g.boarding > 0 && !g.train(), "sliding doors");
    float entry = g.boarding;
    key(VK_ESCAPE);
    tick(30);
    check(g.boarding == entry, "boarding paused");
    key(VK_ESCAPE);
    shot(L"boarding.png");
    tick(85);
    check(g.train(), "board");
    tick(480);
    shot(L"bore.png");
    tick(462);
    shot(L"city.png");
    tick(666);
    shot(L"arrival.png");
    tick(124);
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
    tick(139);
    tick(360);
    shot(L"parallel.png");
    tick(680);
    check(g.inYard(), "yard");
    shot(L"yard.png");
    key(VK_TAB);
    shot(L"map-yard.png");
    key(VK_TAB);
    auto allocate = [&](int from, int to, int seconds) {
        for (int id : {from, to}) {
            g.cam.look(g.pair[id].base.c);
            check(g.aim() == id, "yard sightline");
            in.left = id == from;
            in.right = id == to;
            tick();
        }
        in.wheel = seconds - g.tx.unit;
        tick();
        key('E');
        check(g.tx.active(), "yard transfer");
        while (g.tx.active()) {
            tick();
            check(g.pair[0].ms + g.pair[1].ms + g.pair[2].ms == 5000, "yard conservation");
        }
    };
    walk(-1, 8);
    walk(-7, 10);
    g.cam.look({-9, 1.8f, 18});
    shot(L"hoist.png");
    allocate(0, 1, 5);
    check(!g.complete, "overload");
    allocate(1, 0, 3);
    walk(-1, 8);
    g.cam.look(g.pair[0].base.c);
    in.left = true;
    tick();
    walk(4, 10);
    walk(5, 18);
    g.cam.look(g.pair[2].base.c);
    in.right = true;
    tick();
    check(g.tx.limit(g.pair) == 3000, "keep selection while moving");
    key('E');
    tick(95);
    check(g.complete, "yard interlock");
    tick(120);
    walk(4, 24);
    g.cam.look({4, 3, 30});
    shot(L"yard-open.png");
    in.held['W'] = true;
    tick(231);
    in.held['W'] = false;
    tick(25);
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
    key(VK_F8);
    check(g.inYard() && !g.complete && g.pair[0].ms == 5000, "yard shortcut");
    key(VK_F5);
    key(VK_SPACE);
    key(VK_SPACE);
    tick(62);
    check(g.inYard(), "skip to yard");
    walk(4, 5);
    walk(4, 18);
    walk(4, 26);
    g.cam.yaw = 0;
    in.held['W'] = true;
    tick(170);
    in.held['W'] = false;
    check(g.inYard() && g.player.p.z > 28 && g.player.p.z < 29, "closed gate blocks walking");
    key('F');
    check(g.inYard() && !g.complete && !g.tx.paired() && g.player.p.z == 1, "yard reset");
    log << "PASS travel, two rail journeys, yard allocation and reversal, manual consent, recall, title"
        << std::endl;
}
} // namespace dot
