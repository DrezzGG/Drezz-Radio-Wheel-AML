# AML Touch Bridge

The platform adapter in `src/platform/aml/AmlTouchBridge.cpp` connects the PSDK
`Events::touchScreenEvent` callback to the platform-independent radio-wheel input
controller.

## Verified PSDK contract

The current AML PSDK declares the callback as:

```cpp
void(int actionType, int trackNum, int x, int y)
```

The adapter maps Android motion actions DOWN (0), UP (1), MOVE (2), and CANCEL (3).
Coordinates are normalized using `ScreenUtils::GetWidth()` and
`ScreenUtils::GetHeight()`. Input state changes are queued through
`ThreadSyncer::PushToMain`, following the PSDK's own example.

## Current behavior

- Touch DOWN inside the configured normalized button bounds opens the wheel.
- Touch MOVE updates the radial direction relative to the screen center.
- Touch UP confirms the selected slot when hold-to-open is enabled.
- Touch CANCEL cancels the current interaction.
- The adapter does not consume or suppress the game's original touch event.

## Integration boundary

This file requires the external AML PSDK include tree and is intentionally excluded
from host-only core tests. It is not yet part of an Android NDK plugin target.
The button texture is not rendered yet; renderer/texture lifecycle integration,
INI loading, radio station application, and ARMv7/ARM64 plugin builds remain pending.
