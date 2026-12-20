#include "Room.h"
namespace dot::stage1 {
namespace {
struct Exchange {
    Event start, result;
    Target past, future;
};
constexpr Exchange exchanges[] = {
    {Wake, Pair1Completed, S1_Wire, S1_Tomato},
    {TomatoConsumed, Pair2Completed, S1_Frame, S1_DrawerBattery},
    {DrawerOpened, Pair3Completed, S1_EmployeeCard, S1_DoorIce}};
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
            return;
        }
}
void Room::select(Target id, bool rewind) {
    // The beam can mark any exposed, unchanged prop. Only F checks the solution.
    if (id == None || transfer || progress(id) >= 1.f)
        return;
    Target &slot = rewind ? past : future, &other = rewind ? future : past;
    if (other == id)
        other = None;
    slot = id;
    noticeTime = 0;
}
} // namespace dot::stage1
