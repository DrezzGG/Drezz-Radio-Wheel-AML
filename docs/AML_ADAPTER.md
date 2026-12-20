# AML platform adapter

The first AML bridge is isolated under `src/platform/aml/`; the platform-
independent state and pointer logic remain under `src/core/`.

## Verified SDK contracts

The adapter is based on the AML PSDK declarations and examples:

- `Events::touchScreenEvent`: `void(int actionType, int trackNum, int x, int y)`.
- `Events::drawHudEvent`: no-argument HUD drawing callback.
- `Events::shutdownRwEvent`: RenderWare shutdown lifecycle callback.
- `ThreadSyncer::PushToMain`: used to serialize touch-state changes onto the
  game thread before the HUD callback reads the same state.
- `CSprite2d::SetTexture` and `CSprite2d::Draw`: texture-backed 2D sprite API.

Android MotionEvent action values used by the bridge are DOWN=0, UP=1,
MOVE=2, CANCEL=3. Touch coordinates are normalized using the current
`RsGlobal.maximumWidth/maximumHeight`.

## Texture deployment

The adapter expects the button PNG at
`DrezzRadioWheel/radio_button.png` relative to the game's working directory.
Override `DREZZ_RADIO_BUTTON_TEXTURE` at build time if the packaging layout
uses another path. The PNG still needs to be copied into the final mod package;
this source change does not package it automatically.

## Current limitations

- The wheel artwork is not drawn by this adapter yet.
- Directional touch selection, gamepad input, and station retuning are not
  connected here yet.
- The PSDK adapter is not part of the host-only core test target, so it still
  requires an NDK/AML PSDK build to verify ABI and linker compatibility.
- The repository does not yet produce ARMv7/ARM64 shared libraries.

This is an integration layer, not a ready-to-install plugin.
