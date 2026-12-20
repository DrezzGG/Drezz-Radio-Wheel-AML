#include "../src/core/RadioWheelConfig.h"
#include <cassert>
#include <sstream>

int main() {
    std::istringstream ini(
        "# Original Drezz Radio Wheel settings\n"
        "[configs]\nCenterX=320.0 # screen center\nCenterY=224.0\n"
        "WheelRadius=145.0\nIconSize=36.0\nEnableSounds=1\nSoundVolume=1.2\n"
        "[slots]\nPLAYBACK_slot=0\nKROSE_slot=1\nKDST_slot=2\n"
        "BOUNCE_slot=3\nSFUR_slot=4\nRLS_slot=5\nRADIOX_slot=7\n"
        "CSR_slot=8\nKJAH_slot=9\nMASTER_slot=10\nWCTR_slot=11\n"
        "OFF_slot=6\nTPLAYER_slot=5\n");
    std::istringstream names(
        "DRW0 playback fm\nDRW1 k rose\nDRW11 user track\nDRW12 radio off\n");
    const auto c = drezz::radio::RadioWheelRuntimeConfig::Load(ini, &names);
    assert(c.stationSlots == 13);
    assert(c.RadioIdForSlot(0) == 1);
    assert(c.RadioIdForSlot(4) == 5);
    assert(c.RadioIdForSlot(5) == 12);
    assert(c.RadioIdForSlot(6) == 13);
    assert(c.RadioIdForSlot(7) == 6);
    assert(c.RadioIdForSlot(12) == 11);
    assert(c.centerX == 320 && c.centerY == 224);
    assert(c.wheelRadius == 145.0f && c.iconSize == 36.0f);
    assert(c.enableSounds && c.soundVolume == 1.2f);
    assert(c.stationNames[0] == "playback fm");
    assert(c.stationNames[12] == "radio off");

    const auto button = c.MakeButtonConfig();
    assert(button.enabled && button.visible);
    assert(button.bounds.left < 0.93f && button.bounds.right > 0.93f);

    std::istringstream empty("");
    const auto defaults = drezz::radio::RadioWheelRuntimeConfig::Load(empty);
    assert(defaults.enabled && defaults.stationSlots == 13);
    assert(defaults.RadioIdForSlot(5) == 12);
    assert(defaults.RadioIdForSlot(6) == 13);
    return 0;
}
