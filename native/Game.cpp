#include "Game.h"
#include <windows.h>
namespace dot {
int Game::find(Kind k) const {
    for (int i = 0; i < int(obj.size()); i++)
        if (obj[i].kind == k)
            return i;
    return -1;
}
int Game::time(Kind k) const {
    int id = find(k);
    return id < 0 ? 0 : obj[id].ms;
}
void Game::load(int n) {
    Progress progress = save;
    const bool training = tutorial;
    *this = Game{};
    tutorial = training;
    save = progress;
    save.stage = n;
    mode = Mode::Play;
    tool = n > 0;
    level(n);
    if (n == 8)
        save.admin = 1;
    dirty = true;
    cam.pitch = -.145f;
    if (n == 0)
        cam.yaw = -.085f;
    if (n == 1 || n == 4 || n == 5 || n == 9)
        cam.pitch = -.26f;
    sync();
    collision();
    sound = Chime;
}
void Game::sync() {
    cam.eye = player.p + V{0, 1.65f, 0};
}
void Game::message(Str text, bool bad) {
    notice = std::move(text);
    noticeTime = bad ? 2.2f : 3.15f;
    sound = bad ? Alarm : Click;
}
bool Game::enabled(int i) const {
    if (i < 0 || i >= int(obj.size()) || obj[i].control())
        return false;
    Kind k = obj[i].kind;
    if (stage == 4 && i > 1)
        return obj[i - 1].ms == obj[i - 1].maxMs && player.p.z >= (i == 2 ? 6.f : 10.f);
    if (stage == 6)
        return crossed ? i != 0 : i != 2;
    if (k == Self)
        return button;
    if (stage == 10) {
        if (k == Gate || k == Plant)
            return manage;
        if (k == Life || k == Route)
            return auth && !manage;
        return !manage;
    }
    return true;
}
bool Game::solved() const {
    if (tx.active())
        return false;
    switch (stage) {
    case 0:
        return stamp && tool;
    case 1:
        return tutorial ? time(Bridge) == 0 : time(Plant) == 5000;
    case 2:
        return time(Clock) == 6000;
    case 3:
        return time(Belt) == 3000 && time(Ice) == 5000;
    case 4:
        return !time(Bridge);
    case 5:
        return !time(Bridge) && time(Bomb) == 2000;
    case 6:
        return crossed && obj[0].ms == 3000 && obj[1].ms == 5000 && obj[2].ms == 4000;
    case 7:
        return code && time(Receiver) == 12000;
    case 8:
        return button && time(Receiver) == 5000;
    case 9:
        return button && time(Security) == 4000 && time(Lift) == 10000;
    case 10:
        return manage && !time(Gate) && time(Plant) == 9000;
    default:
        return false;
    }
}
int Game::available(Str *why) const {
    auto deny = [&](const wchar_t *s) {
        if (why)
            *why = s;
        return 0;
    };
    if (tx.active())
        return deny(L"시간 전송 중");
    if (!tx.paired())
        return deny(L"두 대상을 선택하세요");
    if (!enabled(tx.past) || !enabled(tx.future))
        return deny(L"잠긴 대상입니다");
    const auto &a = obj[tx.past];
    const auto &b = obj[tx.future];
    int n = tx.limit(obj);
    if (a.hours() != b.hours())
        return deny(L"같은 단위의 대상끼리 연결하세요");
    if (!n)
        return deny(L"옮길 수 있는 시간이 없습니다");
    if (b.kind == Self)
        return deny(L"개인 기록은 역행만 가능합니다");
    if (stage == 4 && tx.past != 0)
        return deny(L"다리에서 교각으로만 전송할 수 있습니다");
    if (a.kind == Crate && player.support != tx.past)
        return deny(L"상자 위로 점프한 뒤 실행하세요");
    if (b.kind == Belt && (time(Ice) != 5000 || player.support != tx.future))
        return deny(L"얼음을 녹이고 컨베이어에 올라서세요");
    if (a.kind == Self) {
        if (!button || trail.size() < 301 || n != 5000)
            return deny(L"기록 5초와 하층 버튼이 필요합니다");
        if (trail.front().p.y < 3.98f || trail.front().p.x > 1.9f)
            return deny(L"상층 기록이 만료되었습니다 · F 재시작");
        if (b.kind != (stage == 8 ? Receiver : Lift))
            return deny(L"개인 기록을 지정된 장치에 연결하세요");
    }
    if (stage == 9) {
        if (b.kind == Lift && time(Security) < 4000)
            return deny(L"보안 장치에 4초를 먼저 보내세요");
        if (b.kind == Lift && !button)
            n = std::min(n, 5000 - b.ms);
        if (n <= 0)
            return deny(L"하층 안전 잠금을 해제하세요");
    }
    if (stage == 10) {
        if (!((a.kind == Gate && b.kind == Plant) || (a.kind == Salary && b.kind == Central) ||
              (a.kind == Life && b.kind == Route)))
            return deny(L"정산 회로가 일치하지 않습니다");
        if (n != 9000)
            return deny(L"휠로 전송량을 9까지 올리세요");
    }
    return n;
}
void Game::select(bool past) {
    if (tx.active() || !tool)
        return;
    float distance;
    int i = target(&distance);
    if (tutorial)
        shot = {cam.eye + cam.forward() * distance, past, BeamShot::duration};
    if (i < 0)
        return message(L"조준점에 물체를 맞추세요", true);
    if (!enabled(i))
        return message(obj[i].control() ? L"E 키로 조작하세요" : L"현재 잠긴 대상입니다", true);
    if (!tx.select(i, past, obj))
        return message(L"같은 대상을 양쪽에 지정할 수 없습니다", true);
    sound = Click;
    noticeTime = 0;
}
void Game::interact() {
    if (tx.active())
        return;
    if (tx.paired()) {
        Str why;
        int n = available(&why);
        if (!tx.begin(obj, n))
            return message(why, true);
        sound = Send;
        noticeTime = 0;
        return;
    }
    int i = target();
    if (i < 0 || !obj[i].control())
        return message(L"좌클릭과 우클릭으로 두 대상을 지정하세요", true);
    switch (obj[i].kind) {
    case Stamp:
        stamp = true;
        message(L"09:00   출근 확인 · 기록기 옆 T-01을 받으세요");
        break;
    case Tool:
        if (!stamp)
            return message(L"먼저 출근 도장을 찍으세요", true);
        tool = true;
        message(L"오늘의 업무 목표 — 퇴근하십시오.");
        sound = Open;
        break;
    case Button:
        if (stage == 9 && time(Lift) != 5000)
            return message(L"승강기에 먼저 5초를 보내세요", true);
        button = true;
        message(L"잠금 해제 · 개인 기록을 왼쪽 대상으로 선택하세요");
        break;
    case Keypad:
        if (time(Receiver) != 12000)
            return message(L"기록 세 건을 모두 복구하세요", true);
        pin.clear();
        mode = Mode::Pin;
        break;
    case Auth:
        if (!save.admin)
            return message(L"관리자 생체 정보가 없습니다", true);
        auth = true;
        message(L"생체 정보 일치율 100% · 국장 권한 인증");
        break;
    case Manage:
        if (auth && (save.docs & 4)) {
            manage = true;
            tx.cancel();
            message(L"9초 전 퇴근 게이트 시험 개방 기록을 복원할 수 있습니다");
        }
        break;
    default:
        break;
    }
}
void Game::finish() {
    Kind a = obj[tx.past].kind, b = obj[tx.future].kind;
    tx.cancel();
    sound = Chime;
    if (time(Bomb) >= 3000) {
        mode = Mode::Death;
        phase = 0;
        save.deaths++;
        sound = Boom;
        dirty = true;
        return;
    }
    if (stage == 7 && time(a) == 0) {
        int n = a == Paper ? 1 : a == Monitor ? 2 : a == Archive ? 4 : 0;
        if (n) {
            save.docs |= n;
            dirty = true;
            message(n == 1   ? L"직원 2명 · 국장 000000 / 정산원 000001"
                    : n == 2 ? L"CCTV · 매일 아침, 같은 사람이 같은 자리에서 깨어난다."
                             : L"근무 완료 1,847회 × 9시간 = 16,623시간 · 뒷면은 Tab");
        }
    }
    if (stage == 1 && !tutorial && solved())
        message(L"축하합니다. 추가로 발생한 천장 파손은 다음 직원이 처리합니다.");
    if (stage == 10 && b == Central)
        end(1);
    if (stage == 10 && b == Route)
        end(2);
}
void Game::end(int e) {
    result = e;
    mode = Mode::Film;
    phase = 0;
    sound = e == 3 ? Wind : Open;
    save.endings |= 1 << (e - 1);
    save.done |= 1 << 10;
    dirty = true;
}
bool Help::handle(const Input &in, bool paused) {
    // The FPS camera normally keeps the pointer centered. Tab releases it.
    hover = (cursor || paused) && in.x >= 28 && in.x <= 196 && in.y >= 24 && in.y <= 68;
    if (in.pressed['H'] || (hover && in.left)) {
        cursor = open = !open;
        return true;
    }
    if (!paused && in.pressed[VK_TAB]) {
        cursor = !cursor;
        open = false;
        return true;
    }
    if (cursor && (in.pressed[VK_ESCAPE] || in.left || in.right)) {
        *this = {};
        return true;
    }
    return cursor;
}
void Game::play(Input &in) {
    if (tutorial && !in.pressed['R'] && help.handle(in))
        return;
    t += step;
    if (shot.ticks > 0)
        --shot.ticks;
    noticeTime -= step;
    walkDelay -= step;
    if (++unitFrames == 60) {
        unitFrames = 0;
        ++save.seconds;
        if (save.seconds % 15 == 0)
            dirty = true;
    }
    if (in.pressed[VK_ESCAPE]) {
        if (tutorial && (tx.past >= 0 || tx.future >= 0)) {
            tx.duration = 0;
            tx.cancel();
            shot = {};
            noticeTime = 0;
            return;
        }
        mode = Mode::Pause;
        choice = 0;
        return;
    }
    if (!tutorial && in.pressed[VK_TAB]) {
        back = mode;
        mode = Mode::Card;
        return;
    }
    if (tutorial ? in.pressed['R'] : in.pressed['F'] && !tx.active()) {
        load(stage);
        return;
    }
    bool rewind = tx.active() && obj[tx.past].kind == Self;
    if (!rewind)
        cam.turn(in.dx * in.lookScale * .00042f * save.sens, in.dy * in.lookScale * .00042f * save.sens);
    if (!tx.active() && !(tutorial && solved())) {
        tx.wheel(in.wheel);
        if (!tutorial && in.pressed['R']) {
            tx.cancel();
            noticeTime = 0;
        } else {
            if (in.left)
                select(true);
            if (in.right)
                select(false);
            if (tutorial ? (in.pressed['F'] && in.held['F']) : in.pressed['E'])
                interact();
        }
    }
    if (mode != Mode::Play)
        return;
    bool complete = false;
    if (tx.active() && (!tutorial || in.held['F'])) {
        rewind = obj[tx.past].kind == Self;
        int ride = player.support;
        V before = ride >= 0 ? obj[ride].shape(stage).c : V{};
        complete = tx.advance(obj);
        if (rewind) {
            int index = std::clamp((obj[tx.past].ms * 300 + 2500) / 5000, 0, 300);
            Frame f = trail[index];
            player = {};
            player.p = f.p;
            cam.yaw = f.yaw;
            cam.pitch = f.pitch;
        } else if (ride >= 0 && obj[ride].kind != Bridge) {
            V delta = obj[ride].shape(stage).c - before;
            if (obj[ride].kind == Ice)
                delta.y *= 2;
            player.p = player.p + delta;
        }
    }
    if (complete) {
        finish();
        if (mode != Mode::Play)
            return;
    }
    if ((stage == 0 && tool) || (stage == 10 && t >= 13))
        wall = std::min(1.f, wall + step * .62f);
    if (door == 0 && solved())
        sound = Open;
    door = clamp(door + (solved() ? step : -step) * 1.45f);
    collision();
    if (!rewind) {
        if (in.pressed[VK_SPACE])
            player.jump = .15f;
        V flat = {sinf(cam.yaw), 0, cosf(cam.yaw)};
        V wish = (flat * float(in.held['W'] - in.held['S']) +
                  cam.right() * float(in.held['D'] - in.held['A']))
                     .unit() *
                 (in.held[VK_SHIFT] ? 6.55f : 4.55f);
        player.advance(wish, blocks);
        if (player.grounded && wish.length() > 0 && walkDelay <= 0) {
            walkDelay = 2.12f / wish.length();
            if (sound == Silent)
                sound = Walk;
        }
        if ((stage == 8 || stage == 9) && time(Self) > 0) {
            trail.push_back({player.p, cam.yaw, cam.pitch});
            if (trail.size() > 301)
                trail.pop_front();
        }
    }
    sync();
    if (stage == 6 && player.p.z > 9 && obj[0].ms == 3000 && obj[1].ms == 6000)
        crossed = true;
    if (player.p.y < -6) {
        mode = Mode::Death;
        phase = 0;
        save.deaths++;
        sound = Boom;
        dirty = true;
        return;
    }
    if (player.p.z > depart + .47f && solved() && fabsf(player.p.x) < 1.86f) {
        save.done |= 1 << stage;
        dirty = true;
        if (tutorial)
            advanceRequested = true;
        else if (stage == 10)
            end(3);
        else if (stage == 9) {
            mode = Mode::Research;
            phase = 0;
            sound = Chime;
        } else
            load(stage + 1);
    }
}
std::vector<Str> Game::options() const {
    std::vector<Str> items;
    switch (mode) {
    case Mode::Home:
        if (tutorial)
            return {L"게임 시작", L"게임 종료"};
        items = {L"신규 출근", L"이어서 근무", L"업무 기록", L"환경설정", L"게임 종료"};
        break;
    case Mode::Pause:
        if (tutorial)
            return {L"계속하기", L"다시 시작"};
        items = {L"계속 근무", L"현재 층 재시작", L"사원증", L"환경설정", L"메인 화면"};
        break;
    case Mode::Settings:
        items = {L"음향   " + Str(save.muted ? L"꺼짐" : L"켜짐"), L"마우스 감도   " + num(save.sens),
                 L"돌아가기"};
        break;
    case Mode::End:
        items = {L"최종 정산실 재진입", L"메인 화면"};
        break;
    default:
        break;
    }
    return items;
}
void Game::menu(Input &in) {
    if (mode == Mode::Card) {
        if (in.pressed[VK_TAB] || in.pressed[VK_ESCAPE] || in.left || in.pressed[VK_RETURN])
            mode = back;
        return;
    }
    if (mode == Mode::Pin) {
        if (in.pressed[VK_ESCAPE])
            mode = Mode::Play;
        for (int i = 0; i < 10; i++)
            if ((in.pressed['0' + i] || in.pressed[VK_NUMPAD0 + i]) && pin.size() < 4)
                pin += num(i);
        if (in.pressed[VK_BACK] && !pin.empty())
            pin.pop_back();
        if (in.pressed[VK_RETURN]) {
            if (pin == L"1847") {
                code = true;
                mode = Mode::Play;
                sound = Open;
            } else {
                pin.clear();
                sound = Alarm;
            }
        }
        return;
    }
    if (in.pressed[VK_ESCAPE]) {
        if (mode == Mode::Pause)
            mode = Mode::Play;
        else if (mode == Mode::Settings)
            mode = back;
        else if (mode == Mode::End) {
            auto data = save;
            load(0);
            save = data;
            mode = Mode::Home;
        }
        choice = 0;
        return;
    }
    int n = int(options().size());
    if (!n)
        return;
    if (in.pressed[VK_UP] || in.pressed['W'])
        choice = (choice + n - 1) % n;
    if (in.pressed[VK_DOWN] || in.pressed['S'])
        choice = (choice + 1) % n;
    if (in.left) {
        if (in.x < 85 || in.x > 413 || in.y < 312 || in.y >= 312 + 56 * n)
            return;
        choice = int((in.y - 312) / 56);
    } else if (!in.pressed[VK_RETURN] && !in.pressed[VK_SPACE])
        return;
    int c = choice;
    choice = 0;
    sound = Click;
    if (tutorial && mode == Mode::Home) {
        if (c == 0)
            advanceRequested = true;
        else
            quit = true;
        return;
    }
    if (mode == Mode::Settings) {
        if (c == 0)
            save.muted = !save.muted;
        if (c == 1) {
            save.sens = save.sens % 10 + 1;
            choice = 1;
        }
        if (c == 2)
            mode = back;
        dirty = true;
        return;
    }
    if (mode == Mode::End) {
        if (c == 0)
            load(10);
        else {
            auto data = save;
            load(0);
            save = data;
            mode = Mode::Home;
        }
        return;
    }
    if (c == 2 || c == 3) {
        back = mode;
        mode = c == 2 ? Mode::Card : Mode::Settings;
        return;
    }
    if (mode == Mode::Home) {
        if (c == 0) {
            save.shifts++;
            load(0);
        }
        if (c == 1) {
            if (save.shifts)
                load(save.stage);
            else
                sound = Alarm;
        }
        if (c == 4)
            quit = true;
    } else if (mode == Mode::Pause) {
        if (c == 0)
            mode = Mode::Play;
        if (c == 1)
            load(stage);
        if (c == 4) {
            auto data = save;
            load(0);
            save = data;
            mode = Mode::Home;
        }
    }
}
void Game::tick(Input &in) {
    phase += step;
    switch (mode) {
    case Mode::Play:
        play(in);
        break;
    case Mode::Death:
        if (phase > 2.9f)
            load(stage);
        break;
    case Mode::Research:
        if (phase > 13 || in.pressed[VK_RETURN])
            load(10);
        break;
    case Mode::Film:
        if (phase > 13 || in.pressed[VK_RETURN]) {
            mode = Mode::End;
            choice = 0;
        }
        break;
    default:
        menu(in);
    }
    in.flush();
}
Camera Game::view() const {
    Camera c = cam;
    if (mode == Mode::Home || (mode == Mode::Settings && back == Mode::Home)) {
        c.eye = {-4.85f + .045f * sinf(phase * .28f), 1.86f, .02f};
        c.fov = 54;
        c.look({-4.08f, 1.51f, 3.67f});
    }
    if (mode == Mode::Research) {
        c.eye = {0, 5.6f, 25};
        c.look({0, 5.65f, 30});
    }
    if (mode == Mode::Film || mode == Mode::End) {
        c.fov = 60;
        if (result == 1) {
            c.eye = {-1.4f, 1.76f, 1.6f};
            c.look({-2.49f, 1.8f, 3.8f});
        }
        if (result == 2) {
            c.eye = {.24f, 2.04f, 2.68f};
            float fall = ease(phase - 3);
            c.look({-1.96f + .46f * fall, 1.94f - .68f * fall, 4.87f});
        }
        if (result == 3) {
            c.eye = {0, 1.62f, phase * .56f};
            c.pitch = .075f;
            c.yaw = 0;
        }
    }
    return c;
}
} // namespace dot
