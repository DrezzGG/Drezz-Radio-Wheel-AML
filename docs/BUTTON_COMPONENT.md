# Radio Wheel Launcher Button

The launcher button and wheel-state logic are platform-independent C++17
components. `RadioWheelInputController` connects them so a touch on the
launcher opens the wheel, directional input updates the selected station, and
release confirms or cancels.

## Coordinate system

The platform adapter converts raw touch coordinates to normalized screen
coordinates in the range 0.0–1.0. The default hitbox is on the right side:

- left: 0.88
- top: 0.47
- right: 0.98
- bottom: 0.65

The hitbox is independent from PNG artwork dimensions.

## Touch lifecycle

1. PointerDown inside the hitbox captures that pointer and opens the wheel.
2. PointerMove updates the button's pressed visual state for that pointer.
3. Direction input is passed to `UpdateWheelDirection()`.
4. PointerUp inside confirms the selected slot.
5. PointerUp outside or PointerCancel cancels the selection.
6. Other pointers cannot steal or release the active pointer capture.

## Current boundary

The controller implements core input/state behavior only. It does not yet draw
the button or register a GTA SA touchscreen callback. The AML/RenderWare adapter
must translate game touch events into normalized coordinates and must prevent
captured touches from leaking into unrelated game controls.
