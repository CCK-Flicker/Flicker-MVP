#include "Input.h"
#include "Renderer.h"
#include <fstream>
#include <stdexcept>
namespace dot {
class Test {
  public:
    Game g;
    Input input;
    std::ofstream out{"verification.txt"};
    void require(bool ok, const char *name) {
        if (ok)
            return;
        auto p = g.player.p;
        out << "FAIL B" << g.stage << " " << name << " position " << p.x << "," << p.y << "," << p.z
            << " target " << g.target() << " mode " << int(g.mode) << " support " << g.player.support
            << "\n";
        for (auto &o : g.obj)
            out << o.kind << "=" << o.ms << " ";
        out << std::endl;
        throw std::runtime_error(name);
    }
    void tick(int n = 1) {
        for (int i = 0; i < n; i++)
            g.tick(input);
    }
    void press(int key) {
        input.pressed[key] = true;
        tick();
    }
    void aim(int id, V point) {
        g.cam.look(point);
        require(g.target() == id, "ray selection");
    }
    void use(int id, V point) {
        aim(id, point);
        press('E');
    }
    void select(int id, V point, bool src) {
        aim(id, point);
        if (src)
            input.left = true;
        else
            input.right = true;
        tick();
        require((src ? g.tx.past : g.tx.future) == id, "select");
    }
    int total(bool hours = false) {
        int t = 0;
        for (auto &o : g.obj)
            if (o.hours() == hours)
                t += o.ms;
        return t;
    }
    void send(int n) {
        int a = g.tx.past, b = g.tx.future;
        require(g.tx.paired(), "pair required");
        int before = g.obj[a].ms, after = g.obj[b].ms, sum = total(), hours = total(true);
        input.wheel = n - g.tx.unit;
        tick();
        require(g.available() == n * 1000, "transfer limit");
        press('E');
        require(g.tx.active(), "transaction begin");
        input.pressed['R'] = input.pressed['E'] = true;
        input.left = input.right = true;
        input.wheel = 1;
        while (g.tx.active()) {
            require(g.tx.past == a && g.tx.future == b && g.tx.unit == n, "busy guard");
            require(g.obj[a].ms < before && g.obj[b].ms > after &&
                        before - g.obj[a].ms == g.obj[b].ms - after,
                    "simultaneous");
            require(total() == sum && total(true) == hours, "conservation");
            tick();
        }
        require(g.obj[a].ms == before - n * 1000 && g.obj[b].ms == after + n * 1000, "final states");
        require(total() == sum && total(true) == hours, "final total");
    }
    void pair(int a, V p, int b, V q, int amount) {
        select(a, p, true);
        select(b, q, false);
        send(amount);
    }
    void walk(float x, float z, bool jump = false) {
        if (jump)
            input.pressed[VK_SPACE] = true;
        int stage = g.stage;
        input.held['W'] = true;
        int i = 0;
        while (g.mode == Mode::Play && stage == g.stage && i++ < 530) {
            V d = {x - g.player.p.x, 0, z - g.player.p.z};
            if (d.length() < .18f)
                break;
            g.cam.yaw = atan2f(d.x, d.z);
            tick();
        }
        input.held['W'] = false;
        if (g.stage == stage && g.mode == Mode::Play)
            tick(15);
        require(i < 530 && g.mode != Mode::Death, "walking");
    }
    void exit() {
        int s = g.stage;
        require(g.solved(), "solution");
        tick(65);
        walk(0, g.depart + 1.05f);
        if (g.mode == Mode::Research)
            tick(798);
        require(g.stage == s + 1 || (s == 10 && g.mode == Mode::Film), "exit");
        out << "PASS B" << s << std::endl;
    }
    void drop(int idx, float z) {
        walk(.8f, z - 1.55f);
        tick(305);
        walk(4.1f, z - 1.4f);
        tick(21);
        require(g.player.p.y < .1f, "lower floor");
        use(idx, {4.1f, 1, z});
        pair(idx + 1, {2.83f, 1.44f, z + 1.8f}, g.stage == 8 ? 2 : 3, {5.83f, 1.4f, z + 1.8f}, 5);
        require(g.player.p.y > 3.99f && g.button, "history replay");
    }
    Renderer *capture = nullptr;
    void ending(const wchar_t *file) {
        int seconds = total(), hours = total(true);
        for (int frame = 0; frame < 360; ++frame) {
            tick();
            require(g.mode == Mode::Film && !g.tx.active() && total() == seconds && total(true) == hours,
                    "ending conservation");
        }
        if (capture)
            capture->draw(g, file);
    }
    void route() {
        g.load(0);
        tick(5);
        use(0, {-1.14f, 1.32f, 3.42f});
        use(1, {-1.57f, 1.12f, 2.87f});
        tick(108);
        exit();
        V bridge{0, 0, 5}, plant{3, .52f, 3.8f};
        select(1, plant, false);
        press('E');
        require(g.time(Plant) == 0 && !g.tx.active(), "one-sided execution");
        input.left = true;
        tick();
        require(g.tx.past == -1, "same source");
        press('R');
        require(g.tx.future == -1, "cancel");
        select(1, plant, false);
        select(0, bridge, true);
        input.wheel = 7;
        tick();
        require(g.available() == 5000 && g.time(Bridge) == 5000, "clamp / no mutation");
        send(5);
        exit();
        walk(0, 5.05f);
        walk(0, 7.5f, true);
        tick(24);
        pair(0, {0, .8f, 7.89f}, 1, {3.2f, 6.34f, 10.48f}, 6);
        require(fabsf(g.player.p.y - 4) < .01f, "crate carry");
        exit();
        V glass{-3.27f, .26f, 2.58f};
        pair(0, glass, 1, {0, 1.2f, 5}, 5);
        select(0, glass, true);
        walk(0, 8.42f);
        select(2, {0, 0, 9}, false);
        send(3);
        require(g.player.p.z > 16, "belt carry");
        exit();
        pair(0, {0, 0, 4}, 1, {2.46f, 1.14f, 3}, 3);
        walk(0, 7.39f);
        pair(0, {0, 0, 8.4f}, 2, {-2.46f, 1.14f, 8}, 2);
        walk(0, 11.36f);
        pair(0, {0, 0, 12.4f}, 3, {2.46f, 1.14f, 12}, 3);
        exit();
        V bomb{-3.4f, 1.22f, .52f};
        select(0, bridge, true);
        select(1, plant, false);
        select(3, bomb, false);
        require(g.tx.future == 3 && g.time(Bridge) == 7000 && g.time(Plant) == 0,
                "replace before commit");
        press('R');
        require(!g.tx.paired() && g.time(Bomb) == 0, "cancel pair");
        pair(0, bridge, 3, bomb, 3);
        require(g.mode == Mode::Death, "bomb");
        tick(185);
        require(g.time(Bridge) == 7000 && g.time(Bomb) == 0, "reset");
        pair(0, bridge, 1, plant, 3);
        pair(0, bridge, 2, {-3, 1, 4}, 2);
        pair(0, bridge, 3, bomb, 2);
        exit();
        pair(0, {0, 2.33f, 5.5f}, 1, {2.48f, 1, 3.55f}, 5);
        walk(0, 2.94f);
        walk(0, 6.2f, true);
        tick(30);
        walk(0, 9.46f, true);
        tick(30);
        pair(1, {0, 1.92f, 9.82f}, 2, {0, 1.73f, 11.57f}, 1);
        walk(0, 12.05f, true);
        tick(30);
        walk(0, 15, true);
        exit();
        V printer{2.6f, 1, 10};
        pair(0, {-3, .72f, 4}, 3, printer, 4);
        pair(1, {3, .72f, 4}, 3, printer, 5);
        walk(0, 7);
        pair(2, {-3, .72f, 10}, 3, printer, 3);
        walk(-1.18f, 17);
        use(4, {-2.45f, 1, 19});
        for (char c : std::string("1847"))
            press(c);
        press(VK_RETURN);
        walk(0, 17);
        exit();
        drop(0, 6);
        exit();
        pair(0, {0, 0, 4}, 1, {3, 1, 3}, 4);
        pair(0, {0, 0, 4}, 3, {-2.64f, 1, 3}, 2);
        walk(0, 12.04f);
        walk(0, 14.5f, true);
        tick(25);
        pair(2, {0, .8f, 15}, 3, {-2.4f, 5.9f, 17.19f}, 3);
        walk(0, 18.5f);
        drop(4, 21);
        exit();
        tick(867);
        walk(0, 7.7f);
        require(!g.enabled(0) && !g.enabled(7), "locked gate");
        pair(1, {-2.6f, 1, 10}, 2, {2.6f, 1, 10}, 9);
        require(g.result == 1, "ending A");
        ending(L"employee.png");
        press(VK_RETURN);
        press(VK_RETURN);
        tick(867);
        walk(0, 10.75f);
        use(5, {0, 1, 13});
        walk(-1.6f, 12);
        walk(-1.6f, 14);
        pair(3, {-3, 1, 15}, 4, {3, 1, 15}, 9);
        require(g.result == 2, "ending B");
        ending(L"promotion.png");
        press(VK_RETURN);
        press(VK_RETURN);
        tick(867);
        walk(0, 10.75f);
        use(5, {0, 1, 13});
        walk(1.45f, 11.64f);
        walk(1.45f, 16.48f);
        use(6, {2.35f, 1, 18.4f});
        select(7, {0, 1.9f, 21}, true);
        walk(1.44f, 11);
        walk(.1f, 7.84f);
        select(0, {-1.18f, 1.27f, 3.27f}, false);
        send(9);
        walk(1.44f, 11);
        walk(1.44f, 15.58f);
        walk(0, 17);
        exit();
        require(g.result == 3 && g.save.endings == 7, "ending C");
        ending(L"tomorrow.png");
        out << "PASS all pair transfers, 3 endings, death, player rewind, password" << std::endl;
    }
};
int verify(HWND win, bool screenshots) {
    Test test;
    Renderer renderer;
    if (screenshots) {
        renderer.init(win, true);
        auto &g = test.g;
        g.load(0);
        g.mode = Mode::Home;
        renderer.draw(g, L"menu.png");
        for (int i = 0; i <= 10; i++) {
            g.load(i);
            test.tick(i == 10 ? 910 : 7);
            if (i == 1) {
                test.select(0, {0, 0, 5}, true);
                test.select(1, {3, .5f, 3.8f}, false);
                g.cam.yaw = 0;
                g.cam.pitch = -.21f;
            }
            renderer.draw(g, (L"room" + two(i) + L".png").c_str());
        }
        test.capture = &renderer;
    }
    WindowInput io;
    io.window = win;
    io.testing = true;
    io.event(WM_SETFOCUS, 0, 0);
    io.capture(true);
    RECT area{};
    GetClientRect(win, &area);
    auto cursor = [&](int x, int y) {
        io.event(WM_MOUSEMOVE, 0, MAKELPARAM(area.right / 2 + x, area.bottom / 2 + y));
    };
    for (int key : {'W', 'A', 'S', 'D'}) {
        io.event(WM_KEYDOWN, key, 0);
        cursor(4, -2);
        io.motion(6, 3);
        io.motion(5, -4);
        cursor(12, 1);
        io.sampleMouse();
        test.require(io.state.dx == 11 && io.state.dy == -1, "raw and cursor counted twice");
        io.state.flush();
        io.event(WM_KEYDOWN, key, 1L << 30);
        io.motion(0, 0);
        cursor(1, 2);
        cursor(-7, 9);
        io.sampleMouse();
        test.require(io.state.held[key] && !io.state.pressed[key] && io.state.dx == -7 &&
                         io.state.dy == 9, "cursor fallback during key repeat");
        cursor(0, 0);
        io.sampleMouse();
        test.require(io.state.dx == -7 && io.state.dy == 9, "cursor recenter drift");
        io.state.flush();
        io.event(WM_KEYUP, key, 0);
    }
    Game g;
    g.load(0);
    io.event(WM_KEYDOWN, 'W', 0);
    io.motion(95, 44);
    io.sampleMouse();
    for (int i = 0; i < 45; i++)
        g.tick(io.state);
    test.require(g.player.p.z > 2 && g.cam.yaw > -.1f && g.cam.pitch < -.16f, "Win32 input");
    cursor(142, -38);
    io.event(WM_KILLFOCUS, 0, 0);
    test.require(!io.locked && !io.state.held['W'], "focus cleanup");
    io.event(WM_SETFOCUS, 0, 0);
    io.capture(true);
    io.sampleMouse();
    test.require(!io.state.dx && !io.state.dy, "stale motion on resume");
    test.out << "PASS window input and focus loss" << std::endl;
    test.route();
    test.g.load(1);
    test.tick(5);
    test.select(0, {0, 0, 5}, true);
    test.select(1, {3, .52f, 3.8f}, false);
    test.press('E');
    test.tick(32);
    auto t = test.g.time(Bridge);
    test.press(VK_ESCAPE);
    test.tick(45);
    test.require(test.g.time(Bridge) == t && test.total() == 5000, "pause keeps pair intact");
    test.press(VK_RETURN);
    test.tick(92);
    test.require(test.g.solved(), "resume completes pair");
    test.out << "PASS cancel, replacement, pause and resume" << std::endl;
    return 0;
}
} // namespace dot
