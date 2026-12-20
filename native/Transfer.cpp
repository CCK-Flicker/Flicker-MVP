#include "Transfer.h"
namespace dot {
void Transfer::cancel() {
    if (!active())
        past = future = -1;
}
void Transfer::wheel(int delta) {
    if (!active())
        unit = std::clamp(unit + delta, 1, 12);
}
bool Transfer::select(int id, bool reverse, const std::vector<Object> &objects) {
    if (active() || id < 0 || id >= int(objects.size()) || objects[id].control() ||
        id == (reverse ? future : past))
        return false;
    (reverse ? past : future) = id;
    return true;
}
int Transfer::limit(const std::vector<Object> &objects) const {
    if (!paired() || past == future)
        return 0;
    auto &a = objects[past], &b = objects[future];
    if (a.hours() != b.hours())
        return 0;
    return std::min({unit * 1000, a.ms, b.maxMs - b.ms});
}
bool Transfer::begin(const std::vector<Object> &objects, int permitted) {
    if (active() || permitted <= 0 || permitted > limit(objects))
        return false;
    amount = permitted;
    from = objects[past].ms;
    to = objects[future].ms;
    ticks = 0;
    duration = objects[future].kind == Belt ? 130 : objects[past].kind == Self ? 90 : 80;
    return true;
}
// One interpolation and one integer rounding operation for the pair. No per-object timers.
bool Transfer::advance(std::vector<Object> &objects) {
    if (!active())
        return false;
    ++ticks;
    const int moved =
        std::clamp(int(std::lround(amount * ease(float(ticks) / duration))),
                   ticks == duration ? amount : 1, ticks == duration ? amount : amount - 1);
    objects[past].ms = from - moved;
    objects[future].ms = to + moved;
    if (ticks < duration)
        return false;
    duration = 0;
    return true;
}
Box Object::shape(int stage, int time) const {
    const float t = float(time < 0 ? ms : time) / 1000, u = maxMs ? t * 1000 / maxMs : 0;
    Box b = base;
    switch (kind) {
    case Crate:
        b.c.y = 4 - .4f - 3.2f * u * u;
        break;
    case Belt:
        b.c.z += 8 * u;
        break;
    case Ice:
        b.d.y = std::max(.026f, base.d.y * (1 - u));
        b.c.y = b.d.y * .5f;
        break;
    case Piston:
        b.c.y = t * (base.c.z > 10 ? .615f : .32f) - b.d.y * .5f;
        break;
    case Gate:
        b.c.y += 4 * (1 - u);
        break;
    case Bridge: {
        float f = 1 - u;
        if (stage == 4)
            f = t >= 5 ? (8 - t) / 9 : t >= 3 ? (3 + (5 - t) * 1.5f) / 9 : (9 - t) / 9;
        b.d.z = base.d.z * f;
        b.c.z = base.c.z - (base.d.z - b.d.z) * .5f;
        break;
    }
    default:
        break;
    }
    return b;
}
} // namespace dot
