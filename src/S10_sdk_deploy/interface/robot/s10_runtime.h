#pragma once
#include <memory>

namespace rclcpp { class Node; }
namespace s10 {
using Node = std::shared_ptr<rclcpp::Node>;
Node create_node();
void init();
bool ok();
void spin(const Node& node);
void spin_some(const Node& node);
void shutdown();
}  // namespace s10
