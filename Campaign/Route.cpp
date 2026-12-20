#include "Campaign.h"
#include "Opening.h"
#include "../Stage1/Room.h"

namespace dot {
StoryGraph story() {
    // Stable ID, content, next ID (empty means end), optional developer shortcut.
    return {"menu",
            {
                {"menu", makeStage<Opening>, "tutorial", VK_F1},
                {"tutorial", []() -> std::unique_ptr<Stage> { return std::make_unique<Opening>(true); },
                 "stage1", VK_F9},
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
} // namespace dot
