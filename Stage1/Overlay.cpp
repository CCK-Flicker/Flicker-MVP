#include "Room.h"
namespace dot::stage1 {
namespace {
constexpr int cyan = 0x62f3df, amber = 0xffb164, paper = 0xf5f4e9, ink = 0x08171d, muted = 0xb8ccd0;
}
void Room::overlay(Renderer &r) const {
    auto panel = [&](float x, float y, float w, float h, float radius, int color, float opacity = 1) {
        r.brush->SetColor(D2D1::ColorF(color, opacity));
        r.canvas->FillRoundedRectangle({{x, y, x + w, y + h}, radius, radius}, r.brush.Get());
    };
    auto center = [&](float y, float size, Str text, int color = paper) {
        r.text(640, y + 1, size, text, ink, true, true);
        r.text(640, y, size, text, color, true, true);
    };
    auto strip = [&](float y, Str text, int color = paper) {
        float w = 42;
        for (auto c : text)
            w += c == ' ' ? 6.f : c < 128 ? 11.f : 17.f;
        panel(640 - w / 2, y - 6, w, 36, 6, ink, .86f);
        center(y, 17, text, color);
    };
    if (paused || state == Stage1Completed) {
        r.rect(0, 0, 1280, 720, ink, .81f);
        center(259, 16, L"시 간 관 리 국     /     0 1", cyan);
        center(303, 41, paused ? L"일시 정지" : L"첫 번째 방을 나왔다");
        center(407, 17,
               paused ? L"Esc   계속하기        R   처음부터        Q   종료"
                      : L"R   다시 플레이        Q   종료");
        center(457, 15, L"F2   프롤로그로 돌아가기      M   음향", cyan);
        return;
    }
    auto label = [&](V pos, float size, Str text, int color) {
        const auto &cam = r.camera;
        V d = pos - cam.eye;
        float z = scalar(d, cam.forward());
        if (z < .18f || scalar(d.unit(), {0, 0, 1}) < .42f)
            return;
        float f = 360 / tanf(cam.fov * pi / 360) / z;
        float font = clamp(size * f, 11, 39);
        float x = 640 + scalar(d, cam.right()) * f * r.sy / r.sx, y = 360 - scalar(d, cam.up()) * f;
        r.text(x, y - font * .68f, font, text, color, true, true);
    };
    if (state >= Pair2Completed)
        label({1.04f, 1.237f, 2.36f}, .063f, L"서랍을 열어..", ink);
    if (photo) {
        strip(649, L"[Esc] 사진 닫기");
        return;
    }
    if (!drawer && state >= Pair1Completed)
        label({2.43f, .85f, 1.909f}, .096f, num(int(ceilf(10 * (1 - progress(S1_Frame))))) + L"%",
              state < Pair2Completed ? amber : paper);
    int chapter = state < TomatoConsumed ? 1 : state < DrawerOpened ? 2 : 3;
    const wchar_t *title = chapter == 1 ? L"조명과 음식" : chapter == 2 ? L"잠긴 서랍" : L"퇴실";
    panel(28, 26, 224, 72, 8, ink, .87f);
    r.text(45, 35, 30, L"01", paper, true);
    for (int i = 0; i < 3; ++i)
        r.rect(47 + 13.f * i, 81, 10, 3, i < chapter ? cyan : 0x3d565a);
    r.rect(99, 41, 1, 42, muted, .32f);
    r.text(116, 36, 13, L"첫 번째 방", cyan, true);
    r.text(115, 55, 20, title, paper, true);
    if (time < 12) {
        float opacity = clamp(12 - time);
        panel(911, 26, 341, 38, 7, ink, .8f * opacity);
        auto key = [&](float x, float w, Str cap, Str action) {
            panel(x, 34, w, 22, 4, muted, .2f * opacity);
            r.text(x + w * .5f, 35, 13, cap, paper, true, true);
            r.text(x + w + 9, 35, 14, action, paper);
        };
        key(924, 54, L"WASD", L"이동");
        key(1032, 36, L"Esc", L"취소 / 정지");
        key(1162, 23, L"R", L"초기화");
    }
    Target target = aim();
    bool pair = active() != None;
    bool hot = pair && (target == active() || target == active() + 1);
    int color = hot ? (target == active() ? cyan : amber) : paper;
    float radius = hot ? 10.f : 7.f;
    for (int pass = 0; pass < 2; ++pass) {
        float pad = pass ? 0.f : 1.f;
        int tint = pass ? color : ink;
        for (float side : {-1.f, 1.f}) {
            r.rect(638 + side * radius - pad, 359 - pad, 4 + pad * 2, 2 + pad * 2, tint);
            r.rect(639 - pad, 358 + side * radius - pad, 2 + pad * 2, 4 + pad * 2, tint);
        }
        r.rect(639 - pad, 359 - pad, 2 + pad * 2, 2 + pad * 2, tint);
    }
    if (noticeTime > 0)
        strip(555, notice);
    else if (time < 5.5f && state == Wake && past == None && future == None)
        strip(555, L"아 배가 너무 고파.. 불빛은 어딨지?");
    else if (target == S1_DrawerBattery && state == TomatoConsumed && !transfer) {
        strip(555, L"배터리 잔량이 10%야. 미래로 보내면 전원이 꺼질까?");
    }
    if (target == S1_Frame && state >= Pair2Completed && !transfer)
        strip(394, L"[E] 사진 확대");
    if (pair) {
        panel(336, 596, 608, 98, 10, ink, .93f);
        r.rect(354, 649, 572, 1, muted, .2f);
        for (int i = 0; i < 2; i++) {
            Target slot = i ? future : past;
            int col = i ? amber : cyan;
            float x = i ? 676.f : 354.f;
            bool picked = slot != None;
            auto id = picked ? slot : Target(active() + i);
            if (picked || target == id)
                panel(x - 7, 604, 264, 38, 5, col, picked ? .18f : .08f);
            // Indicate the mouse button even before the first selection.
            panel(x + 4, 611, 16, 24, 7, col);
            panel(x + 6, 613, 12, 20, 5, ink);
            panel(x + (i ? 13 : 5), 612, 6, 10, 2, col);
            r.text(x + 31, 612, 15, i ? L"미래" : L"과거", col, true);
            r.rect(x + 76, 615, 1, 16, col, .5f);
            r.text(x + 91, 611, 17, items[id].name, paper, true);
            panel(x + 235, 616, 14, 14, 7, col, picked ? 1.f : .54f);
            panel(x + 237, 618, 10, 10, 5, ink);
            if (picked)
                panel(x + 239, 620, 6, 6, 3, col);
        }
        panel(624, 607, 32, 32, 6, valid() ? paper : muted, valid() ? 1.f : .14f);
        r.text(640, 611, 17, L"F", valid() ? ink : muted, true, true);
        if (transfer) {
            float w = 286.f * transfer / duration;
            r.rect(640 - w, 648, w, 3, cyan);
            r.rect(640, 648, w, 3, amber);
            center(659, 16, L"시간 이동 중     " + num(transfer * 100 / duration) + L"%");
        } else if (valid())
            center(659, 16, L"F를 눌러 시간을 옮기세요.", cyan);
        else if (past != None && future != None)
            center(659, 16, L"방향이 반대입니다. Esc로 선택을 취소하세요.", amber);
        else if (past != None || future != None)
            center(659, 16, past == None ? L"과거로 보낼 대상을 좌클릭하세요."
                                        : L"미래로 보낼 대상을 우클릭하세요.");
        else
            center(659, 16, chapter == 1   ? L"전선을 좌클릭하고 토마토를 우클릭하세요."
                            : chapter == 2 ? L"오른쪽 책상에서 두 대상을 선택하세요."
                                           : L"서랍과 출구의 도어록을 확인하세요.", muted);
        if (hot && !transfer && !valid())
            strip(394,
                  Str(target == active() ? L"좌클릭   과거   /   " : L"우클릭   미래   /   ") +
                      items[target].name,
                  color);
    } else {
        const wchar_t *action = state == Pair1Completed ? L"[E] 익은 토마토 먹기"
                                : state == Pair2Completed
                                    ? (drawer ? L"서랍을 여는 중" : L"[E] 서랍 열기")
                                : state == Pair3Completed ? L"[E] 사원증 획득"
                                : state == CardCollected  ? L"[E] 문 옆 도어록에 사원증 태그"
                                                          : L"열린 출구를 통과하세요.";
        strip(645, action);
    }
}
} // namespace dot::stage1
