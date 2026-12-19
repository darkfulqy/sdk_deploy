#pragma once

#include "state_base.h"
#include "command_factories.h"
#include "s10_factory.h"

namespace qw {
std::shared_ptr<StateBase> MakePolicyState(
    types::RobotName name, const std::shared_ptr<ControllerData>& data);
}  // namespace qw
