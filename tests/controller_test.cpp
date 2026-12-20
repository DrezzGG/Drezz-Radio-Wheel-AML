#include "../src/core/RadioWheelInputController.h"

#include <cassert>

int main() {
    drezz::radio::RadioWheelInputController input(8);

    auto opened = input.PointerDown(3, 0.90f, 0.55f);
    assert(opened.action == drezz::radio::ButtonAction::OpenWheel);
    assert(input.Wheel().IsOpen());

    input.UpdateWheelDirection(1.0f, 0.0f);
    auto confirmed = input.PointerUp(3, 0.90f, 0.55f);
    assert(confirmed.action == drezz::radio::ButtonAction::ConfirmSelection);
    assert(confirmed.confirmedSlot == 2);
    assert(!input.Wheel().IsOpen());

    drezz::radio::RadioWheelButtonConfig tapConfig;
    tapConfig.holdToOpen = false;
    drezz::radio::RadioWheelInputController tapInput(8, tapConfig);
    tapInput.PointerDown(5, 0.90f, 0.55f);
    auto cancelled = tapInput.PointerUp(5, 0.70f, 0.55f);
    assert(cancelled.action == drezz::radio::ButtonAction::CancelSelection);
    assert(!tapInput.Wheel().IsOpen());
    return 0;
}
