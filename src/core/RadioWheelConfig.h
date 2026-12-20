#pragma once

#include "RadioWheelButton.h"
#include <array>
#include <iosfwd>
#include <string>

namespace drezz::radio {
struct RadioWheelRuntimeConfig {
    static constexpr int kStationCount = 13;

    bool enabled = true;
    bool showLauncherButton = true;
    bool holdToOpen = true;
    int stationSlots = kStationCount;
    float buttonCenterX = 0.93f;
    float buttonCenterY = 0.56f;
    float buttonWidth = 0.10f;
    float buttonHeight = 0.18f;
    float hitboxPadding = 0.0f;
    float wheelScale = 1.0f;
    float touchDeadZone = 0.12f;

    // Original Drezz Radio Wheel layout: Playback..WCTR, User Track and Off.
    std::array<int, kStationCount> radioIdsBySlot{{
        1, 2, 3, 4, 5, 12, 13, 6, 7, 8, 9, 10, 11
    }};
    std::array<std::string, kStationCount> stationNames{};

    int centerX = 320;
    int centerY = 224;
    float wheelRadius = 145.0f;
    float iconSize = 36.0f;
    float slotSize = 70.0f;
    float detailSize = 10.0f;
    bool enableSounds = false;
    float soundVolume = 1.2f;

    RadioWheelButtonConfig MakeButtonConfig() const noexcept;
    int RadioIdForSlot(int slot) const noexcept;
    static RadioWheelRuntimeConfig Load(
        std::istream& configInput, std::istream* radioNamesInput = nullptr);
};
} // namespace drezz::radio
