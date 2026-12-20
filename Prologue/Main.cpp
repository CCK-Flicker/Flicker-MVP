#include "Map.h"
#include <wincodec.h>
#include <chrono>
#include <fstream>
#include <imm.h>
#include <mmsystem.h>
#include <stdexcept>
namespace dot {
static void ensure(bool ok) {
    if (!ok)
        throw std::runtime_error("Failed to load embedded artwork");
}
void loadArt(Renderer &r) {
    ComPtr<IWICImagingFactory> w;
    ensure(SUCCEEDED(
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&w))));
    for (int i = 0; i < 5; i++) {
        HRSRC res = FindResourceW(nullptr, MAKEINTRESOURCEW(201 + i), RT_RCDATA);
        ensure(res != nullptr);
        auto data = (BYTE *)LockResource(LoadResource(nullptr, res));
        ComPtr<IWICStream> stream;
        ensure(SUCCEEDED(w->CreateStream(&stream)) &&
               SUCCEEDED(stream->InitializeFromMemory(data, SizeofResource(nullptr, res))));
        ComPtr<IWICBitmapDecoder> dec;
        ensure(SUCCEEDED(
            w->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnLoad, &dec)));
        ComPtr<IWICBitmapFrameDecode> frame;
        ComPtr<IWICFormatConverter> format;
        ensure(SUCCEEDED(dec->GetFrame(0, &frame)) && SUCCEEDED(w->CreateFormatConverter(&format)));
        ensure(SUCCEEDED(format->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA,
                                            WICBitmapDitherTypeNone, nullptr, 0,
                                            WICBitmapPaletteTypeCustom)));
        UINT x, y;
        format->GetSize(&x, &y);
        std::vector<BYTE> pixels(x * y * 4);
        ensure(SUCCEEDED(format->CopyPixels(nullptr, x * 4, UINT(pixels.size()), pixels.data())));
        D3D11_TEXTURE2D_DESC d{};
        d.Width = x;
        d.Height = y;
        d.MipLevels = d.ArraySize = d.SampleDesc.Count = 1;
        d.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        d.Usage = D3D11_USAGE_IMMUTABLE;
        d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA input{pixels.data(), x * 4, 0};
        ComPtr<ID3D11Texture2D> tex;
        ensure(SUCCEEDED(r.dev->CreateTexture2D(&d, &input, &tex)) &&
               SUCCEEDED(r.dev->CreateShaderResourceView(tex.Get(), nullptr, &r.artwork[i])));
    }
}
struct Ambience {
    int last = 0;
    std::vector<short> wav;
    void play(const Map &m) {
        int mood = m.paused || m.quiet || m.place == Place::Title ||
                           (m.place == Place::Ward && m.cam.eye.z >= 16) || m.seat()
                       ? 0
                   : m.final() ? (m.elapsed < 10                     ? 3
                                  : m.elapsed > 57 && m.elapsed < 60 ? 4
                                                                     : 0)
                   : m.train() ? 2
                               : 1;
        if (last == mood)
            return;
        PlaySoundW(nullptr, nullptr, 0);
        last = mood;
        if (!mood)
            return;
        constexpr int hz = 22050, n = hz * 4;
        wav.resize(n + 22);
        WAVEFORMATEX fmt{1, 1, hz, hz * 2, 2, 16, 0};
        unsigned size = n * 2 + 36, bytes = n * 2;
        memcpy(wav.data(), "RIFF", 4);
        memcpy(wav.data() + 2, &size, 4);
        memcpy(wav.data() + 4, "WAVEfmt \x10\0\0\0", 12);
        memcpy(wav.data() + 10, &fmt, 16);
        memcpy(wav.data() + 18, "data", 4);
        memcpy(wav.data() + 20, &bytes, 4);
        for (int j = 0; j < n; j++) {
            float t = float(j) / hz, f = t * 2 * pi, q = fmodf(t, 1.f);
            float a = sin(f * 48) + .44f * sin(f * 49) + .19f * sin(f * 130);
            if (mood == 2)
                a += .79f * sinf(37 * f) + sinf(164 * f) * expf(-fmodf(t, .25f) * 41);
            if (mood == 3)
                a = sinf(57 * f) * (expf(-q * 19) + .58f * expf(-fmodf(q + .81f, 1.f) * 21)) * 4;
            if (mood == 4)
                a = (sinf(44 * f) + sinf(83 * f) + sinf(175 * f)) * expf(-q * 9) * 2;
            wav[22 + j] = short(a * (mood == 1 ? 750 : 1700));
        }
        PlaySoundW((LPCWSTR)wav.data(), nullptr, SND_ASYNC | SND_MEMORY | SND_LOOP | SND_NODEFAULT);
    }
    ~Ambience() { PlaySoundW(nullptr, nullptr, 0); }
};
static WindowInput *io;
static bool lost;
static LRESULT CALLBACK proc(HWND win, UINT msg, WPARAM k, LPARAM l) {
    if (io) {
        io->event(msg, k, l);
        if (msg == WM_KILLFOCUS || msg == WM_CANCELMODE)
            lost = true;
        if (msg == WM_SETCURSOR && io->locked) {
            SetCursor(nullptr);
            return TRUE;
        }
        if (msg == WM_MOVE || msg == WM_SIZE)
            io->capture(false);
    }
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(win, msg, k, l);
}
static void run(HWND win) {
    Renderer r;
    r.init(win);
    loadArt(r);
    Map map;
    map.load(Place::Service);
    WindowInput input;
    input.window = win;
    io = &input;
    io->registerMouse();
    Ambience audio;
    ShowWindow(win, SW_SHOW);
    SetFocus(win);
    io->active = GetForegroundWindow() == win;
    using Clock = std::chrono::steady_clock;
    auto prev = Clock::now();
    double acc = 0;
    for (;;) {
        MSG m{};
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) {
                io = nullptr;
                return;
            }
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
        if (lost) {
            map.paused = true;
            lost = false;
        }
        if (!io->active || IsIconic(win)) {
            audio.play(map);
            WaitMessage();
            prev = Clock::now();
            continue;
        }
        io->capture(!map.paused && !map.final());
        auto now = Clock::now();
        acc += std::min(.13, std::chrono::duration<double>(now - prev).count());
        prev = now;
        while (acc >= step) {
            if (map.paused && io->state.pressed['Q']) {
                io = nullptr;
                return;
            }
            map.tick(io->state);
            acc -= step;
        }
        audio.play(map);
        map.draw(r);
    }
}
} // namespace dot
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR args, int) {
    using namespace dot;
    bool test = wcsstr(args, L"--verify") != nullptr;
    SetProcessDPIAware();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    int code = 0;
    try {
        WNDCLASSW wc{};
        wc.hInstance = instance;
        wc.lpfnWndProc = proc;
        wc.lpszClassName = L"AtlasWalk";
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        if (!RegisterClassW(&wc))
            throw std::runtime_error("Class");
        RECT area{};
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &area, 0);
        LONG w =
            test
                ? 1280
                : std::min({1440L, area.right - area.left - 60, (area.bottom - area.top - 86) * 16 / 9});
        RECT box{0, 0, w, w * 9 / 16};
        AdjustWindowRect(&box, WS_OVERLAPPEDWINDOW, FALSE);
        HWND win = CreateWindowW(wc.lpszClassName, L"037   /   ATLAS   ·   정비 운행",
                                 WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, box.right - box.left,
                                 box.bottom - box.top, nullptr, nullptr, instance, nullptr);
        if (!win)
            throw std::runtime_error("Window");
        ImmAssociateContext(win, nullptr);
        if (test)
            verifyMap(win);
        else
            run(win);
        io = nullptr;
        if (IsWindow(win))
            DestroyWindow(win);
    } catch (const std::exception &e) {
        io = nullptr;
        code = 1;
        if (test)
            std::ofstream("atlas-failure.txt") << e.what();
        else
            MessageBoxA(nullptr, e.what(), "Atlas", MB_ICONERROR);
    }
    CoUninitialize();
    return code;
}
