#include "../Art.h"
namespace dot::stage2 {
void vessel(Scene &s, float u, bool cup) {
    if (cup) {
        s.model(Cup, {0, -.045f, 0}, {.248f, .237f, .248f}, ivory, finish::glaze);
        s.rod({0, .043f, 0}, {0, .057f, 0}, .116f, enamel);
        s.rod({0, .059f, 0}, {0, .063f, 0}, .107f, 0x392821);
        ring(s, {.116f, -.034f, 0}, .073f, alloy, .014f);
        for (int j = 0; j < 5; ++j) {
            auto crack = [&](int i) {
                return V{.023f * (i % 2), .059f - i * .031f * (1 - u), -.122f + i * .003f};
            };
            s.rod(crack(j), crack(j + 1), .005f * (1 - u), coal);
        }
    } else {
        s.rod({0, -.259f, 0}, {0, .059f, 0}, .112f, 0x558278);
        s.ball({0, .053f, 0}, {.224f, .156f, .224f}, 0x558278);
        s.rod({0, .066f, 0}, {0, .168f, 0}, .062f, 0x497164);
        s.rod({0, .157f, 0}, {0, .208f, 0}, .074f, brass, 0, finish::brass);
        s.rod({0, -.18f, 0}, {0, -.045f, 0}, .115f, paper, 0, finish::paper);
        snow(s, {0, -.116f, -.117f}, .052f, enamel);
        for (int i = 0; i < 26; ++i) {
            float x = .087f * sinf(2.4f * i);
            s.ball({x, .082f - .011f * i, -sqrtf(.0133f - x * x)}, V{.014f, .027f, .014f} * (1 - u),
                   0xb7e3eb, .23f);
        }
    }
}
void hall(Scene &s, const Room &m, Target id) {
    float u = m.progress(id);
    if (id == Can) {
        float h = .151f + .153f * u;
        s.rod({0, -.16f, 0}, {0, h - .16f, 0}, .1f, 0x9e422e, 0, finish::painted);
        for (float y : {-.16f, h - .16f})
            s.rod({0, y, 0}, {0, y + .013f, 0}, .102f, alloy, 0, 11);
        for (int i = 1; i < 6; ++i) {
            float y = -.16f + h * i / 6;
            s.rod({0, y, 0}, {0, y + .012f, 0}, .105f, brass);
        }
    } else if (id == Glass)
        vessel(s, u, false);
    else if (id == Stain) {
        for (int i = 0; i < 18; ++i)
            s.ball({.43f * sinf(i * 2.5f), -.024f, .38f * cosf(i * 1.25f)},
                   V{.36f, .008f, .26f} * (1 - u), 0x483728);
        for (int i = 0; i < 14; ++i) {
            V p{.4f - i * .52f, -.022f, (i % 2 ? .113f : -.113f) + .78f * ease((i - 10) / 3.f)};
            float t = i ? u : 1;
            s.ball(p, V{.188f, .009f, .118f} * t, 0x372c25);
            s.box(p + V{.144f, 0, 0}, {.078f * t, .006f, .103f * t}, 0x372c25);
            for (int j = 0; j < 3; ++j)
                s.box(p + V{j * .034f - .04f, .0047f, 0}, {.009f * t, .003f, .096f * t}, 0x544639);
        }
    } else if (id == Printer) {
        panel(s, {0, -.04f, .075f}, {1.12f, .51f, .78f}, enamel);
        panel(s, {0, .207f, .09f}, {1.16f, .071f, .81f}, dark);
        panel(s, {0, .27f, .16f}, {1.02f, .069f, .57f}, trim);
        bolts(s, .492f, .152f, -.326f);
        panel(s, {0, -.04f, -.331f}, {.78f, .171f, .072f}, coal);
        s.box({0, -.126f, -.565f}, {.774f, .037f, .54f}, alloy, 0, 11);
        for (int j = 0; j < 6; ++j)
            s.box({-.33f + .126f * j, -.085f, -.372f}, {.093f, .028f, .07f}, dark);
        s.box({.11f, .112f, -.321f}, {.42f, .052f, .032f}, mint, .73f);
        s.rod({-.393f, .111f, -.33f}, {-.393f, .111f, -.365f}, .045f, orange, .66f);
        float end = -.57f - .38f * u;
        s.box({0, -.073f, (end - .34f) * .5f}, {.54f, .009f, -end - .34f}, paper, 0, finish::paper);
        for (int i = 0; i < 10; ++i)
            if (end + .043f + i * .047f < -.372f)
                s.box({-.043f, -.067f, end + .043f + i * .047f},
                      {i ? .35f + .05f * sinf(i * 3.9f) : .27f, .002f, i ? .009f : .023f},
                      i ? trim : enamel);
    } else {
        panel(s, {}, {.47f, .72f, .19f}, dark);
        panel(s, {0, 0, -.113f}, {.414f, .677f, .045f}, trim);
        bolts(s, .168f, .285f, -.137f);
        bool green = id == Down || (id == Pad ? m.access : m.liftUnlocked);
        s.box({0, .231f, -.14f}, {.28f, .049f, .032f}, green ? mint : orange, 1);
        if (id == Panel) {
            keyModel(s, {0, .111f, -.162f}, .85f, true);
            s.rod({0, -.19f, -.134f}, {0, -.19f, -.17f}, .083f, brass, 0, finish::brass);
            s.box({0, -.19f, -.174f}, {green ? .111f : .019f, green ? .019f : .111f, .012f}, coal);
        } else if (id == Down) {
            ring(s, {}, .157f, brass);
            for (float a : {-1.f, 1.f})
                s.rod({0, -.092f, -.162f}, {a * .121f, .058f, -.162f}, .023f, mint, 1);
        } else {
            for (int i = 0; i < 9; ++i)
                s.box({(i % 3 - 1) * .117f, .09f - (i / 3) * .121f, -.158f}, {.092f, .094f, .047f},
                      ivory, 0, 11);
            s.box({0, -.251f, -.158f}, {.092f, .064f, .047f}, brass);
        }
    }
}
} // namespace dot::stage2
