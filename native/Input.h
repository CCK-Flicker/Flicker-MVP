#pragma once
#include "Game.h"
#include <windows.h>
namespace dot {
struct WindowInput {
    HWND window{};
    Input state;
    bool active = false, locked = false, testing = false;
    bool relativeMotion = false;
    POINT cursorDelta{};
    void registerMouse();
    void capture(bool enable);
    void event(UINT msg, WPARAM key, LPARAM param);
    void motion(int x, int y);
    void sampleMouse();
    ~WindowInput() { capture(false); }
};
int verify(HWND window, bool screenshots);
} // namespace dot
