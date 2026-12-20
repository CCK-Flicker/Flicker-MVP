#pragma once
#include "../../Campaign/Stage.h"

// A small working example used by campaign_flow. Not part of the published story.
namespace dot::checkpoint {
struct Room final : Stage {
    float elapsed = 0;
    bool done = false;
    void tick(Input &input) override;
    bool finished() const override { return done; }
    void draw(Renderer &r, const wchar_t *file) const override;
};
} // namespace dot::checkpoint
