#include "../src/core/RadioWheelConfig.h"
#include <cassert>
#include <sstream>

int main() {
    std::istringstream ini(
        "; test\n[General]\nEnabled=0\nShowLauncherButton=1\n"
        "[Button]\nHoldToOpen=0\nCenterX=0.80\nCenterY=0.40\n"
        "Width=0.20\nHeight=0.10\nHitboxPadding=0.02\n"
        "[Wheel]\nStationSlots=20\nWheelScale=2.0\nTouchDeadZone=0.30\n");
    const auto c = drezz::radio::RadioWheelRuntimeConfig::Load(ini);
    assert(!c.enabled && c.showLauncherButton && !c.holdToOpen);
    assert(c.stationSlots == 12 && c.wheelScale == 1.25f);
    assert(c.touchDeadZone == 0.30f);
    const auto b = c.MakeButtonConfig();
    assert(!b.enabled && b.visible && !b.holdToOpen);
    assert(b.bounds.left < 0.80f && b.bounds.right > 0.80f);
    std::istringstream empty("");
    const auto defaults = drezz::radio::RadioWheelRuntimeConfig::Load(empty);
    assert(defaults.enabled && defaults.stationSlots == 12);
    return 0;
}
