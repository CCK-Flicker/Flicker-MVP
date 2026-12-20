#include "Room.h"
namespace dot::stage1 {
namespace {
bool startsOld(Target id) {
    return id == S1_Wire || id == S1_Frame || id == S1_EmployeeCard;
}
} // namespace

bool Room::exposed(Target id) const {
    if (id == None)
        return false;
    auto canAim = layout.item(id).prop->canAim;
    return !canAim || canAim(*this);
}
bool Room::valid() const {
    return past != future && exposed(past) && exposed(future) && age[past] > 0 && age[future] < capacity(future);
}
bool Room::ready(Target id) const {
    return id != None && id != S1_Clock && age[id] == (startsOld(id) ? 0 : duration);
}
float Room::progress(Target id) const {
    if (id == None)
        return 0;
    if (id == S1_Clock)
        return float(age[id]) / capacity(id);
    return ease(float(startsOld(id) ? duration - age[id] : age[id]) / duration);
}
void Room::advanceTime() {
    // Each held tick moves exactly one unit. Swapping the beams undoes it,
    // even if a different pair was selected in the meantime.
    flowing = true;
    noticeTime = 0;
    --age[past];
    ++age[future];
    if (age[past] == 0 || age[future] == capacity(future)) {
        if (past == S1_Wire && ready(past))
            commit(PowerRestored);
        else if (future == S1_DrawerBattery && ready(future))
            commit(BatteryDrained);
        else if (future == S1_DoorIce && ready(future))
            commit(IceMelted);
        else
            commit(ExchangeEnded);
    }
}
void Room::select(Target id, bool rewind) {
    if (!exposed(id))
        return;
    Target &slot = rewind ? past : future, &other = rewind ? future : past;
    if (other == id)
        other = None;
    slot = id;
    noticeTime = 0;
}
Str Room::hint() const {
    if (state == CardTagged)
        return L"열린 문을 지나 복도로 나가세요.";
    if (drawer && drawer < slide)
        return L"서랍이 열리면 안쪽을 살펴보세요.";
    if (ready(S1_Tomato) && !eaten)
        return L"구석 화분의 빨간 방울토마토에 다가가 E로 먹으세요.";
    if (!drawer && ready(S1_DrawerBattery))
        return L"책상 앞에서 잠금장치를 바라보고 E로 서랍을 여세요.";
    if (!hasCard && drawer && ready(S1_EmployeeCard))
        return L"서랍 속 사원증에 다가가 E로 챙기세요.";
    if (hasCard && ready(S1_DoorIce) && ready(S1_Wire))
        return L"출입문 옆 단말기에 다가가 E로 사원증을 대세요.";

    // Suggest a feasible move from the actual balances, including recovery
    // if both starting sources were spent before opening the drawer.
    Target a = None, b = None;
    for (Target id : {S1_Wire, S1_Frame, S1_EmployeeCard, S1_DoorIce, S1_Tomato, S1_Clock})
        if (exposed(id) && age[id] > 0) {
            a = id;
            break;
        }
    for (Target id : {S1_Tomato, S1_DrawerBattery, S1_DoorIce, S1_Clock})
        if (id != a && exposed(id) && age[id] < capacity(id)) {
            b = id;
            break;
        }
    if (a == None || b == None)
        return L"책상 서랍과 출입문 옆 단말기를 확인하세요.";
    if (past == a && future == b)
        return L"F를 꾹 누르세요. 손을 떼면 그 자리에서 멈춥니다.";
    return Str(layout.item(a).prop->name) + L" 좌클릭  →  " + layout.item(b).prop->name +
           L" 우클릭 후 F를 꾹 누르세요.";
}
} // namespace dot::stage1
