#pragma once
#include "json.hpp"

namespace s10 {
nlohmann::json parse_message(const char* buf, int len);
std::string encode_message(const nlohmann::json& message);
}  // namespace s10
