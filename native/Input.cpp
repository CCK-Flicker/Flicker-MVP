#include "Input.h"
#include <windowsx.h>
namespace dot {
void Input::flush() {
    std::fill_n(pressed, 256, false);
    dx = dy = wheel = 0;
    left = right = false;
}
void WindowInput::registerMouse() {
    RAWINPUTDEVICE reg{1, 2, 0, window};
    raw = RegisterRawInputDevices(&reg, 1, sizeof reg) != FALSE;
}
static POINT center(HWND w) {
    RECT r{};
    GetClientRect(w, &r);
    POINT p{r.right / 2, r.bottom / 2};
    ClientToScreen(w, &p);
    return p;
}
void WindowInput::capture(bool enable) {
    enable = enable && active;
    if (locked == enable)
        return;
    locked = enable;
    state = {};
    if (testing)
        return;
    if (enable) {
        RECT rect{};
        GetClientRect(window, &rect);
        MapWindowPoints(window, nullptr, reinterpret_cast<POINT *>(&rect), 2);
        ClipCursor(&rect);
        SetCursor(nullptr);
        POINT pt = center(window);
        SetCursorPos(pt.x, pt.y);
    } else {
        ClipCursor(nullptr);
        SetCursor(LoadCursor(nullptr, IDC_ARROW));
    }
}
void WindowInput::motion(int x, int y) {
    if (active && locked) {
        state.dx += x;
        state.dy += y;
    }
}
void WindowInput::event(UINT msg, WPARAM key, LPARAM param) {
    if (msg == WM_KILLFOCUS || msg == WM_CANCELMODE || (msg == WM_ACTIVATEAPP && !key)) {
        // Cancelling a modal operation need not generate WM_SETFOCUS.
        active = msg == WM_CANCELMODE && GetFocus() == window;
        capture(false);
        state = {};
        return;
    }
    if (msg == WM_SETFOCUS || (msg == WM_ACTIVATEAPP && key)) {
        active = true;
        return;
    }
    if (!active)
        return;
    if ((msg == WM_KEYDOWN || msg == WM_KEYUP) && key < 256) {
        bool down = msg == WM_KEYDOWN;
        if (down && !state.held[key] && !(param & (1L << 30)))
            state.pressed[key] = true;
        state.held[key] = down;
        return;
    }
    if (msg == WM_INPUT && locked) {
        RAWINPUT data{};
        UINT size = sizeof data;
        if (GetRawInputData(reinterpret_cast<HRAWINPUT>(param), RID_INPUT, &data, &size,
                            sizeof(RAWINPUTHEADER)) == UINT(-1))
            return;
        if (data.header.dwType == RIM_TYPEMOUSE) {
            auto &mouse = data.data.mouse;
            if (raw && !(mouse.usFlags & MOUSE_MOVE_ABSOLUTE))
                motion(mouse.lLastX, mouse.lLastY);
            else
                raw = false;
        }
    }
    if (msg == WM_MOUSEWHEEL) {
        int d = GET_WHEEL_DELTA_WPARAM(key);
        state.wheel += d / 120 ? d / 120 : d > 0 ? 1 : -1;
    }
    if (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN || msg == WM_MOUSEMOVE) {
        POINT pos{GET_X_LPARAM(param), GET_Y_LPARAM(param)};
        RECT r{};
        GetClientRect(window, &r);
        state.x = 1280.f * pos.x / std::max(1L, r.right);
        state.y = 720.f * pos.y / std::max(1L, r.bottom);
        if (msg == WM_LBUTTONDOWN)
            state.left = true;
        if (msg == WM_RBUTTONDOWN)
            state.right = true;
        if (msg == WM_MOUSEMOVE && locked && !raw && !testing) {
            POINT middle = center(window);
            ClientToScreen(window, &pos);
            if (pos.x != middle.x || pos.y != middle.y) {
                motion(pos.x - middle.x, pos.y - middle.y);
                SetCursorPos(middle.x, middle.y);
            }
        }
    }
}
} // namespace dot
