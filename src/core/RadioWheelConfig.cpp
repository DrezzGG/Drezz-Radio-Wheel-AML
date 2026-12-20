#include "RadioWheelConfig.h"
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <istream>
#include <string>

namespace drezz::radio {
namespace {
std::string Trim(const std::string& value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}
std::string Lower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return value;
}
bool ParseBool(const std::string& value, bool fallback) {
    const std::string v = Lower(value);
    if (v == "1" || v == "true" || v == "yes" || v == "on") return true;
    if (v == "0" || v == "false" || v == "no" || v == "off") return false;
    return fallback;
}
float ParseFloat(const std::string& value, float fallback) {
    char* end = nullptr;
    const float parsed = std::strtof(value.c_str(), &end);
    return end != value.c_str() && *end == '\0' && std::isfinite(parsed)
        ? parsed : fallback;
}
int ParseInt(const std::string& value, int fallback) {
    char* end = nullptr;
    const long parsed = std::strtol(value.c_str(), &end, 10);
    return end != value.c_str() && *end == '\0' ? static_cast<int>(parsed) : fallback;
}
struct StationSlot {
    const char* key;
    int radioId;
    int defaultSlot;
};
constexpr StationSlot kStations[] = {
    {"PLAYBACK_slot", 1, 0}, {"KROSE_slot", 2, 1},
    {"KDST_slot", 3, 2}, {"BOUNCE_slot", 4, 3},
    {"SFUR_slot", 5, 4}, {"RLS_slot", 6, 5},
    {"RADIOX_slot", 7, 7}, {"CSR_slot", 8, 8},
    {"KJAH_slot", 9, 9}, {"MASTER_slot", 10, 10},
    {"WCTR_slot", 11, 11}
};
} // namespace

RadioWheelButtonConfig RadioWheelRuntimeConfig::MakeButtonConfig() const noexcept {
    RadioWheelButtonConfig out;
    out.enabled = enabled;
    out.visible = showLauncherButton;
    out.holdToOpen = holdToOpen;
    const float hw = std::clamp(buttonWidth, 0.02f, 0.50f) * 0.5f;
    const float hh = std::clamp(buttonHeight, 0.02f, 0.50f) * 0.5f;
    const float pad = std::clamp(hitboxPadding, 0.0f, 0.20f);
    const float cx = std::clamp(buttonCenterX, 0.0f, 1.0f);
    const float cy = std::clamp(buttonCenterY, 0.0f, 1.0f);
    out.bounds.left = std::clamp(cx - hw - pad, 0.0f, 1.0f);
    out.bounds.top = std::clamp(cy - hh - pad, 0.0f, 1.0f);
    out.bounds.right = std::clamp(cx + hw + pad, 0.0f, 1.0f);
    out.bounds.bottom = std::clamp(cy + hh + pad, 0.0f, 1.0f);
    return out;
}

int RadioWheelRuntimeConfig::RadioIdForSlot(int slot) const noexcept {
    return slot >= 0 && slot < stationSlots ? radioIdsBySlot[static_cast<std::size_t>(slot)] : -1;
}

RadioWheelRuntimeConfig RadioWheelRuntimeConfig::Load(
    std::istream& configInput, std::istream* radioNamesInput) {
    RadioWheelRuntimeConfig c;
    std::array<int, 11> positions{};
    for (std::size_t i = 0; i < positions.size(); ++i) positions[i] = kStations[i].defaultSlot;
    int offSlot = 6;
    int userTrackSlot = 5;

    std::string section, line;
    while (std::getline(configInput, line)) {
        line = Trim(line);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        const auto comment = line.find('#');
        if (comment != std::string::npos) line = Trim(line.substr(0, comment));
        if (line.empty()) continue;
        if (line.front() == '[' && line.back() == ']') {
            section = Lower(Trim(line.substr(1, line.size() - 2)));
            continue;
        }
        const auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        const std::string key = Trim(line.substr(0, eq));
        const std::string value = Trim(line.substr(eq + 1));
        if (key.empty() || value.empty()) continue;

        if (section == "configs") {
            if (key == "EnableSounds") c.enableSounds = ParseBool(value, c.enableSounds);
            else if (key == "SoundVolume") c.soundVolume = ParseFloat(value, c.soundVolume);
            else if (key == "CenterX") c.centerX = ParseInt(value, c.centerX);
            else if (key == "CenterY") c.centerY = ParseInt(value, c.centerY);
            else if (key == "WheelRadius") c.wheelRadius = ParseFloat(value, c.wheelRadius);
            else if (key == "IconSize") c.iconSize = ParseFloat(value, c.iconSize);
            else if (key == "SlotSize") c.slotSize = ParseFloat(value, c.slotSize);
            else if (key == "DetailSize") c.detailSize = ParseFloat(value, c.detailSize);
            else if (key == "ShowRadioWheelButton") c.showLauncherButton = ParseBool(value, c.showLauncherButton);
            else if (key == "RadioWheelButtonX") c.buttonCenterX = ParseFloat(value, c.buttonCenterX);
            else if (key == "RadioWheelButtonY") c.buttonCenterY = ParseFloat(value, c.buttonCenterY);
            else if (key == "RadioWheelButtonWidth") c.buttonWidth = ParseFloat(value, c.buttonWidth);
            else if (key == "RadioWheelButtonHeight") c.buttonHeight = ParseFloat(value, c.buttonHeight);
            else if (key == "RadioWheelButtonHitboxPadding") c.hitboxPadding = ParseFloat(value, c.hitboxPadding);
            else if (key == "ShowUserTrackRadio") userTrackSlot = ParseInt(value, userTrackSlot);
            else if (key == "EnableSlowMotion") { /* not applied by this adapter */ }
            else if (key == "PrimaryKey" || key == "SecondaryKey" ||
                     key == "OpenWheelWithScroll" || key == "SlowMotionWithScroll" ||
                     key == "DeselectTimeScroll" || key == "DelayToOpenWheel" ||
                     key == "DetailR" || key == "DetailG" || key == "DetailB" ||
                     key == "DetailAnimSpeed" || key == "EnableFilter" ||
                     key == "FilterOnScroll" || key == "FilterR" ||
                     key == "FilterG" || key == "FilterB" ||
                     key == "FilterAnimSpeed" || key == "InvertScrollDirection" ||
                     key == "SetNextRadioOnScroll" || key == "AllowPassengerSetRadio" ||
                     key == "DisableOnSAMP" || key == "SlowMotionSpeed") {
                // Retained in the original INI for compatibility; not implemented yet.
            }
        } else if (section == "slots") {
            if (key == "OFF_slot") offSlot = ParseInt(value, offSlot);
            else if (key == "TPLAYER_slot") userTrackSlot = ParseInt(value, userTrackSlot);
            else {
                for (std::size_t i = 0; i < positions.size(); ++i) {
                    if (key == kStations[i].key) {
                        positions[i] = ParseInt(value, positions[i]);
                        break;
                    }
                }
            }
        }
    }

    c.centerX = std::clamp(c.centerX, 0, 640);
    c.centerY = std::clamp(c.centerY, 0, 448);
    c.wheelRadius = std::clamp(c.wheelRadius, 40.0f, 220.0f);
    c.iconSize = std::clamp(c.iconSize, 12.0f, 80.0f);
    c.slotSize = std::clamp(c.slotSize, 24.0f, 120.0f);
    c.detailSize = std::clamp(c.detailSize, 1.0f, 40.0f);
    c.soundVolume = std::clamp(c.soundVolume, 0.0f, 2.0f);
    c.buttonCenterX = std::clamp(c.buttonCenterX, 0.0f, 1.0f);
    c.buttonCenterY = std::clamp(c.buttonCenterY, 0.0f, 1.0f);
    c.buttonWidth = std::clamp(c.buttonWidth, 0.02f, 0.50f);
    c.buttonHeight = std::clamp(c.buttonHeight, 0.02f, 0.50f);
    c.hitboxPadding = std::clamp(c.hitboxPadding, 0.0f, 0.20f);
    offSlot = std::clamp(offSlot, 0, kStationCount - 1);
    userTrackSlot = std::clamp(userTrackSlot, 0, kStationCount - 1);

    c.radioIdsBySlot.fill(-1);
    c.radioIdsBySlot[static_cast<std::size_t>(offSlot)] = 13;
    c.radioIdsBySlot[static_cast<std::size_t>(userTrackSlot)] = 12;
    for (std::size_t i = 0; i < positions.size(); ++i) {
        int slot = positions[i];
        if (slot >= userTrackSlot) ++slot;
        if (slot == offSlot) ++slot; // OFF keeps its configured sector.
        if (slot < 0 || slot >= kStationCount) continue;
        c.radioIdsBySlot[static_cast<std::size_t>(slot)] = kStations[i].radioId;
    }
    // Fill any malformed/duplicate gaps without changing the configured valid entries.
    constexpr int fallbackOrder[kStationCount] = {1,2,3,4,5,12,13,6,7,8,9,10,11};
    for (int slot = 0; slot < kStationCount; ++slot) {
        if (c.radioIdsBySlot[static_cast<std::size_t>(slot)] < 0)
            c.radioIdsBySlot[static_cast<std::size_t>(slot)] = fallbackOrder[slot];
    }
    c.stationSlots = kStationCount;

    if (radioNamesInput) {
        while (std::getline(*radioNamesInput, line)) {
            line = Trim(line);
            if (line.empty() || line[0] == ';' || line[0] == '#') continue;
            const auto split = line.find_first_of(" \t");
            if (split == std::string::npos) continue;
            const std::string key = Trim(line.substr(0, split));
            const std::string name = Trim(line.substr(split + 1));
            if (key.size() < 4 || key.compare(0, 3, "DRW") != 0) continue;
            const int index = ParseInt(key.substr(3), -1);
            if (index >= 0 && index < kStationCount)
                c.stationNames[static_cast<std::size_t>(index)] = name;
        }
    }
    return c;
}
} // namespace drezz::radio
