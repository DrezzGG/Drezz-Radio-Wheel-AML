# AML Touch Bridge

The platform adapter in `src/platform/aml/AmlTouchBridge.cpp` converts a
**semantically classified** touch action into the platform-independent radio-wheel
input controller. It normalizes pixel coordinates using
`ScreenUtils::GetWidth()` and `ScreenUtils::GetHeight()`.

## Verified PSDK contract

The current AML PSDK declares `Events::touchScreenEvent` as:

```cpp
void(int actionType, int trackNum, int x, int y)
```

The active `RadioWheelAmlAdapter.cpp` uses the GTA SA `e_touch` values verified
from CLEO-Android's public touch enum: NONE=0, UP=1, DOWN=2, HOLD=3. The
legacy `AmlTouchBridge.cpp` remains a separate, currently unused abstraction;
it is not registered by the active adapter. The raw event enum has no distinct
CANCEL value, so cancellation is not currently bridged.

## Core behavior

- DOWN inside the configured normalized button bounds opens the wheel.
- MOVE updates radial direction relative to screen center.
- UP confirms the selected slot in hold-to-open mode.
- CANCEL cancels the current interaction.

## Remaining integration

The raw AML event translator, button texture renderer/lifecycle, INI loading,
radio station application, gamepad mapping, and ARMv7/ARM64 plugin target are not
implemented yet. This adapter requires the external AML PSDK include tree and is
excluded from host-only core tests.
