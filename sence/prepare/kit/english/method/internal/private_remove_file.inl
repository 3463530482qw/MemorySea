void Prepare::private_remove_file(const char* path) {
    std::error_code error;
    std::filesystem::remove(path, error);
}
