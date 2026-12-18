#pragma once
#include <stdint.h>
namespace ess_detail {
inline uint32_t& adcConfigEpoch() {
  static uint32_t epoch = 0;
  return epoch;
}
}
