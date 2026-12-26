#include "english/parameters/attribute.inl"
#include "english/parameters/combat.inl"
class Battle {
    public:
        #include "english/available/function.inl"
        #include "中文/可用/函数.inl"
    private:
        #include "english/available/internal/variable.inl"
        #include "english/available/internal/function.inl"
    public:
        Battle();
        ~Battle();
};
using 战局 = Battle;
#include "main.inl"
#include "english/method/public/load.inl"
#include "english/method/public/frame.inl"
#include "english/method/internal/private_number.inl"
#include "english/method/internal/private_find_stat.inl"
#include "english/method/internal/private_read_attribute.inl"
#include "english/method/internal/private_read_stat.inl"
#include "english/method/internal/private_read_position.inl"
#include "english/method/internal/private_text.inl"
#include "english/method/internal/private_find_skill.inl"
#include "english/method/internal/private_find_stance.inl"
#include "english/method/internal/private_read_skill.inl"
#include "english/method/internal/private_read_stance.inl"
#include "english/method/internal/private_read_item.inl"
#include "english/method/internal/private_read_technique.inl"
#include "english/method/internal/private_read_unit.inl"
#include "english/method/internal/private_read_hold.inl"
#include "english/method/internal/private_sum.inl"
#include "english/method/internal/private_order.inl"
#include "english/method/internal/private_place.inl"
#include "english/method/internal/private_advance.inl"
#include "english/method/internal/private_fill.inl"
#include "english/method/internal/private_frame.inl"
#include "english/method/internal/private_label.inl"
#include "english/method/internal/private_paint_sea.inl"
#include "english/method/internal/private_paint_head.inl"
#include "english/method/internal/private_paint_order.inl"
#include "english/method/internal/private_paint_beats.inl"
#include "english/method/internal/private_paint_slot.inl"
#include "english/method/internal/private_paint.inl"
