#include "../Map.h"
namespace dot {
void ring(Scene &s, V c, float r, float w, int col, float light, int n) {
    for (int i = 0; i < n; i++) {
        auto p = [&](int j) {
            float a = j * 2 * pi / n;
            return c + V{sinf(a) * r, 0, cosf(a) * r};
        };
        s.rod(p(i), p(i + 1), w, col, light);
    }
}
void photo(Scene &s, V p, float w) {
    s.box(p, {w, w * .84f, .034f}, casein);
    s.box(p - V{0, 0, .023f}, {w * .91f, w * .716f, .008f}, white, 0, 2);
}
void worker(Scene &s, V p, float yaw, bool old) {
    V u{cosf(yaw), 0, -sinf(yaw)}, v{sinf(yaw), 0, cosf(yaw)}, h{0, 1, 0};
    auto pt = [&](float x, float y, float z = 0) { return p + u * x + h * y + v * z; };
    s.add(Cube, pt(0, .96f), u * .5f, h * .65f, v * .34f, old ? casein : rust);
    s.add(Cube, pt(0, 1.11f), u * .51f, h * .055f, v * .36f, casein);
    s.rod(pt(0, 1.15f), pt(0, 1.45f), .094f, 0x7d6349);
    s.add(Sphere, pt(0, 1.49f), u * (-.35f), h * .451f, v * (-.371f), old ? stone : casein, 0,
          old ? 10.f : 9.f);
    for (float k : {-1.f, 1.f}) {
        s.rod(pt(.24f * k, 1.2f), pt(.31f * k, .78f, .14f), .091f, rust);
        s.rod(pt(.13f * k, .7f), pt(.13f * k, 0), .11f, green);
        s.rod(pt(.16f * k, 1.31f, .09f), pt(.04f * k, 1.19f, .17f), .037f, coal);
        s.rod(pt(.234f * k, 1.158f, .016f), pt(.30f * k, .915f, .09f), .095f, 0x926431);
        s.add(Cube, pt(k * .123f, .987f, .174f), u * .148f, h * .106f, v * .03f, 0x7a5425);
    }
    s.rod(pt(0, 1.22f, .17f), pt(0, .67f, .17f), .014f, coal);
}
void pipes(Scene &s, float x, float z, float end, float y) {
    for (int j = 0; j < 4; j++) {
        float dx = x + j * .32f;
        s.rod({dx, y, z}, {dx, y, end}, .141f, coal);
        for (float a = z; a < end; a += 2.6f)
            s.rod({dx, y, a}, {dx, y, a + .068f}, .162f, steel);
    }
}
void Map::geometry(Scene &s) {
    auto b = [&](V p, V d, int c, float a = 0) { s.box(p, d, c, a); };
    float t = time;
    if (train()) {
        transit(s);
        return;
    }
    if (final()) {
        film(s);
        return;
    }
    if (inYard()) {
        yard(s);
        devices(s);
        return;
    }
    bool service = place == Place::Service, works = place == Place::Works;
    for (auto &a : solids) {
        if (a.top() <= 0)
            continue;
        if ((service || works) && a.c.z == trainDoor().z)
            continue;
        if (!service && !works && a.c.z >= 34)
            continue;
        if (service && a.d.z == 19) {
            s.rod({a.c.x, .95f, 50}, {a.c.x, .95f, 69}, .055f, rust);
            for (float z = 50; z < 69; z += 1.55f)
                b({a.c.x, .45f, z}, {.078f, .9f, .078f}, steel);
            continue;
        }
        if (place == Place::Ward && a.c.x == 3.33f)
            continue;
        if (a.c.x == 9.85f || a.c.z == 29.77f)
            continue;
        b(a.c, a.d, a.d.y >= 3.9f ? stone : green);
        if (a.d.y >= 3.9f) {
            V d = {a.d.x + .042f, .92f, a.d.z + .042f};
            b({a.c.x, .48f, a.c.z}, d, green);
            d.y = .055f;
            b({a.c.x, 1.064f, a.c.z}, d, green);
            d.y = .17f;
            b({a.c.x, .09f, a.c.z}, d, coal);
        }
    }
    for (auto &r : rooms) {
        float cx = (r.x1 + r.x2) / 2, cz = (r.z1 + r.z2) / 2, w = r.x2 - r.x1, d = r.z2 - r.z1;
        if (r.z1 == 34) {
            b({4, -.09f, 42}, {18, .18f, 18}, steel);
            continue;
        }
        bool span = r.z1 == 50;
        if (span) {
            b({4, -5, 59}, {22, .5f, 19}, coal);
            for (float side : {-1.f, 1.f})
                b({4 + side * 9, 0, 59}, {1, 12, 19}, coal);
            b({4, 5, 59}, {20, 1, 19}, coal);
            for (float z = 50; z < 69; z += 2)
                for (float side : {-1.f, 1.f}) {
                    V p{4 + side * 2, -1, z};
                    s.rod(p, p + V{side * 2, 5, 0}, .15f, steel);
                    s.rod(p, p + V{side * 2, 5, 2}, .087f, steel);
                    b(p + V{0, 1.89f, 0}, {.07f, .08f, .24f}, red, 1);
                }
        } else
            b({cx, 4.12f, cz}, {w, .24f, d}, coal);
        for (float z = r.z1; z < r.z2; z += 1) {
            float gap = span && z >= 51 && z < 61 ? (segment == 6 && complete  ? 0
                                                     : segment == 6 && ready() ? pair[0].ratio()
                                                                               : 1)
                                                  : 0;
            float drop = gap * (1.1f + fabsf(sinf(z)) * 1.4f);
            b({cx, -.112f - drop, z + .5f}, {w, .22f, .986f}, span ? steel : 0x555e5d);
            if (span)
                for (float l : {-1.f, 1.f})
                    b({4 + l * 1.25f, .012f - drop, z + .5f}, {.06f, .035f, .96f}, rust);
        }
        if (!span) {
            pipes(s, r.x1 + .26f, r.z1, r.z2, 3.51f);
            for (float x = r.x1 + .53f; x < r.x2; x += 6) {
                for (float z = r.z1 + 1.74f; z < r.z2; z += 5.3f) {
                    V p{w < 4 ? cx : x + .52f, 3.5f, z};
                    b(p, {.44f, .19f, 1.8f}, coal);
                    for (float dx : {-.093f, .093f})
                        s.rod(p + V{dx, -.12f, -.78f}, p + V{dx, -.12f, .78f}, .05f, white,
                              .85f + .12f * sinf(t * 29 + z));
                }
            }
            for (float z = r.z1; z < r.z2; z += 3.1f)
                for (float side : {-1.f, 1.f})
                    b({cx + (w * .5f - .092f) * side, 1.98f, z}, {.13f, 3.96f, .18f}, steel);
        }
    }
    for (size_t i = 1; i < route.size(); i++) {
        V v = route[i] - route[i - 1];
        float dist = v.length();
        if (route[i].z >= 50 || route[i].z > 18 && place == Place::Ward)
            continue;
        for (float a = .2f; a < dist; a += .69f) {
            V dir = v.unit(), side{dir.z, 0, -dir.x};
            s.add(Cube, route[i - 1] + dir * a + V{0, .005f, 0}, side * .075f, {0, .01f, 0}, dir * .51f,
                  rust, .17f);
        }
    }
    if (service)
        serviceArt(s);
    else if (works)
        worksArt(s);
    else
        archive(s);
    devices(s);
}
} // namespace dot
