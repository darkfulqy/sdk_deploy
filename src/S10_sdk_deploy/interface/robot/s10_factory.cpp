#include "s10_factory.h"
#include "hardware/s10_interface.hpp"

namespace qw {
std::shared_ptr<interface::RobotInterface> MakeS10() {
    return std::make_shared<S10Interface>("S10");
}
}  // namespace qw
