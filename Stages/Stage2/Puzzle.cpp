#include "Room.h"
namespace dot::stage2 {
using enum PlaceOf;
bool Room::present(Target t) const {
    switch (t) {
    case None:
        return false;
    case Hook:
        return !rod;
    case Number:
        return !tag;
    case Battery:
        return pack == Installed || (pack == Origin && drawer >= 1);
    case Down:
        return lift >= 1;
    default:
        return true;
    }
}
bool Room::canShift(Target t) const {
    if (!present(t) || items[t].shift == Shift::Fixed)
        return false;
    if (t == Heater)
        return heating;
    if (t == Battery && pack == Installed)
        return !heating && !changed[Heater];
    if (t == Hatch && open)
        return false;
    return true;
}
bool Room::valid() const {
    auto rewindable = [&](Target t) { return (items[t].shift == Shift::Past) != changed[t]; };
    return past != future && canShift(past) && canShift(future) && rewindable(past) &&
           !rewindable(future);
}
float Room::progress(Target t) const {
    float u = (t == past || t == future) ? ease(float(transfer) / duration) : 0.f;
    return changed[t] ? 1 - u : u;
}
void Room::type(const Input &k) {
    if (k.pressed[VK_BACK] && !pin.empty())
        pin.pop_back();
    for (int n = 0; n < 10; ++n)
        if (k.pressed['0' + n] || k.pressed[VK_NUMPAD0 + n])
            pin += num(n);
    if (pin.size() < 3)
        return;
    page = Page::Game;
    access = pin == L"472";
    say(access ? L"해동실 잠금 해제" : L"번호가 맞지 않는다. 세척실의 눈송이 표찰을 찾아보자.");
    pin.clear();
}
void Room::interact(Target t) {
    switch (t) {
    case Printer:
        if (changed[t])
            page = Page::Guide;
        else
            say(L"비상 운전 인수인계서… 아직 출력 중이다.");
        break;
    case Stain:
        say(changed[t] ? L"젖은 발자국이 세척실로 이어진다."
                       : L"진흙이 번졌다. 구두 굽 자국이 남아 있다.");
        break;
    case Hook:
        if (!changed[t])
            say(L"갈고리 자루가 중간에서 부러졌다.");
        else {
            rod = true;
            say(L"갈고리 막대를 챙겼다.");
        }
        break;
    case Sink:
        if (smallKey)
            say(L"부표에 달린 열쇠는 이미 꺼냈다.");
        else if (!changed[t])
            say(L"물이 차오른다. 부표가 위쪽 틈까지 올라오면…");
        else if (!rod)
            say(L"안쪽까지 손이 닿지 않는다. 고리에 뭔가 걸 수 있을 텐데.");
        else {
            smallKey = true;
            say(L"부표를 당겨 번개 표시 열쇠를 꺼냈다.");
        }
        break;
    case Locker:
        if (!smallKey)
            say(L"잠겼다. 자물쇠에 부표와 같은 번개 표시가 있다.");
        else {
            unlocked = true;
            say(L"번호표가 사라졌다. 끊긴 파란 끈이 여과조 쪽에 걸려 있다.");
        }
        break;
    case Battery:
        if (pack == Origin) {
            pack = Held;
            say(changed[t] ? L"충전된 전원팩을 챙겼다."
                           : L"방전된 전원팩이다. 끼운 뒤에도 복원할 수 있다.");
        } else if (heating || changed[Heater] || changed[t])
            interact(Heater);
        else
            say(L"전원팩이 방전됐다.");
        break;
    case Filter:
        say(changed[t] ? L"두 고리 아래에 물방울과 눈송이 표찰이 보인다."
                       : L"펌프가 돌아간다. 흙탕물 속에 두 가닥 끈이 보인다.");
        break;
    case Sample:
    case Number:
        if (!rod)
            say(L"긴 갈고리가 있으면 고리를 걸 수 있겠다.");
        else if (t == Sample)
            page = Page::Test;
        else {
            tag = true;
            page = Page::Tag;
        }
        break;
    case Pad:
        if (access)
            say(L"해동실 잠금이 해제되었다.");
        else {
            pin.clear();
            page = Page::Keypad;
        }
        break;
    case Bucket:
        say(changed[t] ? L"빈 통이 가벼워져 반대편이 내려왔다." : L"작은 구멍으로 물이 새고 있다.");
        break;
    case Hatch:
        if (block != Origin)
            say(L"운반 바구니가 비었다.");
        else if (!changed[t])
            say(L"회수창과 창틀을 굳은 접착제가 붙잡고 있다.");
        else if (!open) {
            open = true;
            say(changed[Bucket] ? L"회수창을 열었다." : L"바구니가 너무 높다.");
        } else if (!changed[Bucket])
            say(L"시소 반대쪽이 너무 무겁다.");
        else if (window >= 1) {
            block = Held;
            say(L"얼음 속에 날개 장식 열쇠가 보인다.");
        }
        break;
    case Heater:
        if (key)
            say(L"열쇠를 챙겼다. 승강장으로 돌아가자.");
        else if (changed[t]) {
            key = true;
            say(L"엘리베이터 비상 열쇠를 꺼냈다.");
        } else if (pack == Held) {
            pack = Installed;
            say(L"전원팩을 끼웠다.");
        } else if (block == Held) {
            block = Installed;
            say(L"얼음을 해동기에 넣었다.");
        } else if (pack != Installed)
            say(L"번개 표시 슬롯이 비었다. 세척실에 전원팩이 있다.");
        else if (!changed[Battery])
            say(L"전원팩에 잔량이 없다.");
        else if (block != Installed)
            say(L"가열실이 비었다. 회수창을 확인하자.");
        else {
            heating = true;
            say(L"열선에 불이 들어왔다. 얼음 끝에서 물이 떨어진다.");
        }
        break;
    case Panel:
        if (!key)
            say(L"비상 운전  ·  날개 장식 열쇠를 꽂아야 한다.");
        else {
            inside = true;
            say(L"잠금 해제  ·  탑승 후 하강 버튼을 누르세요.");
        }
        break;
    case Down:
        if (body.p.z < 3.22f)
            say(L"엘리베이터 안으로 들어가자.");
        else {
            clearSelection();
            descent = 1;
        }
        break;
    default:
        say(items[t].name);
        break;
    }
}
} // namespace dot::stage2
