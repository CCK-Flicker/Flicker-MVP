#include "Room.h"
namespace dot::stage1 {
namespace {
constexpr int cyan = 0x62f3df, amber = 0xffb164, paper = 0xe3f2f4, ink = 0x07121d;
}
void Room::overlay(Renderer &r) const {
    auto center = [&](float y, float size, Str text, int color = paper) {
        r.text(640, y + 1, size, text, ink, true, true);
        r.text(640, y, size, text, color, true, true);
    };
    auto strip = [&](float y, Str text, int color = paper) {
        float w = std::max(220.f, 19.f * text.size() + 48);
        r.rect(640 - w / 2, y - 7, w, 39, ink, .86f);
        center(y, 18, text, color);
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
    r.rect(31, 29, 219, 62, ink, .83f);
    r.rect(31, 29, 3, 62, cyan);
    r.text(49, 36, 13, L"STAGE   1 - " + num(chapter) + L"    /    첫 번째 방", cyan, true);
    r.text(48, 54, 21, title, paper, true);
    r.rect(895, 30, 354, 34, ink, .76f);
    r.text(912, 37, 14, L"WASD   이동      Esc   취소 / 정지      R   초기화", paper, true);
    Target target = aim();
    bool pair = active() != None;
    bool hot = pair && (target == active() || target == active() + 1);
    int color = hot ? (target == active() ? cyan : amber) : paper;
    for (float side : {-1.f, 1.f}) {
        r.rect(639 + side * 7, 359, 3, 2, color);
        r.rect(639, 359 + side * 7, 2, 3, color);
    }
    r.rect(639, 359, 2, 2, color);
    if (time < 5.5f && state == Wake && past == None && future == None && noticeTime <= 0)
        strip(496, L"아 배가 너무 고파.. 불빛은 어딨지?");
    if (noticeTime > 0)
        strip(497, notice);
    else if (target == S1_DrawerBattery && state == TomatoConsumed && !transfer) {
        strip(449, L"배터리가 10% 남았습니다..");
        strip(493, L"미래로 돌리면 배터리가 꺼질 수도..?");
    }
    if (target == S1_Frame && state >= Pair2Completed && !transfer)
        strip(394, L"[E] 사진 확대");
    if (pair) {
        for (int i = 0; i < 2; i++) {
            Target slot = i ? future : past;
            int col = i ? amber : cyan;
            float x = i ? 646.f : 300.f;
            r.rect(x, 565, 334, 51, ink, .91f);
            r.rect(x, 565, 334, 2, col);
            Str role = i ? L"우클릭   미래" : L"좌클릭   과거";
            Str name = items[slot == None ? active() + i : slot].name;
            r.text(x + 167, 579, 17, role + L"   /   " + name + (slot == None ? L"" : L"  ✓"), col, true,
                   true);
        }
        if (transfer) {
            r.rect(300, 627, 680, 4, ink);
            r.rect(300, 627, 680.f * transfer / duration, 4, cyan);
            strip(650, L"시간 이동 중");
        } else if (valid())
            strip(648, L"[F] 시간을 이동합니다.");
        else if (past != None && future != None)
            strip(648, L"방향이 반대입니다. [Esc] 선택 취소");
        else if (past != None || future != None)
            strip(648, L"반대 방향으로 움직일 대상을 선택하세요.");
        else
            strip(648, chapter == 1   ? L"두 대상을 조준해 선택한 뒤 [F]를 누르세요."
                       : chapter == 2 ? L"오른쪽 책상에서 두 대상을 선택하세요."
                                      : L"서랍과 출구의 도어록을 확인하세요.");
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
