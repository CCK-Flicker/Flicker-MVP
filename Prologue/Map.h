#pragma once
#include "../native/Renderer.h"
#include "../native/Input.h"
namespace dot {
enum class Place { Service, Rail, Works, Parallel, Yard, Ward, Chamber, Recall, Title };
struct Sector {
    const wchar_t *name;
    float x1, z1, x2, z2;
};
struct Map {
    Place place = Place::Service;
    Camera cam;
    Player player;
    std::vector<Solid> solids;
    std::vector<Sector> rooms;
    std::vector<V> route;
    std::vector<Object> pair;
    Transfer tx;
    float time = 0, elapsed = 0, fade = 0;
    float boarding = 0, opening = 0;
    Camera approach;
    int segment = 0;
    bool exitRequested = false;
    bool tool = false, paused = false, chart = false, quiet = false, complete = false, terminal = false;
    bool train() const { return place == Place::Rail || place == Place::Parallel; }
    bool seat() const { return place == Place::Chamber; }
    bool final() const { return place == Place::Recall || place == Place::Title; }
    bool ready() const { return pair.size() >= 2; }
    bool inYard() const { return place == Place::Yard; }
    V trainDoor() const { return place == Place::Service ? V{4, 0, 67.25f} : V{2, 0, 25.5f}; }
    bool canBoard() const {
        V delta = player.p - trainDoor();
        return complete && fabsf(delta.x) < 1.5f && delta.length() < 3;
    }
    float rideEnd() const { return place == Place::Rail ? 28.f : 16.f; }
    float travel(float t) const;
    void platform(Scene &);
    void serviceLayout();
    void worksLayout();
    void wardLayout();
    void atChair();
    void yardLayout();
    void serviceTriggers(bool use);
    void worksTriggers();
    void wardTriggers(bool use);
    void serviceArt(Scene &);
    void worksArt(Scene &);
    void updateDevices(Input &);
    void yard(Scene &);
    void yardGates();
    void devices(Scene &);
    V next() const;
    Str hint() const;
    Str line() const;
    void load(Place where);
    void layout();
    void socket(Str source, V a, Str sink, V b);
    void tick(Input &);
    void draw(Renderer &, const wchar_t *file = nullptr);
    void geometry(Scene &);
    void overlay(Renderer &);
    void transit(Scene &);
    void archive(Scene &);
    void film(Scene &);
    int aim() const;
};
void loadArt(Renderer &);
void verifyMap(HWND);
constexpr int coal = 0x172224, steel = 0x4f6061, casein = 0xa5a598, green = 0x374f47, stone = 0x777e7c,
              rust = 0xac7734, white = 0xbce0df, red = 0xf13727, cyan = 0x40e1d1, amber = 0xfa9a3d;
inline V point(float x, float z) {
    return {x, 0, z};
}
void pipes(Scene &, float x, float z, float end, float y);
void ring(Scene &, V, float, float, int, float light = 0, int count = 48);
void worker(Scene &, V, float, bool = false);
void photo(Scene &, V, float);
} // namespace dot
