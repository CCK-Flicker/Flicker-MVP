#include "Room.h"
#include "../native/Renderer.h"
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
        center(202, 15, L"시 간 관 리 국     /     0 2", muted);
        center(246, 41, paused ? L"일시 정지" : L"두 번째 방을 나왔다");
        if (paused) {
            center(333, 16, L"좌클릭   과거       우클릭   미래       F   전송       E   상호작용");
            center(368, 16, L"WASD   이동       Esc   선택 취소 / 계속하기", muted);
        }
        center(432, 16, L"R   다시 시작      F1   시작 화면      M   음향      Q   종료");
        return;
    }
    if (inspecting) {
        center(649, 15, L"Esc   닫기", muted);
        return;
    }
    if (!drawer && state >= Pair1Completed) {
        const auto &cell = layout.item(S1_DrawerBattery);
        V d = cell.point({.35f, .04f, -.131f}) - r.camera.eye;
        float z = scalar(d, r.camera.forward());
        if (z > .18f && scalar(d.unit(), turnY({0, 0, 1}, cell.turns)) > .42f) {
            float f = 360 / tanf(r.camera.fov * pi / 360) / z;
            float font = clamp(.096f * f, 11, 39);
            r.text(640 + scalar(d, r.camera.right()) * f * r.sy / r.sx,
                   360 - scalar(d, r.camera.up()) * f - font * .68f, font,
                   num(int(ceilf(10 * (1 - progress(S1_DrawerBattery))))) + L"%",
                   state < Pair2Completed ? amber : paper, true, true);
        }
    }
    Target target = aim(12.f);
    bool marked = target != None && (target == past || target == future);
    r.reticle(marked ? (target == past ? blue : amber) : paper, target != None);
    if (noticeTime > 0)
        center(404, 16, notice);
    else if (!transfer && target != None && aim() == target && state != CardTagged &&
             !(drawer && drawer < slide)) {
        bool usable = (target == S1_Tomato && state == Pair1Completed) ||
                      (target == S1_Frame && state >= Pair2Completed) ||
                      target == S1_DrawerBattery || target == S1_EmployeeCard || target == S1_DoorIce;
        if (usable)
            center(394, 14, L"[ E ]");
    }
    if (past == None && future == None)
        return;

    // Show only what the player marked. Neither the labels nor the dial test the answer.
    r.panel(28, 604, 302, 88, 5, ink, .84f);
    auto slot = [&](float y, Target id, int col, const wchar_t *label) {
        r.rect(44, y + 4, 3, 14, col, id == None ? .36f : 1.f);
        r.text(57, y, 15, label, col, true);
        r.text(112, y, 15, id == None ? L"—" : layout.item(id).prop->name, paper, true);
    };
    slot(619, past, blue, L"과거");
    slot(650, future, amber, L"미래");
    if (transfer) {
        r.rect(28, 689, 302.f * transfer / duration, 3, paper);
        r.text(289, 637, 14, num(transfer * 100 / duration) + L"%", paper, true, true);
    } else if (past != None && future != None) {
        r.panel(273, 631, 32, 32, 4, muted, .22f);
        r.text(289, 636, 16, L"F", paper, true, true);
    }
}
} // namespace dot::stage1
