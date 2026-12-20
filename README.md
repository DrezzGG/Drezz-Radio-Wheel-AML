# Drezz Radio Wheel AML

An original Android Mod Loader radio-wheel project for GTA San Andreas.

**Targets:** GTA SA Android ARMv7 and ARM64.  
**Author:** Drezz.

## Current implementation stage

The first refactor stage focuses on the new on-screen launcher button.

- [x] Original wheel and button PNG artwork
- [x] Platform-independent radio-wheel selection state
- [x] Launcher button hitbox and pointer capture
- [x] Touch press / release / cancel action contract
- [x] Configurable normalized button position and size
- [x] Host-side tests for wheel state and launcher button
- [ ] RenderWare button texture rendering
- [ ] AML touchscreen callback adapter
- [ ] Gamepad launcher mapping
- [ ] Verified GTA SA radio-retune adapter
- [ ] ARMv7/ARM64 plugin build and in-game tests

## Project layout

```text
assets/textures/       Original PNG UI artwork
config/                RadioWheel.ini
docs/                  Component and integration notes
src/core/              Platform-independent C++17 logic
tests/                 Host-side tests
.github/workflows/     GitHub Actions core test
```

## Launcher button behavior

The button uses normalized screen coordinates. Its default hitbox is placed on
the right side of the screen. A touch inside the hitbox captures its pointer and
requests wheel-open; releasing inside confirms the selection, while releasing
outside or cancelling the pointer cancels the selection.

See [BUTTON_COMPONENT.md](docs/BUTTON_COMPONENT.md) for the input contract.

## Integration boundary

The core component does not call Android, AML, RenderWare, or GTA SA functions.
Those platform-specific adapters are intentionally kept separate. The plugin
must not be considered installable until the rendering, input hooks, radio
adapter, and ARMv7/ARM64 builds are implemented and verified.

Artwork is original and does not include Void Radio Wheel textures, station
logos, game files, or decompiled third-party code.

## References

- [AML Plugin SDK](https://github.com/AndroidModLoader/aml-psdk)
- [AML development documentation](https://github.com/RusJJ/AndroidModLoader)
- [GTA SA Online Radio](https://github.com/AndroidModLoader/GTASA_OnlineRadio)

Third-party repositories are API research references only; their source is not
copied into this project.


Core validation is automated with GitHub Actions on pushes and pull requests.
