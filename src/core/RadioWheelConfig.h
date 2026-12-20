#pragma once

#include "RadioWheelButton.h"
#include <iosfwd>

namespace drezz::radio {
struct RadioWheelRuntimeConfig {
    bool enabled = true;
    bool showLauncherButton = true;
    bool holdToOpen = true;
    int stationSlots = 12;
    float buttonCenterX = 0.93f;
    float buttonCenterY = 0.56f;
    float buttonWidth = 0.10f;
    float buttonHeight = 0.18f;
    float hitboxPadding = 0.0f;
    float wheelScale = 1.0f;
    float touchDeadZone = 0.12f;

    RadioWheelButtonConfig MakeButtonConfig() const noexcept;
    static RadioWheelRuntimeConfig Load(std::istream& input);
};
} // namespace drezz::radio
