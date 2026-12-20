#include "../tests/Walk.h"
#include "Room.h"
#include <stdexcept>
namespace dot::stage1 {
void verify(HWND window, bool shots) {
    Renderer renderer;
    if (shots)
        renderer.init(window, true);
    Campaign game(tests::walk({"service", "recall", "title", "stage1"}));
    Input in;
    int completions = 0;
    auto require = [](bool ok, const char *what) {
        if (!ok)
            throw std::runtime_error(what);
    };
    game.load("recall");
    for (int i = 0; i < 63 * 60 + 5; ++i)
        game.tick(in);
    require(game.map.place == Place::Title && !game.stage && !game.capture(), "title before stage 1");
    if (shots)
        game.draw(renderer, L"stage1-title.png");
    game.loseFocus();
    for (int i = 0; i < 250; ++i)
        game.tick(in);
    require(game.paused() && !game.stage, "pause at title");
    in.pressed[VK_ESCAPE] = true;
    game.tick(in);
    in.held['W'] = true;
    for (int i = 0; i < 250 && !game.stage; ++i)
        game.tick(in);
    require(game.stage && game.capture() && !in.held['W'], "automatic handoff");
    in.pressed[VK_F2] = true;
    game.tick(in);
    require(!game.stage && game.map.place == Place::Service, "return to prologue");
    in.pressed[VK_F9] = true;
    game.tick(in);
    require(game.stage && game.capture(), "stage shortcut");
    in.pressed[VK_F2] = true;
    game.tick(in);
    game.load("title");
    in.pressed[VK_RETURN] = true;
    game.tick(in);
    require(game.stage && dynamic_cast<Room &>(*game.stage).state == Wake, "manual handoff");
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
        key('F');
        frame(58);
        in.left = true;
        in.pressed['E'] = true;
        key('F');
        require(m.progress(a) == .5f && m.progress(b) == .5f && m.valid(), "concurrent animation");
        if (result == Pair1Completed)
            shot(L"stage1-transfer.png");
        frame(60);
        require(m.state == result && m.progress(a) == 1 && m.progress(b) == 1 && !m.transfer, "commit");
    };
    auto walk = [&](int keyCode, int ticks) {
        in.held[keyCode] = true;
        frame(ticks);
        in.held[keyCode] = false;
        frame(10);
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
    key('R');
    shot(L"stage1-start.png");
    pick(S1_Wire, true);
    shot(L"stage1-blue.png");
    frame(Room::flashTicks);
    require(!m.shot.ticks && m.past == S1_Wire, "selection outlasts beam");
    shot(L"stage1-marked.png");
    key('F');
    require(!m.transfer, "single target");
    pick(S1_Wire, false);
    require(m.past == None, "same target");
    shot(L"stage1-orange.png");
    pick(S1_Tomato, true);
    key('F');
    require(!m.transfer, "wrong way");
    key(VK_ESCAPE);
    require(m.past == None && m.future == None, "cancel");
    pick(S1_Tomato, false);
    pick(S1_Wire, true);
    key('F');
    frame(50);
    key('R');
    require(!m.transfer && !m.valid() && m.progress(S1_Wire) == 0, "reset during transfer");
    pick(S1_Wire, true);
    pick(S1_Tomato, false);
    shot(L"stage1-tomato.png");
    execute(Pair1Completed);
    frame(36);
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
    execute(Pair2Completed);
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
    execute(Pair3Completed);
    key('E');
    require(m.state == Pair3Completed && !m.door, "missing card");
    aim(S1_EmployeeCard);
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
    walk('W', 65);
    frame(180);
    require(completions == 1 && m.state == Stage1Completed, "exit crossing");
    require(!game.capture() && game.finished(), "release mouse after stage 1");
    key('R');
    require(m.state == Wake && !m.door && !m.drawer && !m.inspecting && m.walls.size() == Room{}.walls.size(),
            "reset");
}
} // namespace dot::stage1
