#include "command_factories.h"
#include "dds_command_interface.hpp"

namespace qw {
std::shared_ptr<interface::UserCommandInterface> MakeDdsCommands(types::RobotName name) {
    return std::make_shared<DdsCommandInterface>(name);
}

void ShareDdsNode(const std::shared_ptr<interface::UserCommandInterface>& commands,
                  const s10::Node& node) {
    if (auto dds = std::dynamic_pointer_cast<DdsCommandInterface>(commands)) {
        dds->SetNode(node);
    }
}
}  // namespace qw
