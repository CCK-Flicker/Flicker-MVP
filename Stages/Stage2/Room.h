#pragma once
#include "../../Campaign/Stage.h"
#include "../../native/Input.h"
#include "../../native/Scene.h"

namespace dot::stage2 {
enum Target {
    Stain,
    Printer,
    Can,
    Glass,
    Panel,
    Pad,
    Down,
    Hook,
    Sink,
    Locker,
    Battery,
    Filter,
    Sample,
    Number,
    Beaker,
    Bottle,
    Bucket,
    Hatch,
    Heater,
    Mug,
    Note,
    Frost,
    None
};
enum class Shift { Fixed, Past, Future };
struct Item {
    const wchar_t *name;
    V pos, size;
    Shift shift = Shift::Fixed;
    int turns = 0;
};
extern const std::array<Item, None> items;
enum class PlaceOf { Origin, Held, Installed };
enum class Page { Game, Guide, Keypad, Tag, Test };
struct Room final : Stage {
    Player body;
    Camera view;
    std::vector<Solid> walls;
    std::array<int, None> age{};
    Target past = None, future = None;
    BeamShot shot{};
    static constexpr int duration = 120, fadeTicks = 150;
    int intro = 0, descent = 0;
    float time = 0, noticeTime = 0, slide = 0, lift = 0, drawer = 0, window = 0;
    Str notice, pin;
    Help help;
    bool flowing = false;
    Page page = Page::Game;
    PlaceOf pack = PlaceOf::Origin, block = PlaceOf::Origin;
    bool rod = false, smallKey = false, unlocked = false, tag = false, access = false;
    bool open = false, heating = false, key = false, liftUnlocked = false;
    Room();
    void enterFrom(const std::string &id) override;
    bool finished() const override { return descent >= 114; }
    bool capture() const override { return !paused && !help.cursor; }
    int sound() const override;
    void tick(Input &) override;
    void draw(Renderer &, const wchar_t *) const override;
    void overlay(Renderer &) const;
    void compose(Scene &) const;
    Box box(Target) const;
    bool present(Target) const;
    bool canShift(Target) const;
    bool valid() const;
    bool ready(Target) const;
    float progress(Target) const;
    void advanceTime();
    Str hint() const;
    const wchar_t *description(Target) const;
    Target aim(float distance = 3.65f, float *hit = nullptr) const;
    void fire(bool rewind);
    void clearSelection();
    void say(Str text);
    void interact(Target);
    void type(const Input &);
    void setup();
};
} // namespace dot::stage2
