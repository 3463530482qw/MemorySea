void Battle::private_read_unit() {
    配置文件.添加("json/规则/unit.json", "占位角色");
    simdjson::dom::element root = 配置文件.获取("占位角色");
    simdjson::dom::element ally;
    simdjson::dom::element enemy;
    if (root.at_key("ally").get(ally) || root.at_key("enemy").get(enemy)) {
        throw std::runtime_error("Battle::private_read_unit => side missing");
    }
    private_read_side(side_ally, ally);
    private_read_side(side_enemy, enemy);
}
