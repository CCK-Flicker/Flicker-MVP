#include "../Art.h"
namespace dot::stage1 {
void bench(Scene &s) {
    s.box({0, .33f, .52f}, {1.61f, .66f, .93f}, trim);
    s.box({0, .69f, .47f}, {1.72f, .09f, 1.06f}, alloy, 0, 11);
    s.box({0, .68f, -.064f}, {1.68f, .029f, .018f}, brass);
    s.box({0, .39f, .043f}, {1.51f, .4f, .05f}, dark);
    for (int i = -9; i <= 9; i++)
        s.box({i * .074f, .39f, .015f}, {.037f, .36f, .025f}, trim);
    // Recess the emergency bulb beneath a small metal shade.
    s.workLight = s.origin + V{0, 1.99f, .09f};
    s.box({0, 2.055f, .43f}, {1.04f, .105f, .85f}, enamel, 0, 11);
    s.box({0, 2.01f, .026f}, {1.04f, .053f, .044f}, brass);
    s.rod({-.29f, 1.977f, .10f}, {.29f, 1.977f, .10f}, .024f, 0xffd39a, .4f);
    for (float x : {-.32f, .32f})
        s.box({x, 1.986f, .10f}, {.07f, .076f, .09f}, trim);
}
} // namespace dot::stage1
