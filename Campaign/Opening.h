#pragma once
#include "Stage.h"
#include "../native/Renderer.h"

namespace dot {
struct Opening final : Stage {
    Game game;

    Opening() {
        game.tutorial = true;
        game.load(1);
        game.sound = Silent;
    }
    void tick(Input &in) override {
        game.sound = Silent;
        game.tick(in);
        paused = game.mode == Mode::Pause;
    }
    void loseFocus() override {
        if (game.captured()) {
            game.help = {};
            game.mode = Mode::Pause;
            game.choice = 0;
            paused = true;
        }
    }
    bool capture() const override { return game.captured() && !game.help.cursor; }
    bool finished() const override { return game.advanceRequested; }
    bool quit() const override { return game.quit; }
    int sound() const override {
        return game.save.muted || game.sound == Silent ? -1 : int(game.sound);
    }
    void draw(Renderer &r, const wchar_t *file) const override { r.draw(game, file); }
};
} // namespace dot
