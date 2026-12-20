#pragma once
#include "Scene.h"

namespace dot {
struct Vertex {
    V p, n;
};

// Build shared unit meshes once, alongside the primitive meshes in the static vertex buffer.
inline void appendPropMeshes(std::vector<Vertex> &mesh, int *start, int *count) {
    auto grid = [&](Mesh id, int cols, int rows, auto vertex) {
        start[id] = int(mesh.size());
        std::vector<Vertex> points;
        for (int j = 0; j <= rows; ++j)
            for (int i = 0; i <= cols; ++i)
                points.push_back(vertex(float(i) / cols, float(j) / rows));
        for (int j = 0; j < rows; ++j)
            for (int i = 0; i < cols; ++i) {
                int a = j * (cols + 1) + i, b = a + cols + 1;
                mesh.insert(mesh.end(), {points[a], points[b], points[a + 1], points[b], points[b + 1],
                                         points[a + 1]});
            }
        count[id] = int(mesh.size()) - start[id];
    };
    // Revolve a cross-section from the underside up and back down the inside wall.
    auto turn = [&](Mesh id, const std::vector<V> &profile) {
        int end = int(profile.size()) - 1;
        grid(id, 56, end, [&](float u, float v) {
            int i = int(v * end + .5f);
            V p = profile[i], a = profile[std::max(0, i - 1)], b = profile[std::min(end, i + 1)];
            V tangent = ((p - a).unit() + (b - p).unit()).unit();
            V radial{cosf(2 * pi * u), 0, sinf(2 * pi * u)};
            return Vertex{radial * p.x + V{0, p.y, 0}, radial * tangent.y - V{0, tangent.x, 0}};
        });
    };
    turn(Planter, {{0, -.5f},
                   {.321f, -.5f},
                   {.34f, -.489f},
                   {.35f, -.45f},
                   {.429f, .219f},
                   {.432f, .23f},
                   {.485f, .237f},
                   {.497f, .255f},
                   {.5f, .449f},
                   {.494f, .479f},
                   {.478f, .497f},
                   {.455f, .5f},
                   {.437f, .485f},
                   {.431f, .449f},
                   {.421f, .31f},
                   {.314f, -.411f},
                   {0, -.411f}});
    turn(Saucer, {{0, -.5f},
                  {.309f, -.5f},
                  {.33f, -.42f},
                  {.34f, -.24f},
                  {.434f, -.12f},
                  {.488f, .205f},
                  {.5f, .36f},
                  {.496f, .46f},
                  {.476f, .5f},
                  {.459f, .396f},
                  {.434f, .223f},
                  {.371f, .064f},
                  {.302f, -.016f},
                  {0, -.016f}});
    turn(Cup, {{0, -.5f},
               {.357f, -.5f},
               {.381f, -.49f},
               {.396f, -.46f},
               {.424f, -.433f},
               {.448f, -.391f},
               {.46f, -.31f},
               {.485f, .429f},
               {.5f, .459f},
               {.496f, .485f},
               {.478f, .5f},
               {.453f, .49f},
               {.446f, .462f},
               {.413f, -.316f},
               {.39f, -.39f},
               {0, -.39f}});
    turn(Shade, {{.466f, -.5f},
                 {.495f, -.485f},
                 {.5f, -.458f},
                 {.484f, -.421f},
                 {.465f, -.39f},
                 {.433f, -.125f},
                 {.398f, .028f},
                 {.345f, .146f},
                 {.27f, .233f},
                 {.162f, .29f},
                 {.146f, .331f},
                 {.14f, .45f},
                 {.118f, .493f},
                 {0, .5f}});
    turn(Knob, {{0, -.5f},
                {.41f, -.5f},
                {.485f, -.45f},
                {.5f, -.33f},
                {.496f, -.22f},
                {.465f, -.145f},
                {.436f, -.111f},
                {.413f, .137f},
                {.355f, .29f},
                {.26f, .412f},
                {.134f, .493f},
                {0, .5f}});
    turn(Grip, {{0, -.5f},
                {.23f, -.491f},
                {.413f, -.442f},
                {.5f, -.347f},
                {.5f, -.11f},
                {.431f, .202f},
                {.332f, .337f},
                {.349f, .384f},
                {.457f, .425f},
                {.46f, .466f},
                {.39f, .5f},
                {0, .5f}});

    // Differentiate the actual surface so the light follows curls, lobes and fabric folds.
    auto surface = [&](Mesh id, int cols, int rows, auto point) {
        grid(id, cols, rows, [&](float u, float v) {
            float a = clamp(u, .0005f, .9995f), b = clamp(v, .0005f, .9995f);
            V du = (point(a + .0005f, b) - point(a - .0005f, b)).unit();
            V dv = (point(a, b + .0005f) - point(a, b - .0005f)).unit();
            return Vertex{point(u, v), cross(dv, du).unit()};
        });
    };
    surface(Fruit, 64, 32, [](float u, float v) {
        float a = u * 2 * pi, t = v * pi, lobe = cosf(6 * a + .23f * sinf(3 * a));
        float r = .494f * sinf(t) * (1 - .092f * cosf(t) + lobe * (.012f + .048f * powf(v, 4)));
        float y = -.476f * cosf(t) - .126f * expf(-r * r * 85) * v + .016f * lobe * sinf(t) * v;
        return V{r * cosf(a), y, r * sinf(a)};
    });
    surface(Leaf, 32, 10, [](float u, float v) {
        float w = 2 * v - 1, t = sinf(pi * u);
        float width = powf(std::max(t, 0.f), .8f) * (1.1f - .31f * u + .121f * sinf(u * 44));
        return V{u - .5f, t * (.345f - .224f * fabsf(w) + .094f * sinf(12 * u + 3 * w)) - .245f * u * u,
                 .5f * w * width + .054f * sinf(5 * u)};
    });
    surface(Pillow, 64, 32, [](float u, float v) {
        auto bend = [](float a) { return copysignf(powf(fabsf(a), .55f), a); };
        float t = (v - .5f) * pi, x = bend(cosf(2 * pi * u)) * bend(cosf(t)),
              z = bend(sinf(2 * pi * u)) * bend(cosf(t));
        float edge = std::max(fabsf(x), fabsf(z));
        float folds = .043f * sinf(x * 24 + z * 3) * sinf(z * 21 + x * 3) * edge;
        return V{.5f * x, bend(sinf(t)) * (.5f - .13f * edge * edge + folds), .5f * z};
    });
    surface(Quilt, 52, 54, [](float u, float v) {
        float w = 2 * u - 1, side = ease((fabsf(w) - .84f) / .16f);
        float fold = sinf(v * 27 + 3 * w) + .54f * sinf(v * 51 - w * 8) + .33f * cosf(w * 23 + v * 11);
        return V{w * (.582f - .084f * side) + side * .009f * fold,
                 .4f - side * .87f + .043f * fold + .08f * sinf(8 * w + v * 7),
                 v - .5f + .008f * sinf(8 * w)};
    });
    surface(Drape, 64, 24, [](float u, float v) {
        float t = (u - .5f) * 2, spread = .37f + .68f * powf(fabsf(v - .414f) * 1.69f, .76f);
        float a = u * 10 * pi + sinf(5 * v + u * 7) * .48f;
        return V{(.33f * cosf(a) + .055f * sinf(a * 2)) * spread + .14f * sinf(7 * v),
                 v - .5f + .006f * cosf(a), .5f * t * spread};
    });
    surface(Crystal, 14, 9, [](float u, float v) {
        float a = 2 * pi * u + .31f * sinf(v * 8);
        float r = .48f * powf(std::max(0.f, sinf(v * pi)), .53f) *
                  (1 + .062f * sinf(a * 5 + 7 * v) + .08f * cosf(a * 3 - 5 * v));
        return V{r * cosf(a), v - .5f + .08f * r * sinf(a * 3), r * sinf(a)};
    });
    surface(Icicle, 17, 23, [](float u, float v) {
        float a = 2 * pi * u, r = .49f * powf(v, .71f) * (1 + .12f * sinf(38 * v) + .06f * cosf(a * 3));
        return V{r * cosf(a) + .086f * sinf(6 * v), v - .5f, r * sinf(a)};
    });
    surface(Coat, 64, 36, [](float u, float v) {
        float a = 2 * pi * u;
        float x = copysignf(powf(fabsf(cosf(a)), .45f), cosf(a));
        float z = copysignf(powf(fabsf(sinf(a)), .45f), sinf(a));
        float width = .51f - .04f * sinf(v * pi) - .33f * ease((v - .9f) * 10);
        float pleats =
            .044f * sinf(13 * a + 3 * v) + .028f * cosf(7 * a - 6 * v) + .018f * sinf(41 * v + 9 * a);
        return V{width * x, v - .5f + .008f * sinf(a * 7), (.47f + pleats) * z};
    });
    surface(Roll, 52, 24, [](float u, float v) {
        float a = u * 2 * pi, r = .5f * sinf(pi * v) * (1 + .025f * sinf(7 * a + 4 * v));
        float x = r * cosf(a), z = r * sinf(a);
        float score = sinf((x + .34f * z) * 13);
        return V{x, std::max(-.38f, -.5f * cosf(pi * v) - .087f * powf(score, 12.f) * v), z};
    });
}
} // namespace dot
