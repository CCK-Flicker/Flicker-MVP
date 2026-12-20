#include "../Art.h"
namespace dot::stage1 {
void bench(Scene &s) {
    s.workLight = s.origin + V{.35f, 2.33f, .06f};
    s.box({.13f, .33f, .52f}, {3.14f, .66f, .93f}, trim);
    s.box({.13f, .69f, .47f}, {3.27f, .09f, 1.06f}, alloy, 0, 11);
    s.box({.13f, .68f, -.064f}, {3.18f, .029f, .018f}, brass);
    s.box({.13f, .39f, .043f}, {3, .4f, .05f}, dark);
    for (int i = 0; i < 38; i++)
        s.box({-1.24f + i * .074f, .39f, .015f}, {.037f, .36f, .025f}, trim);
    s.box({.35f, 2.46f, .54f}, {1.04f, .16f, .92f}, enamel, 0, 11);
    s.box({.35f, 2.38f, .54f}, {1.02f, .032f, .93f}, brass);
    for (float x : {-.08f, .78f}) {
        s.rod({x, 2.51f, .16f}, {x, 3.2f, .16f}, .018f, trim);
        s.box({x, 2.345f, .16f}, {.087f, .143f, .16f}, dark);
        bolt(s, {x, 2.45f, .075f});
    }
    s.rod({-.05f, 2.337f, .16f}, {.75f, 2.337f, .16f}, .046f, 0xffcb79, .98f);
    // Enamel plate on the unlit end of the worktop.
    s.rod({-1.2f, .736f, .27f}, {-1.2f, .75f, .27f}, .222f, enamel);
    s.rod({-1.2f, .75f, .27f}, {-1.2f, .757f, .27f}, .205f, ivory);
    s.ball({-1.2f, .803f, .27f}, {.32f, .145f, .22f}, 0x996f46);
    for (int i = 0; i < 3; ++i)
        s.ball({-1.26f + .05f * i, .857f, .235f}, {.068f, .039f, .073f}, 0x596442);
}
} // namespace dot::stage1
