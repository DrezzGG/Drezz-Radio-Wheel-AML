# Drezz Radio Wheel AML

An original Android Mod Loader radio-wheel project for GTA San Andreas.

**Targets:** GTA SA Android ARMv7 and ARM64.  
**Author:** Drezz.

## Current implementation stage

The first refactor stage focuses on the new on-screen launcher button and its
connection to the radio-wheel state.

- [x] Original wheel and button PNG artwork
- [x] Platform-independent radio-wheel selection state
- [x] Launcher button hitbox and pointer capture
- [x] Touch press / release / cancel action contract
- [x] Controller connects button actions to wheel open / confirm / cancel
- [x] Configurable normalized button position and size
- [x] Host-side tests for wheel, button and controller logic
- [x] Initial RenderWare launcher sprite adapter (`CSprite2d`)
- [x] AML touchscreen callback adapter (serialized through `ThreadSyncer`)
- [ ] Gamepad launcher mapping
- [ ] Verified GTA SA radio-retune adapter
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

## Launcher button behavior

The launcher uses normalized screen coordinates. Touching inside its hitbox
opens the wheel; moving the finger updates the pressed visual state; releasing
inside confirms the selected slot; releasing outside cancels. Pointer capture
prevents a second finger from interfering with the active touch.

See [BUTTON_COMPONENT.md](docs/BUTTON_COMPONENT.md) and [AML_ADAPTER.md](docs/AML_ADAPTER.md).

## Integration boundary

The platform adapter now connects AML touch events to the tested core and draws
the launcher PNG through `CSprite2d`. The button texture is expected at
`DrezzRadioWheel/radio_button.png` in the game's working directory. The wheel
itself, gamepad input, station switching, packaging, and ARMv7/ARM64 builds are
still pending. The plugin is not installable yet.

Artwork is original and does not include Void Radio Wheel textures, station
logos, game files, or decompiled third-party code.

## References

- [AML Plugin SDK](https://github.com/AndroidModLoader/aml-psdk)
- [AML development documentation](https://github.com/RusJJ/AndroidModLoader)
- [GTA SA Online Radio](https://github.com/AndroidModLoader/GTASA_OnlineRadio)

Third-party repositories are API research references only; their source is not
copied into this project.

Core validation runs through GitHub Actions on pushes and pull requests.
