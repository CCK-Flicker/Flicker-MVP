#include "Map.h"
namespace dot {
Str Map::hint() const {
    V p = player.p;
    if (boarding)
        return L"승차 중";
    if (train())
        return elapsed > rideEnd() - 2 ? L"잠시 후 정차합니다"
                                       : L"마우스   둘러보기      ·      Space   다음 풍경";
    if (inYard()) {
        if (complete)
            return opening < 1 ? L"화물 인양 중" : L"들어 올린 화물 아래로 지나 거주동에 진입하세요";
        if (tx.active())
            return L"시간 전송 중";
        if (tx.paired() && tx.limit(pair))
            return L"휠   전송량 조절      ·      E   " + num(tx.limit(pair) / 1000) +
                   L"초 전송      ·      R   선택 취소";
        if (tx.paired())
            return L"시간이 남은 장치를 왼쪽 버튼으로 다시 선택하세요";
        if (tx.past >= 0)
            return L"우클릭   시간을 받을 장치 선택   ·   이동해도 선택이 유지됩니다";
        if (pair[1].ms > 2000 || pair[2].ms > 3000)
            return L"초과한 장치를 좌클릭해 남는 시간을 옮기세요";
        return L"좌클릭   시간을 뺄 장치      ·      우클릭   시간을 받을 장치      ·      Tab   배치도";
    }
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
        if (canBoard())
            return L"E   정제동 급행 탑승";
        if (p.z < 47)
            return L"승강문 통과  /  철교 접근";
        return L"철교 건너 열차 앞  /  E   탑승";
    }
    if (place == Place::Works)
        return canBoard() ? L"E   거주동 순환선 탑승"
               : p.z > 17 ? L"순환선 승강문에 접근하세요"
                          : L"정제 장치 왼편으로 돌아 반대편 승강장으로 이동";
    if (p.z < 16)
        return L"중앙 통로 폐쇄  /  오른쪽 우회로";
    if (p.z < 30)
        return L"관찰 통로로 이동";
    return L"중앙 의자 옆  /  E   단말기 확인";
}
Str Map::line() const {
    auto t = elapsed;
    if (inYard() && t < 5)
        return L"거주동 승강장이 폐쇄되었습니다. 하부 집하장을 경유하십시오.";
    if (inYard() && complete && opening < 1)
        return L"회수 품목 037. 가족사진 207장. 전량 폐기 예정입니다.";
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
    s.cellLights = {};
    s.tag = 0;
    s.pass = Opaque;
    s.alpha = 1;
    geometry(s);
    if (place == Place::Service && (elapsed < 7 || cam.eye.z < 3)) {
        // Keep the portrait aligned with the ID panel as the window resizes.
        r.resize();
        float pixel = .51f * tanf(.96f * .5f) / 360;
        float aspect = r.sx / r.sy;
        s.pass = Device;
        s.box({575 * pixel * aspect, 292 * pixel, .511f}, {66 * pixel * aspect, 66 * pixel, .002f},
              white, 0, 8);
        s.pass = Opaque;
    }
    float palette = inYard()                                              ? 4.5f
                    : train() || boarding                                 ? 4.f
                    : final() && elapsed >= 57                            ? 7.f
                    : seat() || (cam.eye.z >= 33 && place == Place::Ward) ? 6.f
                    : place == Place::Ward                                ? 5.f
                    : place == Place::Service                             ? 3.5f
                                                                          : 3.f;
    Camera view = cam;
    if (train()) {
        float motion = clamp((travel(elapsed + .05f) - travel(elapsed)) * 20);
        view.eye.y += .009f * motion * sinf(elapsed * 9);
        view.eye.x += .024f * motion * sinf(elapsed * 2.1f);
        view.pitch += .005f * motion * sinf(elapsed * 3.3f);
    }
    if (place == Place::Parallel) {
        float f = ease((elapsed - 1) / 2) * (1 - ease((elapsed - 8) / 2));
        view.yaw += 1.56f * f;
        view.fov -= f * 12;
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
        r.panel(x, y, w, h, w >= 1280 ? 0.f : 7.f, 0x08171d, a);
    };
    float t = elapsed;
    if (final()) {
        if (place == Place::Title || t >= 60) {
            r.rect(0, 0, 1280, 720, 0, 1);
            if (place == Place::Title) {
                center(282, 60, L"시 간 관 리 국");
                center(383, 18, L"D E P A R T M E N T    O F    T I M E", 0x92a09c);
                center(520, 16, L"01    첫 번째 방으로 이어집니다    ·    Enter  바로 시작", 0xb9cfca);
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
        if (!train() && !boarding) {
            panel(28, 26, inYard() ? 392.f : 350.f, 72, .86f);
            text(47, 37, 13, L"037    /    시설 정비", cyan);
            float tab = inYard() ? 310.f : 268.f;
            r.panel(tab, 36, 37, 21, 4, 0xb8ccd0, .2f);
            r.text(tab + 18, 37, 13, L"Tab", white, true, true);
            r.text(tab + 44, 37, 13, L"배치도", 0xc1d2d4);
            text(46, 59, 18,
                 inYard() ? (complete ? L"하부 집하장    /    거주동 진입"
                                      : L"하부 집하장   /   폐객차의 5초 배분")
                          : L"중앙 시간 원자로를 복구하십시오.");
            if (inYard() && !complete) {
                panel(28, 104, 392, 40, .82f);
                text(48, 113, 15, L"기록계  " + num(pair[0].ms / 1000) + L"초", cyan);
                text(159, 113, 15, L"인양기  " + num(pair[1].ms / 1000) + L" / 2초",
                     pair[1].ms == 2000 ? white : amber);
                text(289, 113, 15, L"방화문  " + num(pair[2].ms / 1000) + L" / 3초",
                     pair[2].ms == 3000 ? white : amber);
            }
            if (place == Place::Service && (elapsed < 7 || cam.eye.z < 3)) {
                panel(1003, 26, 172, 84, .85f);
                text(1021, 41, 13, L"중앙 정비반   /   037", 0xadc6c4);
                text(1021, 65, 18, L"윤재현    기술자");
                r.rect(1182, 104, 66, 3, cyan);
            }
            int target = aim();
            if (tool || ready())
                r.reticle(target < 0 ? 0xf5f4e9 : target ? amber : cyan, target >= 0);
            else if (elapsed > 3)
                r.panel(638, 358, 4, 4, 2, white);
            if (ready() && !complete) {
                panel(28, 514, 291, 122);
                text(47, 527, 16,
                     L"좌클릭     " + (tx.past < 0 ? Str(L"역행 대상") : pair[tx.past].name), cyan);
                text(47, 558, 16,
                     L"우클릭     " + (tx.future < 0 ? Str(L"진행 대상") : pair[tx.future].name), amber);
                r.rect(47, 589, 253, 1, white, .26f);
                text(47, 598, 15,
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
        } else if (train() && (t < 3 || t > rideEnd() - 3.5f)) {
            panel(48, 46, 296, 77, .79f);
            text(67, 55, 14, place == Place::Rail ? L"01    정제동 급행" : L"02    거주동 순환선",
                 casein);
            text(67, 80, 21,
                 t < 3                  ? L"출발"
                 : place == Place::Rail ? L"정제동    도착"
                                        : L"하부 집하장    임시 정차",
                 white);
            r.rect(48, 120, 296 * clamp(t / rideEnd()), 3, place == Place::Rail ? amber : cyan);
        } else if (place == Place::Rail && t > 15 && t < 26) {
            panel(938, 81, 263, 91);
            text(960, 90, 14, L"중앙 원자로  /  붕괴까지", casein);
            text(960, 111, 35, L"06 : 14 : " + two(60 - int(t)), red);
        }
        auto caption = [&](const Str &s, float y, float size, int col) {
            if (s.empty())
                return;
            float w = 42;
            for (auto c : s)
                w += size * (c == ' ' ? .35f : c < 128 ? .66f : 1.f);
            panel(640 - w * .5f, y, w, 41, .81f);
            center(y + 8, size, s, col);
        };
        caption(line(), ready() && !complete ? 456.f : 592.f, 18, 0xfff0d2);
        caption(hint(), 653, 16, 0xe6f2f0);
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
            if (inYard()) {
                for (int i = 0; i < 3; i++) {
                    V p = pair[i].base.c;
                    r.rect(x(p.x) - 6, y(p.z) - 6, 12, 12, i ? amber : cyan);
                    text(x(p.x), y(p.z) - 29, 15, pair[i].name, i ? amber : cyan, true);
                }
            }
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
        if (train())
            panel(0, 0, 1280, 720, ease((elapsed - rideEnd() + .66f) / .66f));
    }
    if (paused) {
        panel(0, 0, 1280, 720, .91f);
        center(210, 32, L"운행 일시 정지");
        center(397, 17, L"F9   첫 번째 방으로 이동", cyan);
        center(302, 18, L"WASD 이동   ·   Shift 달리기   ·   E 작동   ·   Tab 배치도    ·    M 음향");
        center(350, 17,
               L"F2 숙소   /   F3 도시선   /   F4 공장   /   F5 거주선   /   F8 집하장   /   F6 거주동  "
               L" /   F7 의자",
               white);
        center(444, 18, L"Esc 계속    ·    F 현재 구역 재시작    ·    Q 종료");
    }
}
} // namespace dot
