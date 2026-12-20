#include "../Art.h"
namespace dot::stage1 {
static void toolShelf(Scene &s) {
    s.box({-1.32f, 1.52f, .782f}, {.62f, .047f, .345f}, 0x815239, 0, 1);
    for (float x : {-1.55f, -1.092f}) {
        s.box({x, 1.38f, .87f}, {.033f, .24f, .038f}, trim);
        s.rod({x, 1.29f, .87f}, {x, 1.51f, .635f}, .014f, trim);
    }
    for (int i = 0; i < 3; ++i) {
        float x = -1.525f + i * .197f, top = i == 1 ? 1.889f : 1.781f;
        s.rod({x, 1.544f, .771f}, {x, top, .771f}, .08f, i == 1 ? 0x87452d : enamel);
        s.rod({x, 1.596f, .771f}, {x, 1.707f, .771f}, .081f, 0xc9b588);
        s.rod({x, top, .771f}, {x, top + .026f, .771f}, .085f, brass);
        s.box({x, 1.661f, .689f}, {.089f, .012f, .005f}, trim);
    }
}
static void logbook(Scene &s) {
    // Taped maintenance log beside the circuit box.
    s.box({.46f, 1.803f, .942f}, {.335f, .456f, .045f}, 0x78462e, 0, 1);
    s.box({.46f, 1.803f, .913f}, {.302f, .412f, .014f}, 0xe5d2ab);
    s.box({.46f, 2.004f, .896f}, {.158f, .057f, .024f}, trim);
    s.box({.438f, 1.929f, .903f}, {.197f, .023f, .005f}, enamel);
    for (int i = 0; i < 6; ++i) {
        float y = 1.869f - .044f * i;
        s.box({.361f, y, .902f}, {.021f, .021f, .005f}, i < 4 ? enamel : 0xbb5d33);
        s.box({.459f, y, .902f}, {.124f + .024f * sinf(i * 3.7f), .008f, .005f}, trim);
    }
}
static void workMat(Scene &s) {
    s.box({-.144f, .74f, .227f}, {1.133f, .01f, .481f}, 0x23413f);
    for (int i = 0; i < 22; ++i)
        s.box({-.669f + .05f * i, .746f, .015f}, {.005f, .002f, i % 5 ? .02f : .04f}, alloy);
    // Two screwdrivers and a half-used spool of copper wire.
    for (int i = 0; i < 2; ++i) {
        V p{-.615f, .781f, .143f + .178f * i}, shaft{1, 0, i ? -.21f : .056f};
        s.add(Grip, p + shaft * .103f, {0, .076f, 0}, shaft * .206f, {0, 0, .076f}, i ? 0x8c3821 : dark,
              0, finish::rubber);
        s.rod(p + shaft * .199f, p + shaft * .225f, .031f, brass);
        s.rod(p + shaft * .224f, p + shaft * .426f, .012f, alloy);
    }
    for (float y : {.746f, .905f})
        s.rod({.192f, y, .286f}, {.192f, y + .016f, .286f}, .121f, dark);
    s.rod({.192f, .758f, .286f}, {.192f, .908f, .286f}, .09f, 0xad5732);
    for (int i = 0; i < 7; i++) {
        float y = .773f + .019f * i;
        s.rod({.192f, y, .286f}, {.192f, y + .005f, .286f}, .092f, 0xe09352);
    }
    s.rod({.192f, .921f, .286f}, {.192f, .924f, .286f}, .041f, coal);
    // Enamel cup behind the tool mat.
    s.model(Cup, {.554f, .838f, .7f}, {.222f, .204f, .222f}, ivory, finish::glaze);
    s.rod({.554f, .916f, .7f}, {.554f, .921f, .7f}, .108f, enamel);
    s.rod({.554f, .898f, .7f}, {.554f, .902f, .7f}, .098f, 0x361d12, 0, finish::glaze);
    for (int i = 0; i < 16; ++i) {
        auto arc = [](float a) { return V{.651f + .067f * sinf(a), .837f + .06f * cosf(a), .7f}; };
        s.rod(arc(i * pi / 16), arc((i + 1) * pi / 16), .012f, ivory, 0, finish::glaze);
    }
}
void bench(Scene &s) {
    s.at({.253f, 0, 0}, toolShelf);
    s.at({.396f, 0, 0}, logbook);
    workMat(s);
    s.box({0, .33f, .52f}, {1.61f, .66f, .93f}, trim);
    s.box({0, .69f, .47f}, {1.72f, .09f, 1.06f}, alloy, 0, 11);
    s.box({0, .68f, -.064f}, {1.68f, .029f, .018f}, brass);
    s.box({0, .39f, .043f}, {1.51f, .4f, .05f}, dark);
    for (int i = -9; i <= 9; i++)
        s.box({i * .074f, .39f, .015f}, {.037f, .36f, .025f}, trim);
    for (float x : {-.44f, .44f}) {
        s.rod({x, 2.101f, .18f}, {x, 3.19f, .18f}, .014f, trim);
        bolt(s, {x, 2.064f, .004f});
    }
    // Recess the emergency bulb beneath a small metal shade.
    s.workLight = s.origin + V{0, 1.99f, .09f};
    s.box({0, 2.055f, .43f}, {1.04f, .105f, .85f}, enamel, 0, 11);
    s.box({0, 2.01f, .026f}, {1.04f, .053f, .044f}, brass);
    s.rod({-.29f, 1.977f, .10f}, {.29f, 1.977f, .10f}, .024f, 0xffd39a, .4f);
    for (float x : {-.32f, .32f})
        s.box({x, 1.986f, .10f}, {.07f, .076f, .09f}, trim);
}
} // namespace dot::stage1
