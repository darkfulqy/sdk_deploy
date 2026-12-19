#pragma once

#include "s10_runtime.h"
#include <functional>
#include <utility>

// Foxy predates the generic topic API. Check the selected rclcpp headers
// so every translation unit uses the same transport on a given host.
#if !__has_include(<rclcpp/generic_publisher.hpp>) || !__has_include(<rclcpp/generic_subscription.hpp>)
#define S10_TYPED_TOPICS
#include <rclcpp/node.hpp>

namespace s10 {
using Subscription = std::shared_ptr<rclcpp::SubscriptionBase>;

template <typename Message>
Subscription subscribe(
    const Node& node, const char* topic, size_t depth,
    std::function<void(std::shared_ptr<Message>)> callback) {
    return node->create_subscription<Message>(topic, depth, std::move(callback));
}

template <typename Message>
class Publisher {
public:
    Publisher(const Node& node, const char* topic, size_t depth)
        : handle_(node->create_publisher<Message>(topic, depth)) {}

    void publish(const Message& message) { handle_->publish(message); }

private:
    std::shared_ptr<rclcpp::Publisher<Message>> handle_;
};
}  // namespace s10
#else
#include <rclcpp/serialization.hpp>
#include <rosidl_runtime_cpp/traits.hpp>
#include <rclcpp/serialized_message.hpp>

namespace rclcpp {
class GenericSubscription;
class GenericPublisher;
}

namespace s10 {
using Subscription = std::shared_ptr<rclcpp::GenericSubscription>;
using PublisherHandle = std::shared_ptr<rclcpp::GenericPublisher>;
using SerializedCallback = std::function<void(std::shared_ptr<rclcpp::SerializedMessage>)>;

PublisherHandle advertise(const Node& node, const char* topic, const char* type, size_t depth);
Subscription subscribe_wire(const Node& node, const char* topic, const char* type,
                            size_t depth, SerializedCallback callback);
void publish_wire(const PublisherHandle& publisher, const rclcpp::SerializedMessage& wire);

template <typename Message>
Subscription subscribe(
    const Node& node, const char* topic, size_t depth,
    std::function<void(std::shared_ptr<Message>)> callback) {
    SerializedCallback receive = [cb = std::move(callback)](std::shared_ptr<rclcpp::SerializedMessage> wire) {
        rclcpp::Serialization<Message> serializer;
        auto message = std::make_shared<Message>();
        serializer.deserialize_message(wire.get(), message.get());
        cb(std::move(message));
    };
    return subscribe_wire(node, topic, rosidl_generator_traits::name<Message>(),
                          depth, std::move(receive));
}

// Keep the topic and payload type bound together. The transport layer
// uses ROS-provided type support for both serialization and discovery.
template <typename Message>
class Publisher {
public:
    Publisher(const Node& node, const char* topic, size_t depth)
        : handle_(advertise(node, topic, rosidl_generator_traits::name<Message>(), depth)) {}

    void publish(const Message& message) {
        rclcpp::Serialization<Message> serializer;
        rclcpp::SerializedMessage wire;
        serializer.serialize_message(&message, &wire);
        publish_wire(handle_, wire);
    }

private:
    PublisherHandle handle_;
};
}  // namespace s10
#endif
