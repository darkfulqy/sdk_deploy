#include "user_command_interface.h"
#include "motion_state_feedback.hpp"

uint8_t interface::UserCommandInterface::CurrentMotionState() const {
    return msfb_->GetCurrentState();
}
