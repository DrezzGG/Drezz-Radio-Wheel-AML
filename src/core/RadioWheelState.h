#pragma once
namespace drezz::radio {
class RadioWheelState {
public:
    static constexpr int kDefaultSlotCount = 12;
    explicit RadioWheelState(int slotCount = kDefaultSlotCount) noexcept;
    void Open() noexcept;
    void Cancel() noexcept;
    void UpdateDirection(float x, float y, float deadZone = 0.25f) noexcept;
    int Confirm() noexcept;
    bool IsOpen() const noexcept { return open_; }
    int SelectedSlot() const noexcept { return selected_; }
    int SlotCount() const noexcept { return slotCount_; }
private:
    int slotCount_;
    int selected_;
    bool open_;
};
} // namespace drezz::radio
