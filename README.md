# Drezz Radio Wheel AML

An original Android Mod Loader radio-wheel project for GTA San Andreas.

**Targets:** GTA SA Android ARMv7 and ARM64.  
**Author:** Drezz.

## Current implementation stage

The current milestone connects the launcher to a first rendered wheel surface and
12-slot directional selection.

- [x] Original wheel and button PNG artwork
- [x] Platform-independent radio-wheel selection state
- [x] Launcher button hitbox and pointer capture
- [x] Touch press / release / cancel action contract
- [x] Controller connects button actions to wheel open / confirm / cancel
- [x] Host-side tests for wheel, button and controller logic
- [x] Initial RenderWare launcher sprite adapter (`CSprite2d`)
- [x] AML touchscreen callback adapter (serialized through `ThreadSyncer`)
- [x] Wheel base sprite rendering when open
- [x] Aspect-corrected touch direction mapping for 12 slots
- [x] Selected-sector marker rendering
- [x] Cardinal-direction tests for the 12-slot selector
- [ ] Station labels / artwork mapping
- [x] PSDK radio ID mapping and retune call on confirmed selection
- [ ] Config.ini loading and texture packaging
- [ ] ARMv7/ARM64 plugin build and in-game tests

## Project layout

```text
assets/textures/       Original PNG UI artwork
config/                RadioWheel.ini
docs/                  Component and integration notes
src/core/              Platform-independent C++17 logic
src/platform/aml/      AML touch and RenderWare bridge
tests/                 Host-side tests
.github/workflows/     GitHub Actions core test
```

## Input behavior

The launcher uses normalized screen coordinates. Holding the launcher opens the
wheel; moving the finger selects one of 12 sectors; releasing confirms the
current core selection. Cancelling the touch closes the interaction. The
selection marker is positioned around the wheel using the selected slot index.

See [BUTTON_COMPONENT.md](docs/BUTTON_COMPONENT.md) and
[AML_ADAPTER.md](docs/AML_ADAPTER.md).

## Integration boundary

The adapter now draws the wheel base texture and a selection marker through
`CSprite2d`. It expects `DrezzRadioWheel/radio_wheel_base.png` and
`DrezzRadioWheel/radio_button.png` in the game's working directory. Texture
deployment is not automated.

The adapter maps the 12 selected sectors to PSDK radio IDs 1 through 12 and
calls `CAudioEngine::RetuneRadio` after confirmation. The mapping excludes the
Police Band internal ID and the separate Off state. The platform adapter is not
part of the host-only CI target and has not been compiled against the Android
NDK/AML PSDK. No installable ARMv7/ARM64 libraries are available yet.

Artwork is original and does not include third-party station logos, game files,
or decompiled third-party code.

## References

- [AML Plugin SDK](https://github.com/AndroidModLoader/aml-psdk)
- [AML development documentation](https://github.com/RusJJ/AndroidModLoader)
- [GTA SA Online Radio](https://github.com/AndroidModLoader/GTASA_OnlineRadio)

Third-party repositories are API research references only; their source is not
copied into this project.

Core validation runs through GitHub Actions on pushes and pull requests.
