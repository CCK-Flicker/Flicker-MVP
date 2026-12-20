#include "../Map.h"
namespace dot {
void Map::socket(Str a, V p, Str b, V q) {
    tx = {};
    pair = {{Self, a, {p, {1.24f, 1.65f, 1.1f}}, 5000, 5000},
            {Receiver, b, {q, {1.24f, 1.65f, 1.1f}}, 0, 5000}};
}
int Map::aim() const {
    if (!ready() || complete)
        return -1;
    float limit = 11;
    for (auto &b : solids)
        limit = std::min(limit, b.intersect(cam.eye, cam.forward()) + .96f);
    int id = -1;
    for (int i = 0; i < int(pair.size()); ++i) {
        Box b = pair[i].base;
        if (seat())
            b.d = {.64f, .93f, .52f};
        float d = b.intersect(cam.eye, cam.forward());
        if (d < limit) {
            limit = d;
            id = i;
        }
    }
    return id;
}
void Map::updateDevices(Input &in) {
    if (ready() && !complete && !tx.active()) {
        tx.wheel(in.wheel);
        if (in.pressed['R'])
            tx.cancel();
        else {
            if (in.left)
                tx.select(aim(), true, pair);
            if (in.right)
                tx.select(aim(), false, pair);
            if (in.pressed['E'] && tx.limit(pair) > 0)
                tx.begin(pair, tx.limit(pair));
        }
    }
    if (tx.active() && tx.advance(pair)) {
        tx.cancel();
        if (inYard()) {
            complete = pair[1].ms == 2000 && pair[2].ms == 3000;
        } else if (pair[1].ms == 5000) {
            if (seat()) {
                exitRequested = true;
                return;
            }
            complete = true;
            pair.clear();
        }
    }
}
void Map::devices(Scene &s) {
    if (ready()) {
        for (int i = 0; i < int(pair.size()); ++i) {
            V p = pair[i].base.c;
            float k = seat() ? .46f : 1;
            if (size_t(i) < s.cellLights.size())
                s.cellLights[i] = {p.x, p.y, p.z, (i ? 1.f : -1.f) * pair[i].ratio() * k};
            s.tag = tx.past == i ? 1.f : tx.future == i ? 2.f : 0.f;
            int col = complete ? white : i ? amber : cyan;
            s.rod(p - V{0, .79f * k, 0}, p + V{0, .79f * k, 0}, .47f * k, coal);
            s.rod({p.x, 0, p.z}, p - V{0, .77f * k, 0}, .15f * k, steel);
            ring(s, {p.x, .055f, p.z}, .29f * k, .053f, coal, 0, 16);
            for (int j = 0; j < 10; j++) {
                V q = p + V{0, (-.55f + j * .12f) * k, 0};
                s.rod(q, q + V{0, .081f * k, 0}, .48f * k, j < 10 * pair[i].ratio() ? col : steel,
                      j < 10 * pair[i].ratio() ? .81f : .08f);
            }
            for (float dy : {-.74f, .69f}) {
                // Cast end caps, radial clamps and recessed bolt heads.
                float sign = dy > 0 ? 1.f : -1.f;
                V cap = p + V{0, .78f * sign * k, 0};
                s.rod(cap, cap + V{0, sign * .053f * k, 0}, .424f * k, steel);
                for (int j = 0; j < 8; ++j) {
                    float a = pi * j * .25f;
                    V out{cosf(a), 0, sinf(a)}, tangent{-sinf(a), 0, cosf(a)};
                    V lug = p + (out * .479f + V{0, dy, 0}) * k;
                    s.add(Cube, lug, out * (.127f * k), {0, .158f * k, 0}, tangent * (.105f * k),
                          j % 2 ? rust : green);
                    s.rod(lug + out * (.063f * k), lug + out * (.08f * k), .033f * k, coal);
                    s.rod(lug + out * (.08f * k), lug + out * (.088f * k), .019f * k, casein);
                }
                ring(s, p + V{0, k * dy, 0}, .48f * k, .055f * k, inYard() ? col : steel,
                     inYard() ? .72f : 0, 16);
                ring(s, p + V{0, k * dy * .914f, 0}, .482f * k, .014f * k, col, .47f, 24);
            }
            for (int j = 0; j < 4; j++) {
                float a = pi * (.25f + .5f * j);
                V q = p + V{cosf(a), 0, sinf(a)} * (.501f * k);
                // The scale is visible from either approach to a transfer cylinder.
                if (j % 2 == 0) {
                    V tangent{-sinf(a), 0, cosf(a)};
                    V out{cosf(a), 0, sinf(a)};
                    s.add(Cube, q, out * (.052f * k), {0, 1.16f * k, 0}, tangent * (.112f * k), coal);
                    for (int mark = 0; mark < 10; ++mark) {
                        V tick = q + (out * .03f + V{0, -.51f + mark * .12f, 0}) * k;
                        s.add(Cube, tick, out * (.011f * k), {0, .016f * k, 0},
                              tangent * ((mark % 2 ? .051f : .09f) * k), casein);
                    }
                }
                s.rod(q - V{0, .73f * k, 0}, q + V{0, .71f * k, 0}, .025f * k, steel);
                for (float y : {-.59f, .55f})
                    s.rod(q + V{0, y * k, 0}, q + V{0, (y + .07f) * k, 0}, .044f * k, rust);
            }
            s.tag = 0;
            Str name = pair[i].name;
            if (inYard())
                name += L"   " + num(pair[i].ms / 1000) +
                        (i == 1   ? L" / 2초"
                         : i == 2 ? L" / 3초"
                                  : L"초");
            s.label(p + V{0, k * 1.06f, 0}, name, col, k * .16f);
            int delta = tx.active() ? 0 : tx.limit(pair);
            if (delta && (tx.past == i || tx.future == i)) {
                s.pass = Ghost;
                s.alpha = .44f;
                float q = (pair[i].ms + (tx.past == i ? -delta : delta)) / 5000.f;
                s.rod(p - V{0, k * .58f, 0}, p + V{0, k * (1.18f * q - .562f), 0}, .537f * k, col, 1);
                s.alpha = 1;
                s.pass = Opaque;
            }
        }
        if (tx.paired()) {
            V a = pair[tx.past].base.c, bp = pair[tx.future].base.c, last = a;
            for (int j = 1; j <= 60; j++) {
                float f = j / 60.f;
                V q = mix(a, bp, f) + V{0, sinf(pi * f) * (seat() ? .24f : .77f), 0};
                s.rod(last, q, tx.active() ? .028f : .014f,
                      fmodf(f + 1 - fmodf(time, 1.f), 1.f) < .09f ? white
                      : f < .5f                                   ? cyan
                                                                  : amber,
                      1);
                last = q;
            }
        }
    }
    if (tool && !boarding && !seat() && !(place == Place::Ward && cam.eye.z > 20)) {
        s.pass = Device;
        Game state;
        state.tx = tx;
        state.t = time;
        s.instrument(state, {.328f, -.213f, .54f}, .73f);
        s.pass = Opaque;
    }
}
} // namespace dot
