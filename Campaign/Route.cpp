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
                {"stage1", makeStage<stage1::Room>, "stage2", VK_F10},
                {"stage2", makeStage<stage2::Room>, ""},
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
