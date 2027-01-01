#include "vmain.inl"

int main() {
    try {
        Gnik_luos::initialize();
        {
            配置文件.添加("json/main.json", "初始化配置");
            simdjson::dom::element boot = 配置文件.获取("初始化配置");
            std::string_view font_path;
            if (boot.at_key("font").get_string().get(font_path)) {
                throw std::runtime_error("main => font path missing");
            }
            字体.load(std::string(font_path));
            场景.批量加载(配置文件.获取("初始化配置"), "scene");
            场景.当前场景 = "主菜单";
            场景.目标场景 = 场景.当前场景;

            Gnik_luos::窗口配置信息 窗口配置信息;
            窗口配置信息.批量加载(配置文件.获取("初始化配置"), "window_info");
            窗口.设置(窗口配置信息);

            Gnik_luos::窗口创建信息 窗口创建信息;
            窗口创建信息.批量加载(配置文件.获取("初始化配置"), "window_create_info");
            窗口.创建(窗口创建信息);
            std::error_code setting_error;
            if (std::filesystem::exists("json/savadata/setting.json", setting_error) && !setting_error) {
                配置文件.添加("json/savadata/setting.json", "画面设置");
                bool full = false;
                if (!配置文件.获取("画面设置").at_key("fullscreen").get_bool().get(full) && full && 窗口.id != nullptr) {
                    SDL_SetWindowFullscreen(窗口.id, true);
                }
            }
            窗口.time.batch_load(配置文件.获取("初始化配置"), "window_time");

            Gnik_luos::图片 临时图片;
            临时图片.load(窗口.icon.c_str());
            窗口.set_icon(临时图片.pack[0][0]);

            // 火山是通用服务(见 vmain),窗口只借用:实例/设备归火山,窗口管自己的表面与交换链
            Gnik_luos::火山初始化信息 火山初始化信息;
            火山初始化信息.batch_load(配置文件.获取("初始化配置"), "vulkan_info");
            火山初始化信息.window_name = 窗口.name;   // 窗口名以窗口配置为准
            火山.init(火山初始化信息);
            窗口.window_vulkan.init(火山);

            运行.指定场景(场景);
            运行.指定线程(线程);
            运行.specify_window(窗口);

        }
        while (窗口.isrun) {
            if (auto it = 场景.数据.find(场景.目标场景); it != 场景.数据.end()) {
                it->second();
            }
        }
        // 收尾由 ~Window 负责:先销毁窗口火山持有的表面/交换链,再关窗口
    } catch (const std::exception& e) {
        std::cerr << "异常: " << e.what() << std::endl;
        std::cin.get();
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
