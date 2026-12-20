# Project Structure

```text
assets/
  textures/                    Original UI PNG artwork
config/
  RadioWheel.ini               User-facing options and default layout
docs/
  BUTTON_COMPONENT.md          Launcher button and controller contract
  INPUT_AND_UI.md              Wheel input/UI integration plan
  PROJECT_STRUCTURE.md        Repository map
  RADIO_ADAPTER.md             Verified radio-retune boundary
src/
  core/
    RadioWheelButton.h/.cpp    Launcher hit testing and pointer capture
    RadioWheelState.h/.cpp     Direction-to-station selection
    RadioWheelInputController.h/.cpp
                                Button-to-wheel input orchestration
tests/
  button_test.cpp              Launcher button tests
  controller_test.cpp          End-to-end core input flow tests
  state_test.cpp               Wheel selection tests
.github/
  workflows/core-tests.yml     Host-side C++ tests
```

Keep Android/AML/RenderWare-specific code in a separate adapter layer. Core UI
logic must remain buildable with a standard C++17 compiler.
