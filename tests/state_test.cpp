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
    wheel.Open();
    wheel.Cancel();
    assert(!wheel.IsOpen());
    return 0;
}
