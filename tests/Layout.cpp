#include "Check.h"
#include "../Campaign/Campaign.h"
namespace dot::tests {
void prologueLayout() {
    Campaign game;
    auto &m = game.map;
    for (const char *id : {"service", "works", "ward", "yard"}) {
        game.load(id);
        check(!m.rooms.empty() && !m.route.empty() && !m.solids.empty(), "empty playable area");
        for (auto &box : m.solids) {
            check(box.d.x > 0 && box.d.y > 0 && box.d.z > 0, "invalid solid");
            check(box.top() <= 0 || !box.covers(m.player.p, .2f), "blocked spawn");
        }
        Scene scene;
        m.geometry(scene);
        check(!scene.data[Opaque][Cube].empty(), "no background");
    }
    check(m.pair.size() == 3, "yard devices");
    Scene scene;
    m.devices(scene);
    for (size_t i = 0; i < m.pair.size(); ++i) {
        auto light = scene.cellLights[i];
        check((V{light.x, light.y, light.z} - m.pair[i].base.c).length() < .0001f,
              "device and light alignment");
    }
    game.load("rail");
    check(m.solids.empty() && m.rooms.empty() && m.route.empty() && m.pair.empty(),
          "layout persisted on train");
}
} // namespace dot::tests
