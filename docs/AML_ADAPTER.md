# AML platform adapter

The AML bridge is isolated under `src/platform/aml/`; platform-independent
selection and pointer logic remain under `src/core/`.

## Verified SDK contracts

The adapter is based on AML PSDK declarations:

- `Events::touchScreenEvent`: `void(int actionType, int trackNum, int x, int y)`.
- `Events::drawHudEvent`: no-argument HUD drawing callback.
- `Events::shutdownRwEvent`: RenderWare shutdown lifecycle callback.
- `ThreadSyncer::PushToMain`: serializes touch-state changes onto the game thread.
- `CSprite2d::SetTexture` and `CSprite2d::Draw`: texture-backed 2D sprite API.

Android MotionEvent values used by the bridge are DOWN=0, UP=1, MOVE=2,
CANCEL=3. Touch coordinates are normalized using the current
`RsGlobal.maximumWidth/maximumHeight`.

## Wheel rendering and touch selection

When the launcher opens the wheel, the adapter draws
`DrezzRadioWheel/radio_wheel_base.png` centered on the screen. Touch movement
is converted to an aspect-corrected vector relative to screen center and sent
to the core 12-slot selector. A small instance of the project's button artwork
marks the selected sector. The launcher is hidden while the wheel is open.

The wheel base texture is expected at
`DrezzRadioWheel/radio_wheel_base.png`; the launcher/selection texture is
expected at `DrezzRadioWheel/radio_button.png`. Both paths can be overridden
at build time with `DREZZ_RADIO_WHEEL_TEXTURE` and
`DREZZ_RADIO_BUTTON_TEXTURE`.

## Current limitations

- This stage draws the base artwork and selected-slot marker, then calls
  `CAudioEngine::RetuneRadio` when a slot is confirmed. The 12 wheel slots map
  to PSDK radio IDs `RS_CLASSIC_HIP_HOP` through `RS_MP3` (IDs 1 through 12).
- Station labels and the Off option are not included in the 12-sector mapping.
- Selection follows HOLD movement while the wheel is open. UP confirms the
  selection. The exposed touch enum does not provide a separate cancel action.
- Texture deployment into the final mod package is not automated yet.
- The PSDK adapter is not part of the host-only core test target, so it still
  requires an NDK/AML PSDK build to verify ABI and linker compatibility.
- The repository does not yet produce ARMv7/ARM64 shared libraries.

This is an integration milestone, not a ready-to-install plugin.
