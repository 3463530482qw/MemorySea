class Menu {
    public:
        #include "english/available/variable.inl"
        #include "中文/可用/变量.inl"
    public:
        #include "english/available/function.inl"
        #include "中文/可用/函数.inl"
    private:
        #include "english/available/internal/variable.inl"
        #include "english/available/internal/function.inl"
    public:
        Menu();
        ~Menu();
};
using 菜单 = Menu;
#include "main.inl"
#include "english/method/public/load.inl"
#include "english/method/public/frame.inl"
#include "english/method/internal/private_hit.inl"
#include "english/method/internal/private_in_record.inl"
#include "english/method/internal/private_record_ready.inl"
#include "english/method/internal/private_progress_ready.inl"
#include "english/method/internal/private_map_ready.inl"
#include "english/method/internal/private_row_ready.inl"
#include "english/method/internal/private_activate.inl"
#include "english/method/internal/private_fill.inl"
#include "english/method/internal/private_label.inl"
#include "english/method/internal/private_paint.inl"
#include "english/method/internal/private_paint_sea.inl"
#include "english/method/internal/private_paint_title.inl"
#include "english/method/internal/private_paint_items.inl"
#include "english/method/internal/private_paint_record.inl"
