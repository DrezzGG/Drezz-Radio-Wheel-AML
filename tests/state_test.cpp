#include "../src/core/RadioWheelState.h"

#include <cassert>

int main() {
    drezz::radio::RadioWheelState wheel(8);
    assert(!wheel.IsOpen());
    assert(wheel.Confirm() == -1);
    wheel.Open();
    wheel.UpdateDirection(0.0f, -1.0f);
    assert(wheel.SelectedSlot() == 0);
    wheel.UpdateDirection(1.0f, 0.0f);
    assert(wheel.SelectedSlot() == 2);
    const int selected = wheel.Confirm();
    assert(selected == 2);
    assert(!wheel.IsOpen());

    // Validate all four cardinal directions for the actual 12-slot wheel.
    drezz::radio::RadioWheelState twelveSlotWheel(12);
    twelveSlotWheel.Open();
    twelveSlotWheel.UpdateDirection(0.0f, -1.0f);
    assert(twelveSlotWheel.SelectedSlot() == 0);
    twelveSlotWheel.UpdateDirection(1.0f, 0.0f);
    assert(twelveSlotWheel.SelectedSlot() == 3);
    twelveSlotWheel.UpdateDirection(0.0f, 1.0f);
    assert(twelveSlotWheel.SelectedSlot() == 6);
    twelveSlotWheel.UpdateDirection(-1.0f, 0.0f);
    assert(twelveSlotWheel.SelectedSlot() == 9);
    twelveSlotWheel.UpdateDirection(0.0f, 0.0f);
    assert(twelveSlotWheel.SelectedSlot() == 9);
    twelveSlotWheel.Cancel();
    assert(!twelveSlotWheel.IsOpen());

    return 0;
}
