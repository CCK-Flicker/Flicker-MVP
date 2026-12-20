#include "Renderer.h"
#include "Input.h"
#include <filesystem>
#include <fstream>
#include <chrono>
#include <shlobj.h>
#include <mmsystem.h>
#include <imm.h>
#pragma comment(lib, "imm32")
namespace dot {
static WindowInput *input = nullptr;
static bool focusLost = false;
LRESULT CALLBACK handler(HWND w, UINT msg, WPARAM k, LPARAM l) {
    if (input && input->window == w) {
        input->event(msg, k, l);
        if (msg == WM_KILLFOCUS || (msg == WM_ACTIVATEAPP && !k) || msg == WM_CANCELMODE)
            focusLost = true;
        if (msg == WM_SETCURSOR && input->locked) {
            SetCursor(nullptr);
            return TRUE;
        }
        if (msg == WM_ENTERSIZEMOVE || msg == WM_MOVE || msg == WM_SIZE)
            input->capture(false);
        if (msg == WM_GETMINMAXINFO) {
            reinterpret_cast<MINMAXINFO *>(l)->ptMinTrackSize = {800, 500};
            return 0;
        }
    }
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(w, msg, k, l);
}
std::filesystem::path saveFile() {
    wchar_t path[MAX_PATH]{};
    if (FAILED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0, path)))
        return {};
    return std::filesystem::path(path) / L"Flicker" / L"DepartmentOfTime" / L"progress.v1";
}
Progress read() {
    Progress s{};
    std::ifstream f(saveFile());
    if (!(f >> s.stage >> s.done >> s.docs >> s.deaths >> s.endings >> s.admin >> s.shifts >> s.muted >>
          s.sens >> s.seconds) ||
        s.stage < 0 || s.stage > 10 || s.sens < 1 || s.sens > 10)
        return {};
    return s;
}
bool write(Progress s) {
    auto p = saveFile();
    if (p.empty())
        return false;
    std::error_code ec;
    std::filesystem::create_directories(p.parent_path(), ec);
    auto tmp = p;
    tmp += L".tmp";
    std::ofstream f(tmp);
    f << s.stage << ' ' << s.done << ' ' << s.docs << ' ' << s.deaths << ' ' << s.endings << ' '
      << s.admin << ' ' << s.shifts << ' ' << s.muted << ' ' << s.sens << ' ' << s.seconds;
    f.close();
    return f && MoveFileExW(tmp.c_str(), p.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
}
class Audio {
    std::array<std::vector<unsigned char>, 9> bank;

  public:
    Audio() {
        for (int c = 1; c <= 8; c++) {
            int n = c == Walk ? 1700 : c == Send || c == Boom || c == Wind ? 23500 : 7300;
            auto &v = bank[c];
            v.resize(n * 2 + 44);
            auto put = [&](int offset, unsigned value, int bytes = 4) {
                memcpy(v.data() + offset, &value, bytes);
            };
            memcpy(v.data(), "RIFF", 4);
            put(4, n * 2 + 36);
            memcpy(v.data() + 8, "WAVEfmt ", 8);
            put(16, 16);
            put(20, 1, 2);
            put(22, 1, 2);
            put(24, 22050);
            put(28, 44100);
            put(32, 2, 2);
            put(34, 16, 2);
            memcpy(v.data() + 36, "data", 4);
            put(40, n * 2);
            unsigned rnd = 271;
            for (int i = 0; i < n; i++) {
                float t = i / 22050.f, u = float(i) / n;
                rnd = 1664525 * rnd + 1013904223;
                float hiss = float(rnd >> 16) / 32768.f - 1;
                float freq = c == Send    ? 260 + u * 495
                             : c == Chime ? 660
                             : c == Alarm ? 149
                             : c == Open  ? 91
                             : c == Wind  ? 1850 + 330 * sinf(t * 28)
                             : c == Walk  ? 80
                             : c == Boom  ? 56
                                          : 411;
                float wave = sinf(2 * pi * freq * t) * .45f;
                if (c == Walk || c == Boom || c == Open)
                    wave += hiss * .31f;
                if (c == Send || c == Chime)
                    wave += .28f * sinf(3 * pi * freq * t);
                short sample = short(wave * 11000 * (1 - u) * (1 - u) * clamp(t * 90));
                put(44 + 2 * i, unsigned(sample), 2);
            }
        }
    }
    void play(Cue c) {
        if (c != Silent)
            PlaySoundW(reinterpret_cast<LPCWSTR>(bank[c].data()), nullptr,
                       SND_ASYNC | SND_MEMORY | SND_NODEFAULT | (c == Walk ? SND_NOSTOP : 0));
    }
    ~Audio() { PlaySoundW(nullptr, nullptr, 0); }
};
int run(HWND win, bool smoke) {
    Renderer renderer;
    renderer.init(win);
    Audio audio;
    WindowInput io;
    io.window = win;
    input = &io;
    io.testing = smoke;
    if (!smoke)
        io.registerMouse();
    Game g;
    g.load(0);
    if (!smoke)
        g.save = read();
    g.dirty = false;
    g.mode = Mode::Home;
    int frame = 0;
    if (smoke)
        SendMessageW(win, WM_SETFOCUS, 0, 0);
    else {
        ShowWindow(win, SW_SHOW);
        SetFocus(win);
        io.active = GetForegroundWindow() == win;
    }
    using Clock = std::chrono::steady_clock;
    auto prev = Clock::now();
    double elapsed = 0;
    while (!g.quit) {
        if (smoke) {
            // Exercise the real window procedure without taking desktop focus or moving the user's
            // pointer.
            if (frame == 1)
                PostMessageW(win, WM_LBUTTONDOWN, 0, MAKELPARAM(176, 330));
            if (frame == 2) {
                PostMessageW(win, WM_KEYDOWN, 'W', 0);
                PostMessageW(win, WM_MOUSEMOVE, 0, MAKELPARAM(740, 400));
            }
            if (frame == 12)
                PostMessageW(win, WM_KEYUP, 'W', 0);
            if (frame == 13) {
                if (g.mode != Mode::Play || g.player.p.z < .42f || g.cam.yaw < -.1f ||
                    g.cam.pitch > -.17f)
                    throw std::runtime_error("movement in window loop");
                SendMessageW(win, WM_KILLFOCUS, 0, 0);
                SendMessageW(win, WM_SETFOCUS, 0, 0);
            }
            if (frame == 14) {
                if (g.mode != Mode::Pause)
                    throw std::runtime_error("focus pause");
                PostMessageW(win, WM_KEYDOWN, VK_RETURN, 0);
            }
            if (frame == 15) {
                if (g.mode != Mode::Play || !io.locked)
                    throw std::runtime_error("resume");
                break;
            }
            ++frame;
        }
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT)
                g.quit = true;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g.quit)
            break;
        if (focusLost) {
            if (g.mode == Mode::Play) {
                g.mode = Mode::Pause;
                g.choice = 0;
                g.dirty = true;
            }
            focusLost = false;
        }
        if (!io.active || IsIconic(win)) {
            io.capture(false);
            WaitMessage();
            prev = Clock::now();
            continue;
        }
        io.capture(g.captured());
        io.sampleMouse();
        auto now = Clock::now();
        elapsed += std::min(.12, std::chrono::duration<double>(now - prev).count());
        prev = now;
        if (smoke)
            elapsed = step;
        while (elapsed >= step) {
            g.tick(io.state);
            elapsed -= step;
            if (!smoke && !g.save.muted)
                audio.play(g.sound);
            g.sound = Silent;
            io.capture(g.captured());
        }
        if (g.dirty && !smoke) {
            if (!write(g.save))
                g.message(L"진행 파일을 저장할 수 없습니다.", true);
            g.dirty = false;
        }
        renderer.draw(g);
    }
    io.capture(false);
    input = nullptr;
    if (!smoke)
        write(g.save);
    return 0;
}
} // namespace dot
int WINAPI wWinMain(HINSTANCE module, HINSTANCE, PWSTR args, int) {
    using namespace dot;
    bool test = wcsstr(args, L"--verify") != nullptr, smoke = wcsstr(args, L"--smoke") != nullptr;
    SetProcessDPIAware();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    int status = 1;
    try {
        WNDCLASSW wc{};
        wc.hInstance = module;
        wc.lpfnWndProc = handler;
        wc.lpszClassName = L"FlickerTimeOffice";
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        if (!RegisterClassW(&wc))
            throw std::runtime_error("RegisterClass");
        RECT work{};
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
        LONG width = smoke || test ? 1280L
                                   : std::max(768L, std::min({1440L, work.right - work.left - 52,
                                                              (work.bottom - work.top - 90) * 16 / 9}));
        RECT box{0, 0, width, width * 9 / 16};
        AdjustWindowRect(&box, WS_OVERLAPPEDWINDOW, FALSE);
        HWND win = CreateWindowW(wc.lpszClassName, L"시간 관리국   /   DEPARTMENT OF TIME",
                                 WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, box.right - box.left,
                                 box.bottom - box.top, nullptr, nullptr, module, nullptr);
        if (!win)
            throw std::runtime_error("CreateWindow");
        ImmAssociateContext(win, nullptr);
        status = test ? verify(win, wcsstr(args, L"--shots") != nullptr) : run(win, smoke);
        input = nullptr;
        if (IsWindow(win))
            DestroyWindow(win);
    } catch (const std::exception &e) {
        if (test || smoke)
            std::ofstream("failure.txt") << e.what();
        else
            MessageBoxA(nullptr, e.what(), "Department of Time", MB_ICONERROR);
    }
    CoUninitialize();
    return status;
}
