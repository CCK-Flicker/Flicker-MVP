#pragma once
#include "Math.h"
namespace dot {
enum Kind {
    Bridge,
    Plant,
    Crate,
    Clock,
    Glass,
    Ice,
    Belt,
    Receiver,
    Bomb,
    Piston,
    Paper,
    Monitor,
    Archive,
    Security,
    Lift,
    Self,
    Gate,
    Salary,
    Life,
    Central,
    Route,
    Stamp,
    Tool,
    Button,
    Keypad,
    Auth,
    Manage
};
struct Object {
    Kind kind;
    Str name;
    Box base;
    int ms, maxMs;
    bool hours() const { return kind >= Salary && kind <= Route; }
    bool control() const { return kind >= Stamp; }
    float sec() const { return float(ms) * .001f; }
    float ratio() const { return maxMs ? float(ms) / maxMs : 0; }
    Box shape(int stage, int time = -1) const;
};
struct BeamShot {
    static constexpr int duration = 13;
    V impact;
    bool rewind = false;
    int ticks = 0;
};
struct Transfer {
    int past = -1, future = -1, unit = 5;
    int ticks = 0, duration = 0, amount = 0, from = 0, to = 0;
    bool active() const { return duration > 0; }
    bool paired() const { return past >= 0 && future >= 0; }
    bool select(int id, bool reverse, const std::vector<Object> &objects);
    void cancel();
    void wheel(int delta);
    int limit(const std::vector<Object> &objects) const;
    bool begin(const std::vector<Object> &objects, int permitted);
    bool advance(std::vector<Object> &objects);
};
} // namespace dot
