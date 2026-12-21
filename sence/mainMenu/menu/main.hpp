namespace Gnik_luos {
    class Menu {   // 主菜单界面:条目与素材名都由 json 给出,这里只负责铺到窗口上
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
            #include "中文/可用/函数.inl"
        private:
            #include "english/available/internal/function.inl"
    };
    using 菜单 = Menu;
}
#include "english/method/load.inl"
#include "english/method/mount.inl"
#include "english/method/internal/private_item.inl"
#include "english/method/internal/private_items.inl"
#include "english/method/internal/private_place.inl"
#include "english/method/internal/private_draw.inl"
#include "english/method/internal/private_click.inl"
