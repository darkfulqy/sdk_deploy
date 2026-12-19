#include <rclcpp/node.hpp>
#include <rclcpp/executors.hpp>
#include "s10_topics.h"

namespace s10 {
void init() { rclcpp::init(0, nullptr); }
void shutdown() { rclcpp::shutdown(); }
bool ok() { return rclcpp::ok(); }

Node create_node() {
    return std::make_shared<rclcpp::Node>("rl_deploy");
}

void spin(const Node& node) {
    rclcpp::spin(node);
}

void spin_some(const Node& node) {
    rclcpp::spin_some(node);
}

#ifndef S10_TYPED_TOPICS
PublisherHandle advertise(const Node& node, const char* topic, const char* type, size_t depth) {
    return node->create_generic_publisher(topic, type, rclcpp::QoS(depth));
}

Subscription subscribe_wire(const Node& node, const char* topic, const char* type,
                            size_t depth, SerializedCallback callback) {
    return node->create_generic_subscription(topic, type, rclcpp::QoS(depth), std::move(callback));
}

void publish_wire(const PublisherHandle& publisher, const rclcpp::SerializedMessage& wire) {
    if (!rclcpp::ok()) {
        return;
    }
    try {
        publisher->publish(wire);
    } catch (const rclcpp::exceptions::RCLError& error) {
        // Match a typed publisher when shutdown races the last control update.
        // All other publication failures must still propagate.
        if (error.ret != RCL_RET_PUBLISHER_INVALID || rclcpp::ok()) {
            throw;
        }
    }
}
#endif
}  // namespace s10
