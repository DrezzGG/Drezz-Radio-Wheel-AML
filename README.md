# Drezz Radio Wheel AML

Android Mod Loader radio-wheel plugin for GTA San Andreas.

**Author:** Drezz  
**Targets:** Android ARMv7 (32-bit) and ARM64 (64-bit).

## Implemented

- Original `DrezzRadioWheel.ini` and `RadioNames.ini` parsing.
- 13 radio sectors, including User Track and Radio Off.
- Configurable station order and User Track / Off positions.
- On-screen launcher button with configurable normalized position, size, and touch hitbox.
- Touch input capture and radio selection through the AML PSDK.
- RenderWare wheel, launcher, and station-icon rendering.
- Optional open, select, and close UI sounds through Android MediaPlayer JNI.
- Audio asset existence diagnostics and runtime event logs.
- Core config/input tests.

## Required files on the device

Keep the original user-provided assets in this exact app-specific files directory:

```text
Android/data/<game-package>/files/
└── Drezz/
    └── RadioWheel/
        ├── DrezzRadioWheel.ini
        ├── RadioNames.ini
        ├── Texture/
        │   ├── Button_RW.png
        │   ├── circle.png
        │   └── radio_*.png
        └── audio/
            ├── open.mp3
            ├── close.mp3
            └── select.mp3
```

**Important:** PNG and MP3 assets are intentionally not included in the GitHub build artifact. Keep the original asset folders already installed on the device; the plugin package supplies the native libraries and INI configuration only.

The original configuration uses `[configs]` and `[slots]`. User Track is inserted at `TPLAYER_slot`; Radio Off remains at `OFF_slot`.

## Build outputs

GitHub Actions builds:

- `libDrezzRadioWheel.so` — ARMv7 / 32-bit.
- `libDrezzRadioWheel64.so` — ARM64 / 64-bit.

Both native libraries and the configuration-only source package are uploaded as the `DrezzRadioWheel-AML-SourceBuild` workflow artifact.

## Configuration notes

- The launcher button is enabled by default in the supplied INI.
- UI sounds are controlled by `EnableSounds`; the preserved original INI currently has this set to `0`. Set it to `1` to request sound playback.
- Original PNG and MP3 files must remain in their documented device paths.

## Validation status

Native ARMv7 and ARM64 compilation plus core tests pass in GitHub Actions. The launcher is rendered through RenderWare, prefers the user's existing `Button_RW.png`, and retains a native fallback surface if that artwork cannot be loaded. Touch input and drawing are gated until `initGameStage3Event`; each world start resets pointer capture and wheel state, while shutdown/restart closes the input gate. In-game behavior with CLEO still requires device testing. Options such as slow motion, color filter, scroll-wheel navigation, keyboard controls, and passenger radio changes are not yet confirmed as implemented.

## References

- [AML Plugin SDK](https://github.com/AndroidModLoader/aml-psdk)
- [AML development documentation](https://github.com/RusJJ/AndroidModLoader)
