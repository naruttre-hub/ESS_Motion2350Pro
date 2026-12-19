# ESS_Motion2350Pro v0.1.3 — Black Line & Drive Trim

## Changes
- Added `moveUntilBlack(leftSpeed, rightSpeed)` and the custom-timeout overload; both apply per-side Drive Trim.
- Added `lineSetThreshold(left, right)` and `lineSetBlackHigh(bool)`. GP26/GP27, 12-bit ADC; black-low by default.
- Stops the configured drive when either sensor detects black or the timeout expires (default 3000 ms). Invalid thresholds or zero timeout prevent movement; already on black returns true without starting.
- Existing two-speed movement semantics and Servo/Sound logic are unchanged.
- Updated example 09 and documentation.

## Acceptance
- Software CI: both workflows passed on the tested main commit 0f1f4a2745d4b19f20ba4e9fd88cc9bcab62bb9f; the release workflow also requires both workflows on the final documentation commit.
- Hardware: maintainer reported 16/16 PASS on 2026-12-19, including motor, trim, line detection, timeouts, safety guards, Servo, Sound and integrated mission. [Acceptance record](https://github.com/naruttre-hub/ESS_Motion2350Pro/pull/19#issuecomment-7868150806). Exact installed ZIP hash was not separately attested. This is not a certification of electrical safety.
- [Black Line & Drive Trim guide](https://github.com/naruttre-hub/ESS_Motion2350Pro/blob/main/docs/Black_Line_Trim.md)

## Installation
Install or update ESS_Motion2350Pro in Arduino Library Manager once indexed, or use the source ZIP via Sketch > Include Library > Add .ZIP Library. Back up the old library outside the libraries folder.
