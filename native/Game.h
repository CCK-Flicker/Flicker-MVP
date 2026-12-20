#pragma once
#include "Transfer.h"
#include <deque>
namespace dot {
enum class Mode { Home, Play, Pause, Card, Settings, Pin, Death, Research, Film, End };
enum Cue { Silent, Click, Send, Alarm, Chime, Walk, Boom, Open, Wind };
struct Progress {
    int stage = 0, done = 0, docs = 0, deaths = 0, endings = 0, admin = 0, shifts = 0, muted = 0,
        sens = 5, seconds = 0;
};
struct Input {
    bool held[256]{}, pressed[256]{};
    int dx = 0, dy = 0, wheel = 0;
    bool left = false, right = false;
    float x = 0, y = 0, lookScale = 1;
    void flush();
};
struct Renderer;
struct Help {
    bool cursor = false, open = false, hover = false;
    bool handle(const Input &in, bool paused = false);
    void draw(Renderer &r, const Str &hint) const;
};
struct Frame {
    V p;
    float yaw, pitch;
};
struct Game {
    Progress save;
    bool dirty = false, quit = false;
    // The integrated game reuses the first training room.
    bool tutorial = false, advanceRequested = false;
    Mode mode = Mode::Home, back = Mode::Home;
    int stage = 0, unitFrames = 0, choice = 0, result = 0;
    float t = 0, wall = 0, door = 0, phase = 0, noticeTime = 0, walkDelay = 0, depart = 21;
    bool stamp = false, tool = false, button = false, code = false, auth = false, manage = false,
         crossed = false;
    Str notice, pin;
    Cue sound = Silent;
    Camera cam;
    Player player;
    Help help;
    Transfer tx;
    BeamShot shot;
    std::vector<Object> obj;
    std::vector<Solid> floor, blocks;
    std::deque<Frame> trail;
    int find(Kind k) const;
    int time(Kind k) const;
    int target(float *distance = nullptr) const;
    void level(int n);
    void collision();
    void load(int n);
    void sync();
    void message(Str text, bool bad = false);
    bool enabled(int i) const;
    bool solved() const;
    int available(Str *why = nullptr) const;
    void interact();
    void select(bool past);
    void finish();
    void tick(Input &in);
    void play(Input &in);
    void end(int outcome);
    void menu(Input &in);
    std::vector<Str> options() const;
    Str goal() const;
    Str line() const;
    Str title() const;
    Str department() const;
    Camera view() const;
    bool captured() const { return mode == Mode::Play; }
};
} // namespace dot
