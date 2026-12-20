#pragma once

#include "RadioWheelButton.h"
#include "RadioWheelState.h"

#include <cstdint>

namespace drezz::radio {

struct InputResult {
    ButtonAction action = ButtonAction::None;
    int confirmedSlot = -1;
};

class RadioWheelInputController {
public:
    explicit RadioWheelInputController(
        int stationCount = RadioWheelState::kDefaultSlotCount,
        RadioWheelButtonConfig buttonConfig = {}) noexcept;

    InputResult PointerDown(std::int32_t pointerId, float x, float y) noexcept;
    InputResult PointerMove(std::int32_t pointerId, float x, float y) noexcept;
    InputResult PointerUp(std::int32_t pointerId, float x, float y) noexcept;
    InputResult PointerCancel(std::int32_t pointerId) noexcept;

    void UpdateWheelDirection(float x, float y, float deadZone = 0.25f) noexcept;
    RadioWheelState& Wheel() noexcept { return wheel_; }
    const RadioWheelState& Wheel() const noexcept { return wheel_; }
    RadioWheelButton& Button() noexcept { return button_; }
    const RadioWheelButton& Button() const noexcept { return button_; }

private:
    InputResult Apply(ButtonAction action) noexcept;

    RadioWheelState wheel_;
    RadioWheelButton button_;
};

} // namespace drezz::radio
