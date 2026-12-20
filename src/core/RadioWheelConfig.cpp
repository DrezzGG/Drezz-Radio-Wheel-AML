#include "RadioWheelConfig.h"
#include <algorithm>
#include <cctype>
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
bool ParseBool(const std::string& value, bool fallback) {
    std::string v = value;
    std::transform(v.begin(), v.end(), v.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    if (v == "1" || v == "true" || v == "yes" || v == "on") return true;
    if (v == "0" || v == "false" || v == "no" || v == "off") return false;
    return fallback;
}
float ParseFloat(const std::string& value, float fallback) {
    char* end = nullptr;
    const float parsed = std::strtof(value.c_str(), &end);
    return end != value.c_str() && *end == '\0' ? parsed : fallback;
}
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

RadioWheelRuntimeConfig RadioWheelRuntimeConfig::Load(std::istream& input) {
    RadioWheelRuntimeConfig c;
    std::string section, line;
    while (std::getline(input, line)) {
        line = Trim(line);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        if (line.front() == '[' && line.back() == ']') {
            section = Trim(line.substr(1, line.size() - 2));
            continue;
        }
        const auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        const std::string key = Trim(line.substr(0, eq));
        const std::string value = Trim(line.substr(eq + 1));
        if (key.empty() || value.empty()) continue;
        if (section == "General") {
            if (key == "Enabled") c.enabled = ParseBool(value, c.enabled);
            else if (key == "ShowLauncherButton") c.showLauncherButton = ParseBool(value, c.showLauncherButton);
        } else if (section == "Button") {
            if (key == "Visible") c.showLauncherButton = ParseBool(value, c.showLauncherButton);
            else if (key == "HoldToOpen") c.holdToOpen = ParseBool(value, c.holdToOpen);
            else if (key == "CenterX") c.buttonCenterX = ParseFloat(value, c.buttonCenterX);
            else if (key == "CenterY") c.buttonCenterY = ParseFloat(value, c.buttonCenterY);
            else if (key == "Width") c.buttonWidth = ParseFloat(value, c.buttonWidth);
            else if (key == "Height") c.buttonHeight = ParseFloat(value, c.buttonHeight);
            else if (key == "HitboxPadding") c.hitboxPadding = ParseFloat(value, c.hitboxPadding);
        } else if (section == "Wheel") {
            if (key == "StationSlots") c.stationSlots = static_cast<int>(ParseFloat(value, static_cast<float>(c.stationSlots)));
            else if (key == "WheelScale") c.wheelScale = ParseFloat(value, c.wheelScale);
            else if (key == "TouchDeadZone") c.touchDeadZone = ParseFloat(value, c.touchDeadZone);
        }
    }
    c.stationSlots = std::clamp(c.stationSlots, 1, 12);
    c.wheelScale = std::clamp(c.wheelScale, 0.50f, 1.25f);
    c.touchDeadZone = std::clamp(c.touchDeadZone, 0.0f, 0.90f);
    return c;
}
} // namespace drezz::radio
