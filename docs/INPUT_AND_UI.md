# Input and UI design

## Touchscreen
1. Draw a small launcher button at the configured screen anchor.
2. A press on the launcher opens the wheel and captures that pointer.
3. While captured, normalize pointer position relative to wheel center and pass the vector to `RadioWheelState::UpdateDirection`.
4. On release, call `Confirm()`; on Android cancel/back, call `Cancel()`.
5. Ignore other touches while the wheel owns a pointer. Never consume unrelated gameplay touches.

## Gamepad
The gamepad adapter must translate actual Android/GTASA controller events into the same wheel-state API:
- Configured hold button: `Open()` while held.
- Left-stick or D-pad direction: `UpdateDirection(x, y, deadZone)`.
- Button release: `Confirm()`.
- Cancel/back: `Cancel()`.

Do not assume Xbox/PlayStation button IDs are identical across Android drivers. Detect controller source and validate mappings on-device. The current repository does not yet include a verified Android gamepad event hook.

## Shared selection logic
Touch and gamepad must not implement separate station-selection math. Both feed normalized direction into `RadioWheelState`, so slot selection stays consistent.

## Rendering
The PNG files in `assets/textures` are original UI art. The eventual AML renderer should load them as RenderWare textures and draw the launcher, wheel, and selection overlay in the HUD render stage. PNG files are source assets; they are not automatically loaded by the game merely because they exist in the repository.
