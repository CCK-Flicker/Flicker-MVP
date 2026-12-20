#include "../Campaign/Campaign.h"
#include "../Campaign/Opening.h"
#include "Room.h"
#include <stdexcept>
namespace dot::stage1 {
void verify(HWND window, bool shots) {
    Renderer renderer;
    if (shots) {
        renderer.init(window, true);
        loadArt(renderer);
    }
    Campaign game;
    Input in;
    int completions = 0;
    auto require = [](bool ok, const char *what) {
        if (!ok)
            throw std::runtime_error(what);
    };
    require(game.current().id == "menu" && !game.capture(), "reactor menu");
    if (shots) {
        game.draw(renderer, L"reactor-menu.png");
        in.pressed[VK_DOWN] = in.pressed[VK_RETURN] = true;
        game.tick(in);
        game.draw(renderer, L"settings.png");
        in.pressed[VK_DOWN] = in.pressed[VK_RIGHT] = true;
        game.tick(in);
        game.draw(renderer, L"settings-sensitivity.png");
        in.pressed[VK_LEFT] = true;
        game.tick(in);
        in.pressed[VK_ESCAPE] = true;
        game.tick(in);
        in.pressed[VK_UP] = true;
        game.tick(in);
        for (int i = 0; i < 450; ++i)
            game.tick(in);
        game.draw(renderer, L"reactor-near.png");
    }
    in.pressed[VK_RETURN] = true;
    game.tick(in);
    require(game.current().id == "tutorial" && game.capture(), "menu -> bridge");
    auto &training = dynamic_cast<Opening &>(*game.stage).game;
    auto advance = [&](int ticks) {
        for (int i = 0; i < ticks; ++i)
            game.tick(in);
    };
    advance(10);
    if (shots)
        game.draw(renderer, L"tutorial-start.png");
    training.cam.look({0, 0, 5});
    in.left = true;
    game.tick(in);
    require(training.shot.rewind && training.shot.ticks && training.tx.past >= 0, "bridge beam");
    if (shots)
        game.draw(renderer, L"tutorial-beam.png");
    in.pressed[VK_ESCAPE] = true;
    game.tick(in);
    require(!game.paused() && training.tx.past < 0 && !training.shot.ticks, "cancel bridge");
    in.left = true;
    game.tick(in);
    training.cam.look({3, 1.48f, 3.8f});
    in.right = true;
    game.tick(in);
    require(training.available() == 5000, "bridge -> sapling");
    training.cam.yaw = 0;
    training.cam.pitch = -.15f;
    in.pressed['F'] = in.held['F'] = true;
    advance(23);
    in.held['F'] = false;
    int left = training.time(Bridge);
    advance(100);
    require(left > 0 && left < 5000 && training.time(Bridge) == left, "tutorial release");
    in.pressed['F'] = in.held['F'] = true;
    advance(100);
    in.held['F'] = false;
    require(training.solved() && training.time(Bridge) == 0 && training.time(Plant) == 5000,
            "restored bridge and grown tree");
    if (shots)
        game.draw(renderer, L"tutorial-restored.png");
    in.held['W'] = true;
    for (int i = 0; i < 400 && game.current().id == "tutorial"; ++i)
        game.tick(in);
    require(game.current().id == "stage1" && game.capture() && !in.held['W'], "crossing -> stage 1");
    Room &m = dynamic_cast<Room &>(*game.stage);
    auto frame = [&](int count = 1) {
        while (count--) {
            auto state = m.state;
            game.tick(in);
            require(game.stage.get() == &m, "unexpected node during room walk");
            if (state != m.state && m.state == Stage1Completed)
                ++completions;
        }
    };
    auto shot = [&](const wchar_t *name) {
        if (shots)
            game.draw(renderer, name);
    };
    auto key = [&](int k) {
        in.pressed[k] = true;
        frame();
    };
    auto face = [&](V p) {
        Camera goal = m.view;
        goal.look(p);
        in.dx = int(roundf((goal.yaw - m.view.yaw) / .002f));
        in.dy = int(roundf((m.view.pitch - goal.pitch) / .002f));
        frame();
    };
    auto aim = [&](Target t) {
        face(m.layout.item(t).center);
        require(m.aim() == t, "target out of reach");
    };
    auto pick = [&](Target t, bool past) {
        aim(t);
        in.left = past;
        in.right = !past;
        frame();
    };
    auto execute = [&](Event result) {
        require(m.valid(), "pair invalid");
        Target a = m.past, b = m.future;
        in.held['F'] = true;
        key('F');
        frame(59);
        require(m.progress(a) == .5f && m.progress(b) == .5f && m.valid(), "concurrent animation");
        if (result == PowerRestored)
            shot(L"stage1-transfer.png");
        in.held['F'] = false;
        frame(90);
        require(!m.flowing && m.progress(a) == .5f && m.progress(b) == .5f, "continued after release");
        in.held['F'] = true;
        frame(60);
        in.held['F'] = false;
        require(m.state == result && m.progress(a) == 1 && m.progress(b) == 1 && !m.flowing, "commit");
    };
    auto walk = [&](int keyCode, int ticks) {
        in.held[keyCode] = true;
        frame(ticks);
        in.held[keyCode] = false;
        frame(10);
    };
    frame(40);
    shot(L"stage1-waking.png");
    frame(64);
    shot(L"stage1-rising.png");
    frame(Room::rise - 104);
    require(m.awake() && m.dialogue(), "missing waking line");
    shot(L"stage1-start.png");
    key(VK_TAB);
    require(!game.capture(), "release pointer for Help");
    in.x = 83;
    in.y = 45;
    in.left = true;
    frame();
    require(m.help.open && !m.shot.ticks && m.past == None, "help click leaked to time gun");
    shot(L"stage1-help.png");
    key(VK_ESCAPE);
    require(game.capture() && !m.help.open && !m.paused, "close help");
    auto restart = [&] {
        key('R');
        require(!m.awake(), "restart should replay rise");
        key(VK_SPACE);
        require(m.awake(), "skip rise");
    };
    // Feed both input paths through diagonal movement, then keep looking
    // after collision stops forward movement.
    WindowInput mouse;
    mouse.testing = true;
    mouse.window = window;
    mouse.event(WM_SETFOCUS, 0, 0);
    mouse.capture(true);
    mouse.event(WM_KEYDOWN, 'W', 0);
    mouse.event(WM_KEYDOWN, 'D', 0);
    auto turn = [&](bool relative) {
        RECT area{};
        GetClientRect(window, &area);
        mouse.event(WM_MOUSEMOVE, 0, MAKELPARAM(area.right / 2 + 4, area.bottom / 2 - 2));
        if (relative)
            mouse.motion(4, -2);
        mouse.sampleMouse();
        auto prev = m.view;
        m.tick(mouse.state);
        require(fabsf(m.view.yaw - prev.yaw - .008f) < .0001f &&
                    fabsf(m.view.pitch - prev.pitch - .004f) < .0001f,
                "look while walking");
    };
    V start = m.body.p;
    for (int i = 0; i < 8; i++)
        turn(i % 2 == 0);
    require(m.body.p.x > start.x && m.body.p.z > start.z, "diagonal movement");
    mouse.event(WM_KEYUP, 'D', 0);
    for (int i = 0; i < 55; i++)
        m.tick(mouse.state);
    float stopped = m.body.p.z;
    turn(false);
    require(stopped > 1 && m.body.p.z == stopped, "look at workbench collision");
    restart();
    face(m.layout.item(S1_Wire).center);
    walk('W', 42);
    face(m.layout.item(S1_Wire).point({0, -.14f, -.16f}));
    shot(L"stage1-wire-close.png");
    restart();
    pick(S1_Wire, true);
    shot(L"stage1-blue.png");
    frame(BeamShot::duration);
    require(!m.shot.ticks && m.past == S1_Wire, "selection outlasts beam");
    shot(L"stage1-marked.png");
    key('F');
    require(!m.flowing, "single target");
    pick(S1_Wire, false);
    require(m.past == None, "same target");
    shot(L"stage1-orange.png");
    pick(S1_Tomato, true);
    key('F');
    require(!m.flowing, "wrong way");
    key(VK_ESCAPE);
    require(m.past == None && m.future == None, "cancel");
    pick(S1_Tomato, false);
    pick(S1_Wire, true);
    in.held['F'] = true;
    key('F');
    frame(50);
    in.held['F'] = false;
    restart();
    require(!m.flowing && !m.valid() && m.progress(S1_Wire) == 0, "reset during transfer");
    pick(S1_Wire, true);
    pick(S1_Tomato, false);
    shot(L"stage1-tomato.png");
    execute(PowerRestored);
    frame(36);
    aim(S1_Clock);
    shot(L"stage1-clock.png");
    aim(S1_Tomato);
    shot(L"stage1-light.png");
    key('E');
    key('E');
    require(m.state == TomatoConsumed, "eat");
    pick(S1_Frame, true);
    shot(L"stage1-frame.png");
    face(m.view.eye + V{1, 0, 0});
    walk('W', 26);
    aim(S1_DrawerBattery);
    shot(L"stage1-desk.png");
    key('E');
    require(m.drawer == 0, "locked");
    require(m.past == S1_Frame, "selection lost crossing the room");
    pick(S1_DrawerBattery, false);
    execute(BatteryDrained);
    aim(S1_Frame);
    key('E');
    require(m.inspecting, "observe");
    shot(L"stage1-message.png");
    key(VK_ESCAPE);
    face(m.view.eye + V{1, 0, 0});
    walk('W', 27);
    aim(S1_DrawerBattery);
    key('E');
    frame(30);
    require(m.state == DrawerOpened, "drawer");
    aim(S1_EmployeeCard);
    key('E');
    require(m.state == DrawerOpened, "broken card");
    shot(L"stage1-card.png");
    pick(S1_EmployeeCard, true);
    face(m.view.eye + V{1, 0, 0});
    walk('W', 27);
    aim(S1_DoorIce);
    key('E');
    require(m.state == DrawerOpened, "frozen");
    pick(S1_DoorIce, false);
    shot(L"stage1-ice.png");
    execute(IceMelted);
    key('E');
    require(m.state == IceMelted && !m.door, "missing card");
    aim(S1_EmployeeCard);
    frame(140); // Let the reader's previous status clear before photographing the repaired card.
    shot(L"stage1-restored.png");
    key('E');
    key('E');
    require(m.state == CardCollected, "collect");
    face(m.view.eye + V{1, 0, 0});
    walk('W', 48);
    require(m.body.p.x <= 3.7f && m.state == CardCollected, "closed door collision");
    face(m.view.eye - V{1, 0, 0});
    walk('W', 26);
    aim(S1_DoorIce);
    key('E');
    key('E');
    frame(63);
    require(m.state == CardTagged && !completions, "tag alone");
    face(m.view.eye + V{1, 0, 0});
    shot(L"stage1-door.png");
    in.held['W'] = true;
    for (int i = 0; i < 90 && !completions; ++i)
        frame();
    require(completions == 1 && !game.finished(), "exit crossing");
    frame(Room::clearHold);
    shot(L"stage1-clear.png");
    frame(Room::fadeOut / 2);
    shot(L"stage1-fade.png");
    frame(Room::exitTicks - m.clearTicks - 1);
    shot(L"stage1-black.png");
    require(game.current().id == "stage1" && !game.finished(), "hold black before handoff");
    game.tick(in); // Destroys the first room. Do not use m or frame beyond this point.
    require(game.current().id == "stage2" && !game.finished() && !in.held['W'], "stage 1 -> stage 2");
    shot(L"stage1-handoff.png");
    advance(75);
    shot(L"stage1-next-title.png");
    advance(90);
    shot(L"stage1-next-room.png");
}
} // namespace dot::stage1
