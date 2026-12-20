#include "Check.h"
#include "../Campaign/Campaign.h"
#include "../Stage1/Room.h"
#include "../Stages/Stage2/Room.h"
#include "../native/Renderer.h"
#include <iostream>

namespace dot::stage2 {
using tests::check;
void verify(Renderer *r) {
    Campaign game;
    game.load("stage2");
    check(dynamic_cast<Room &>(*game.stage).intro == 0, "direct start");
    game.load("stage1");
    Input k;
    auto tick = [&](int n = 1) {
        while (n--)
            game.tick(k);
    };
    auto key = [&](int code) {
        k.pressed[code] = true;
        tick();
    };
    auto holdTransfer = [&](int frames) {
        k.pressed['F'] = true;
        k.held['F'] = true;
        tick(frames);
        k.held['F'] = false;
    };
    auto capture = [&](const wchar_t *file) {
        if (r)
            game.draw(*r, file);
    };
    // Start at the Stage 1 door. Allow time for CLEAR and the fade to black.
    auto &first = dynamic_cast<stage1::Room &>(*game.stage);
    first.wakeTicks = stage1::Room::rise + 240;
    first.age[stage1::S1_Wire] = 0;
    first.eaten = true;
    first.commit(stage1::CardTagged);
    const V exit = first.layout.exit.c;
    first.body.p = exit - V{1.93f, 0, 0};
    first.view.eye = first.body.p + V{0, 1.62f, 0};
    first.view.look(exit + V{0, 1.52f, 0});
    first.door = stage1::Room::opening - 1;
    tick();
    k.held['W'] = true;
    for (int i = 0; i < 100 + stage1::Room::exitTicks && game.current().id == "stage1"; ++i) {
        if (r && i % 8 == 0)
            game.draw(*r);
        tick();
    }
    check(game.current().id == "stage2" && !game.finished() && !k.held['W'],
          "walk through stage 1 exit");
    auto &m = dynamic_cast<Room &>(*game.stage);
    check(m.intro == Room::fadeTicks, "entry animation");
    check(!k.held['F'] && !k.left && !k.right, "old input cleared");
    capture(L"stage2-before.png");
    holdTransfer(21);
    capture(L"stage2-bright.png");
    tick(50);
    capture(L"stage2-title.png");
    tick(79);
    check(!m.intro && !m.flowing, "entry done");
    auto face = [&](Target t) {
        m.view.look(m.box(t).c);
        if (m.aim(12) != t)
            throw std::runtime_error("aim " + std::to_string(t) + " hit " + std::to_string(m.aim(12)));
    };
    auto move = [&](float x, float z) {
        V goal{x, 0, z};
        for (int i = 0; i < 650; ++i) {
            V d = goal - m.body.p;
            if (d.length() < .086f)
                break;
            m.view.look(m.view.eye + d);
            k.held['W'] = true;
            tick();
        }
        k.held['W'] = false;
        tick(12);
        check((goal - m.body.p).length() < .18f, "walk to station");
    };
    auto use = [&](Target t) {
        face(t);
        check(m.aim() == t, "use distance");
        key('E');
    };
    auto fire = [&](Target t, bool rewind) {
        face(t);
        k.left = rewind;
        k.right = !rewind;
        tick();
    };
    auto exchange = [&](Target from, Target to, bool futureFirst = false) {
        auto expected = m.age;
        if (futureFirst) {
            fire(to, false);
            fire(from, true);
        } else {
            fire(from, true);
            fire(to, false);
        }
        check(m.valid(), "free pair");
        const int amount = std::min(expected[from], Room::duration - expected[to]);
        holdTransfer(amount);
        expected[from] -= amount;
        expected[to] += amount;
        check(m.age == expected && m.past == None && m.future == None, "only selected props change");
    };
    auto code = [&]() {
        use(Pad);
        key('4');
        key('7');
        key(VK_NUMPAD2);
        tick(48);
        check(m.access, "access");
    };
    auto dropPositions = [&](int color) {
        Scene scene;
        m.compose(scene);
        auto component = [color](int shift) {
            return static_cast<float>((color >> shift) & 255) / 255.f;
        };
        std::vector<std::array<float, 3>> positions;
        for (const auto &sphere : scene.data[Opaque][Sphere]) {
            if (sphere.color.x == component(16) && sphere.color.y == component(8) &&
                sphere.color.z == component(0))
                positions.push_back({sphere.pos.x, sphere.pos.y, sphere.pos.z});
        }
        return positions;
    };
    auto toWash = [&]() {
        move(0, 0);
        move(-8.55f, 0);
    };
    auto toThaw = [&]() {
        move(2.5f, 0);
        m.view.look({8.12f, 2.17f, 2.33f});
        capture(L"stage2-window.png");
        code();
        move(6.91f, 0);
    };
    auto startDescent = [&]() {
        move(0, 0);
        use(Panel);
        tick(50);
        check(m.liftUnlocked, "unlocked lift");
        move(0, 3.84f);
        use(Down);
        check(m.descent > 0 && !game.finished(), "start descent from inside the lift");
    };
    key(VK_TAB);
    check(!game.capture(), "Help cursor");
    k.x = 89;
    k.y = 48;
    k.left = true;
    tick();
    check(m.help.open, "Help click");
    key(VK_ESCAPE);
    check(!m.help.open && game.capture(), "Help exit");

    exchange(Can, Printer, true);
    check(!m.ready(Stain), "independent hint");
    exchange(Printer, Can);
    fire(Stain, true);
    fire(Printer, false);
    holdTransfer(41);
    const auto held = m.age;
    check(held[Stain] == Room::duration - 41 && held[Printer] == 41, "same amount each way");
    tick(30);
    check(m.age == held && !m.flowing, "release pauses both");
    move(-3.45f, .65f);
    fire(Glass, false);
    holdTransfer(37);
    auto switched = held;
    switched[Stain] -= 37;
    switched[Glass] += 37;
    check(m.age == switched, "new partner preserves previous transfer");
    key(VK_ESCAPE);
    check(m.age == switched && !m.valid(), "cancel keeps current state");
    exchange(Glass, Stain, true);
    check(m.age == held, "reverse the last transfer");
    fire(Stain, true);
    fire(Printer, false);
    holdTransfer(20);
    key('R');
    check(m.age == Room{}.age && !m.flowing && !m.valid(), "reset during transfer");

    fire(Printer, false);
    holdTransfer(5);
    check(m.age[Printer] == 0, "one target");
    fire(Printer, true);
    check(!m.valid() && m.future == None, "same target");
    key(VK_ESCAPE);
    check(m.past == None, "cancel");
    exchange(Stain, Printer, true);
    move(-1.5f, 0);
    use(Printer);
    check(m.page == Page::Guide, "guide");
    capture(L"stage2-guide.png");
    key(VK_ESCAPE);
    toWash();
    m.view.look({-8, 1.28f, 2});
    capture(L"stage2-wash.png");
    move(-9.74f, 0);
    face(Hook);
    capture(L"stage2-hook.png");
    exchange(Hook, Sink);
    use(Hook);
    use(Sink);
    use(Locker);
    tick(36);
    move(-6.36f, 0);
    exchange(Battery, Filter, true);
    m.view.look({-6.5f, 1.36f, 2});
    capture(L"stage2-filter.png");
    use(Sample);
    check(m.page == Page::Test, "decoy");
    key(VK_ESCAPE);
    use(Number);
    check(m.tag, "tag");
    key(VK_ESCAPE);
    use(Battery);
    toThaw();
    move(6.92f, -1.05f);
    m.view.look({6.89f, 1.39f, 2});
    capture(L"stage2-thaw.png");
    constexpr int tankWater = 0x83daee;
    const auto tankDrops = dropPositions(tankWater);
    check(!tankDrops.empty(), "visible tank droplets");
    tick(27);
    check(dropPositions(tankWater) == tankDrops, "tank droplets remain suspended");
    capture(L"stage2-thaw-still.png");
    move(6.91f, 0);
    fire(Hatch, true);
    fire(Bucket, false);
    check(m.valid(), "hatch and tank exchange");
    holdTransfer(Room::duration / 2);
    check(dropPositions(tankWater) == tankDrops, "tank droplets stay still during transfer");
    holdTransfer(Room::duration / 2);
    check(m.ready(Hatch) && m.ready(Bucket) && dropPositions(tankWater).empty(), "tank fully drained");
    m.view.look({8.08f, 1.02f, 2});
    capture(L"stage2-lowered.png");
    use(Hatch);
    tick(33);
    use(Hatch);
    move(10, 0);
    use(Heater);
    use(Heater);
    use(Heater);
    check(m.heating, "powered heater");
    face(Heater);
    capture(L"stage2-glow.png");
    constexpr int meltWater = 0xabe3ff;
    const auto heaterDrops = dropPositions(meltWater);
    check(!heaterDrops.empty(), "visible heater droplets");
    tick(27);
    check(dropPositions(meltWater) == heaterDrops, "heater droplets remain suspended");
    capture(L"stage2-glow-still.png");
    fire(Heater, false);
    fire(Mug, true);
    tick(19);
    m.view.look({10.08f, 1.25f, 2});
    capture(L"stage2-heater.png");
    check(m.valid(), "heater exchange");
    holdTransfer(Room::duration / 2);
    check(dropPositions(meltWater) == heaterDrops, "heater droplets stay still while ice melts");
    capture(L"stage2-heater-melting.png");
    holdTransfer(Room::duration / 2);
    check(m.ready(Heater) && dropPositions(meltWater).empty(), "melt complete");
    use(Heater);
    check(m.key, "key");
    startDescent();
    tick(58);
    check(game.current().id == "stage2" && !game.finished(), "lift is still descending");
    key('R');
    check(!m.descent && !m.access && !m.intro && !m.key, "reset in the lift");

    // Enter the thaw room first. Open the window and drain the bucket separately.
    toThaw();
    exchange(Hatch, Frost, true);
    use(Hatch);
    tick(33);
    use(Hatch);
    check(m.block == PlaceOf::Origin, "still too high");
    move(10, 0);
    exchange(Note, Bucket);
    move(7.4f, 0);
    use(Hatch);
    move(10, 0);
    use(Heater);
    check(m.block == PlaceOf::Installed && !m.heating, "ice before power");
    move(-8.5f, 0);
    exchange(Beaker, Filter);
    move(-10.12f, 0);
    exchange(Hook, Bottle, true);
    use(Hook);
    use(Sink);
    check(!m.smallKey, "water too low");
    exchange(Bottle, Sink);
    use(Sink);
    move(-7.45f, 0);
    use(Locker);
    tick(36);
    use(Battery);
    move(10, 0);
    use(Heater);
    use(Heater);
    check(!m.heating && !m.ready(Battery), "empty pack");
    exchange(Battery, Note, true);
    use(Heater);
    exchange(Mug, Heater);
    use(Heater);
    check(!m.ready(Printer) && !m.tag && m.key, "skip clues");
    startDescent();
    tick(108);
    check(game.current().id == "stage2" && !game.finished(), "stay in the lift until the blackout");
    capture(L"stage2-elevator-black.png");
    k.held['W'] = true;
    for (int i = 0; i < 20 && game.current().id == "stage2"; ++i)
        tick();
    const auto &dorm = game.map;
    check(game.current().id == "service" && !game.stage && !game.finished() && dorm.place == Place::Service,
          "stage 2 leads into the prologue");
    check(!dorm.rooms.empty() && Str(dorm.rooms.front().name) == L"숙소 037" &&
              !dorm.tool && !dorm.paused && !k.held['W'] && dorm.dormWakeRemaining == Map::dormWakeSeconds,
          "fresh dorm spawn with the wake animation and no carried input");
    capture(L"stage2-dorm-black.png");
    const V pillow = dorm.player.p;
    k.held['W'] = true;
    tick(40);
    k.held['W'] = false;
    check((dorm.player.p - pillow).length() == 0 && dorm.dormWakeRemaining > 0, "wake starts in bed");
    capture(L"stage2-dorm-waking.png");
    tick(46);
    check(dorm.dormWakeRemaining == 0 && game.capture(), "dorm wakes into live play");
    capture(L"stage2-dorm-awake.png");
    k.held['W'] = true;
    tick(24);
    check(dorm.player.p.z > pillow.z + .25f && !game.finished(), "walk in the dorm after waking");
}
} // namespace dot::stage2
int main(int argc, char **) {
    try {
        if (argc > 1) {
            CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
            HWND w = CreateWindowW(L"STATIC", L"stage2", WS_POPUP, 0, 0, 1280, 720, nullptr, nullptr,
                                   GetModuleHandle(nullptr), nullptr);
            dot::Renderer r;
            r.init(w, true);
            dot::stage2::verify(&r);
            DestroyWindow(w);
        } else
            dot::stage2::verify(nullptr);
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
