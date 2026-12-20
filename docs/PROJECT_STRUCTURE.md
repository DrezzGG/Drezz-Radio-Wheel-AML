# Project structure

```text
Drezz-Radio-Wheel-AML/
├── assets/textures/
│   ├── radio_wheel_base.png
│   ├── radio_button.png
│   └── selection_highlight.png
├── config/RadioWheel.ini
├── docs/
│   ├── INPUT_AND_UI.md
│   ├── RADIO_ADAPTER.md
│   └── PROJECT_STRUCTURE.md
├── src/core/
│   ├── RadioWheelState.h
│   └── RadioWheelState.cpp
├── tests/state_test.cpp
└── .github/workflows/core-tests.yml
```

The first stage keeps directional-selection logic independent of Android and AML. AML rendering, touch events, controller events, and radio retuning are adapters added only after their APIs are verified.
