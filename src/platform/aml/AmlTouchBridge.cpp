#include "AmlTouchBridge.h"

#include "../../core/RadioWheelInputController.h"

#include <aml-psdk/game_sa/utils/ScreenUtils.h>

namespace drezz::radio::aml {
namespace {

RadioWheelInputController& Controller() {
    static RadioWheelInputController controller;
    return controller;
}

} // namespace

void DispatchTouch(TouchAction action, std::int32_t pointerId, int pixelX, int pixelY) {
    const int width = ScreenUtils::GetWidth();
    const int height = ScreenUtils::GetHeight();
    if (width <= 0 || height <= 0) return;

    const float x = static_cast<float>(pixelX) / static_cast<float>(width);
    const float y = static_cast<float>(pixelY) / static_cast<float>(height);
    auto& controller = Controller();

    switch (action) {
        case TouchAction::Down:
            controller.PointerDown(pointerId, x, y);
            break;
        case TouchAction::Move:
            controller.PointerMove(pointerId, x, y);
            if (controller.Wheel().IsOpen()) {
                controller.UpdateWheelDirection((x - 0.5f) * 2.0f, (y - 0.5f) * 2.0f);
            }
            break;
        case TouchAction::Up:
            if (controller.Wheel().IsOpen()) {
                controller.UpdateWheelDirection((x - 0.5f) * 2.0f, (y - 0.5f) * 2.0f);
            }
            controller.PointerUp(pointerId, x, y);
            break;
        case TouchAction::Cancel:
            controller.PointerCancel(pointerId);
            break;
    }
}

} // namespace drezz::radio::aml
