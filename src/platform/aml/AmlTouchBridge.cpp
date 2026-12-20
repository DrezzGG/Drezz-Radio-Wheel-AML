#include "AmlTouchBridge.h"

#include "../../core/RadioWheelInputController.h"

#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/utils/ScreenUtils.h>
#include <aml-psdk/game_sa/utils/ThreadSyncer.h>

namespace drezz::radio::aml {
namespace {

constexpr int kActionDown = 0;
constexpr int kActionUp = 1;
constexpr int kActionMove = 2;
constexpr int kActionCancel = 3;

RadioWheelInputController& Controller() {
    static RadioWheelInputController controller;
    return controller;
}

void DispatchTouch(int actionType, int pointerId, int pixelX, int pixelY) {
    const int width = ScreenUtils::GetWidth();
    const int height = ScreenUtils::GetHeight();
    if (width <= 0 || height <= 0) return;

    const float x = static_cast<float>(pixelX) / static_cast<float>(width);
    const float y = static_cast<float>(pixelY) / static_cast<float>(height);

    auto& controller = Controller();
    switch (actionType) {
        case kActionDown:
            controller.PointerDown(pointerId, x, y);
            break;
        case kActionMove:
            controller.PointerMove(pointerId, x, y);
            if (controller.Wheel().IsOpen()) {
                // The radial selector is centered on screen. The core applies its
                // own dead-zone and sector mapping; screen coordinates stay normalized.
                controller.UpdateWheelDirection((x - 0.5f) * 2.0f, (y - 0.5f) * 2.0f);
            }
            break;
        case kActionUp:
            if (controller.Wheel().IsOpen()) {
                controller.UpdateWheelDirection((x - 0.5f) * 2.0f, (y - 0.5f) * 2.0f);
            }
            controller.PointerUp(pointerId, x, y);
            break;
        case kActionCancel:
            controller.PointerCancel(pointerId);
            break;
        default:
            break;
    }
}

void OnTouchScreenEvent(int actionType, int trackNum, int x, int y) {
    // AML's touch callback may run outside the game thread. Defer all core state
    // changes to the main game thread, matching the PSDK's documented pattern.
    ThreadSyncer::PushToMain([=]() {
        DispatchTouch(actionType, trackNum, x, y);
    });
}

} // namespace

void RegisterTouchBridge() {
    Events::touchScreenEvent += OnTouchScreenEvent;
}

} // namespace drezz::radio::aml
