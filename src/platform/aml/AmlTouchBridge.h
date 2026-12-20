#pragma once

#include <cstdint>

// AML touch action values are deliberately translated at the platform boundary.
// Do not pass raw Events::touchScreenEvent actionType values until the complete
// target-game enum has been verified.
namespace drezz::radio::aml {

enum class TouchAction : std::uint8_t {
    Down,
    Move,
    Up,
    Cancel
};

void DispatchTouch(TouchAction action, std::int32_t pointerId, int pixelX, int pixelY);

} // namespace drezz::radio::aml
