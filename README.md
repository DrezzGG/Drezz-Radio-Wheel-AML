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
- [x] Runtime loading for General, Button and Wheel settings\n- [ ] Gamepad and Behavior settings (reserved; not active yet)
- [x] Texture packaging for the AML app files directory
- [x] ARMv7/ARM64 NDK build and ELF verification
- [ ] In-game tests on ARMv7 and ARM64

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

The launcher uses normalized screen coordinates. GTA SA DOWN opens the wheel,
HOLD movement selects one of 12 sectors, and UP confirms the current selection.
The selection marker is positioned around the wheel using the selected slot
index. A distinct system-cancel event is not yet mapped.

See [BUTTON_COMPONENT.md](docs/BUTTON_COMPONENT.md) and
[AML_ADAPTER.md](docs/AML_ADAPTER.md).

## Integration boundary

The adapter loads its original PNG textures from the app-specific AML files
directory using `aml->GetAndroidDataPath()`:
`DrezzRadioWheel/assets/radio_wheel_base.png` and
`DrezzRadioWheel/assets/radio_button.png`. Runtime configuration is read from\n`DrezzRadioWheel/RadioWheel.ini`; missing or invalid values fall back to safe defaults.\nThe parser applies Enabled, launcher visibility, button hold behavior and geometry,\nslot count, wheel scale, and touch dead zone. Gamepad and Behavior sections are\nreserved and are not active yet.

The Android build produces verified ARMv7 and ARM64 shared libraries. The
workflow artifact contains both libraries and a ready-to-extract package.
Copy the ABI-matching `.so` into the existing AML mods folder, then copy the
package's `files/DrezzRadioWheel` directory into the game's app-specific
`Android/data/<package>/files/` directory. In-game behavior has not yet been
tested.

The adapter maps the 12 selected sectors to PSDK radio IDs 1 through 12 and
calls `CAudioEngine::RetuneRadio` after confirmation. The mapping excludes the
Police Band internal ID and the separate Off state.

Artwork is original and does not include third-party station logos, game files,
or decompiled third-party code.

## References

- [AML Plugin SDK](https://github.com/AndroidModLoader/aml-psdk)
- [AML development documentation](https://github.com/RusJJ/AndroidModLoader)
- [GTA SA Online Radio](https://github.com/AndroidModLoader/GTASA_OnlineRadio)

Third-party repositories are API research references only; their source is not
copied into this project.

Core validation runs through GitHub Actions on pushes and pull requests.
