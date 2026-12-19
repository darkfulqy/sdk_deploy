#pragma once

namespace s10 {
struct PolicyGains {
    float kp[4];
    float kd[4];
};

// One leg, in hip-x, hip-y, knee, wheel order. Shared by all four legs.
extern const PolicyGains policy_gains;
}  // namespace s10
