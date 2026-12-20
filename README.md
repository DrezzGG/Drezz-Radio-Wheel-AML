# Drezz Radio Wheel AML

Android Mod Loader radio-wheel plugin for GTA San Andreas.

**Targets:** GTA SA Android ARMv7 and ARM64.  
**Author:** Drezz.

## Current implementation

The AML adapter now targets the original Drezz Radio Wheel file layout and 13 radio sectors.

- [x] Original INI format parser: `DrezzRadioWheel.ini`
- [x] Original station-name parser: `RadioNames.ini`
- [x] 13-sector station mapping, including User Track and Radio Off
- [x] Configurable station order and User Track / Off positions
- [x] Launcher touch hitbox and pointer capture
- [x] RenderWare wheel base, launcher and station-icon rendering
- [x] PSDK radio ID retune on selection
- [x] Host-side tests for config and input logic
- [ ] Original PNG and MP3 assets committed under the exact app files path
- [ ] Original open / close / select sound playback
- [ ] In-game tests on ARMv7 and ARM64

## Required Android files layout

The plugin reads files from the app-specific AML files directory:

```text
Android/data/<game-package>/files/
└── Drezz/
    └── RadioWheel/
        ├── DrezzRadioWheel.ini
        ├── RadioNames.ini
        ├── Texture/
        │   ├── Button_RW.png
        │   ├── circle.png
        │   ├── radio_BOUNCE.png
        │   ├── radio_CSR.png
        │   ├── radio_KDST.png
        │   ├── radio_KJAH.png
        │   ├── radio_KROSE.png
        │   ├── radio_MASTER.png
        │   ├── radio_OFF.png
        │   ├── radio_PLAYBACK.png
        │   ├── radio_RADIOX.png
        │   ├── radio_RLS.png
        │   ├── radio_SFUR.png
        │   ├── radio_TPLAYER.png
        │   └── radio_WCTR.png
        └── audio/
            ├── open.mp3
            ├── close.mp3
            └── select.mp3
```

The original configuration uses `[configs]` and `[slots]`. User Track is inserted at `TPLAYER_slot`; the Off sector remains at `OFF_slot`. The adapter resolves station IDs through the configured slot order rather than assuming that wheel-sector order equals the GTA radio enum order.

## Build

GitHub Actions builds `libDrezzRadioWheel.so` for ARMv7 and `libDrezzRadioWheel64.so` for ARM64. A successful native build does not replace the required in-game validation.

## Current limitations

- The original MP3 files are identified and reserved in the package layout, but audio playback has not been implemented.
- Filter, slow-motion, keyboard, scroll-wheel and passenger options in the original INI are not active in this AML adapter.
- Original artwork still needs to be committed into the repository before the Android package can be considered complete.

## References

- [AML Plugin SDK](https://github.com/AndroidModLoader/aml-psdk)
- [AML development documentation](https://github.com/RusJJ/AndroidModLoader)
