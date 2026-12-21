Menu& load(const Slot& slot, const simdjson::dom::element& json);
Menu& mount(Thread& thread, Window& window);   // 挂进绘制包:每帧重登记,因为绘制器铺完会清空命令
