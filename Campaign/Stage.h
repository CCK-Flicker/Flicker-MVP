#pragma once
#include "../native/Game.h"

namespace dot {
struct Renderer;
// A playable node owns its state and signals completion. The campaign owns routing.
struct Stage {
    bool paused = false;
    virtual ~Stage() = default;
    virtual void tick(Input &input) = 0;
    virtual bool finished() const = 0;
    virtual void enterFrom(const std::string &) {}
    virtual void draw(Renderer &renderer, const wchar_t *file) const = 0;
    virtual bool capture() const { return !paused; }
    virtual void loseFocus() { paused = !finished(); }
    virtual bool quit() const { return false; }
    virtual const wchar_t *dialogue() const { return nullptr; }
    virtual int sound() const { return -1; }
};
} // namespace dot
