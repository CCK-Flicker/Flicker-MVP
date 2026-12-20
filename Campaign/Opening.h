#pragma once
#include "Stage.h"
#include "../native/Renderer.h"

namespace dot {
struct Opening final : Stage {
    Game game;

    explicit Opening(bool training = false) {
        game.tutorial = true;
        game.load(training ? 1 : 0);
        game.sound = Silent;
        if (!training)
            game.mode = Mode::Home;
    }
    void tick(Input &in) override {
        game.sound = Silent;
        game.tick(in);
        paused = game.mode == Mode::Pause;
    }
    void loseFocus() override {
        if (game.captured()) {
            game.mode = Mode::Pause;
            game.choice = 0;
            paused = true;
        }
    }
    bool capture() const override { return game.captured(); }
    bool finished() const override { return game.advanceRequested; }
    bool quit() const override { return game.quit; }
    int sound() const override {
        return game.save.muted || game.sound == Silent ? -1 : int(game.sound);
    }
    void draw(Renderer &r, const wchar_t *file) const override { r.draw(game, file); }
};
} // namespace dot
