#include "Title.h"
#include <wincodec.h>
#include <stdexcept>

namespace dot {
namespace {
constexpr float rowY(int i) {
    return 338.f + 79 * i;
}
constexpr int brass = 0xc79755, dark = 0x081c22, ivory = 0xfff3d8, mint = 0x74fbe2;
int hit(float x, float y) {
    if (x >= 83 && x <= 421)
        for (int i = 0; i < 3; ++i)
            if (fabsf(y - rowY(i)) <= 32)
                return i;
    if (x >= 296 && x <= 421 && y >= 563 && y <= 627)
        return 3;
    return -1;
}

void loadLogo(Renderer &r, int slot, UINT size) {
    auto &bitmap = r.logos[slot];
    if (bitmap)
        return;
    auto check = [](HRESULT result) {
        if (FAILED(result))
            throw std::runtime_error("Cannot decode title logo");
    };
    auto resource = FindResourceW(nullptr, MAKEINTRESOURCEW(203 + slot), RT_RCDATA);
    if (!resource)
        throw std::runtime_error("Missing title logo");
    ComPtr<IWICImagingFactory> w;
    check(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&w)));
    ComPtr<IWICStream> stream;
    check(w->CreateStream(&stream));
    check(
        stream->InitializeFromMemory(static_cast<BYTE *>(LockResource(LoadResource(nullptr, resource))),
                                     SizeofResource(nullptr, resource)));
    ComPtr<IWICBitmapDecoder> decoder;
    check(w->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnLoad, &decoder));
    ComPtr<IWICBitmapFrameDecode> frame;
    check(decoder->GetFrame(0, &frame));
    ComPtr<IWICBitmapScaler> scaler;
    check(w->CreateBitmapScaler(&scaler));
    check(scaler->Initialize(frame.Get(), size, size, WICBitmapInterpolationModeFant));
    ComPtr<IWICFormatConverter> format;
    check(w->CreateFormatConverter(&format));
    check(format->Initialize(scaler.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone,
                             nullptr, 0, WICBitmapPaletteTypeCustom));
    check(r.canvas->CreateBitmapFromWicBitmap(format.Get(), nullptr, &bitmap));
}
} // namespace

void Title::tick(Input &in) {
    time += step;
    github = false;
    cue = Silent;
    const int hover = hit(in.x, in.y);
    if ((in.left || lastX != in.x || lastY != in.y) && hover >= 0)
        choice = hover;
    lastX = in.x;
    lastY = in.y;
    if (in.pressed[VK_UP] || in.pressed['W'])
        choice = (choice + 3) % 4;
    if (in.pressed[VK_DOWN] || in.pressed['S'])
        choice = (choice + 1) % 4;
    const bool confirm = (in.left && hover >= 0) || in.pressed[VK_RETURN] || in.pressed[VK_SPACE];
    int delta =
        int(in.pressed[VK_RIGHT] || in.pressed['D']) - int(in.pressed[VK_LEFT] || in.pressed['A']);
    if (settings && hover == 1 && in.wheel) {
        choice = 1;
        delta += in.wheel;
    }
    if (settings && in.pressed[VK_ESCAPE]) {
        settings = false;
        choice = 1;
    } else if (choice == 3 && confirm)
        github = true;
    else if (!settings && confirm) {
        if (choice == 0)
            start = true;
        if (choice == 1) {
            settings = true;
            choice = 0;
        }
        if (choice == 2)
            exit = true;
    } else if (settings) {
        if (choice == 0 && (confirm || delta))
            muted = delta ? delta < 0 : !muted;
        if (choice == 1) {
            if (in.left && hover == 1 && in.x >= 265)
                sensitivity = std::clamp(1 + int((in.x - 265) / 14), 1, 10);
            else if (delta)
                sensitivity = std::clamp(sensitivity + delta, 1, 10);
            else if (confirm)
                sensitivity = sensitivity % 10 + 1;
        }
        if (choice == 2 && confirm) {
            settings = false;
            choice = 1;
        }
    }
    if (confirm || (settings && delta))
        cue = Click;
    in.flush();
}

// Front faces use the same 1280 x 720 layout as the input system. Place
// each layer on its own depth plane so the edges, wells and bolts have relief.
void terminal(Renderer &r, const Title &m, const Camera &cam) {
    Scene &s = r.scene;
    float aspect = r.sx / r.sy;
    float focal = 672 * std::min(aspect, 1.f);
    auto point = [&](float x, float y, float z) {
        return cam.eye + V{(x - 640) * aspect * z / focal, (360 - y) * z / focal, z};
    };
    auto plate = [&](float x, float y, float w, float h, float z, float d, int color, float light = 0,
                     float style = finish::painted) {
        s.box(point(x, y, z) + V{0, 0, d * .5f}, {w * aspect * z / focal, h * z / focal, d}, color,
              light, style);
    };
    auto circle = [&](float x, float y, float rad, float z, float d, int color, float light = 0) {
        float diameter = 2 * rad * z / focal;
        s.add(Cylinder, point(x, y, z) + V{0, 0, d * .5f}, {diameter * aspect, 0, 0}, {0, 0, d},
              {0, -diameter, 0}, color, light, finish::brass);
    };
    for (float x : {112.f, 392.f}) {
        s.rod(point(x, 600, 2.29f), point(x, 850, 2.29f), .068f, 0x374951);
        s.rod(point(x, 645, 2.29f), point(x, 699, 2.29f), .083f, brass, 0, finish::brass);
    }
    plate(252, 356, 420, 620, 2.12f, .24f, 0x182b32);
    plate(252, 356, 412, 612, 2.08f, .06f, brass, .15f, finish::brass);
    plate(252, 356, 406, 606, 2, .105f, 0x204444);
    for (float x : {70.f, 434.f})
        for (float y : {79.f, 633.f}) {
            circle(x, y, 8, 1.98f, .025f, dark);
            circle(x, y, 6, 1.967f, .02f, brass, .21f);
            plate(x, y, 8, 1.7f, 1.963f, .005f, dark);
        }
    plate(252, 181, 340, 194, 1.98f, .03f, 0x0d2327);
    plate(252, 181, 334, 188, 1.967f, .02f, 0x091c21);
    circle(252, 141, 48, 1.955f, .021f, brass, .24f);
    circle(252, 141, 45, 1.947f, .012f, ivory, .42f);
    for (float sign : {-1.f, 1.f}) {
        plate(252 + sign * 104, 141, 82, 2, 1.954f, .02f, brass, .27f);
        circle(252 + sign * 145, 141, 3, 1.945f, .028f, brass, .28f);
    }
    for (int i = 0; i < 3; ++i) {
        float y = rowY(i);
        bool on = m.choice == i;
        float z = on ? 1.889f : 1.935f;
        plate(252, y, 346, 72, 1.978f, .033f, dark);
        plate(252, y, 335, 61, z, .1f, on ? 0xf5d79d : 0x274c4e, on ? .46f : .05f);
        plate(105, y, 7, 33, z - .012f, .017f, on ? 0x408676 : 0x152d30, on ? .52f : 0);
        if (m.settings && i == 1)
            for (int k = 0; k < 10; ++k)
                plate(272 + 14.f * k, y, 10, 23, z - .016f, .02f,
                      k < m.sensitivity ? (on ? 0x0d564d : mint) : (on ? 0xb39469 : 0x15232a),
                      k < m.sensitivity ? .51f : (on ? .31f : 0));
    }
    plate(252, 548, 336, 2, 1.98f, .03f, brass, .24f);
    plate(147, 595, 123, 60, 1.965f, .045f, 0xeddab2, .46f);
    for (int i = 0; i < 7; ++i)
        plate(230 + 9.f * i, 595, 4, 34, 1.974f, .028f, dark);
    plate(363, 595, 114, 51, 1.966f, .04f, dark);
    plate(363, 595, 106, 43, 1.93f, .046f, m.choice == 3 ? 0xf5d79d : 0x294447,
          m.choice == 3 ? .48f : .08f);
}

void lettering(Renderer &r, const Title &m) {
    loadLogo(r, 0, 240);
    loadLogo(r, 1, 216);
    r.canvas->DrawBitmap(r.logos[1].Get(), D2D1::RectF(206, 95, 298, 187));
    r.canvas->DrawBitmap(r.logos[0].Get(), D2D1::RectF(115, 560, 179, 624));
    r.text(252, 191, 36, m.settings ? L"환경설정" : L"시간 관리국", ivory, true, true);
    r.text(252, 248, 12,
           m.settings ? L"S Y S T E M   S E T T I N G S" : L"D E P A R T M E N T   O F   T I M E",
           0xdab986, true, true);
    const wchar_t *home[] = {L"게임 시작", L"환경설정", L"게임 종료"};
    const wchar_t *options[] = {L"게임 음향", L"마우스 감도", L"돌아가기"};
    for (int i = 0; i < 3; ++i) {
        float y = rowY(i);
        int color = m.choice == i ? dark : ivory;
        r.text(127, y - 16, m.settings ? 18.f : 22.f, m.settings ? options[i] : home[i], color, true);
        if (!m.settings)
            r.text(377, y - 15, 21, m.choice == i ? L"→" : L"·", color, true, true);
        else if (i == 0)
            r.text(357, y - 14, 18, m.muted ? L"꺼짐" : L"켜짐", color, true, true);
        else if (i == 1)
            r.text(245, y - 13, 17, std::to_wstring(m.sensitivity), color, true, true);
        else if (i == 2)
            r.text(362, y - 12, 16, L"Esc", color, true, true);
    }
    r.text(363, 582, 17, L"GitHub  ↗", m.choice == 3 ? dark : ivory, true, true);
    r.panel(805, 648, 425, 43, 6, 0x051318, .83f);
    r.text(1017, 659, 15,
           m.settings ? L"↑ ↓   선택       ← →   조절       Esc   돌아가기"
                      : L"↑ ↓   선택       Enter   확인       M   음향",
           ivory, true, true);
}
} // namespace dot
