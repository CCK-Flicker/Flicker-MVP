#include "Campaign.h"
#include "../Stage1/Room.h"

namespace dot {
StoryGraph story() {
    // Stable ID, content, next ID (empty means end), optional developer shortcut.
    return {"service",
            {
                {"service", Place::Service, "rail", VK_F2},
                {"rail", Place::Rail, "works", VK_F3},
                {"works", Place::Works, "parallel", VK_F4},
                {"parallel", Place::Parallel, "yard", VK_F5},
                {"yard", Place::Yard, "ward", VK_F8},
                {"ward", Place::Ward, "chamber", VK_F6},
                {"chamber", Place::Chamber, "recall"},
                {"recall", Place::Recall, "title"},
                {"title", Place::Title, "stage1"},
                {"stage1", makeStage<stage1::Room>, "", VK_F9},
            }};
}
} // namespace dot
