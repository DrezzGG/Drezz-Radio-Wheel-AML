#pragma once

#include <cstdint>

namespace drezz::radio {

struct NormalizedRect {
    float left;
    float top;
    float right;
    float bottom;

    bool Contains(float x, float y) const noexcept;
};

struct RadioWheelButtonConfig {
    bool enabled = true;
    bool visible = true;
    bool holdToOpen = true;
    NormalizedRect bounds{0.88f, 0.47f, 0.98f, 0.65f};
};

enum class ButtonAction : std::uint8_t {
    None,
    OpenWheel,
    ConfirmSelection,
    CancelSelection
};

class RadioWheelButton {
public:
    explicit RadioWheelButton(RadioWheelButtonConfig config = {}) noexcept;

    void SetConfig(const RadioWheelButtonConfig& config) noexcept;
    const RadioWheelButtonConfig& GetConfig() const noexcept { return config_; }

    ButtonAction PointerDown(std::int32_t pointerId, float x, float y) noexcept;
    ButtonAction PointerMove(std::int32_t pointerId, float x, float y) noexcept;
    ButtonAction PointerUp(std::int32_t pointerId, float x, float y) noexcept;
    ButtonAction PointerCancel(std::int32_t pointerId) noexcept;

    bool IsPressed() const noexcept { return pressed_; }
    bool HasPointerCapture() const noexcept { return captured_; }
    std::int32_t CapturedPointerId() const noexcept { return pointerId_; }

private:
    RadioWheelButtonConfig config_;
    std::int32_t pointerId_;
    bool captured_;
    bool pressed_;
    bool releaseInside_;
};

} // namespace drezz::radio
