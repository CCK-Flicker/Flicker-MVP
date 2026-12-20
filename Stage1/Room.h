#pragma once
#include "Layout.h"
#include "../Campaign/Stage.h"
#include "../native/Input.h"

namespace dot::stage1 {
// Events drive one-shot cues. Prop state is independent of the order of those cues.
enum Event {
    Wake,
    PowerRestored,
    TomatoConsumed,
    BatteryDrained,
    DrawerOpened,
    IceMelted,
    ExchangeEnded,
    CardCollected,
    CardTagged,
    Stage1Completed
};
struct Room final : Stage {
    Layout layout;
    Event state = Wake;
    Camera view;
    Player body;
    std::vector<Solid> walls;
    BeamShot shot;
    Target past = None, future = None;
    static constexpr int duration = 120, slide = 30, opening = 60;
    static constexpr int rise = 180;
    static constexpr int clearHold = 72, fadeOut = 48, blackHold = 12;
    static constexpr int exitTicks = clearHold + fadeOut + blackHold;
    int clearTicks = 0;
    static constexpr int capacity(Target id) { return id == S1_Clock ? 2 * duration : duration; }
    // Age is conserved. Wire, frame and card start at the end of their timeline.
    std::array<int, None> age{};
    int wakeTicks = 0, drawer = 0, door = 0;
    bool eaten = false, hasCard = false, flowing = false;
    Help help;
    float time = 0, since = 0, noticeTime = 0;
    Str notice;
    bool inspecting = false;
    explicit Room(Layout plan = firstRoom());
    bool finished() const override { return state == Stage1Completed && clearTicks >= exitTicks; }
    int sound() const override { return since < .5f ? int(state) : 0; }
    bool awake() const { return wakeTicks >= rise; }
    bool capture() const override { return !paused && !help.cursor; }
    const wchar_t *dialogue() const override {
        return awake() && wakeTicks < rise + 240 && !eaten ? L"으.. 여기가 어디지? 배고파.." : nullptr;
    }
    bool exposed(Target id) const;
    bool ready(Target id) const;
    void advanceTime();
    Str hint() const;
    Target aim(float range = 3.65f, float *distance = nullptr) const;
    void fire(bool rewind);
    bool valid() const;
    float progress(Target id) const;
    void tick(Input &in) override;
    void select(Target id, bool rewind);
    void interact(Target id);
    void say(Str s);
    void commit(Event event);
    void compose(Scene &scene, float light) const;
    void draw(Renderer &r, const wchar_t *file = nullptr) const override;
    void overlay(Renderer &r) const;
};
void verify(HWND window, bool shots);
} // namespace dot::stage1
