#pragma once
#include <stdint.h>
namespace ess_detail {
bool safetyPermitMotor();
void safetyNoteMotorCommand();
void safetyService();
bool safetyMonitoring();
}
