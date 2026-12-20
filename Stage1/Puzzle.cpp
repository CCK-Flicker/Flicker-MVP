#include "Room.h"
namespace dot::stage1 {
namespace {
struct Exchange {
    Event start, result;
    Target past, future;
    const wchar_t *notice;
};
constexpr Exchange exchanges[] = {
    {Wake, Pair1Completed, S1_Wire, S1_Tomato, L"전선 연결 완료   ·   토마토가 익었다."},
    {TomatoConsumed, Pair2Completed, S1_Frame, S1_DrawerBattery, L"사진 복구 완료   ·   서랍 잠금 해제"},
    {DrawerOpened, Pair3Completed, S1_EmployeeCard, S1_DoorIce,
     L"사원증 복구 완료   ·   얼음이 녹았다."}};
} // namespace

Target Room::active(bool rewind) const {
    for (auto &e : exchanges)
        if (state == e.start)
            return rewind ? e.past : e.future;
    return None;
}
bool Room::valid() const {
    return active() != None && past == active() && future == active(false);
}
float Room::progress(Target id) const {
    for (auto &e : exchanges)
        if (id == e.past || id == e.future)
            return state == e.start ? ease(float(transfer) / duration) : state >= e.result ? 1.f : 0.f;
    return 0;
}
void Room::finishTransfer() {
    for (auto &e : exchanges)
        if (state == e.start) {
            transfer = 0;
            commit(e.result);
            say(e.notice);
            return;
        }
}
void Room::select(Target id, bool rewind) {
    if (active() == None || (id != active() && id != active(false)))
        return;
    Target &slot = rewind ? past : future, &other = rewind ? future : past;
    if (other == id)
        other = None;
    slot = id;
    noticeTime = 0;
}
} // namespace dot::stage1
