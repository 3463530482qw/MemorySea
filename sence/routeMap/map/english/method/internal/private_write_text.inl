void Route_make::private_write_text(const char* path, const std::string& body) {
    std::filesystem::path target(path);
    std::filesystem::create_directories(target.parent_path());
    std::filesystem::path temp = target;
    temp += ".tmp";
    {
        std::ofstream out(temp, std::ios::binary | std::ios::trunc);
        if (!out) {
            throw std::runtime_error(std::string("Route_make::private_write_text => cannot open ") + path);
        }
        out << body;
        if (!out) {
            throw std::runtime_error(std::string("Route_make::private_write_text => cannot write ") + path);
        }
    }
    std::error_code error;
    std::filesystem::remove(target, error);
    error.clear();
    std::filesystem::rename(temp, target, error);
    if (error) {
        throw std::runtime_error(std::string("Route_make::private_write_text => cannot replace ") + path);
    }
}
