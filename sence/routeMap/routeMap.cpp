#include "vmode.inl"
#include "map/main.hpp"

extern "C" __declspec(dllexport) void 路线生成() {
    Route_make map;
    map.load();
    float seconds = 0.0f;
    float pulse = 1.0f;
    while (场景.目标场景 == "路线生成" && 窗口.isrun) {
        seconds = static_cast<float>(窗口.time.current);
        pulse = 0.55f + 0.45f * std::sin(seconds * 2.2f);
        map.frame(seconds, pulse);
        窗口.run();
    }
}
