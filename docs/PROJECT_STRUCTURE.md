# Project Structure

```text
assets/
  textures/                 Original UI PNG artwork
config/
  RadioWheel.ini            User-facing options and default layout
docs/
  BUTTON_COMPONENT.md       Launcher button behavior and coordinate contract
  INPUT_AND_UI.md           Wheel input/UI integration plan
  PROJECT_STRUCTURE.md     Repository map
  RADIO_ADAPTER.md          Verified radio-retune boundary
src/
  core/
    RadioWheelButton.h      Platform-independent launcher button API
    RadioWheelButton.cpp    Pointer capture and hit testing
    RadioWheelState.h       Platform-independent wheel selection API
    RadioWheelState.cpp     Direction-to-station selection
tests/
  button_test.cpp           Launcher button behavior tests
  state_test.cpp            Wheel selection tests
.github/
  workflows/
    core-tests.yml          Host-side C++ tests
```

Keep Android/AML/RenderWare-specific code in a separate adapter layer. Core UI
logic must remain buildable with a standard C++17 compiler.
