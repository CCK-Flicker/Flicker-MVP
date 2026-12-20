#include "Art.h"
#include "../../native/Help.h"
namespace dot::stage2 {
namespace {
constexpr int blue = 0x67baff, amber = 0xffa659, white = 0xf5f4e9, ink = 0x08171d, muted = 0xa2b3b9;
void transition(Renderer &r, int tick) {
    float alpha = ease(tick / 45.f) * ease((Room::fadeTicks - tick) / 55.f);
    constexpr int light = 0xf4f1e5;
    r.rect(0, 0, 1280, 720, light, alpha);
    if (tick < 45 || tick > 95)
        return;
    float title = ease((tick - 45) / 13.f) * ease((95 - tick) / 13.f);
    r.text(640, 311, 56, L"STAGE 2", ink, true, true);
    r.rect(592, 402, 96, 2, enamel);
    r.rect(0, 0, 1280, 720, light, 1 - title);
}
} // namespace
void Room::overlay(Renderer &r) const {
    auto center = [&](float y, float size, const Str &text, int color = white) {
        r.text(640, y + 1, size, text, ink, true, true);
        r.text(640, y, size, text, color, true, true);
    };
    if (intro)
        transition(r, fadeTicks - intro);
    if (descent)
        r.rect(0, 0, 1280, 720, ink, .93f * ease((descent - 19) / 86.f));
    if (paused || finished()) {
        if (!descent)
            r.rect(0, 0, 1280, 720, ink, .87f);
        center(202, 15, L"시 간 관 리 국     /     0 2", muted);
        center(246, 41, paused ? L"일시 정지" : L"스테이지 2 완료");
        if (paused) {
            if (!intro && !descent && page == Page::Game)
                help.draw(r, help.open ? hint() : Str{});
            center(333, 16, L"좌클릭   과거       우클릭   미래       F   꾹 누르기       E   상호작용");
            center(368, 16, L"WASD   이동       Esc   선택 취소 / 계속하기", muted);
        }
        center(432, 16, L"R   다시 시작      F1   시작 화면      M   음향      Q   종료");
        return;
    }
    if (intro || descent)
        return;
    if (page != Page::Game) {
        r.rect(0, 0, 1280, 720, ink, .68f);
        if (page == Page::Guide) {
            r.panel(314, 139, 652, 436, 5, paper);
            r.text(369, 187, 16,
                   L"시 간 관 리 국     /     시설관리부                                       02",
                   enamel, true);
            r.rect(369, 224, 542, 2, enamel);
            r.text(369, 247, 29, L"비상 운전 인수인계서", ink, true);
            r.text(369, 320, 18, L"냉각관 누수로 얼어붙은 비상 열쇠를 해동실로 옮겼습니다.", ink);
            r.text(369, 361, 18, L"해동기 전원팩과 오늘의 출입번호표는 세척실에 있습니다.", ink);
            r.rect(369, 442, 542, 1, enamel);
            r.text(640, 472, 20, L"←  세척실              하강 승강장              해동실  →", enamel,
                   true, true);
        } else {
            r.panel(404, 225, 472, 245, 6, ink, .96f);
            bool pad = page == Page::Keypad;
            center(264, 19,
                   pad                 ? L"해동실  /  출입번호"
                   : page == Page::Tag ? L"눈송이  /  해동실 출입번호"
                                       : L"물방울  /  필터 교체일",
                   mint);
            Str digits = pad ? pin : page == Page::Tag ? L"472" : L"05. 17";
            while (digits.size() < 3)
                digits += L"_";
            center(311, 46, digits);
            if (pad)
                center(399, 16,
                       tag ? L"회수한 번호표   472     ·     숫자 키로 입력"
                           : L"숫자 키로 입력     ·     세척실 당직자 관리",
                       muted);
            else
                center(399, 16,
                       page == Page::Tag ? L"파란 끈이 끊어진 표찰이다." : L"이건 여과조 점검 기록이다.",
                       muted);
        }
        center(628, 15, L"Esc   닫기", muted);
        return;
    }
    help.draw(r, help.open ? hint() : Str{});
    if (help.open)
        return;

    // Room signs are projected onto the lintels. Hide their backs and occluded faces.
    auto label = [&](V p, V normal, const Str &text, float h) {
        V d = p - view.eye;
        float z = scalar(d, view.forward());
        if (z < .3f || scalar(d.unit(), normal) > -.49f)
            return;
        for (const auto &w : walls)
            if (w.id != 3 && w.intersect(view.eye, d.unit()) < d.length() - .03f)
                return;
        float f = 360 / tanf(view.fov * pi / 360) / z;
        float size = clamp(h * f, 10, 46);
        r.text(640 + scalar(d, view.right()) * f * r.sy / r.sx,
               360 - scalar(d, view.up()) * f - size * .67f, size, text, white, true, true);
    };
    label({0, 2.755f, 2.683f}, {0, 0, -1}, L"▼    하 강 승 강 장", .128f);
    label({-3.782f, 2.755f, 0}, {1, 0, 0}, L"01    세 척 실", .132f);
    label({3.782f, 2.755f, 0}, {-1, 0, 0}, L"02    해 동 실", .132f);
    float aimDistance;
    Target t = aim(12, &aimDistance);
    if (t != None && aimDistance <= 3.f) {
        const auto hitBox = box(t);
        const V point = hitBox.c + V{0, hitBox.d.y * .5f + .08f, 0};
        const V d = point - view.eye;
        const float z = scalar(d, view.forward());
        if (z > .035f) {
            const float scale = 360.f / (tanf(view.fov * pi / 360.f) * z);
            const float x = 640.f + scalar(d, view.right()) * scale * r.sy / r.sx;
            const float y = 360.f - scalar(d, view.up()) * scale;
            const float left = clamp(x - 183.f, 16.f, 898.f);
            const float top = clamp(y - 67.f, 16.f, 496.f);
            r.panel(left, top, 366, 59, 6, ink, .93f);
            r.text(left + 13, top + 7, 15, items[t].name, muted, true);
            r.text(left + 13, top + 30, 16, description(t), white);
        }
    }
    bool marked = t != None && (t == past || t == future);
    r.reticle(marked ? (t == past ? blue : amber) : white, t != None);
    if (noticeTime > 0)
        center(404, 16, notice);
    else if (!flowing && t != None && aim() == t)
        center(394, 14, Str(L"[ E ]   ") + items[t].name);
    if (past == None && future == None)
        return;
    r.panel(28, 565, 318, 127, 5, ink, .9f);
    auto slot = [&](float y, Target id, int color, const wchar_t *name) {
        r.rect(44, y + 4, 3, 14, color, id == None ? .36f : 1.f);
        r.text(57, y, 15, name, color, true);
        r.text(112, y, 15, id == None ? L"—" : items[id].name, white, true);
        if (id != None) {
            const float amount = float(age[id]) / duration;
            r.rect(229, y + 9, 57, 4, muted, .25f);
            r.rect(229, y + 9, 57 * amount, 4, color);
            r.text(312, y + 1, 13, num(age[id] * 100 / duration) + L"%", color, true, true);
        }
    };
    slot(580, past, blue, L"과거");
    slot(611, future, amber, L"미래");
    r.rect(44, 645, 286, 1, muted, .28f);
    if (past != None && future != None)
        r.text(45, 655, 15,
               flowing ? L"시간 전송 중    ·    F를 떼면 멈춤" : L"[ F ]   꾹 눌러 시간 전송",
               flowing ? blue : white, true);
    else
        r.text(45, 655, 14, L"좌클릭   과거      우클릭   미래", muted);
}
} // namespace dot::stage2
