#pragma once

#include <memory>
#include "user_command_interface.h"
#include "s10_runtime.h"

class UdpServer;

namespace qw {
std::shared_ptr<interface::UserCommandInterface> MakeGamepad(
    types::RobotName name, std::shared_ptr<UdpServer>& server);
std::shared_ptr<interface::UserCommandInterface> MakeDdsCommands(types::RobotName name);
void ShareDdsNode(const std::shared_ptr<interface::UserCommandInterface>& commands,
                  const s10::Node& node);
}  // namespace qw
