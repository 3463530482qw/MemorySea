#include "vmode.inl"
#include "slot/main.hpp"
#include "menu/main.hpp"

extern "C" EXPORT void 主菜单() {
    Gnik_luos::槽位 槽位;
    Gnik_luos::菜单 菜单;
    配置文件.添加("json/mainMenu/slot.json", "主菜单资源");
    配置文件.添加("json/mainMenu/menu.json", "主菜单界面");
    槽位.装载(图片, 配置文件.获取("主菜单资源"));
    菜单.装载(槽位, 配置文件.获取("主菜单界面"));
    菜单.挂上(线程, 窗口);
    运行.开始();
    线程.清空();
}
