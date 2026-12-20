#include "../src/core/RadioWheelButton.h"

#include <cassert>

using drezz::radio::ButtonAction;
using drezz::radio::RadioWheelButton;

int main() {
    RadioWheelButton button;

    // Only a touch inside the normalized hitbox may open the wheel.
    assert(button.PointerDown(4, 0.50f, 0.50f) == ButtonAction::None);
    assert(button.PointerDown(4, 0.90f, 0.55f) == ButtonAction::OpenWheel);
    assert(button.IsPressed());
    assert(button.HasPointerCapture());

    // A different pointer must not steal or release the active touch.
    assert(button.PointerUp(7, 0.90f, 0.55f) == ButtonAction::None);
    assert(button.HasPointerCapture());

    // Releasing inside confirms; the button resets its capture state.
    assert(button.PointerUp(4, 0.90f, 0.55f) == ButtonAction::ConfirmSelection);
    assert(!button.IsPressed());
    assert(!button.HasPointerCapture());

    // Hold-to-open mode confirms on release after dragging outside the launcher.
    assert(button.PointerDown(2, 0.90f, 0.55f) == ButtonAction::OpenWheel);
    button.PointerMove(2, 0.70f, 0.55f);
    assert(!button.IsPressed());
    assert(button.PointerUp(2, 0.70f, 0.55f) == ButtonAction::ConfirmSelection);

    // Cancellation and disabled state must always clear pointer capture.
    assert(button.PointerDown(9, 0.90f, 0.55f) == ButtonAction::OpenWheel);
    assert(button.PointerCancel(9) == ButtonAction::CancelSelection);
    assert(!button.HasPointerCapture());

    auto config = button.GetConfig();
    config.enabled = false;
    button.SetConfig(config);
    assert(button.PointerDown(1, 0.90f, 0.55f) == ButtonAction::None);
    return 0;
}
