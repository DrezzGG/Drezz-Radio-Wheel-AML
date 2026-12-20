#include "RadioWheelButton.h"

namespace drezz::radio {

bool NormalizedRect::Contains(float x, float y) const noexcept {
    return x >= left && x <= right && y >= top && y <= bottom;
}

RadioWheelButton::RadioWheelButton(RadioWheelButtonConfig config) noexcept
    : config_(config), pointerId_(-1), captured_(false), pressed_(false),
      releaseInside_(false) {}

void RadioWheelButton::SetConfig(const RadioWheelButtonConfig& config) noexcept {
    config_ = config;
    if (!config_.enabled || !config_.visible) {
        pointerId_ = -1;
        captured_ = false;
        pressed_ = false;
        releaseInside_ = false;
    }
}

ButtonAction RadioWheelButton::PointerDown(
    std::int32_t pointerId, float x, float y) noexcept {
    if (!config_.enabled || !config_.visible || captured_ ||
        !config_.bounds.Contains(x, y)) {
        return ButtonAction::None;
    }

    pointerId_ = pointerId;
    captured_ = true;
    pressed_ = true;
    releaseInside_ = true;
    return ButtonAction::OpenWheel;
}

ButtonAction RadioWheelButton::PointerMove(
    std::int32_t pointerId, float x, float y) noexcept {
    if (!captured_ || pointerId != pointerId_) {
        return ButtonAction::None;
    }

    releaseInside_ = config_.bounds.Contains(x, y);
    pressed_ = releaseInside_;
    return ButtonAction::None;
}

ButtonAction RadioWheelButton::PointerUp(
    std::int32_t pointerId, float x, float y) noexcept {
    if (!captured_ || pointerId != pointerId_) {
        return ButtonAction::None;
    }

    const bool releasedInside = releaseInside_ && config_.bounds.Contains(x, y);
    // Hold-to-open radial menus are selected by dragging and releasing anywhere.
    const bool confirm = config_.holdToOpen || releasedInside;
    pointerId_ = -1;
    captured_ = false;
    pressed_ = false;
    releaseInside_ = false;
    return confirm ? ButtonAction::ConfirmSelection : ButtonAction::CancelSelection;
}

ButtonAction RadioWheelButton::PointerCancel(std::int32_t pointerId) noexcept {
    if (!captured_ || pointerId != pointerId_) {
        return ButtonAction::None;
    }

    pointerId_ = -1;
    captured_ = false;
    pressed_ = false;
    releaseInside_ = false;
    return ButtonAction::CancelSelection;
}

} // namespace drezz::radio
