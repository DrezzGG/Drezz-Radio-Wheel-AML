# Radio Wheel Launcher Button

The launcher button is a platform-independent UI input component. It does not call
Android APIs, RenderWare, AML hooks, or GTA SA functions directly.

## Coordinate system

Touch coordinates must be converted by the platform adapter to normalized screen
coordinates in the range 0.0–1.0 before calling the component. The default hitbox
is on the right side of the screen:

- left: 0.88
- top: 0.47
- right: 0.98
- bottom: 0.65

The hitbox is independent from the PNG artwork size. The renderer can draw the
texture with padding while input still uses a predictable rectangle.

## Touch lifecycle

1. PointerDown inside the hitbox captures that pointer and returns OpenWheel.
2. PointerMove updates the pressed visual state for the captured pointer only.
3. PointerUp inside the hitbox returns ConfirmSelection.
4. PointerUp outside the hitbox, or PointerCancel, returns CancelSelection.
5. Additional pointers cannot steal or release the active pointer capture.

The game adapter is responsible for translating these actions into calls to
RadioWheelState::Open(), Confirm(), and Cancel(). It must also avoid forwarding
the same touch to unrelated game controls when the launcher has captured it.

## Current boundary

This component implements hit testing and pointer state only. It does not yet
draw the button or register a GTA SA touchscreen callback. The AML/RenderWare
adapter is a later integration stage after this component passes host tests.
