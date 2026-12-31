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
#include "english/method/internal/private_in_panel.inl"
#include "english/method/internal/private_record_ready.inl"
#include "english/method/internal/private_progress_ready.inl"
#include "english/method/internal/private_map_ready.inl"
#include "english/method/internal/private_row_ready.inl"
#include "english/method/internal/private_activate.inl"
#include "english/method/internal/private_fill.inl"
#include "english/method/internal/private_line.inl"
#include "english/method/internal/private_fade.inl"
#include "english/method/internal/private_diamond.inl"
#include "english/method/internal/private_chevron.inl"
#include "english/method/internal/private_ease.inl"
#include "english/method/internal/private_intro.inl"
#include "english/method/internal/private_reveal.inl"
#include "english/method/internal/private_beat.inl"
#include "english/method/internal/private_intro_skip.inl"
#include "english/method/internal/private_side_wave.inl"
#include "english/method/internal/private_mark.inl"
#include "english/method/internal/private_label.inl"
#include "english/method/internal/private_paint.inl"
#include "english/method/internal/private_paint_back.inl"
#include "english/method/internal/private_paint_frame.inl"
#include "english/method/internal/private_paint_title.inl"
#include "english/method/internal/private_paint_items.inl"
#include "english/method/internal/private_open_items.inl"
#include "english/method/internal/private_paint_panel.inl"
#include "english/method/internal/private_paint_record.inl"
#include "english/method/internal/private_paint_setting.inl"
