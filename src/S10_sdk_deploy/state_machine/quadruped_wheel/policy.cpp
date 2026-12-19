#include <filesystem>
#include <unordered_map>
#include "s10_components.h"
#include "rl_control_state.hpp"

namespace qw {
std::shared_ptr<StateBase> MakePolicyState(RobotName name, const std::shared_ptr<ControllerData>& data) {
    return std::make_shared<RLControlState>(name, "rl_control", data);
}
}  // namespace qw
