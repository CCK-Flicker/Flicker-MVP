#include "Check.h"
#include "../Campaign/Campaign.h"
#include "../Stage1/Room.h"
#include "../Stages/Checkpoint/Room.h"

namespace dot::tests {
void campaignFlow() {
    auto shipped = story();
    shipped.validate();
    Campaign full(shipped);
    Input command;
    check(full.current().id == "menu" && !full.capture(), "start at menu");
    full.loseFocus();
    command.left = true;
    command.x = 357;
    command.y = 593;
    full.tick(command);
    check(full.openGithub && full.current().id == "menu", "project link");
    full.tick(command);
    check(!full.openGithub, "do not reopen the browser");
    command.left = true;
    command.x = 150;
    command.y = 330;
    full.tick(command);
    check(full.current().id == "tutorial" && full.capture(), "start click");
    full.loseFocus();
    check(full.paused() && !full.capture(), "bridge focus pause");
    command.pressed[VK_ESCAPE] = true;
    full.tick(command);
    check(full.capture(), "bridge resume");
    command.pressed[VK_F10] = true;
    full.tick(command);
    check(full.current().id == "stage1", "stage 1 shortcut");
    command.pressed[VK_F1] = true;
    full.tick(command);
    check(full.current().id == "menu" && !full.capture(), "back to menu");
    command.pressed[VK_DOWN] = true;
    command.pressed[VK_RETURN] = true;
    full.tick(command);
    check(!full.stage->quit() && !full.capture(), "open settings");
    command.pressed[VK_RETURN] = true;
    full.tick(command);
    check(full.map.quiet, "toggle sound");
    command.pressed[VK_DOWN] = command.pressed[VK_RIGHT] = true;
    full.tick(command);
    check(full.sensitivity == 6, "keyboard sensitivity");
    command.left = true;
    command.x = 393;
    command.y = 420;
    full.tick(command);
    check(full.sensitivity == 10, "mouse sensitivity");
    command.wheel = 1;
    full.tick(command);
    check(full.sensitivity == 10, "clamp sensitivity");
    command.wheel = -1;
    full.tick(command);
    check(full.sensitivity == 9, "wheel sensitivity");
    command.pressed[VK_RIGHT] = true;
    full.tick(command);
    command.pressed[VK_ESCAPE] = true;
    full.tick(command);
    command.pressed[VK_DOWN] = command.pressed[VK_RETURN] = true;
    full.tick(command);
    check(full.stage->quit(), "exit menu");
    full.load("tutorial");
    command.dx = 10;
    full.tick(command);
    check(command.lookScale == 2 && full.map.quiet, "settings follow player");
    full.load("title");
    command.pressed[VK_RETURN] = true;
    full.tick(command);
    check(full.current().id == "title" && full.finished() && !full.capture(),
          "prologue title ends the campaign without looping to the tutorial");
    command.pressed[VK_F1] = true;
    full.tick(command);
    check(full.current().id == "menu" && !full.finished(), "restart from the menu");
    command.pressed[VK_F2] = true;
    full.tick(command);
    check(full.current().id == "service" && full.map.dormWakeRemaining == 0 && full.capture(),
          "direct dorm shortcut still works");
    for (const auto &node : shipped.nodes) {
        full.load(node.id);
        check(full.current().id == node.id && !full.paused(), "direct start");
    }
    rejects([&] { full.load("missing-id"); }, "accepted unknown start ID");

    // Out-of-order declarations. Insert the sample on both sides of a real room.
    StoryGraph graph{"title",
                     {
                         {"stage1", makeStage<stage1::Room>, "after", VK_F9},
                         {"title", Place::Title, "checkpoint"},
                         {"after", makeStage<checkpoint::Room>, "rail"},
                         {"checkpoint", makeStage<checkpoint::Room>, "stage1"},
                         {"rail", Place::Rail, ""},
                     }};
    Campaign game(graph);
    Input in;
    in.held['W'] = in.pressed[VK_RETURN] = true;
    game.tick(in);
    check(game.current().id == "checkpoint" && !in.held['W'] && !in.pressed[VK_RETURN],
          "title -> checkpoint");
    game.loseFocus();
    in.pressed['E'] = true;
    game.tick(in);
    check(game.paused() && !game.capture() && game.current().id == "checkpoint", "pause blocks handoff");
    in.pressed[VK_ESCAPE] = true;
    game.tick(in);
    in.held['W'] = in.pressed['E'] = in.pressed['M'] = true;
    game.tick(in);
    check(game.current().id == "stage1" && game.capture() && !in.held['W'] && !in.pressed['E'],
          "checkpoint -> room");
    auto &room = dynamic_cast<stage1::Room &>(*game.stage);
    room.commit(stage1::Stage1Completed);
    for (int i = 1; i < stage1::Room::exitTicks; ++i)
        game.tick(in);
    check(game.current().id == "stage1" && !game.finished(), "wait for blackout");
    game.tick(in);
    check(game.current().id == "after" && !game.finished(), "room -> next stage");
    in.pressed['E'] = true;
    game.tick(in);
    check(!game.stage && game.map.train() && game.map.quiet, "stage -> train preserves mute");
    game.map.elapsed = game.map.rideEnd();
    game.tick(in);
    check(game.finished() && !game.capture(), "terminal map releases capture");
    in.pressed[VK_F9] = true;
    game.tick(in);
    check(dynamic_cast<stage1::Room &>(*game.stage).state == stage1::Wake, "jump creates a fresh room");

    auto invalid = [&](auto change, const char *why) {
        auto bad = graph;
        change(bad);
        rejects([&] { bad.validate(); }, why);
    };
    invalid([](auto &g) { g.start = "lost"; }, "missing start");
    invalid([](auto &g) { g.nodes[0].id = "title"; }, "duplicate ID");
    invalid([](auto &g) { g.nodes[0].next = "unknown"; }, "dangling edge");
    invalid([](auto &g) { g.nodes[0].next = "title"; }, "cycle");
    invalid([](auto &g) { g.nodes[1].next = "stage1"; }, "unreachable node");
    invalid([](auto &g) { g.nodes[1].shortcut = VK_F9; }, "duplicate shortcut");
    invalid([](auto &g) { g.nodes[0].shortcut = VK_F7; }, "reserved shortcut");
    invalid([](auto &g) { g.nodes[0].content = StageFactory{}; }, "null factory");
}
} // namespace dot::tests
