#include "RadioWheelInputController.h"

namespace drezz::radio {

RadioWheelInputController::RadioWheelInputController(
    int stationCount, RadioWheelButtonConfig buttonConfig) noexcept
    : wheel_(stationCount), button_(buttonConfig) {}

InputResult RadioWheelInputController::Apply(ButtonAction action) noexcept {
    InputResult result;
    result.action = action;

    switch (action) {
        case ButtonAction::OpenWheel:
            wheel_.Open();
            break;
        case ButtonAction::ConfirmSelection:
            result.confirmedSlot = wheel_.Confirm();
            break;
        case ButtonAction::CancelSelection:
            wheel_.Cancel();
            break;
        case ButtonAction::None:
        default:
            break;
    }
    return result;
}

InputResult RadioWheelInputController::PointerDown(
    std::int32_t pointerId, float x, float y) noexcept {
    return Apply(button_.PointerDown(pointerId, x, y));
}

InputResult RadioWheelInputController::PointerMove(
    std::int32_t pointerId, float x, float y) noexcept {
    return Apply(button_.PointerMove(pointerId, x, y));
}

InputResult RadioWheelInputController::PointerUp(
    std::int32_t pointerId, float x, float y) noexcept {
    return Apply(button_.PointerUp(pointerId, x, y));
}

InputResult RadioWheelInputController::PointerCancel(
    std::int32_t pointerId) noexcept {
    return Apply(button_.PointerCancel(pointerId));
}

void RadioWheelInputController::UpdateWheelDirection(
    float x, float y, float deadZone) noexcept {
    wheel_.UpdateDirection(x, y, deadZone);
}

} // namespace drezz::radio
