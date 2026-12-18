#pragma once
#include "ESS_Motion2350Pro.h"

// Internal bridge between the drive group and individual motor configuration.
namespace ess_detail {
void configureDriveMotor(MotorChannel motor, int limit, uint32_t rampMs);
void setMotorUntrimmed(MotorChannel motor, int power);
}
