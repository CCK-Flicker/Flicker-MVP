#include "Help.h"
namespace dot {
constexpr int ivory = 0xf3efdd, mint = 0x58f5de, orange = 0xffad58, ink = 0x102721, sage = 0xbdd0c5;
void Renderer::rect(float x, float y, float width, float height, int rgb, float a) {
    brush->SetColor(D2D1::ColorF(rgb, a));
    canvas->FillRectangle({x, y, x + width, y + height}, brush.Get());
}
void Renderer::panel(float x, float y, float width, float height, float radius, int rgb, float a) {
    brush->SetColor(D2D1::ColorF(rgb, a));
    canvas->FillRoundedRectangle({{x, y, x + width, y + height}, radius, radius}, brush.Get());
}
void Renderer::reticle(int rgb, bool focused) {
    float radius = focused ? 10.f : 7.f;
    for (int pass = 0; pass < 2; ++pass) {
        float pad = pass ? 0.f : 1.f;
        int tint = pass ? rgb : 0x08171d;
        for (float side : {-1.f, 1.f}) {
            rect(638 + side * radius - pad, 359 - pad, 4 + pad * 2, 2 + pad * 2, tint);
            rect(639 - pad, 358 + side * radius - pad, 2 + pad * 2, 4 + pad * 2, tint);
        }
        rect(639 - pad, 359 - pad, 2 + pad * 2, 2 + pad * 2, tint);
    }
}
void Renderer::text(float x, float y, float size, const Str &s, int rgb, bool bold, bool centered) {
    if (s.empty())
        return;
    int key = int(size * 2) * 2 + int(bold);
    auto &font = fonts[key];
    if (!font) {
        if (FAILED(writer->CreateTextFormat(
                L"Malgun Gothic", nullptr, bold ? DWRITE_FONT_WEIGHT_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"ko-KR", &font)))
            return;
        font->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    }
    font->SetTextAlignment(centered ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
    brush->SetColor(D2D1::ColorF(rgb));
    canvas->DrawText(s.c_str(), UINT32(s.size()), font.Get(),
                     {x - (centered ? 700.f : 0), y, x + 700, y + size * 3}, brush.Get());
}
Str Game::goal() const {
    if (tutorial)
        return {};
    if (solved())
        return stage == 0    ? L"열린 벽을 지나 교육 시설로 이동하세요"
               : stage == 10 ? L"퇴근 게이트를 직접 통과하세요"
                             : L"출구가 열렸습니다";
    switch (stage) {
    case 0:
        return stamp ? L"기록기 옆 T-01을 조준하고 E" : L"왼쪽 책상의 출근 기록기를 조준하고 E";
    case 1:
        return L"다리를 되돌려 화분에 5초를 보내세요";
    case 2:
        return L"상자 위로 점프해 상자와 상층 벽시계를 연결하세요";
    case 3:
        return time(Ice) < 5000 ? L"왼쪽 유리벽의 시간으로 얼음을 녹이세요"
                                : L"유리벽을 먼저 지정하고 컨베이어에 올라 전송하세요";
    case 4:
        return L"통로를 교각 A, B, C 순으로 연결해 복구하세요";
    case 5:
        return L"다리의 7초를 분배하세요 · 폭탄은 3초에 폭발합니다";
    case 6:
        return crossed ? L"B에서 C로 1초를 보내 마지막 계단을 맞추세요"
                       : L"A에서 B로 5초 전송 · 오른쪽 B 연결 단자 사용 가능";
    case 7:
        return time(Receiver) < 12000 ? L"폐기물 3건을 복원 기록 인쇄기와 연결하세요"
                                      : L"근무 완료 횟수를 입력하세요 · Tab 기록";
    case 8:
    case 9:
        if (stage == 9) {
            if (time(Security) < 4000)
                return L"통로에서 보안 장치로 4초를 보내세요";
            if (time(Bridge))
                return L"통로의 남은 시간을 왼쪽 승강기 단자로 보내세요";
            if (time(Crate))
                return L"상자에 올라 상자의 3초를 상층 승강기로 보내세요";
        }
        return button ? L"개인 기록 → 오른쪽 장치 5초 · 만료 시 F"
                      : L"오른쪽 아래로 내려가 버튼을 누르고 5초 안에 역행하세요";
    case 10:
        return wall < 1 ? L"국장과 면담 중"
               : manage ? L"9초 전 시험 개방 · 책상의 화분을 기억하세요"
               : auth   ? L"생체 인증 완료 · 게이트 설비를 확인하세요"
                        : L"개인 근무 시간 9시간을 중앙 정산기로 보내세요";
    default:
        return L"";
    }
}
Str Game::line() const {
    if (mode == Mode::Research) {
        static const wchar_t *record[] = {
            L"첫 번째 실험은 성공했다.", L"그는 매일 자신이 처음 출근했다고 생각한다.",
            L"나와 같은 기억을 가지고 있지만 나와 같은 미래를 가질 필요는 없다.",
            L"매일 오후 6시, 그가 살아온 아홉 시간을 회수한다.", L"이제 나는 더 이상 늙지 않아도 된다."};
        return record[std::min(4, int(phase / 2.6f))];
    }
    if (mode == Mode::Film) {
        static const wchar_t *lines[3][5] = {
            {L"오늘도 정말 수고했어.", L"내일 보자.", L"기억 회수 중   /   18:00 → 09:00",
             L"근무 완료 1,848회   ·   최초 출근 안내 1,849회",
             L"시간 관리국에 처음 오신 것을 환영합니다."},
            {L"잠깐. 그 시간은 내 거야.", L"기존 국장의 직무 수행이 불가능합니다.",
             L"후임자 검색 중   ·   생체 정보 일치율 100%", L"신규 국장 임명 완료   ·   000000",
             L"국장은 모든 직원의 퇴근을 확인한 후 퇴근할 수 있습니다."},
            {L"그건…… 그렇게 사용하는 장치가 아닌데.", L"퇴근이 정상적으로 처리되었습니다.", L"내일도……",
             L"내일은 어떻게 되는 거죠?", L"당신에게 내일이 생겼습니다."}};
        return lines[result - 1][std::min(4, int(phase / 2.6f))];
    }
    if (noticeTime > 0)
        return notice;
    if ((stage == 8 || stage == 9) && button && time(Self) && !tx.active()) {
        int count = 0;
        for (auto &frame : trail) {
            if (frame.p.y < 3.98f || frame.p.x > 1.9f)
                break;
            ++count;
        }
        if (count == 0)
            return L"상층 위치 기록 만료 · F로 다시 시작하세요";
        if (trail.size() < 301)
            return L"5초 기록 확보 중 · 두 대상을 선택해 두세요";
        return L"상층 복귀 가능 시간   " + num((count + 59) / 60) +
               L"초    ·    개인 기록에서 장치로 5초를 전송하세요";
    }
    if (stage == 10 && t < 13) {
        static const wchar_t *boss[] = {
            L"이번에는 여기까지 오는 데 꽤 걸렸네.", L"지난번에는 조금 더 빨랐는데.",
            L"네가 무슨 생각을 하는지 알아. 나도 너였으니까.", L"우리는 평생 시간을 아끼려고 노력하지.",
            L"그런데 나는 더 좋은 방법을 찾았어. 누군가가 대신 살아주는 거야."};
        return boss[std::min(4, int(t / 2.6f))];
    }
    if (tutorial)
        return {};
    if (t > 8.8f)
        return L"";
    if (stage == 0)
        return t < 3   ? L"시간 관리국에 처음 오신 것을 환영합니다."
               : t < 6 ? L"오늘도 무사히 퇴근하시길 기원합니다."
                       : L"본 안내 방송은 최초 출근자에게만 제공됩니다.";
    static const wchar_t *welcome[] = {
        L"",
        L"시간은 만들 수도, 없앨 수도 없습니다. 두 대상을 지정하고 E를 누르세요.",
        L"직원용 엘리베이터는 예산 절감으로 철거되었습니다. 추락물을 이용하세요.",
        L"오늘 사용한 시간이 누구의 것이었는지 생각해 보셨습니까?",
        L"복구된 통로를 걸어서 다음 교각을 연결하십시오.",
        L"사망은 유효한 퇴근 사유가 아닙니다.",
        L"금색 표시를 따라 피스톤 계단을 완성하십시오.",
        L"해당 기록은 신입 직원이 열람할 수 없습니다. 신입 직원이 맞으시죠?",
        L"중복 생체 정보 발견 · 사원 000001 / 국장 000000 · 일치율 100%",
        L"누적 회수 시간 16,623시간. 기여해 주셔서 감사합니다.",
        L""};
    return welcome[stage];
}
void Renderer::hud(const Game &g) {
    float focal = 360.f / tanf(camera.fov * pi / 360);
    for (auto &l : scene.labels) {
        if ((g.mode == Mode::Film || g.mode == Mode::End) &&
            (g.result != 1 || l.pos.z > 4))
            continue;
        V v = l.pos - camera.eye;
        float z = scalar(v, camera.forward());
        if (z < .25f)
            continue;
        float x = 640 + scalar(v, camera.right()) * focal * sy / (sx * z),
              y = 360 - scalar(v, camera.up()) * focal / z;
        if (x < 0 || x > 1280 || y < 0 || y > 720)
            continue;
        bool covered = false;
        for (auto &b : g.blocks)
            if (b.intersect(camera.eye, v.unit()) < v.length() - .45f) {
                covered = true;
                break;
            }
        if (covered)
            continue;
        if ((g.tool && x > 810 && y > 465) || x < 22 || x > 1258)
            continue;
        float sz = clamp(roundf(l.size * focal / z), 7, 132);
        text(x, y - sz * .65f, sz, l.text, l.color, true, true);
    }
    auto mode = g.mode;
    if (mode == Mode::Play) {
        if (g.tutorial) {
            rect(204, 24, 205, 44, ink, .85f);
            text(220, 36, 14, L"튜토리얼    /    나무와 다리", sage, true);
        } else {
            rect(32, 27, 475, 82, ink, .85f);
            rect(32, 27, 3, 82, mint);
            text(50, 39, 14, (g.stage ? L"B" + two(g.stage) : L"지상") + L"    /    " +
                 g.department() + L"    ·    " + g.title(), sage, true);
            text(50, 67, 16, g.goal(), ivory, true);
        }
        bool bridgeReady = g.tutorial && g.solved();
        float aimDistance;
        int id = g.target(&aimDistance);
        rect(636, 356, 8, 8, 0x051512, .7f);
        rect(638, 358, 4, 4, ivory);
        if (g.tutorial && id >= 0 && aimDistance <= 3.f) {
            const Object &object = g.obj[id];
            V anchor = object.base.c + V{0, object.base.d.y * .5f + .14f, 0};
            const wchar_t *name = object.name.c_str();
            const wchar_t *description = nullptr;
            switch (object.kind) {
            case Bridge: {
                const V hit = g.cam.eye + g.cam.forward() * aimDistance;
                anchor = {hit.x, .25f, hit.z};
                if (object.ms == 0)
                    name = L"복구된 다리";
                description = object.ms == 0 ? L"끊어졌던 부분이 이어졌다."
                                             : L"가운데가 무너져 건널 수 없다.";
                break;
            }
            case Plant:
                anchor.y += .6f + 3.2f * object.ratio();
                name = L"묘목";
                description = object.ms == object.maxMs ? L"묘목이 자라 가지를 뻗었다."
                              : object.ms > 0           ? L"묘목이 조금 자랐다."
                                                        : L"화분에 작은 묘목이 심겨 있다.";
                break;
            default:
                break;
            }

            const V delta = anchor - camera.eye;
            const float depth = scalar(delta, camera.forward());
            if (description && depth > .035f) {
                float scale = 360.f / (tanf(camera.fov * pi / 360.f) * depth);
                float x = 640.f + scalar(delta, camera.right()) * scale * sy / sx;
                float y = 360.f - scalar(delta, camera.up()) * scale;
                const float width = 284.f;
                const float height = 59.f;
                const float left = clamp(x - width * .5f, 16.f, 1264.f - width);
                const float top = clamp(y - height - 10.f, 12.f, 490.f - height);
                panel(left, top, width, height, 6, ink, .93f);
                text(left + 13, top + 7, 15, name, sage, true);
                text(left + 13, top + 30, 16, description, ivory);
            }
        } else if (!g.tutorial && id >= 0) {
            auto &o = g.obj[id];
            Str s = o.name;
            if (o.control())
                s = L"[ E ]   " + s;
            else
                s += L"    " + num(o.ms / 1000) + L" / " + num(o.maxMs / 1000) +
                     (o.hours() ? L"시간" : L"초");
            rect(662, 379, 276, 40, ink, .89f);
            text(676, 387, 16, s, g.enabled(id) || o.control() ? ivory : orange, true);
        }
        if (g.tool && !bridgeReady) {
            rect(32, 507, 355, 161, ink, .9f);
            text(50, 520, 13, L"T–01    /    동시 시간 전송", sage, true);
            auto side = [&](int target, bool reverse, float y) {
                int col = reverse ? (g.tutorial ? 0x67baff : mint) : orange;
                text(50, y, 16, reverse ? L"좌  ◀  과거" : L"우  ▶  미래", col, true);
                text(161, y, 16, target < 0 ? L"대상 선택" : g.obj[target].name, col, true);
            };
            side(g.tx.past, true, 549);
            side(g.tx.future, false, 578);
            Str reason;
            int n = g.tutorial ? 0 : g.available(&reason);
            if (g.tutorial)
                reason = L"좌클릭   과거       우클릭   미래";
            int q = g.tx.active() ? g.tx.amount / 1000 : n ? n / 1000 : g.tx.unit;
            bool hr = (g.tx.past >= 0 && g.obj[g.tx.past].hours()) ||
                      (g.tx.future >= 0 && g.obj[g.tx.future].hours());
            text(50, 611, 16,
                 L"휠  " + two(q) + (hr ? L"시간" : L"초") + L"      " +
                     (g.tutorial && g.tx.paired() ? L"[ F ]  꾹 누르기"
                      : g.tx.active()              ? L"동시 전송 중…"
                      : n                          ? L"[ E ]  전송 가능"
                                                   : L"대기 중"),
                 n ? mint : ivory, true);
            if (g.tx.active())
                rect(51, 647, 312.f * g.tx.ticks / g.tx.duration, 4, mint);
            else
                text(50, 641, 12, n ? L"실제 전송량 표시    /    설정 " + num(g.tx.unit) : reason, sage);
        }
        rect(207, 681, 702, 31, ink, .75f);
        text(558, 686, 14,
             g.tutorial ? L"WASD 이동     마우스 시점     F 꾹 누르기     Esc 선택 취소 / 정지     R 다시 시작" :
             L"WASD 이동    Shift 달리기    Space 점프    E 실행    R 선택 취소    F 초기화    Tab 기록 "
             L"   Esc 정지",
             ivory, true, true);
        Str line = g.line();
        if (!line.empty()) {
            rect(286, 430, 708, 44, ink, .87f);
            text(640, 440, 17, line, ivory, true, true);
        }
        if (g.tutorial)
            g.help.draw(*this, bridgeReady ? L"복구된 다리를 건너 반대편으로 이동하세요."
                              : g.tx.active() || g.available() ? L"F를 꾹 눌러 다리를 복구하세요."
                              : L"다리를 좌클릭하고 오른쪽 묘목을 우클릭하세요.");
        return;
    }
    if (mode == Mode::Film || mode == Mode::Research) {
        rect(0, 0, 1280, 78, 0x050d0a);
        rect(0, 613, 1280, 107, 0x050d0a);
        text(640, 646, 21, g.line(), ivory, true, true);
        if (mode == Mode::Research) {
            rect(242, 227, 796, 220, ink, .92f);
            text(640, 265, 23, L"기밀   /   연구 책임자 000000", mint, true, true);
            text(640, 324, 28, L"과거 복제 실험    ·    정산원 000001", ivory, true, true);
            text(640, 385, 18, L"매일 09시로 신체 및 기억 복구   ·   원본과 생체 정보 동일", sage, true,
                 true);
        } else if (g.result == 3 && g.phase >= 8)
            text(640, 284, 68, L"18:00:" + two(std::min(4, int(g.phase - 7))), ivory, true, true);
        else if (g.result == 2 && g.phase > 5)
            text(640, 295, 52, g.phase > 8 ? L"000000" : L"000001", ivory, true, true);
        return;
    }
    if (mode == Mode::Card || mode == Mode::Pin || mode == Mode::Death) {
        rect(0, 0, 1280, 720, 0x04130f, .63f);
        rect(310, 145, 660, 430, ink);
        rect(310, 145, 660, 4, mint);
        if (mode == Mode::Death) {
            text(356, 205, 38, L"사망 확인서", ivory, true);
            text(356, 288, 23, g.time(Bomb) >= 3000 ? L"사망 원인    폭발" : L"사망 원인    추락");
            text(356, 341, 20, L"근무 상태  정상     /     퇴근 인정  불가");
            text(356, 400, 19, L"사망은 유효한 퇴근 사유가 아닙니다.", orange);
            if (g.phase > 1.7f)
                text(356, 490, 17, L"비상 복구 재원   ·   사원번호 000001", sage);
        } else if (mode == Mode::Pin) {
            text(640, 218, 22, L"비밀번호는 귀하의 근무 완료 횟수입니다.", ivory, true, true);
            text(640, 305, 55, g.pin + Str(4 - g.pin.size(), L'·'), mint, true, true);
            text(640, 476, 17, L"숫자 입력     Enter 인증     Esc 돌아가기", sage, false, true);
        } else {
            text(353, 173, 18, L"시 간 관 리 국     /     사 원 증", sage, true);
            text(353, 209, 38, L"000001     " + g.department(), ivory, true);
            text(353, 274, 17,
                 L"출근 " + num(g.save.shifts) + L"회   ·   사망 " + num(g.save.deaths) + L"회   ·   " +
                     num(g.save.seconds / 60) + L"분   ·   " +
                     (g.save.admin ? L"관리자 인증" : L"일반 직원"),
                 mint);
            if (g.save.docs & 1)
                text(353, 322, 16, L"직원 명단    국장 000000  /  정산원 000001");
            if (g.save.docs & 2)
                text(353, 356, 16, L"CCTV    매일 같은 자리, 같은 커피 앞에서 눈을 뜬다.");
            if (g.save.docs & 4) {
                text(353, 390, 16, L"정산 기록    1,847일 × 9시간 = 16,623시간");
                text(353, 424, 16, L"정비 기록    퇴근 게이트는 정산 9초 전 시험 개방됩니다.", orange);
            }
            text(353, 497, 16,
                 Str(L"결말    ") + (g.save.endings & 1 ? L"우수 사원" : L"―") + L"    /    " +
                     (g.save.endings & 2 ? L"승진" : L"―") + L"    /    " +
                     (g.save.endings & 4 ? L"내일" : L"―") + L"           Tab 닫기",
                 sage);
        }
        return;
    }
    for (int i = 0; i < 128; i++)
        rect(i * 10.f, 0, 10.1f, 720, 0x061612, .96f * (1 - ease((i - 24) / 62.f)));
    rect(88, 54, 29, 29, ivory);
    text(103, 54, 19, L"◷", ink, true, true);
    text(131, 56, 16, L"시간 관리국   │   인사관리시스템", ivory, true);
    bool end = mode == Mode::End;
    Str headline = mode == Mode::Home       ? L"시간 관리국"
                   : mode == Mode::Settings ? L"환경설정"
                   : mode == Mode::Pause    ? L"일시정지"
                   : g.result == 1          ? L"우수 사원"
                   : g.result == 2          ? L"승진"
                                            : L"내일";
    text(83, 145, 68, headline, ivory, true);
    text(90, 246, 16,
         end ? g.result == 1   ? L"퇴근에 실패했습니다."
               : g.result == 2 ? L"당신은 이제 시간 관리국의 국장입니다."
                               : L"출근 1,848회   ·   퇴근 1회"
             : L"D E P A R T M E N T   O F   T I M E",
         sage, true);
    auto items = g.options();
    for (int i = 0; i < int(items.size()); i++) {
        float y = 312.f + 56 * i;
        bool selected = i == g.choice;
        if (selected)
            rect(85, y, 328, 51, ivory);
        text(107, y + 11, 19, items[i],
             selected                                         ? ink
             : !g.tutorial && !g.save.shifts && i == 1 && mode == Mode::Home ? 0x81978d
                                                              : ivory,
             true);
        if (selected)
            text(369, y + 10, 19, L"→", ink, true);
    }
    text(90, 655, 14, g.tutorial && mode == Mode::Pause ? L"Esc  계속하기      F1  시작 화면      Q  종료"
                                                        : L"↑ ↓  선택     Enter  확인     /     T–01",
         sage, true);
}
} // namespace dot
