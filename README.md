# Drezz Radio Wheel AML

An original Android Mod Loader radio-wheel project for GTA San Andreas.

**Targets:** GTA SA Android ARMv7 and ARM64.  
**Inputs planned:** touchscreen and physical gamepad.  
**Author:** Drezz.

## Current status

This repository contains original UI artwork and a platform-independent wheel-state core. It is **not yet a finished or installable AML plugin**.

- [x] Original wheel/button artwork (PNG; created for this project)
- [x] Shared wheel state logic for directional selection, confirm and cancel
- [x] Input/configuration design
- [ ] AML lifecycle and game-version detection
- [ ] RenderWare texture loading and rendering
- [ ] Touchscreen event integration
- [ ] Android gamepad event integration
- [ ] Verified GTA SA radio-retune adapter
- [ ] ARMv7/ARM64 plugin build and in-game tests

## Layout

```text
assets/textures/       Original PNG UI artwork
config/                User configuration example
docs/                  Input, UI and integration notes
src/core/              Platform-independent wheel state logic
tests/                 Host-side logic tests
.github/workflows/     Core test workflow
```

## Important

The wheel UI and input state are separated from the game-radio adapter. This avoids calling unverified GTA SA addresses or function signatures. Radio selection must only be committed after the correct retune method is verified for each supported game build.

Artwork is original and does not include Void Radio Wheel textures, station logos, game files, or decompiled third-party code.

## References

- [AML Plugin SDK](https://github.com/AndroidModLoader/aml-psdk)
- [AML development documentation](https://github.com/RusJJ/AndroidModLoader)
- [GTA SA Online Radio (integration reference)](https://github.com/AndroidModLoader/GTASA_OnlineRadio)

Third-party repositories are API research references only; their source is not copied here.
