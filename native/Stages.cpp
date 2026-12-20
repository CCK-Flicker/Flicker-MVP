#include "Game.h"
namespace dot {
Str Game::title() const {
    static const wchar_t *text[] = {L"인사등록실", L"원상복구",     L"추락의 역방향", L"유통기한",
                                    L"구간 복구",  L"안전제일",     L"균형",          L"폐기 대상",
                                    L"인적 자원",  L"1,847번째 나", L"국장실"};
    return text[stage];
}
Str Game::department() const {
    static const wchar_t *text[] = {L"총무과",     L"신입교육부",     L"시설관리부", L"운송관리부",
                                    L"자원분배부", L"안전관리부",     L"시간연구부", L"폐기물처리부",
                                    L"인적자원부", L"중앙시간저장소", L"중앙정산부"};
    return text[stage];
}
void Game::level(int s) {
    stage = s;
    depart = s == 0 ? 11.f : s == 9 ? 30.f : 21.f;
    auto deck = [&](float a, float b, float y = 0, float x = 0, float w = 16) {
        floor.push_back({{{x, y - .4f, (a + b) / 2}, {w, .8f, b - a}}, -1});
    };
    auto add = [&](Kind k, Str name, V c, V d, int t = 0, int max = 0) {
        obj.push_back({k, name, {c, d}, t * 1000, max * 1000});
    };
    auto tank = [&](Kind k, Str name, float x, float y, float z, int n, int t = 0) {
        add(k, name, {x, y + 1.15f, z}, {1.24f, 2.3f, 1.24f}, t, n);
    };
    auto panel = [&](Kind k, Str label, float x, float z) {
        float h = k == Button ? .51f : .82f;
        add(k, label, {x, h, z}, {.91f, h * 2, .6f});
    };
    auto bridge = [&](float a, float b, int n) {
        add(Bridge, tutorial ? L"부서진 다리" : L"파손된 통로", {0, -.18f, (a + b) / 2}, {3, .36f, b - a}, n, n);
    };
    auto lower = [&](float z) {
        panel(Button, L"안전 잠금 해제", 4.1f, z);
        tank(Self, L"나의 최근 기록", 2.83f, 0, z + 1.8f, 5, 5);
    };
    switch (s) {
    case 0:
    case 10:
        deck(-5, depart + 2);
        floor.push_back({{{-2.45f, .46f, 3.36f}, {3.64f, .92f, 1.57f}}, -1});
        if (!s) {
            add(Stamp, L"출근 도장", {-1.14f, 1.32f, 3.52f}, {.64f, .8f, .56f});
            add(Tool, L"T-01 지급", {-1.57f, 1.12f, 2.87f}, {.84f, .38f, .46f});
        } else {
            add(Plant, L"국장의 화분", {-1.18f, 1.27f, 3.27f}, {.68f, .7f, .68f}, 0, 9);
            tank(Salary, L"나의 근무 시간", -2.6f, 0, 10, 9, 9);
            tank(Central, L"중앙 정산기", 2.6f, 0, 10, 9);
            tank(Life, L"국장 생명 유지", -3, 0, 15, 9, 9);
            tank(Route, L"퇴근 전력", 3, 0, 15, 9);
            panel(Auth, L"관리자 생체 인증", 0, 13);
            panel(Manage, L"게이트 관리 모드", 2.35f, 18.4f);
            add(Gate, L"퇴근 게이트", {0, 1.85f, 21}, {3.6f, 3.7f, .4f}, 9, 9);
        }
        break;
    case 1:
    case 4:
    case 5:
        deck(-5, s == 4 ? 4.f : 5.f);
        deck(s == 4 ? 16.f : 15.f, 23);
        if (s == 4) {
            bridge(4, 16, 8);
            for (int i = 0; i < 3; i++) {
                float z = i ? 4.f + 4 * i : 3, x = i == 1 ? -2.46f : 2.46f;
                if (i) {
                    deck(z - 1.3f, z + 1.3f, 0, x, 2.1f);
                    floor.push_back({{{x * 1.89f, 1.97f, z - 1.42f}, {5.86f, 4.22f, .24f}}, -1});
                }
                tank(Receiver, L"교각 " + Str(1, wchar_t('A' + i)), x, 0, z, i == 1 ? 2 : 3);
            }
        } else {
            bridge(5, 15, s == 1 ? 5 : 7);
            add(Plant, tutorial ? L"화분 속 나무" : L"화분", {3, .52f, 3.8f}, {1.15f, 1.05f, 1.15f}, 0, s == 1 ? 5 : 3);
            if (s == 5) {
                add(Ice, L"얼음", {-3, 1.61f, 4}, {2, 3.22f, 1.72f}, 0, 2);
                tank(Bomb, L"폭탄", -3.4f, 0, .52f, 3);
            }
        }
        break;
    case 2:
        deck(-5, 9);
        deck(9, 23, 4);
        add(Crate, L"낙하 상자", {0, 0, 7.5f}, {3, .8f, 3}, 6, 6);
        add(Clock, L"상층 벽시계", {3.2f, 6.34f, 10.48f}, {2.5f, 2.5f, .54f}, 0, 6);
        break;
    case 3:
        deck(-5, 7);
        deck(18, 23);
        add(Glass, L"파손 유리", {-3.27f, 1.5f, 2.58f}, {3.1f, 3, .42f}, 8, 8);
        add(Ice, L"냉동 격벽", {0, 1.67f, 5}, {3.6f, 3.34f, 1.5f}, 0, 5);
        add(Belt, L"컨베이어", {0, -.17f, 8.5f}, {3, .34f, 3}, 0, 3);
        for (float x : {-4.9f, 4.9f})
            floor.push_back({{{x, 2, 5}, {6.2f, 4, .44f}}, -1});
        break;
    case 6:
        deck(-5, 4);
        deck(13, 23, 3.1f);
        for (int i = 0; i < 3; i++)
            add(Piston, L"피스톤 " + Str(1, wchar_t('A' + i)), {0, 0, 5.5f + i * 3}, {3, .45f, 3},
                i == 0   ? 8
                : i == 1 ? 1
                         : 3,
                8);
        for (float x : {-4.8f, 4.8f})
            floor.push_back({{{x, 2, 8.5f}, {6.4f, 6, .45f}}, -1});
        break;
    case 7:
        deck(-5, 23);
        add(Paper, L"불탄 직원 명단", {-3, 1.2f, 4}, {2.1f, 2.4f, .64f}, 4, 4);
        add(Monitor, L"파손 CCTV", {3, 1.2f, 4}, {2.1f, 2.4f, .64f}, 5, 5);
        add(Archive, L"파쇄 정산 기록", {-3, 1.2f, 10}, {2.1f, 2.4f, .64f}, 3, 3);
        tank(Receiver, L"복원 기록 인쇄기", 2.6f, 0, 10, 12);
        panel(Keypad, L"근무 횟수 입력", -2.45f, 19);
        break;
    case 8:
        player.p.y = 4;
        deck(-5, 23, 4, -3, 10);
        deck(-5, 23, 0, 5, 6);
        lower(6);
        tank(Receiver, L"스캐너 구동부", 5.83f, 0, 7.8f, 5);
        break;
    case 9:
        deck(-5, 4);
        bridge(4, 12, 6);
        deck(12, 16);
        deck(16, 32, 4, -3, 10);
        deck(16, 32, 0, 5, 6);
        tank(Security, L"보안 장치", 3, 0, 3, 4);
        add(Crate, L"낙하 상자", {0, 0, 14.5f}, {3, .8f, 3}, 3, 3);
        tank(Lift, L"중앙 승강기", -2.4f, 4, 17.19f, 10);
        lower(21);
        break;
    }
}
void Game::collision() {
    blocks = floor;
    auto wallAt = [&](V c, V d, int id = -1) { blocks.push_back({{c, d}, id}); };
    for (int i = 0; i < int(obj.size()); ++i) {
        auto &o = obj[i];
        Box b = o.shape(stage);
        if (o.kind == Tool || (o.kind == Manage && (!auth || !(save.docs & 4))) || b.d.z < .001f)
            continue;
        if (o.kind == Glass && o.ms > 0)
            b.c.y = (b.d.y = .52f) * .5f;
        if (o.kind == Piston) {
            float h = b.top();
            b.d.y = h + 3;
            b.c.y = (h - 3) * .5f;
        }
        wallAt(b.c, b.d, i);
    }
    if (stage == 0 || stage == 10)
        wallAt({0, 2.35f + wall * 5, 7}, {16, 4.7f, .38f});
    if (stage == 6) {
        wallAt({2.48f, 1, 3.55f}, {1, 2, .6f}, 1);
        if (!crossed && (obj[0].ms != 3000 || obj[1].ms != 6000 || tx.active()))
            wallAt({0, 3.25f, 8.5f}, {3.2f, 6.5f, .4f});
    }
    if (stage == 9) {
        wallAt({-2.64f, 1.15f, 3}, {1.24f, 2.3f, 1.24f}, 3);
        wallAt({5.83f, 1.15f, 22.8f}, {1.24f, 2.3f, 1.24f}, 3);
    }
    for (float a : {-1.f, 1.f}) {
        wallAt({8.2f * a, 3, depart * .5f}, {.4f, 24, depart + 16});
        wallAt({4.9f * a, 3, depart}, {6.2f, 20, .64f});
    }
    wallAt({0, 3, -5.2f}, {16, 20, .4f});
    wallAt({0, 3, depart + 2}, {16, 20, .4f});
    wallAt({0, 12.2f, depart * .5f}, {16, .4f, depart + 16});
    if (stage != 10)
        wallAt({0,
                1.85f +
                    (stage == 6                 ? 3.1f
                     : stage == 2 || stage >= 8 ? 4.f
                                                : 0.f) +
                    door * 4,
                depart},
               {3.6f, 3.7f, .4f});
}
int Game::target(float *distance) const {
    int id = -1;
    float best = 100;
    for (auto b : blocks) {
        float d = b.intersect(cam.eye, cam.forward());
        if (d < best) {
            id = b.id;
            best = d;
        }
    }
    for (int i = 0; i < int(obj.size()); i++) {
        auto &o = obj[i];
        if ((o.kind == Tool && !tool) || o.kind == Bridge || o.kind == Glass || o.kind == Piston ||
            o.kind == Ice || (tutorial && o.kind == Plant)) {
            Box b = o.shape(stage);
            if (o.kind == Plant) {
                // Include the shoot in the aim volume without enlarging the solid pot.
                float height = .6f + 3.2f * o.ratio();
                b.c.y += height * .5f;
                b.d.y += height;
            }
            if (o.kind == Bridge) {
                b = o.base;
                b.c.y = 0;
                b.d.y = .46f;
                b.d.z += .42f;
            }
            float d = b.intersect(cam.eye, cam.forward());
            if (d < best) {
                id = i;
                best = d;
            }
        }
    }
    if (distance)
        *distance = std::min(best, 12.f);
    return id >= 0 && best <= (obj[id].control() ? 3.85f : 12.f) ? id : -1;
}
} // namespace dot
