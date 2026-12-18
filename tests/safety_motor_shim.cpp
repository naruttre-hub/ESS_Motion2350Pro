#include "SafetyInternal.h"
#include "ESS_Motion2350Pro.h"
// Legacy motor regression tests run with monitoring disabled.
// Dedicated safety tests exercise the real safety backend.
namespace ess_detail {
bool safetyPermitMotor(){return true;}
void safetyNoteMotorCommand(){}
void safetyService(){}
bool safetyMonitoring(){return false;}
}
bool motionEnabled(){return true;}
