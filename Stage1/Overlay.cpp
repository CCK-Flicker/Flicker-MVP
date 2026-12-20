#include "Room.h"
#include "../native/Help.h"
namespace dot::stage1 {
namespace {
constexpr int blue = 0x67baff, amber = 0xffa659, paper = 0xf5f4e9, ink = 0x08171d, muted = 0xa2b3b9;
}
void Room::overlay(Renderer &r) const {
    auto center = [&](float y, float size, const Str &text, int color = paper) {
        r.text(640, y + 1, size, text, ink, true, true);
        r.text(640, y, size, text, color, true, true);
    };
    if (paused || finished()) {
        r.rect(0, 0, 1280, 720, ink, .87f);
        center(202, 15, L"시 간 관 리 국     /     0 1", muted);
        center(246, 41, paused ? L"일시 정지" : L"스테이지 1 완료");
        if (paused) {
            if (awake() && !inspecting)
                help.draw(r, help.open ? hint() : Str{});
            center(333, 16, L"좌클릭   과거       우클릭   미래       F   꾹 누르기       E   상호작용");
            center(368, 16, L"WASD   이동       Esc   선택 취소 / 계속하기", muted);
        }
        center(432, 16, L"R   다시 시작      F1   시작 화면      M   음향      Q   종료");
        return;
    }
    if (!awake())
        return;
    if (inspecting) {
        center(649, 15, L"Esc   닫기", muted);
        return;
    }
    help.draw(r, help.open ? hint() : Str{});
    if (help.open)
        return;
    if (auto line = dialogue()) {
        r.panel(452, 599, 376, 52, 5, ink, .85f);
        center(610, 21, line);
    }
    if (!drawer && (ready(S1_Wire) || past == S1_DrawerBattery || future == S1_DrawerBattery)) {
        const auto &cell = layout.item(S1_DrawerBattery);
        V d = cell.point({.35f, .04f, -.131f}) - r.camera.eye;
        float z = scalar(d, r.camera.forward());
        if (z > .18f && scalar(d.unit(), turnY({0, 0, 1}, cell.turns)) > .42f) {
            float f = 360 / tanf(r.camera.fov * pi / 360) / z;
            float font = clamp(.096f * f, 11, 39);
            r.text(640 + scalar(d, r.camera.right()) * f * r.sy / r.sx,
                   360 - scalar(d, r.camera.up()) * f - font * .68f, font,
                   num(int(ceilf(10 * (1 - progress(S1_DrawerBattery))))) + L"%",
                   !ready(S1_DrawerBattery) ? amber : paper, true, true);
        }
    }
    Target target = aim(12.f);
    bool marked = target != None && (target == past || target == future);
    r.reticle(marked ? (target == past ? blue : amber) : paper, target != None);
    if (noticeTime > 0)
        center(404, 16, notice);
    else if (!flowing && target != None && aim() == target && state != CardTagged &&
             !(drawer && drawer < slide)) {
        bool usable = (target == S1_Tomato && ready(target)) ||
                      (target == S1_Frame && ready(target)) ||
                      target == S1_DrawerBattery || target == S1_EmployeeCard || target == S1_DoorIce;
        if (usable)
            center(394, 14, L"[ E ]");
    }
    if (past == None && future == None)
        return;

    // Each gauge shows time held by that prop, independent of its partner.
    r.panel(28, 565, 318, 127, 5, ink, .9f);
    auto slot = [&](float y, Target id, int col, const wchar_t *label) {
        r.rect(44, y + 4, 3, 14, col, id == None ? .36f : 1.f);
        r.text(57, y, 15, label, col, true);
        r.text(112, y, 15, id == None ? L"—" : layout.item(id).prop->name, paper, true);
        if (id != None) {
            float amount = float(age[id]) / duration;
            r.rect(229, y + 9, 57, 4, muted, .25f);
            r.rect(229, y + 9, 57 * amount, 4, col);
            r.text(312, y + 1, 13, num(age[id] * 100 / duration) + L"%", col, true, true);
        }
    };
    slot(580, past, blue, L"과거");
    slot(611, future, amber, L"미래");
    r.rect(44, 645, 286, 1, muted, .28f);
    if (past != None && future != None)
        r.text(45, 655, 15, flowing ? L"시간 전송 중    ·    F를 떼면 멈춤" : L"[ F ]   꾹 눌러 시간 전송",
               flowing ? blue : paper, true);
    else
        r.text(45, 655, 14, L"좌클릭   과거      우클릭   미래", muted);
}
} // namespace dot::stage1
