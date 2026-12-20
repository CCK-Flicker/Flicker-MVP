#pragma once
#include "Layout.h"
#include "../Campaign/Stage.h"
#include "../native/Input.h"

namespace dot::stage1 {
// Each event is also the last committed checkpoint. Animations never mutate just one item.
enum Event {
    Wake,
    Pair1Completed,
    TomatoConsumed,
    Pair2Completed,
    DrawerOpened,
    Pair3Completed,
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
    struct Shot {
        V impact;
        bool rewind = false;
        int ticks = 0;
    } shot;
    static constexpr int flashTicks = 13;
    Target past = None, future = None;
    static constexpr int duration = 120, slide = 30, opening = 60;
    int transfer = 0, drawer = 0, door = 0;
    float time = 0, since = 0, noticeTime = 0;
    Str notice;
    bool inspecting = false;
    explicit Room(Layout plan = firstRoom());
    bool finished() const override { return state == Stage1Completed; }
    int sound() const override { return since < .5f ? int(state) : 0; }
    Target active(bool rewind = true) const;
    void finishTransfer();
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
