#include "RadioWheelState.h"
#include <algorithm>
#include <cmath>
namespace drezz::radio {
RadioWheelState::RadioWheelState(int slotCount) noexcept
    : slotCount_(std::max(1, std::min(slotCount, 32))), selected_(0), open_(false) {}
void RadioWheelState::Open() noexcept { open_ = true; }
void RadioWheelState::Cancel() noexcept { open_ = false; }
void RadioWheelState::UpdateDirection(float x, float y, float deadZone) noexcept {
    if (!open_) return;
    const float magnitudeSquared = x * x + y * y;
    const float safeDeadZone = std::max(0.0f, std::min(deadZone, 0.95f));
    if (magnitudeSquared < safeDeadZone * safeDeadZone) return;
    constexpr float kPi = 3.14159265358979323846f;
    float angle = std::atan2(x, -y); // zero at top, clockwise positive
    if (angle < 0.0f) angle += 2.0f * kPi;
    const float sectorWidth = (2.0f * kPi) / static_cast<float>(slotCount_);
    const int slot = static_cast<int>(std::floor((angle + sectorWidth * 0.5f) / sectorWidth));
    selected_ = slot % slotCount_;
}
int RadioWheelState::Confirm() noexcept {
    if (!open_) return -1;
    open_ = false;
    return selected_;
}
} // namespace drezz::radio
