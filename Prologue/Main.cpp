#include "../Campaign/Campaign.h"
#include "../Stage1/Room.h"
#include "../Stage1/Audio.h"
#include <wincodec.h>
#include <chrono>
#include <fstream>
#include <filesystem>
#include <shlobj.h>
#include <shellapi.h>
#include <imm.h>
#include <mmsystem.h>
#include <sapi.h>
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
    for (UINT i = 0; i < r.artwork.size(); i++) {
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
// Use a local Korean voice only. The same line is captioned on all machines.
struct Narration {
    ComPtr<ISpVoice> voice;
    bool active = false, playing = false;
    void update(const wchar_t *line, bool quiet) {
        if (!line || quiet) {
            if (playing && voice)
                voice->Speak(nullptr, SPF_ASYNC | SPF_PURGEBEFORESPEAK, nullptr);
            playing = false;
            active = line != nullptr;
            return;
        }
        if (active)
            return;
        active = true;
        if (!voice) {
            ComPtr<ISpObjectTokenCategory> category;
            ComPtr<IEnumSpObjectTokens> tokens;
            ComPtr<ISpObjectToken> korean;
            ComPtr<ISpVoice> speaker;
            if (FAILED(CoCreateInstance(CLSID_SpObjectTokenCategory, nullptr, CLSCTX_INPROC_SERVER,
                                        IID_PPV_ARGS(&category))) ||
                FAILED(category->SetId(SPCAT_VOICES, FALSE)) ||
                FAILED(category->EnumTokens(L"Language=412", nullptr, &tokens)) ||
                tokens->Next(1, &korean, nullptr) != S_OK ||
                FAILED(CoCreateInstance(CLSID_SpVoice, nullptr, CLSCTX_INPROC_SERVER,
                                        IID_PPV_ARGS(&speaker))) ||
                FAILED(speaker->SetVoice(korean.Get())))
                return;
            speaker->SetRate(-1);
            voice = std::move(speaker);
        }
        playing = SUCCEEDED(voice->Speak(line, SPF_ASYNC | SPF_IS_NOT_XML, nullptr));
    }
};
struct Ambience {
    Narration narration;
    int last = 0;
    std::vector<short> wav;
    stage1::Audio effects;
    void play(const Campaign &game) {
        const auto &m = game.map;
        narration.update(game.stage ? game.stage->dialogue() : nullptr, m.quiet || game.paused());
        if (game.stage) {
            int id = m.quiet || game.paused() ? -1 : game.stage->sound();
            if (last != 10 + id) {
                effects.play(id);
                last = 10 + id;
            }
            return;
        }
        int mood = m.paused || m.quiet || m.place == Place::Title ||
                           (m.place == Place::Ward && m.cam.eye.z >= 16) || m.seat()
                       ? 0
                   : m.boarding                                ? 5
                   : m.train()                                 ? (m.elapsed > m.rideEnd() - 3.7f ? 6
                                                                  : m.elapsed < 3.3f             ? 7
                                                                                                 : 2)
                   : m.inYard() && m.complete && m.opening < 1 ? 8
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
            float t = float(j) / hz, f = t * 2 * pi;
            float a = sin(f * 48) + .44f * sin(f * 49) + .19f * sin(f * 130);
            if (mood == 2)
                a += .79f * sinf(37 * f) + sinf(164 * f) * expf(-fmodf(t, .25f) * 41);
            if (mood == 5 || mood == 6) {
                bool arriving = mood == 6;
                float u = t - (arriving ? 2.12f : .03f);
                float first = arriving ? 784.f : 523.25f;
                float second = arriving ? 523.25f : 784.f;
                a *= .38f;
                if (u > 0)
                    a += sinf(2 * pi * first * u) * expf(-u * 5);
                if (u > .28f)
                    a += sinf(2 * pi * second * (u - .28f)) * expf(-4 * (u - .28f));
                if (arriving) {
                    float brake = 1 - ease(t / 2.4f);
                    a += brake * (sinf(f * (47 - 3 * t)) + .18f * sinf(f * (770 - 71 * t)));
                } else
                    a += .41f * sinf(f * (87 + 12 * t)) * sinf(pi * clamp(t / .9f));
            }
            if (mood == 7 || mood == 8) {
                float speed = mood == 7 ? ease((t - .9f) / 2.4f) : 1 - ease((t - 1.25f) / .6f);
                a *= .36f + .64f * speed;
                a += .78f * speed * sinf(f * (27 + 1.5f * t));
                a += sinf(78 * f) * expf(-std::max(0.f, t - .72f) * 18) * ease((t - .69f) / .03f);
            }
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
static std::string startNode(const wchar_t *args) {
    auto option = wcsstr(args, L"--start=");
    if (!option)
        return {};
    std::string id;
    for (auto it = option + 8; *it && *it != L' ' && *it != L'\t'; ++it) {
        if (*it > 127)
            throw std::invalid_argument("Use an ASCII node ID for --start");
        id += static_cast<char>(*it);
    }
    if (id.empty())
        throw std::invalid_argument("Missing --start ID");
    return id;
}
static void run(HWND win, const std::string &start, bool preview) {
    Renderer r;
    r.init(win, preview);
    loadArt(r);
    Campaign game(playableStory());
    if (!start.empty())
        game.load(start);
    if (preview) {
        Input input;
        // Let the entry fade finish without any keyboard or pointer input.
        int previewTicks = start == "stage1" ? stage1::Room::rise : 30;
        for (int i = 0; i < previewTicks && game.current().id == start; ++i)
            game.tick(input);
        if (game.current().id != start)
            game.load(start);
        std::wstring path = L"node-" + std::wstring(start.begin(), start.end()) + L".png";
        game.draw(r, path.c_str());
        return;
    }
    wchar_t local[MAX_PATH]{};
    std::filesystem::path settings;
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0, local))) {
        settings = std::filesystem::path(local) / L"Flicker" / L"DepartmentOfTime" / L"settings.v1";
        int sensitivity;
        bool muted;
        if (std::ifstream(settings) >> sensitivity >> muted && sensitivity >= 1 && sensitivity <= 10) {
            game.sensitivity = sensitivity;
            game.map.quiet = muted;
        }
    }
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
            game.loseFocus();
            lost = false;
        }
        if (!io->active || IsIconic(win)) {
            audio.play(game);
            WaitMessage();
            prev = Clock::now();
            continue;
        }
        io->capture(game.capture());
        io->sampleMouse();
        auto now = Clock::now();
        acc += std::min(.13, std::chrono::duration<double>(now - prev).count());
        prev = now;
        while (acc >= step) {
            if ((game.paused() || game.finished()) && io->state.pressed['Q']) {
                io = nullptr;
                return;
            }
            const int sensitivity = game.sensitivity;
            const bool muted = game.map.quiet;
            game.tick(io->state);
            if (!settings.empty() && (sensitivity != game.sensitivity || muted != game.map.quiet)) {
                std::error_code ec;
                std::filesystem::create_directories(settings.parent_path(), ec);
                if (!ec)
                    std::ofstream(settings) << game.sensitivity << ' ' << game.map.quiet;
            }
            if (game.openGithub)
                ShellExecuteW(win, L"open", L"https://github.com/CCK-Flicker/Flicker-MVP", nullptr,
                              nullptr, SW_SHOWNORMAL);
            if (game.stage && game.stage->quit()) {
                io = nullptr;
                return;
            }
            acc -= step;
        }
        audio.play(game);
        game.draw(r);
    }
}
} // namespace dot
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR args, int) {
    using namespace dot;
    bool test = wcsstr(args, L"--verify") != nullptr;
    bool skip = wcsstr(args, L"--stage1") != nullptr;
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
        HWND win = CreateWindowW(wc.lpszClassName, L"시간 관리국   /   DEPARTMENT OF TIME",
                                 WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, box.right - box.left,
                                 box.bottom - box.top, nullptr, nullptr, instance, nullptr);
        if (!win)
            throw std::runtime_error("Window");
        ImmAssociateContext(win, nullptr);
        auto start = startNode(args);
        if (!start.empty())
            run(win, start, test);
        else if (test && skip)
            stage1::verify(win, wcsstr(args, L"--shots") != nullptr);
        else if (test)
            verifyMap(win);
        else
            run(win, skip ? "stage1" : "", false);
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
