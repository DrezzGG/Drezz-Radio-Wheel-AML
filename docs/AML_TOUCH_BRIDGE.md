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

The PSDK declaration confirms the callback signature, but does not define the
integer values for every touch action. An existing AML plugin example checks
`actionType == 2` as `TOUCH_PRESS`; that is not enough evidence to safely map
all DOWN/MOVE/UP/CANCEL values. Therefore this adapter does **not** register a raw
event callback or guess those values. A small verified event translator must call
`DispatchTouch(TouchAction::..., pointerId, x, y)` once the target game's complete
action enum is confirmed.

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
