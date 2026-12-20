#pragma once
#include "../native/Math.h"

namespace dot {
struct Scene;
}
namespace dot::stage1 {
struct Room;
enum Target { S1_Wire, S1_Tomato, S1_Frame, S1_DrawerBattery, S1_EmployeeCard, S1_DoorIce, S1_Clock, None };

// The same center drives picking and rendering. Model geometry is local to it.
struct Prop {
    Target id;
    const wchar_t *name;
    V hitSize;
    void (*draw)(Scene &, const Room &);
    void (*use)(Room &) = nullptr;
    bool (*canAim)(const Room &) = nullptr;
};
namespace props {
extern const Prop wire, tomato, frame, battery, card, lock, clock;
}
struct Placement {
    const Prop *prop;
    V center;
    int turns = 0;
    V point(V local) const { return center + turnY(local, turns); }
    Box hit() const {
        V size = prop->hitSize;
        if (turns & 1)
            std::swap(size.x, size.z);
        return {center, size};
    }
};
struct Layout {
    V spawn, lookAt, bench, desk;
    int deskTurns = 2;
    std::array<Placement, None> props;
    std::vector<Solid> walls;
    Box exit;
    const Placement &item(Target id) const;
    void validate() const;
};
constexpr int exitBarrier = 1, drawerClearance = 2;
Layout firstRoom();
} // namespace dot::stage1
