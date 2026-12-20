#include "RadioWheelAmlAdapter.h"

#include "../../core/RadioWheelInputController.h"

#include <mod/amlmod.h>
#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/engine/RsGlobal.h>
#include <aml-psdk/game_sa/engine/Sprite2d.h>
#include <aml-psdk/game_sa/utils/ThreadSyncer.h>

#ifndef DREZZ_RADIO_BUTTON_TEXTURE
#define DREZZ_RADIO_BUTTON_TEXTURE "DrezzRadioWheel/radio_button.png"
#endif

namespace drezz::radio::aml {
namespace {

constexpr int kActionDown = 0;
constexpr int kActionUp = 1;
constexpr int kActionMove = 2;
constexpr int kActionCancel = 3;

RadioWheelInputController g_controller;
CSprite2d g_buttonSprite;
bool g_textureAttempted = false;

void EnsureButtonTexture() {
    if (g_textureAttempted) return;
    g_textureAttempted = true;
    g_buttonSprite.SetTexture(DREZZ_RADIO_BUTTON_TEXTURE);
}

float NormalizeX(int x) {
    const int width = RsGlobal.maximumWidth;
    return width > 0 ? static_cast<float>(x) / static_cast<float>(width) : 0.0f;
}

float NormalizeY(int y) {
    const int height = RsGlobal.maximumHeight;
    return height > 0 ? static_cast<float>(y) / static_cast<float>(height) : 0.0f;
}

void HandleTouch(int actionType, int pointerId, int x, int y) {
    const float nx = NormalizeX(x);
    const float ny = NormalizeY(y);

    switch (actionType) {
        case kActionDown:
            g_controller.PointerDown(pointerId, nx, ny);
            break;
        case kActionMove:
            g_controller.PointerMove(pointerId, nx, ny);
            break;
        case kActionUp:
            g_controller.PointerUp(pointerId, nx, ny);
            break;
        case kActionCancel:
            g_controller.PointerCancel(pointerId);
            break;
        default:
            break;
    }
}

void DrawLauncherButton() {
    const auto& config = g_controller.Button().GetConfig();
    if (!config.enabled || !config.visible) return;

    EnsureButtonTexture();
    if (!g_buttonSprite.m_pTexture) return;

    const float screenW = static_cast<float>(RsGlobal.maximumWidth);
    const float screenH = static_cast<float>(RsGlobal.maximumHeight);
    if (screenW <= 0.0f || screenH <= 0.0f) return;

    const auto& bounds = config.bounds;
    const float x = bounds.left * screenW;
    const float y = bounds.top * screenH;
    const float width = (bounds.right - bounds.left) * screenW;
    const float height = (bounds.bottom - bounds.top) * screenH;

    const CRGBA tint = g_controller.Button().IsPressed()
        ? CRGBA(210, 210, 210, 255)
        : CRGBA(255, 255, 255, 255);

    g_buttonSprite.Draw(x, y, width, height, tint);
}

} // namespace

void RegisterRadioWheelAmlAdapter() {
    Events::touchScreenEvent += [](int actionType, int trackNum, int x, int y) {
        // AML touch callbacks may arrive outside the game thread. All core state
        // mutation is serialized onto the main thread before draw callbacks read it.
        ThreadSyncer::PushToMain([=]() {
            HandleTouch(actionType, trackNum, x, y);
        });
    };

    Events::drawHudEvent += []() {
        DrawLauncherButton();
    };

    Events::shutdownRwEvent += []() {
        g_buttonSprite.Delete();
        g_textureAttempted = false;
    };
}

} // namespace drezz::radio::aml

ON_MOD_LOAD() {
    drezz::radio::aml::RegisterRadioWheelAmlAdapter();
}
