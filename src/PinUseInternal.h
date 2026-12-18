#pragma once

namespace ess_detail {
// Shared across translation units; only GP0-GP7 are supported here.
// Library ownership, not a detector of direct Arduino GPIO calls.
inline bool* inputReservations() {
  static bool reserved[8] = {};
  return reserved;
}
inline bool inputReserved(int pin) {
  return pin >= 0 && pin < 8 && inputReservations()[pin];
}
inline void reserveInput(int pin, bool on) {
  if (pin >= 0 && pin < 8) inputReservations()[pin] = on;
}
}
