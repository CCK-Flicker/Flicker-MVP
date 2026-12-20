#pragma once
#include "Renderer.h"
namespace dot {
inline void Help::draw(Renderer &r, const Str &hint) const {
    constexpr int base = 0x08171d, cool = 0x79c7ff, white = 0xf5f4e9, grey = 0xbacdd4;
    r.panel(28, 24, 168, 44, 5, hover || open ? 0x153752 : base, .93f);
    r.rect(28, 31, 3, 30, cool);
    r.panel(41, 34, 24, 24, 4, cool, .19f);
    r.text(53, 36, 14, L"H", cool, true, true);
    r.text(75, 33, 17, L"Help", white, true);
    r.text(123, 37, 12, open ? L"닫기" : cursor ? L"클릭" : L"Tab 커서", grey, true);
    if (!open)
        return;
    r.panel(28, 76, 510, 121, 6, base, .97f);
    r.text(48, 91, 14, L"다음 행동", cool, true);
    r.text(48, 119, 16, hint, white, true);
    r.rect(48, 155, 468, 1, grey, .21f);
    r.text(48, 164, 13, L"H  /  Esc   닫기", grey, true);
}
} // namespace dot
