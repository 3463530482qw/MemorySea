#include "vmode.inl"
#include "route/main.hpp"

extern "C" __declspec(dllexport) void pixelDungeon() {
    Route route;
    route.load();
    float pointer_x = 0.0f;
    float pointer_y = 0.0f;
    bool click = false;
    bool back = false;
    float seconds = 0.0f;
    float pulse = 1.0f;
    while (场景.目标场景 == "pixelDungeon" && 窗口.isrun) {
        pointer_x = 窗口.mouse.x;
        pointer_y = static_cast<float>(窗口.logic_height) - 窗口.mouse.y;
        click = 窗口.key.press(Gnik_luos::yk_lbutton);
        back = 窗口.key.press(Gnik_luos::yk_escape);
        seconds = static_cast<float>(窗口.time.current);
        pulse = 0.55f + 0.45f * std::sin(seconds * 2.4f);
        route.frame(pointer_x, pointer_y, click, back, seconds, pulse);
        窗口.run();
    }
}
