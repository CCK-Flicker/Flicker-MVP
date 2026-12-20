#pragma once
#include "Stage.h"
#include "../native/Renderer.h"

namespace dot {
struct Title final : Stage {
    float time = 0, lastX = -1, lastY = -1;
    int choice = 0, sensitivity = 5;
    bool settings = false, muted = false, start = false, exit = false, github = false;
    Cue cue = Silent;
    void tick(Input &in) override;
    void draw(Renderer &r, const wchar_t *file) const override;
    bool capture() const override { return false; }
    void loseFocus() override {}
    bool finished() const override { return start; }
    bool quit() const override { return exit; }
    int sound() const override { return cue == Silent ? -1 : int(cue); }
};
} // namespace dot
