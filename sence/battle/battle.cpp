#include "vmode.inl"
#include "fight/main.hpp"

extern "C" __declspec(dllexport) void 战斗() {
    Battle battle;
    battle.load();
    float pointer_x = 0.0f;
    float pointer_y = 0.0f;
    bool click = false;
    float seconds = 0.0f;
    float pulse = 1.0f;
    while (场景.目标场景 == "战斗" && 窗口.isrun) {
        pointer_x = 窗口.mouse.x;
        pointer_y = static_cast<float>(窗口.logic_height) - 窗口.mouse.y;
        click = 窗口.key.press(Gnik_luos::yk_lbutton);
        seconds = static_cast<float>(窗口.time.current);
        pulse = 0.55f + 0.45f * std::sin(seconds * 2.2f);
        battle.frame(pointer_x, pointer_y, click, seconds, pulse);
        窗口.run();
    }
}
