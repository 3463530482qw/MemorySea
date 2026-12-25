void Prepare::private_join(std::string& body, const std::string* slot, int count) {
    body += "[";
    for (int i = 0; i < count; i++) {
        if (i > 0) {
            body += ", ";
        }
        body += "\"";
        body += private_escape(slot[i]);
        body += "\"";
    }
    body += "]";
}
