#include "Check.h"
#include "../Campaign/Campaign.h"
#include "../Stage1/Room.h"
#include "../Stages/Stage2/Room.h"
#include "../native/Renderer.h"
#include <iostream>

namespace dot::stage2 {
using tests::check;
void verify(Renderer *r) {
    Campaign game(playableStory());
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
    auto capture = [&](const wchar_t *file) {
        if (r)
            game.draw(*r, file);
    };
    auto &first = dynamic_cast<stage1::Room &>(*game.stage);
    first.commit(stage1::CardTagged);
    first.view.look(first.layout.exit.c);
    first.door = stage1::Room::opening;
    capture(L"stage2-before.png");
    first.body.p = first.layout.exit.c;
    first.body.p.y = 0;
    k.held['W'] = true;
    tick();
    check(game.current().id == "stage2" && !game.finished() && !k.held['W'],
          "walk through stage 1 exit");
    auto &m = dynamic_cast<Room &>(*game.stage);
    check(m.intro == Room::fadeTicks, "entry animation");
    key('F');
    tick(20);
    capture(L"stage2-bright.png");
    tick(50);
    capture(L"stage2-title.png");
    tick(79);
    check(!m.intro && !m.transfer, "entry done");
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
    auto exchange = [&](Target a, Target b, bool futureFirst = false) {
        auto before = m.changed;
        if (futureFirst) {
            fire(b, false);
            fire(a, true);
        } else {
            fire(a, true);
            fire(b, false);
        }
        check(m.valid(), "free pair");
        key('F');
        tick(59);
        check(m.changed == before && m.progress(a) == .5f && m.progress(b) == .5f, "both halfway");
        tick(60);
        before[a] = !before[a];
        before[b] = !before[b];
        check(!m.transfer && m.changed == before, "only selected props change");
    };
    auto code = [&]() {
        use(Pad);
        key('4');
        key('7');
        key(VK_NUMPAD2);
        tick(48);
        check(m.access, "access");
    };
    auto toWash = [&]() {
        move(0, 0);
        move(-8.55f, 0);
    };
    auto toThaw = [&]() {
        move(2.5f, 0);
        code();
        move(6.91f, 0);
    };
    auto descend = [&]() {
        move(0, 0);
        use(Panel);
        tick(50);
        check(m.inside, "unlocked lift");
        move(0, 3.84f);
        use(Down);
        tick(120);
        check(game.finished() && !game.capture(), "down");
    };
    fire(Printer, false);
    key('F');
    check(!m.transfer, "one target");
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
    move(6.91f, 0);
    exchange(Hatch, Bucket);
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
    fire(Heater, false);
    fire(Mug, true);
    tick(19);
    m.view.look({10.08f, 1.25f, 2});
    capture(L"stage2-heater.png");
    key('F');
    tick(120);
    use(Heater);
    check(m.key, "key");
    descend();
    key('R');
    check(!game.finished() && !m.access && !m.intro && !m.key, "reset");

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
    check(!m.heating && !m.changed[Battery], "empty pack");
    exchange(Battery, Note, true);
    use(Heater);
    exchange(Mug, Heater);
    use(Heater);
    check(!m.changed[Printer] && !m.tag && m.key, "skip clues");
    descend();
    key('R');
    exchange(Can, Printer, true);
    check(!m.changed[Stain], "independent hint");
    exchange(Printer, Can);
    fire(Stain, true);
    fire(Printer, false);
    key('F');
    tick(20);
    key('R');
    check(!m.transfer && !m.changed[Printer] && !m.changed[Stain], "reset during transfer");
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
