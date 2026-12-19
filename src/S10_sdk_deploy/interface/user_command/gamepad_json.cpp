#include "gamepad_json.h"

namespace s10 {
nlohmann::json parse_message(const char* buf, int len) {
    return nlohmann::json::parse(buf, buf + len);
}

std::string encode_message(const nlohmann::json& message) {
    return message.dump();
}
}  // namespace s10
