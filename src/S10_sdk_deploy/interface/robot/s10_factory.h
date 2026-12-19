#pragma once

#include <memory>

namespace interface { class RobotInterface; }
namespace qw {
std::shared_ptr<interface::RobotInterface> MakeS10();
}
