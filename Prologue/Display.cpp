#include "Map.h"
namespace dot {
Str Map::hint() const {
    V p = player.p;
    if (train())
        return L"Space   다음 풍경으로";
    if (terminal && !seat())
        return L"E   의자에 앉기";
    if (ready()) {
        if (tx.active())
            return L"전송 중";
        if (tx.paired() && tx.limit(pair) > 0)
            return L"E   시간 전송";
        if (tx.paired())
            return L"R   선택을 지우고 방향을 바꾸세요";
        return L"왼쪽 버튼으로 청록색, 오른쪽 버튼으로 주황색 장치를 조준해 선택하세요";
    }
    if (place == Place::Service) {
        if (!tool)
            return p.z < 18 ? L"바닥선을 따라 비상 정비실로 이동"
                            : L"왼쪽 작업대에 접근  /  E   전송기 수령";
        if (p.z < 32)
            return L"오른쪽 화물 출입구로 이동";
        if (p.z > 64)
            return L"E   정제동 급행 탑승";
        if (p.z < 47)
            return L"승강문 통과  /  철교 접근";
        return L"철교 건너 열차 앞  /  E   탑승";
    }
    if (place == Place::Works)
        return (p - point(2, 25)).length() < 3 ? L"E   거주동 순환선 탑승"
               : p.z > 17                      ? L"종점 표지 아래 두 문에 접근하세요"
                                               : L"정제 장치 왼편으로 돌아 반대편 승강장으로 이동";
    if (p.z < 16)
        return L"중앙 통로 폐쇄  /  오른쪽 우회로";
    if (p.z < 30)
        return L"관찰 통로로 이동";
    return L"중앙 의자 옆  /  E   단말기 확인";
}
Str Map::line() const {
    auto t = elapsed;
    if (place == Place::Service && t < 6)
        return L"윤재현 기술자님. 전 직원은 식사를 마치고 지정 구역으로 이동하십시오.";
    if (place == Place::Rail && t > 17 && t < 25)
        return L"여러분의 희생으로 인류의 내일이 이어집니다.";
    if (place == Place::Parallel) {
        if (t < 4)
            return L"오른쪽 창에 객실 불빛이 비친다.";
        if (t > 10)
            return t < 11.5f   ? L"윤재현 기술자님."
                   : t < 14.6f ? L"현재 관측하신 현상은 시간 누출로 인한 일시적인 시각 장애입니다."
                               : L"업무에 집중하십시오.";
    }
    if (place == Place::Recall) {
        if (t < 10)
            return L"";
        if (t < 20)
            return L"1,847번째 개체. 정상입니다.";
        if (t < 30)
            return t < 25 ? L"가족 기억은 기존 데이터를 그대로 사용합니까?"
                          : L"그래. 지난번 것과 동일하게.";
        if (t < 40)
            return t < 35 ? L"원자로 안정화 완료." : L"소모된 개체는 교체하십시오.";
        if (t < 50)
            return t < 43   ? L"내가 다 기억할 거야."
                   : t < 46 ? L"너희가 무슨 짓을 했는지 전부 기억할 거라고!"
                            : L"전에도 그렇게 말씀하셨습니다.";
        if (t > 52 && t < 56)
            return t < 53   ? L"윤재현 기술자님."
                   : t < 54 ? L"응답하십시오."
                            : L"현재 원자로의 붕괴까지 6시간 14분 남았습니다.";
    }
    return {};
}
void Map::draw(Renderer &r, const wchar_t *file) {
    auto &s = r.scene;
    for (auto &pass : s.data)
        for (auto &m : pass)
            m.clear();
    s.labels.clear();
    s.tag = 0;
    s.pass = Opaque;
    s.alpha = 1;
    geometry(s);
    float palette = train()                                               ? 4.f
                    : final() && elapsed >= 57                            ? 7.f
                    : seat() || (cam.eye.z >= 33 && place == Place::Ward) ? 6.f
                    : place == Place::Ward                                ? 5.f
                                                                          : 3.f;
    Camera view = cam;
    if (place == Place::Parallel) {
        float f = ease((elapsed - 1) / 2) * (1 - ease((elapsed - 8) / 2));
        view.yaw += 1.56f * f;
        view.fov -= f * 25;
    }
    r.renderScene(view, view.eye + view.forward() * 7, palette, time, [&] { overlay(r); }, file);
}
void Map::overlay(Renderer &r) {
    auto text = [&](float x, float y, float size, Str str, int col = 0xe4e5d8, bool center = false) {
        r.text(x + 1, y + 1, size, str, 0x050a0c, true, center);
        r.text(x, y, size, str, col, true, center);
    };
    auto center = [&](float y, float size, Str str, int col = 0xe4e5d8) {
        text(640, y, size, str, col, true);
    };
    auto panel = [&](float x, float y, float w, float h, float a = .82f) {
        r.rect(x, y, w, h, 0x070e11, a);
    };
    float t = elapsed;
    if (final()) {
        if (place == Place::Title || t >= 60) {
            r.rect(0, 0, 1280, 720, 0, 1);
            if (place == Place::Title) {
                center(282, 60, L"시 간 관 리 국");
                center(383, 18, L"D E P A R T M E N T    O F    T I M E", 0x92a09c);
            }
        } else {
            if (t < 10)
                panel(0, 0, 1280, 720, ease((t - 4) / 4));
            if (t >= 10 && t < 20)
                r.rect(0, 0, 1280, 720, 0x083f45, .29f);
            panel(0, 0, 1280, 63, 1);
            panel(0, 641, 1280, 80, 1);
            center(665, 21, line());
            if (t >= 56 && t < 58) {
                center(438, 21, L"기억 삭제 시술 이전의 신경 활동 감지.");
                center(478, 25, L"개체 JH-037-1847의 자아 각성 확인.", red);
            }
            if (t >= 58) {
                panel(0, 0, 1280, 720, .87f);
                center(293, 22, L"중앙 시간 원자로를 복구하십시오.", stone);
                r.rect(459, 308, 362 * ease((t - 58) * 2), 2, 0xf2efe1);
                if (t > 58.65f)
                    center(354, 32, L"그들이 빼앗은 시간을 되찾으십시오.");
            }
        }
    } else {
        for (auto &l : r.scene.labels) {
            V d = l.pos - r.camera.eye;
            float z = scalar(d, r.camera.forward());
            if (z < .4f || z > 11)
                continue;
            bool hidden = false;
            for (auto &b : solids)
                if (b.intersect(r.camera.eye, d.unit()) < d.length() - .28f) {
                    hidden = true;
                    break;
                }
            if (hidden)
                continue;
            float f = 360 / tanf(r.camera.fov * pi / 360) / z;
            float size = clamp(l.size * f, 10, 50);
            text(640 + scalar(d, r.camera.right()) * f * r.sy / r.sx,
                 360 - scalar(d, r.camera.up()) * f - size * .55f, size, l.text, l.color, true);
        }
        if (!train()) {
            panel(30, 28, 390, 66, .72f);
            r.rect(30, 28, 3, 66, rust);
            text(48, 36, 12, L"037    /    시설 정비         ·         TAB  배치도", 0x9bb1ad);
            text(48, 57, 18, L"중앙 시간 원자로를 복구하십시오.");
            if (place == Place::Service && (elapsed < 7 || cam.eye.z < 3)) {
                text(912, 76, 13, L"중앙 정비반   /   037", 0xadc6c4);
                text(912, 99, 19, L"윤재현    기술자");
            }
            int col = aim() < 0 ? white : aim() ? amber : cyan;
            r.rect(637, 357, 6, 6, col);
            if (ready()) {
                panel(30, 507, 371, 122);
                text(47, 520, 16, L"좌   ◀  " + (tx.past < 0 ? Str(L"역행 대상") : pair[tx.past].name),
                     cyan);
                text(47, 551, 16,
                     L"우   ▶  " + (tx.future < 0 ? Str(L"진행 대상") : pair[tx.future].name), amber);
                text(47, 589, 15,
                     L"휠  " +
                         num(tx.active()   ? tx.amount / 1000
                             : tx.paired() ? tx.limit(pair) / 1000
                                           : tx.unit) +
                         L"초     R  취소     " +
                         (tx.active()      ? L"진행 중"
                          : tx.limit(pair) ? L"E  실행 가능"
                                           : L"대기"));
                if (seat() && tx.limit(pair)) {
                    panel(226, 82, 828, 97);
                    center(95, 21, L"경고   /   해당 작업은 허가되지 않았습니다.", red);
                    center(132, 17,
                           L"기억 삭제 이전의 신경 상태를 복원할 경우 현재 개체의 인격 안정성을 보장할 "
                           L"수 없습니다.");
                }
            }
            if (terminal && !seat()) {
                panel(375, 169, 530, 350, .95f);
                center(201, 23, L"MEMORY ADJUSTMENT SYSTEM", cyan);
                const wchar_t *rows[] = {L"현재 대상        JH-037-1847", L"생체 연령        31년",
                                         L"개체 가동 기간   11일", L"기억 정합률      99.87%",
                                         L"삭제된 기억 영역   접근 제한"};
                for (int i = 0; i < 5; i++)
                    text(470, 263 + 41.f * i, 19, rows[i]);
            }
        } else if (place == Place::Rail && t > 15 && t < 26) {
            panel(938, 81, 263, 91);
            text(960, 90, 14, L"중앙 원자로  /  붕괴까지", casein);
            text(960, 111, 35, L"06 : 14 : " + two(60 - int(t)), red);
        }
        if (!line().empty()) {
            panel(140, 431, 1000, 46, .64f);
            center(441, 18, line());
        }
        panel(262, 652, 756, 42, .78f);
        center(662, 16, hint());
        if (chart && !rooms.empty()) {
            panel(0, 0, 1280, 720, .99f);
            text(226, 77, 21, L"시 설 배 치 도      /      037");
            float k = 482.f / (rooms.back().z2 - rooms.front().z1);
            auto x = [&](float a) { return 521.f + a * k; };
            auto y = [&](float z) { return 604.f - (z - rooms.front().z1) * k; };
            int j = 0;
            for (auto &a : rooms) {
                r.rect(x(a.x1), y(a.z2), k * (a.x2 - a.x1), k * (a.z2 - a.z1) - 1, 0x354e50);
                text(827, 150 + 45.f * j, 17, a.name);
                j++;
            }
            for (auto &b : solids)
                if (b.top() > 0)
                    r.rect(x(b.c.x - b.d.x * .5f), y(b.c.z + b.d.z * .5f), std::max(2.f, k * b.d.x),
                           std::max(2.f, k * b.d.z), 0x7c8881);
            for (size_t i = 1; i < route.size(); i++)
                for (int p = 0; p < 80; p++) {
                    V d = mix(route[i - 1], route[i], p / 80.f);
                    r.rect(x(d.x) - 1, y(d.z) - 1, 2, 2, 0xe1a54d);
                }
            r.rect(x(player.p.x) - 5, y(player.p.z) - 5, 10, 10, cyan);
            text(827, 495, 16, L"■  현재 위치", cyan);
            text(827, 529, 16, L"━  정비 동선", amber);
        }
        if (fade > 0)
            panel(0, 0, 1280, 720, clamp(fade * 2));
    }
    if (paused) {
        panel(0, 0, 1280, 720, .91f);
        center(210, 32, L"운행 일시 정지");
        center(302, 18, L"WASD 이동   ·   Shift 달리기   ·   E 작동   ·   Tab 배치도    ·    M 음향");
        center(350, 17,
               L"F2 숙소   /   F3 도시선   /   F4 공장   /   F5 거주선   /   F6 거주동   /   F7 의자",
               white);
        center(444, 18, L"Esc 계속    ·    F 현재 구역 재시작    ·    Q 종료");
    }
}
} // namespace dot
