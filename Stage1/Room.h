#pragma once
#include "../native/Renderer.h"
#include "../native/Input.h"

namespace dot::stage1 {
enum Target { S1_Wire, S1_Tomato, S1_Frame, S1_DrawerBattery, S1_EmployeeCard, S1_DoorIce, None };
struct Item {
    Box hit;
    const wchar_t *name;
};
inline constexpr Item items[] = {{{{-2.35f, 1.46f, 2.48f}, {1.24f, .96f, .36f}}, L"전선"},
                                 {{{-.95f, 1.32f, 2.34f}, {.94f, 1.28f, .8f}}, L"토마토"},
                                 {{{.9f, 1.47f, 2.36f}, {1.02f, .82f, .32f}}, L"액자"},
                                 {{{2.08f, .81f, 2.04f}, {1.28f, .58f, .3f}}, L"잠금장치 배터리"},
                                 {{{2.08f, .93f, 1.64f}, {1.14f, .30f, .68f}}, L"사원증"},
                                 {{{3.81f, 1.39f, 1.49f}, {.38f, .89f, .72f}}, L"도어록 얼음"}};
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
struct Room {
    Event state = Wake;
    Camera view;
    Player body;
    std::vector<Solid> walls;
    Target past = None, future = None;
    static constexpr int duration = 120, slide = 30, opening = 60;
    int transfer = 0, drawer = 0, door = 0;
    float time = 0, since = 0, noticeTime = 0;
    Str notice;
    bool photo = false, paused = false;
    Room();
    Target active() const;
    Target aim(float range = 3.65f) const;
    bool valid() const;
    float progress(Target id) const;
    void tick(Input &in);
    void select(Target id, bool rewind);
    void interact(Target id);
    void say(Str s);
    void commit(Event event);
    void draw(Renderer &r, const wchar_t *file = nullptr) const;
    void overlay(Renderer &r) const;
};
void verify(HWND window, bool shots);
} // namespace dot::stage1
