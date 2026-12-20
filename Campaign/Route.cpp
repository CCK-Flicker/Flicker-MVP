#include "Campaign.h"
#include "../Stages/Stage2/Room.h"
#include "Opening.h"
#include "Title.h"
#include "../Stage1/Room.h"

namespace dot {
StoryGraph story() {
    // Stable ID, content, next ID (empty means end), optional developer shortcut.
    return {"menu",
            {
                {"menu", makeStage<Title>, "tutorial", VK_F1},
                {"tutorial", makeStage<Opening>, "stage1", VK_F9},
                {"stage1", makeStage<stage1::Room>, "", VK_F10},
                {"service", Place::Service, "rail", VK_F2},
                {"rail", Place::Rail, "works", VK_F3},
                {"works", Place::Works, "parallel", VK_F4},
                {"parallel", Place::Parallel, "yard", VK_F5},
                {"yard", Place::Yard, "ward", VK_F8},
                {"ward", Place::Ward, "chamber", VK_F6},
                {"chamber", Place::Chamber, "title"},
                {"title", Place::Title, "tutorial"},
            },
            {"service"}};
}
// Keep the standalone first-room verification route intact. The player and
// integrated walkthrough use the extended graph, including direct starts.
StoryGraph playableStory() {
    auto graph = story();
    for (auto &node : graph.nodes)
        if (node.id == "stage1")
            node.next = "stage2";
    graph.nodes.push_back({"stage2", makeStage<stage2::Room>, ""});
    return graph;
}
} // namespace dot
