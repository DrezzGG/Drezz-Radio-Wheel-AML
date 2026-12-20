#include "RadioWheelAmlAdapter.h"

#include "../../core/RadioWheelInputController.h"
#include "../../core/RadioWheelConfig.h"

#include <cmath>
#include <fstream>
#include <string>

#include <mod/amlmod.h>

extern IAML* aml;
#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/audio/AudioEngine.h>
#include <aml-psdk/game_sa/enum/Audio.h>
#include <aml-psdk/game_sa/engine/RsGlobal.h>
#include <aml-psdk/game_sa/engine/Sprite2d.h>
#include <aml-psdk/game_sa/utils/ThreadSyncer.h>

namespace drezz::radio::aml {
namespace {

// GTA SA touch enum (e_touch): NONE=0, UP=1, DOWN=2, HOLD=3.
constexpr int kActionUp = 1;
constexpr int kActionDown = 2;
constexpr int kActionHold = 3;
constexpr float kWheelDiameterScale = 0.78f;
constexpr float kSelectionRadiusScale = 0.39f;
constexpr float kSelectionMarkerScale = 0.095f;

RadioWheelInputController g_controller;
RadioWheelRuntimeConfig g_config;
float g_wheelScale = 1.0f;
CSprite2d g_buttonSprite;
CSprite2d g_wheelSprite;
bool g_buttonTextureAttempted = false;
bool g_wheelTextureAttempted = false;

void LoadRuntimeConfig() {
    g_config = RadioWheelRuntimeConfig{};
    if (::aml) {
        const char* dataPath = ::aml->GetAndroidDataPath();
        if (dataPath && *dataPath) {
            std::string path(dataPath);
            if (path.back() != '/') path += '/';
            path += "DrezzRadioWheel/RadioWheel.ini";
            std::ifstream file(path);
            if (file.good()) g_config = RadioWheelRuntimeConfig::Load(file);
        }
    }
    g_controller = RadioWheelInputController(g_config.stationSlots, g_config.MakeButtonConfig());
    g_wheelScale = g_config.wheelScale;
}

std::string BuildTexturePath(const char* filename) {
    if (!::aml || !filename || !*filename) return {};

    const char* dataPath = ::aml->GetAndroidDataPath();
    if (!dataPath || !*dataPath) return {};

    std::string path(dataPath);
    if (path.back() != '/') path += '/';
    path += "DrezzRadioWheel/assets/";
    path += filename;
    return path;
}

void EnsureButtonTexture() {
    if (g_buttonTextureAttempted) return;
    const std::string path = BuildTexturePath("radio_button.png");
    if (path.empty()) return;
    g_buttonTextureAttempted = true;
    g_buttonSprite.SetTexture(path.c_str());
}

void EnsureWheelTexture() {
    if (g_wheelTextureAttempted) return;
    const std::string path = BuildTexturePath("radio_wheel_base.png");
    if (path.empty()) return;
    g_wheelTextureAttempted = true;
    g_wheelSprite.SetTexture(path.c_str());
}

float NormalizeX(int x) {
    const int width = RsGlobal.maximumWidth;
    return width > 0 ? static_cast<float>(x) / static_cast<float>(width) : 0.0f;
}

float NormalizeY(int y) {
    const int height = RsGlobal.maximumHeight;
    return height > 0 ? static_cast<float>(y) / static_cast<float>(height) : 0.0f;
}

void UpdateSelectionFromTouch(float nx, float ny) {
    if (!g_controller.Wheel().IsOpen()) return;

    const float screenW = static_cast<float>(RsGlobal.maximumWidth);
    const float screenH = static_cast<float>(RsGlobal.maximumHeight);
    const float minDimension = screenW < screenH ? screenW : screenH;
    if (minDimension <= 0.0f) return;

    // Convert to a circular, aspect-corrected vector around screen center.
    const float x = (nx - 0.5f) * screenW / (minDimension * 0.5f);
    const float y = (ny - 0.5f) * screenH / (minDimension * 0.5f);
    g_controller.UpdateWheelDirection(x, y, g_config.touchDeadZone);
}

void HandleTouch(int actionType, int pointerId, int x, int y) {
    const float nx = NormalizeX(x);
    const float ny = NormalizeY(y);

    switch (actionType) {
        case kActionDown:
            g_controller.PointerDown(pointerId, nx, ny);
            break;
        case kActionHold:
            UpdateSelectionFromTouch(nx, ny);
            g_controller.PointerMove(pointerId, nx, ny);
            break;
        case kActionUp: {
            UpdateSelectionFromTouch(nx, ny);
            const auto result = g_controller.PointerUp(pointerId, nx, ny);
            if (result.confirmedSlot >= 0 &&
                result.confirmedSlot < (RS_MP3 - RS_CLASSIC_HIP_HOP + 1)) {
                // Wheel sectors 0..11 map to selectable radio IDs 1..12.
                const auto stationId = static_cast<i8>(
                    RS_CLASSIC_HIP_HOP + result.confirmedSlot);
                AudioEngine.RetuneRadio(stationId);
            }
            break;
        }
        default:
            break;
    }
}

void DrawRadioWheel() {
    if (!g_controller.Wheel().IsOpen()) return;

    const float screenW = static_cast<float>(RsGlobal.maximumWidth);
    const float screenH = static_cast<float>(RsGlobal.maximumHeight);
    const float minDimension = screenW < screenH ? screenW : screenH;
    if (minDimension <= 0.0f) return;

    EnsureWheelTexture();
    if (g_wheelSprite.m_pTexture) {
        const float diameter = minDimension * kWheelDiameterScale * g_wheelScale;
        g_wheelSprite.Draw(
            (screenW - diameter) * 0.5f,
            (screenH - diameter) * 0.5f,
            diameter,
            diameter,
            CRGBA(255, 255, 255, 235));
    }

    // Reuse the project's own button artwork as a lightweight selection marker.
    EnsureButtonTexture();
    if (!g_buttonSprite.m_pTexture) return;

    constexpr float kTwoPi = 6.28318530717958647692f;
    const int slotCount = g_controller.Wheel().SlotCount();
    const int selected = g_controller.Wheel().SelectedSlot();
    if (slotCount <= 0 || selected < 0) return;

    const float angle = kTwoPi * static_cast<float>(selected) /
        static_cast<float>(slotCount);
    const float centerX = screenW * 0.5f;
    const float centerY = screenH * 0.5f;
    const float markerCenterX = centerX + std::sin(angle) *
        minDimension * kSelectionRadiusScale;
    const float markerCenterY = centerY - std::cos(angle) *
        minDimension * kSelectionRadiusScale;
    const float markerSize = minDimension * kSelectionMarkerScale;

    g_buttonSprite.Draw(
        markerCenterX - markerSize * 0.5f,
        markerCenterY - markerSize * 0.5f,
        markerSize,
        markerSize,
        CRGBA(255, 255, 255, 255));
}

void DrawLauncherButton() {
    if (g_controller.Wheel().IsOpen()) return;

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
    LoadRuntimeConfig();
    Events::touchScreenEvent += [](int actionType, int trackNum, int x, int y) {
        // Serialize touch-state changes onto the game thread before HUD rendering.
        ThreadSyncer::PushToMain([=]() {
            HandleTouch(actionType, trackNum, x, y);
        });
    };

    Events::drawHudEvent += []() {
        DrawRadioWheel();
        DrawLauncherButton();
    };

    Events::shutdownRwEvent += []() {
        g_buttonSprite.Delete();
        g_wheelSprite.Delete();
        g_buttonTextureAttempted = false;
        g_wheelTextureAttempted = false;
    };
}

} // namespace drezz::radio::aml

