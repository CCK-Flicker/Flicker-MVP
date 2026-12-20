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
        return heating && !key;
    if (t == Battery && pack == Installed)
        return !heating;
    if (t == Hatch && open)
        return false;
    return true;
}
bool Room::valid() const {
    return past != future && canShift(past) && canShift(future) && age[past] > 0 &&
           age[future] < duration;
}
bool Room::ready(Target t) const {
    return age[t] == (items[t].shift == Shift::Past ? 0 : duration);
}
float Room::progress(Target t) const {
    const int advanced = items[t].shift == Shift::Past ? duration - age[t] : age[t];
    return ease(float(advanced) / duration);
}
void Room::advanceTime() {
    flowing = true;
    noticeTime = 0;
    --age[past];
    ++age[future];
    if (age[past] == 0 || age[future] == duration)
        clearSelection();
}
const wchar_t *Room::description(Target t) const {
    switch (t) {
    case Stain:
        return ready(t) ? L"젖은 발자국이 세척실로 이어진다." : L"진흙 얼룩에 구두 굽 자국이 남아 있다.";
    case Printer:
        return ready(t) ? L"인수인계서가 출력됐다." : L"인수인계서가 롤러에 반쯤 걸려 있다.";
    case Can:
        return ready(t) ? L"캔 옆면이 다시 펴졌다." : L"옆면이 눌려 찌그러졌다.";
    case Glass:
    case Bottle:
        return ready(t) ? L"유리 표면이 맑아졌다." : L"유리 표면에 물기가 맺혀 있다.";
    case Panel:
        return liftUnlocked ? L"잠금이 풀려 문이 열린다." : L"날개 표시 아래에 열쇠 구멍이 있다.";
    case Pad:
        return access ? L"출입문 잠금이 해제됐다." : L"세 자리 번호를 입력하는 잠금장치다.";
    case Down:
        return L"승강기 안에서 누르는 하강 버튼이다.";
    case Hook:
        return ready(t) ? L"손잡이와 갈고리가 이어졌다." : L"갈고리 자루가 중간에서 부러졌다.";
    case Sink:
        if (smallKey)
            return L"부표에 매달렸던 열쇠를 건졌다.";
        return ready(t) ? L"부표가 회수 틈 높이까지 올라왔다." : L"물이 흐르고 부표는 틈보다 낮다.";
    case Locker:
        return unlocked ? L"눈송이 표찰이 있던 자리에 끊긴 끈이 남아 있다."
                        : L"자물쇠 옆에 번개 표시가 있다.";
    case Battery:
        return ready(t) ? L"잔량 표시등이 모두 켜져 있다." : L"전원팩이 방전됐다.";
    case Filter:
        return ready(t) ? L"물이 맑아져 표찰 두 개가 드러났다." : L"펌프가 돌고 물이 탁하다.";
    case Sample:
    case Number:
        if (!ready(Filter))
            return L"고리 아래로 끈이 이어진다.";
        return t == Sample ? L"물방울 표찰과 연결된 고리다." : L"파란 끈과 눈송이 표찰이 보인다.";
    case Bucket:
        return ready(t) ? L"물이 빠져 반대쪽 바구니가 내려왔다." : L"가득 찬 통 아래로 물이 샌다.";
    case Hatch:
        if (open)
            return L"회수창이 올라갔다.";
        return ready(t) ? L"창틀과 창 사이에 틈이 보인다." : L"굳은 접착제가 창을 붙잡고 있다.";
    case Heater:
        if (key)
            return L"비상 열쇠를 꺼낸 가열실이다.";
        if (ready(t))
            return L"얼음이 녹고 받침에 열쇠가 남았다.";
        return heating ? L"열선이 뜨겁고 얼음에서 물이 떨어진다."
                       : L"옆면에 번개 표시가 있는 전원 슬롯이 있다.";
    case Beaker:
    case Mug:
        return ready(t) ? L"옆면의 금이 사라졌다." : L"옆면에 금이 나 있다.";
    case Note:
        return ready(t) ? L"종이의 접힌 부분이 펴졌다." : L"점검표가 구겨져 있다.";
    case Frost:
        return ready(t) ? L"얼음 표본이 물로 바뀌었다." : L"얕은 받이 위의 얼음 표본이다.";
    default:
        return L"";
    }
}
Str Room::hint() const {
    if (liftUnlocked)
        return L"승강기 안으로 들어가 하강 버튼을 누르세요.";
    if (key)
        return L"중앙 승강장에서 날개 표시가 붙은 열쇠 구멍을 살피세요.";
    if (past != None && future != None)
        return valid() ? L"F를 누르는 동안 양쪽의 시간이 함께 변합니다."
                       : L"과거 게이지에 잔량, 미래 게이지에 빈 공간이 필요합니다.";
    if (body.p.x > 4) {
        if (ready(Heater))
            return L"해동기 받침에서 비상 열쇠를 꺼내세요.";
        if (heating)
            return L"작동 중인 해동기와 시간을 내줄 소품을 찾아보세요.";
        if (block == Origin)
            return L"새는 물통과 회수창의 접합부를 살피세요.";
        if (pack == Origin)
            return L"해동기 슬롯의 번개 표시를 세척실에서 찾아보세요.";
        return L"얼음과 잔량이 있는 전원팩을 해동기에 넣으세요.";
    }
    if (body.p.x < -4) {
        if (!rod || !smallKey)
            return L"세면대의 부표 고리와 옆에 있는 갈고리를 살피세요.";
        if (!unlocked)
            return L"보관함 자물쇠에 부표와 같은 번개 표시가 있습니다.";
        if (!tag && !access)
            return L"끊긴 파란 끈을 따라 여과조를 확인하세요.";
        if (pack == Origin)
            return L"보관함 안의 전원팩을 챙기세요.";
    }
    if (access)
        return L"오른쪽 해동실에 비상 열쇠가 있습니다.";
    if (tag)
        return L"번호표의 숫자를 오른쪽 해동실 번호키에 입력하세요.";
    return L"인쇄기와 바닥을 살피거나 물소리가 나는 방으로 가세요.";
}
void Room::type(const Input &k) {
    if (k.pressed[VK_BACK] && !pin.empty())
        pin.pop_back();
    for (int n = 0; n < 10 && pin.size() < 3; ++n)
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
        if (ready(t))
            page = Page::Guide;
        else
            say(L"비상 운전 인수인계서… 아직 출력 중이다.");
        break;
    case Stain:
        say(ready(t) ? L"젖은 발자국이 세척실로 이어진다."
                     : L"진흙이 번졌다. 구두 굽 자국이 남아 있다.");
        break;
    case Hook:
        if (!ready(t))
            say(L"갈고리 자루가 중간에서 부러졌다.");
        else {
            rod = true;
            say(L"갈고리 막대를 챙겼다.");
        }
        break;
    case Sink:
        if (smallKey)
            say(L"부표에 달린 열쇠는 이미 꺼냈다.");
        else if (!ready(t))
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
            say(ready(t) ? L"충전된 전원팩을 챙겼다."
                         : L"방전된 전원팩이다. 끼운 뒤에도 복원할 수 있다.");
        } else if (heating || ready(Heater) || ready(t))
            interact(Heater);
        else
            say(L"전원팩이 방전됐다.");
        break;
    case Filter:
        say(ready(t) ? L"두 고리 아래에 물방울과 눈송이 표찰이 보인다."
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
        say(ready(t) ? L"빈 통이 가벼워져 반대편이 내려왔다." : L"작은 구멍으로 물이 새고 있다.");
        break;
    case Hatch:
        if (block != Origin)
            say(L"운반 바구니가 비었다.");
        else if (!ready(t))
            say(L"회수창과 창틀을 굳은 접착제가 붙잡고 있다.");
        else if (!open) {
            open = true;
            say(ready(Bucket) ? L"회수창을 열었다." : L"바구니가 너무 높다.");
        } else if (!ready(Bucket))
            say(L"시소 반대쪽이 너무 무겁다.");
        else if (window >= 1) {
            block = Held;
            say(L"얼음 속에 날개 장식 열쇠가 보인다.");
        }
        break;
    case Heater:
        if (key)
            say(L"열쇠를 챙겼다. 승강장으로 돌아가자.");
        else if (ready(t)) {
            key = true;
            heating = false;
            say(L"엘리베이터 비상 열쇠를 꺼냈다.");
        } else if (pack == Held) {
            pack = Installed;
            say(L"전원팩을 끼웠다.");
        } else if (block == Held) {
            block = Installed;
            say(L"얼음을 해동기에 넣었다.");
        } else if (pack != Installed)
            say(L"번개 표시 슬롯이 비었다. 세척실에 전원팩이 있다.");
        else if (!ready(Battery))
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
            liftUnlocked = true;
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
