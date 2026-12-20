#include "Room.h"
#include "../native/Help.h"
namespace dot::stage1 {
namespace {
constexpr int blue = 0x67baff, amber = 0xffa659, paper = 0xf5f4e9, ink = 0x08171d, muted = 0xa2b3b9;

const wchar_t *description(const Room &room, Target id) {
    const bool changed = room.ready(id);
    switch (id) {
    case S1_Wire: return changed ? L"전선이 이어져 전기가 흐른다." : L"전선이 끊겨 구리 가닥이 드러나 있다.";
    case S1_Tomato: return changed ? L"방울토마토가 빨갛게 익었다." : L"화분에 아직 덜 익은 방울토마토가 달려 있다.";
    case S1_Frame: return changed ? L"유리가 온전하고 붉은 글씨가 보인다." : L"액자의 유리가 깨져 있다.";
    case S1_DrawerBattery: return changed ? L"배터리가 방전됐다." : L"서랍 잠금장치에 배터리가 연결돼 있다.";
    case S1_EmployeeCard: return changed ? L"사원증이 한 장으로 이어졌다." : L"사원증이 두 조각으로 부러져 있다.";
    case S1_DoorIce: return changed ? L"얼음이 녹아 단말기가 드러났다." : L"얼음이 출입문 단말기를 뒤덮고 있다.";
    case S1_Clock: return L"시간을 받아 두거나, 저장한 시간을 내보낼 수 있다.";
    default: return L"";
    }
}

void describe(Renderer &r, const Room &room, Target id) {
    const auto &slot = room.layout.item(id);
    V point = slot.point({0, slot.prop->hitSize.y * .5f + .08f, 0});
    if (id == S1_DrawerBattery)
        point = slot.point({.35f, .23f, -.13f});
    const Camera &cam = r.camera;
    const V d = point - cam.eye;
    const float z = scalar(d, cam.forward());
    if (z <= .035f)
        return;
    const float scale = 360.f / (tanf(cam.fov * pi / 360.f) * z);
    const float x = 640.f + scalar(d, cam.right()) * scale * r.sy / r.sx;
    const float y = 360.f - scalar(d, cam.up()) * scale;
    const float width = id == S1_Clock ? 418.f : 366.f;
    const float height = id == S1_Clock ? 80.f : 59.f;
    const float left = clamp(x - width * .5f, 16.f, 1264.f - width);
    const float top = clamp(y - height - 8.f, 16.f, 555.f - height);
    r.panel(left, top, width, height, 6, ink, .93f);
    r.text(left + 13, top + 7, 15, slot.prop->name, muted, true);
    r.text(left + 13, top + 30, 16, description(room, id), paper);
    if (id == S1_Clock) {
        const int tenths = (room.age[id] + 3) / 6;
        const Str balance = num(tenths / 10) + L"." + num(tenths % 10);
        r.text(left + 13, top + 53, 14, L"저장된 시간   " + balance + L" / " + num(Room::capacity(id) / 60) + L"초",
               blue, true);
    }
}
}
void Room::overlay(Renderer &r) const {
    auto center = [&](float y, float size, const Str &text, int color = paper) {
        r.text(640, y + 1, size, text, ink, true, true);
        r.text(640, y, size, text, color, true, true);
    };
    if (state == Stage1Completed) {
        const float reveal = ease(clearTicks / 14.f);
        const float fade = ease(float(clearTicks - clearHold) / fadeOut);
        r.rect(0, 0, 1280, 720, ink, .62f * reveal);
        const float lift = 10.f * (1 - reveal);
        center(279 + lift, 16, L"STAGE  01", 0x87e7d9);
        center(303 + lift, 60, L"CLEAR");
        r.rect(640 - 48 * reveal, 402, 96 * reveal, 2, 0x52f2dc);
        r.rect(0, 0, 1280, 720, 0, fade);
        return;
    }
    if (paused) {
        r.rect(0, 0, 1280, 720, ink, .87f);
        center(202, 15, L"시 간 관 리 국     /     0 1", muted);
        center(246, 41, L"일시 정지");
        if (awake() && !inspecting)
            help.draw(r, help.open ? hint() : Str{});
        center(333, 16, L"좌클릭   과거       우클릭   미래       F   꾹 누르기       E   상호작용");
        center(368, 16, L"WASD   이동       Esc   선택 취소 / 계속하기", muted);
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
    float aimDistance;
    Target target = aim(12.f, &aimDistance);
    if (target != None && aimDistance <= 3.f)
        describe(r, *this, target);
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
            float amount = float(age[id]) / capacity(id);
            r.rect(229, y + 9, 57, 4, muted, .25f);
            r.rect(229, y + 9, 57 * amount, 4, col);
            r.text(312, y + 1, 13, num(age[id] * 100 / capacity(id)) + L"%", col, true, true);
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
