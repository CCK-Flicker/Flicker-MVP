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
    // WM_MOUSEMOVE stays enabled even if registration succeeds.
    RegisterRawInputDevices(&reg, 1, sizeof reg);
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
    cursorDelta = {};
    relativeMotion = false;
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
    if (active && locked && (x || y)) {
        relativeMotion = true;
        state.dx += x;
        state.dy += y;
    }
}
void WindowInput::sampleMouse() {
    // The same motion may arrive on both paths, in either order. Prefer
    // relative packets for this pump only. Absolute devices, remote sessions
    // and drivers that stop sending raw deltas still have the cursor path.
    // Some drivers update the system pointer while withholding move
    // messages during typing. Avoid consuming a packet from the next pump.
    if (locked && !testing && !relativeMotion && !cursorDelta.x && !cursorDelta.y &&
        (state.held['W'] || state.held['A'] || state.held['S'] || state.held['D'])) {
        POINT cursor{}, pt = center(window);
        if (GetCursorPos(&cursor) && (cursor.x != pt.x || cursor.y != pt.y) &&
            !HIWORD(GetQueueStatus(QS_RAWINPUT | QS_MOUSEMOVE)))
            cursorDelta = {cursor.x - pt.x, cursor.y - pt.y};
    }
    if (locked && (cursorDelta.x || cursorDelta.y)) {
        if (!relativeMotion) {
            state.dx += cursorDelta.x;
            state.dy += cursorDelta.y;
        }
        if (!testing) {
            POINT pt = center(window);
            SetCursorPos(pt.x, pt.y);
        }
    }
    cursorDelta = {};
    relativeMotion = false;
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
            if (!(mouse.usFlags & MOUSE_MOVE_ABSOLUTE))
                motion(mouse.lLastX, mouse.lLastY);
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
        // Positions are absolute. Use the last one, never sum distances
        // from the center or count the event produced by recentering.
        if (msg == WM_MOUSEMOVE && locked)
            cursorDelta = {pos.x - r.right / 2, pos.y - r.bottom / 2};
    }
}
} // namespace dot
