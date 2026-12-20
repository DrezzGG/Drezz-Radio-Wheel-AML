#include "RadioWheelAmlAdapter.h"

#include "../../core/RadioWheelInputController.h"
#include "../../core/RadioWheelConfig.h"

#include <array>
#include <cmath>
#include <fstream>
#include <string>
#include <sys/stat.h>
#include <android/log.h>
#include <jni.h>
#include <algorithm>
#include <atomic>


#include <mod/amlmod.h>

extern IAML* aml;
extern JNIEnv* GetCurrentJNI() __attribute__((weak));

JNIEnv* GetAmlJNI() {
    return GetCurrentJNI ? GetCurrentJNI() : nullptr;
}
#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/audio/AudioEngine.h>
#include <aml-psdk/game_sa/enum/Audio.h>
#include <aml-psdk/game_sa/engine/RsGlobal.h>
#include <aml-psdk/game_sa/engine/Sprite2d.h>
#include <aml-psdk/game_sa/utils/ThreadSyncer.h>

namespace drezz::radio::aml {
namespace {

constexpr const char* kLogTag = "DrezzRadioWheel";
#define RW_LOGI(...) __android_log_print(ANDROID_LOG_INFO, kLogTag, __VA_ARGS__)
#define RW_LOGW(...) __android_log_print(ANDROID_LOG_WARN, kLogTag, __VA_ARGS__)

constexpr int kActionUp = 1;
constexpr int kActionDown = 2;
constexpr int kActionHold = 3;
constexpr float kBaseResolutionWidth = 640.0f;
constexpr float kBaseResolutionHeight = 448.0f;

RadioWheelInputController g_controller;
RadioWheelRuntimeConfig g_config;
CSprite2d g_buttonSprite;
CSprite2d g_wheelSprite;
std::array<CSprite2d, RadioWheelRuntimeConfig::kStationCount> g_stationSprites;
std::array<bool, RadioWheelRuntimeConfig::kStationCount> g_stationTextureAttempted{};
bool g_buttonTextureAttempted = false;
bool g_wheelTextureAttempted = false;
jobject g_soundPlayer = nullptr;
std::atomic<bool> g_gameplayReady{false};

std::string BuildTexturePath(const char* relativePath) {
    if (!::aml || !relativePath || !*relativePath) return {};
    const char* dataPath = ::aml->GetAndroidDataPath();
    if (!dataPath || !*dataPath) return {};
    std::string path(dataPath);
    if (path.back() != '/') path += '/';
    path += "Drezz/RadioWheel/";
    path += relativePath;
    return path;
}

bool AudioAssetExists(const char* filename) {
    const std::string path = BuildTexturePath(filename);
    struct stat info {};
    return !path.empty() && stat(path.c_str(), &info) == 0 && S_ISREG(info.st_mode);
}

void LogAudioAssetStatus() {
    const char* files[] = {"audio/open.mp3", "audio/close.mp3", "audio/select.mp3"};
    for (const char* file : files) {
        if (AudioAssetExists(file)) RW_LOGI("AUDIO_ASSET_READY: %s", file);
        else RW_LOGW("AUDIO_ASSET_MISSING: %s", file);
    }
}

void ReleaseSoundPlayer(JNIEnv* env) {
    if (!env || !g_soundPlayer) return;
    jclass playerClass = env->GetObjectClass(g_soundPlayer);
    if (playerClass) {
        jmethodID stop = env->GetMethodID(playerClass, "stop", "()V");
        jmethodID release = env->GetMethodID(playerClass, "release", "()V");
        if (stop) env->CallVoidMethod(g_soundPlayer, stop);
        if (env->ExceptionCheck()) env->ExceptionClear();
        if (release) env->CallVoidMethod(g_soundPlayer, release);
        if (env->ExceptionCheck()) env->ExceptionClear();
        env->DeleteLocalRef(playerClass);
    }
    env->DeleteGlobalRef(g_soundPlayer);
    g_soundPlayer = nullptr;
}

void PlayUiSound(const char* filename) {
    if (!g_config.enableSounds) {
        RW_LOGI("AUDIO_SKIPPED: sounds disabled in config");
        return;
    }
    const std::string path = BuildTexturePath(filename);
    if (path.empty() || !AudioAssetExists(filename)) {
        RW_LOGW("AUDIO_PLAY_FAILED: asset unavailable: %s", filename);
        return;
    }

    JNIEnv* env = GetAmlJNI();
    if (!env) {
        RW_LOGW("AUDIO_PLAY_FAILED: JNI environment unavailable");
        return;
    }

    ReleaseSoundPlayer(env);
    jclass playerClass = env->FindClass("android/media/MediaPlayer");
    if (!playerClass) {
        if (env->ExceptionCheck()) env->ExceptionClear();
        RW_LOGW("AUDIO_PLAY_FAILED: MediaPlayer class unavailable");
        return;
    }

    jmethodID constructor = env->GetMethodID(playerClass, "<init>", "()V");
    jmethodID setDataSource = env->GetMethodID(
        playerClass, "setDataSource", "(Ljava/lang/String;)V");
    jmethodID prepare = env->GetMethodID(playerClass, "prepare", "()V");
    jmethodID setVolume = env->GetMethodID(playerClass, "setVolume", "(FF)V");
    jmethodID start = env->GetMethodID(playerClass, "start", "()V");
    jmethodID release = env->GetMethodID(playerClass, "release", "()V");
    if (!constructor || !setDataSource || !prepare || !setVolume || !start || !release) {
        if (env->ExceptionCheck()) env->ExceptionClear();
        env->DeleteLocalRef(playerClass);
        RW_LOGW("AUDIO_PLAY_FAILED: MediaPlayer methods unavailable");
        return;
    }

    jobject player = env->NewObject(playerClass, constructor);
    if (!player || env->ExceptionCheck()) {
        if (env->ExceptionCheck()) env->ExceptionClear();
        env->DeleteLocalRef(playerClass);
        RW_LOGW("AUDIO_PLAY_FAILED: MediaPlayer creation failed");
        return;
    }

    jstring sourcePath = env->NewStringUTF(path.c_str());
    if (sourcePath) env->CallVoidMethod(player, setDataSource, sourcePath);
    if (sourcePath) env->DeleteLocalRef(sourcePath);
    if (!env->ExceptionCheck()) env->CallVoidMethod(player, prepare);
    const float volume = std::clamp(g_config.soundVolume, 0.0f, 1.0f);
    if (!env->ExceptionCheck()) env->CallVoidMethod(player, setVolume, volume, volume);
    if (!env->ExceptionCheck()) env->CallVoidMethod(player, start);

    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        env->CallVoidMethod(player, release);
        if (env->ExceptionCheck()) env->ExceptionClear();
        env->DeleteLocalRef(player);
        env->DeleteLocalRef(playerClass);
        RW_LOGW("AUDIO_PLAY_FAILED: MediaPlayer could not play %s", filename);
        return;
    }

    g_soundPlayer = env->NewGlobalRef(player);
    if (!g_soundPlayer) {
        env->CallVoidMethod(player, release);
        if (env->ExceptionCheck()) env->ExceptionClear();
    }
    env->DeleteLocalRef(player);
    env->DeleteLocalRef(playerClass);
    if (g_soundPlayer) RW_LOGI("AUDIO_PLAY_START: %s", filename);
    else RW_LOGW("AUDIO_PLAY_FAILED: could not retain player for %s", filename);
}

void LoadRuntimeConfig() {
    g_config = RadioWheelRuntimeConfig{};
    if (::aml) {
        const char* dataPath = ::aml->GetAndroidDataPath();
        if (dataPath && *dataPath) {
            std::string root(dataPath);
            if (root.back() != '/') root += '/';

            // User-editable config requested for the AML configs/net folder.
            const std::string configsDir = root + "configs";
            const std::string netDir = configsDir + "/net";
            const std::string configPath =
                netDir + "/net.void.drezzradiowheel.ini";
            ::mkdir(configsDir.c_str(), 0755);
            ::mkdir(netDir.c_str(), 0755);

            std::ifstream configFile(configPath);
            if (!configFile.good()) {
                std::ofstream defaults(configPath);
                if (defaults.good()) {
                    defaults
                        << "; Drezz Radio Wheel AML configuration\n"
                        << "; Edit values, then restart GTA San Andreas.\n\n"
                        << "[configs]\n"
                        << "ShowRadioWheelButton = 1\n"
                        << "RadioWheelButtonX = 0.93\n"
                        << "RadioWheelButtonY = 0.56\n"
                        << "RadioWheelButtonWidth = 0.10\n"
                        << "RadioWheelButtonHeight = 0.18\n"
                        << "RadioWheelButtonHitboxPadding = 0.0\n"
                        << "EnableSounds = 0\n"
                        << "SoundVolume = 1.0\n"
                        << "CenterX = 320\n"
                        << "CenterY = 224\n"
                        << "WheelRadius = 145\n"
                        << "IconSize = 36\n\n"
                        << "[slots]\n"
                        << "PLAYBACK_slot = 0\n"
                        << "KROSE_slot = 1\n"
                        << "KDST_slot = 2\n"
                        << "BOUNCE_slot = 3\n"
                        << "SFUR_slot = 4\n"
                        << "RLS_slot = 5\n"
                        << "RADIOX_slot = 7\n"
                        << "CSR_slot = 8\n"
                        << "KJAH_slot = 9\n"
                        << "MASTER_slot = 10\n"
                        << "WCTR_slot = 11\n"
                        << "OFF_slot = 6\n"
                        << "TPLAYER_slot = 5\n";
                    RW_LOGI("CONFIG_CREATED: %s", configPath.c_str());
                } else {
                    RW_LOGW("CONFIG_CREATE_FAILED: %s", configPath.c_str());
                }
                configFile.close();
                configFile.open(configPath);
            }

            // Keep custom station names in the existing asset directory.
            const std::string namesPath =
                root + "Drezz/RadioWheel/RadioNames.ini";
            std::ifstream namesFile(namesPath);
            if (configFile.good()) {
                g_config = RadioWheelRuntimeConfig::Load(
                    configFile, namesFile.good() ? &namesFile : nullptr);
                RW_LOGI("CONFIG_PATH: %s", configPath.c_str());
            } else {
                RW_LOGW("CONFIG_OPEN_FAILED: %s", configPath.c_str());
            }
        }
    }
    g_controller = RadioWheelInputController(
        g_config.stationSlots, g_config.MakeButtonConfig());
}

const char* TextureForRadioId(int radioId) {
    switch (radioId) {
        case 1: return "Texture/radio_PLAYBACK.png";
        case 2: return "Texture/radio_KROSE.png";
        case 3: return "Texture/radio_KDST.png";
        case 4: return "Texture/radio_BOUNCE.png";
        case 5: return "Texture/radio_SFUR.png";
        case 6: return "Texture/radio_RLS.png";
        case 7: return "Texture/radio_RADIOX.png";
        case 8: return "Texture/radio_CSR.png";
        case 9: return "Texture/radio_KJAH.png";
        case 10: return "Texture/radio_MASTER.png";
        case 11: return "Texture/radio_WCTR.png";
        case 12: return "Texture/radio_TPLAYER.png";
        case 13: return "Texture/radio_OFF.png";
        default: return nullptr;
    }
}

void EnsureButtonTexture() {
    if (g_buttonTextureAttempted) return;
    const std::string path = BuildTexturePath("Texture/Button_RW.png");
    if (path.empty()) return;

    // Do not ask RenderWare to decode a missing file. Keep retrying on later
    // HUD frames so an asset copied after first launch can still be detected.
    struct stat info {};
    if (stat(path.c_str(), &info) != 0 || !S_ISREG(info.st_mode)) {
        return;
    }

    g_buttonTextureAttempted = true;
    g_buttonSprite.SetTexture(const_cast<char*>(path.c_str()));
    if (g_buttonSprite.m_pTexture) {
        RW_LOGI("BUTTON_TEXTURE_READY: %s", path.c_str());
    } else {
        RW_LOGW("BUTTON_TEXTURE_LOAD_FAILED: %s", path.c_str());
    }
}

void EnsureWheelTexture() {
    if (g_wheelTextureAttempted) return;
    const std::string path = BuildTexturePath("Texture/circle.png");
    if (path.empty()) return;
    g_wheelTextureAttempted = true;
    g_wheelSprite.SetTexture(path.c_str());
}

void EnsureStationTexture(int slot) {
    if (slot < 0 || slot >= g_config.stationSlots) return;
    const auto index = static_cast<std::size_t>(slot);
    if (g_stationTextureAttempted[index]) return;
    const char* texture = TextureForRadioId(g_config.RadioIdForSlot(slot));
    if (!texture) return;
    const std::string path = BuildTexturePath(texture);
    if (path.empty()) return;
    g_stationTextureAttempted[index] = true;
    g_stationSprites[index].SetTexture(path.c_str());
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

    const float centerX = (static_cast<float>(g_config.centerX) /
        kBaseResolutionWidth) * screenW;
    const float centerY = (static_cast<float>(g_config.centerY) /
        kBaseResolutionHeight) * screenH;
    const float x = (nx * screenW - centerX) / (minDimension * 0.5f);
    const float y = (ny * screenH - centerY) / (minDimension * 0.5f);
    g_controller.UpdateWheelDirection(x, y, g_config.touchDeadZone);
}

void HandleTouch(int actionType, int pointerId, int x, int y) {
    if (!g_gameplayReady.load(std::memory_order_acquire)) return;
    const float nx = NormalizeX(x);
    const float ny = NormalizeY(y);
    switch (actionType) {
        case kActionDown: {
            const auto& bounds = g_controller.Button().GetConfig().bounds;
            const auto result = g_controller.PointerDown(pointerId, nx, ny);
            if (result.action == ButtonAction::OpenWheel) {
                RW_LOGI("BUTTON_OPEN: pointer=%d x=%.3f y=%.3f",
                    pointerId, nx, ny);
                PlayUiSound("audio/open.mp3");
            } else {
                RW_LOGI(
                    "BUTTON_MISS: pointer=%d x=%.3f y=%.3f bounds=%.3f,%.3f,%.3f,%.3f enabled=%d visible=%d",
                    pointerId, nx, ny,
                    bounds.left, bounds.top, bounds.right, bounds.bottom,
                    g_controller.Button().GetConfig().enabled ? 1 : 0,
                    g_controller.Button().GetConfig().visible ? 1 : 0);
            }
            break;
        }
        case kActionHold:
            UpdateSelectionFromTouch(nx, ny);
            g_controller.PointerMove(pointerId, nx, ny);
            break;
        case kActionUp: {
            UpdateSelectionFromTouch(nx, ny);
            const auto result = g_controller.PointerUp(pointerId, nx, ny);
            if (result.confirmedSlot >= 0 &&
                result.confirmedSlot < g_config.stationSlots) {
                const int radioId = g_config.RadioIdForSlot(result.confirmedSlot);
                RW_LOGI("RADIO_SELECTED: slot=%d radio=%d",
                    result.confirmedSlot, radioId);
                PlayUiSound("audio/select.mp3");
                if (radioId >= RS_CLASSIC_HIP_HOP && radioId <= RS_OFF)
                    AudioEngine.RetuneRadio(static_cast<i8>(radioId));
            } else if (result.action == ButtonAction::CancelSelection) {
                RW_LOGI("WHEEL_CLOSED: selection_cancelled");
                PlayUiSound("audio/close.mp3");
            }
            break;
        }
        default:
            break;
    }
}

void DrawRadioWheel() {
    if (!g_gameplayReady.load(std::memory_order_acquire)) return;
    if (!g_controller.Wheel().IsOpen()) return;
    const float screenW = static_cast<float>(RsGlobal.maximumWidth);
    const float screenH = static_cast<float>(RsGlobal.maximumHeight);
    const float minDimension = screenW < screenH ? screenW : screenH;
    if (minDimension <= 0.0f) return;

    const float centerX = (static_cast<float>(g_config.centerX) /
        kBaseResolutionWidth) * screenW;
    const float centerY = (static_cast<float>(g_config.centerY) /
        kBaseResolutionHeight) * screenH;
    const float radius = (g_config.wheelRadius / kBaseResolutionHeight) *
        minDimension * g_config.wheelScale;
    const float diameter = radius * 2.0f;

    EnsureWheelTexture();
    if (g_wheelSprite.m_pTexture) {
        g_wheelSprite.Draw(centerX - radius, centerY - radius,
            diameter, diameter, CRGBA(255, 255, 255, 235));
    }

    constexpr float kTwoPi = 6.28318530717958647692f;
    const int slotCount = g_controller.Wheel().SlotCount();
    const int selected = g_controller.Wheel().SelectedSlot();
    if (slotCount <= 0) return;

    const float iconSize = (g_config.iconSize / kBaseResolutionHeight) *
        minDimension;
    for (int slot = 0; slot < slotCount; ++slot) {
        EnsureStationTexture(slot);
        auto& sprite = g_stationSprites[static_cast<std::size_t>(slot)];
        if (!sprite.m_pTexture) continue;

        const float angle = kTwoPi * static_cast<float>(slot) /
            static_cast<float>(slotCount);
        const float iconCenterX = centerX + std::sin(angle) * radius * 0.68f;
        const float iconCenterY = centerY - std::cos(angle) * radius * 0.68f;
        const float size = slot == selected ? iconSize * 1.16f : iconSize;
        const CRGBA tint = slot == selected
            ? CRGBA(255, 255, 255, 255)
            : CRGBA(220, 220, 220, 230);
        sprite.Draw(iconCenterX - size * 0.5f,
            iconCenterY - size * 0.5f, size, size, tint);
    }
}

void DrawLauncherButton() {
    if (!g_gameplayReady.load(std::memory_order_acquire)) return;
    if (g_controller.Wheel().IsOpen()) return;
    const auto& config = g_controller.Button().GetConfig();
    if (!config.enabled || !config.visible) return;

    const float screenW = static_cast<float>(RsGlobal.maximumWidth);
    const float screenH = static_cast<float>(RsGlobal.maximumHeight);
    if (screenW <= 0.0f || screenH <= 0.0f) return;

    const auto& bounds = config.bounds;
    const float x = bounds.left * screenW;
    const float y = bounds.top * screenH;
    const float width = (bounds.right - bounds.left) * screenW;
    const float height = (bounds.bottom - bounds.top) * screenH;
    if (width <= 0.0f || height <= 0.0f) return;

    const bool pressed = g_controller.Button().IsPressed();

    // Always draw a native RenderWare button surface first. This makes the
    // launcher visible and testable even when the optional PNG is absent or
    // cannot be decoded on a particular device/GPU.
    const CRect buttonRect(x, y + height, x + width, y);
    const CRGBA border = pressed
        ? CRGBA(255, 255, 255, 235)
        : CRGBA(35, 35, 35, 225);
    const CRGBA fill = pressed
        ? CRGBA(70, 150, 220, 235)
        : CRGBA(18, 24, 32, 205);
    CSprite2d::DrawRect(buttonRect, border);
    const float insetX = std::max(1.0f, width * 0.07f);
    const float insetY = std::max(1.0f, height * 0.04f);
    const CRect innerRect(
        x + insetX, y + height - insetY,
        x + width - insetX, y + insetY);
    CSprite2d::DrawRect(innerRect, fill);

    // Prefer the user's original artwork whenever it is available.
    EnsureButtonTexture();
    if (g_buttonSprite.m_pTexture) {
        const CRGBA tint = pressed
            ? CRGBA(210, 225, 245, 255)
            : CRGBA(255, 255, 255, 255);
        g_buttonSprite.Draw(x, y, width, height, tint);
    }
}

} // namespace

void RegisterRadioWheelAmlAdapter() {
    LoadRuntimeConfig();
    LogAudioAssetStatus();
    RW_LOGI("CONFIG_LOADED: launcher=%s sounds=%s volume=%.2f",
        g_config.showLauncherButton ? "enabled" : "disabled",
        g_config.enableSounds ? "enabled" : "disabled", g_config.soundVolume);
    // Keep the overlay completely inactive in the front-end and loading menus.
    // Stage 3 is reached only after the game world has been initialized.
    Events::initGameStage3Event += []() {
        // Rebuild input state for every fresh world. This prevents a stale
        // pointer capture or an open wheel from surviving a reload/restart.
        g_controller = RadioWheelInputController(
            g_config.stationSlots, g_config.MakeButtonConfig());
        g_gameplayReady.store(true, std::memory_order_release);
        const auto& button = g_controller.Button().GetConfig();
        RW_LOGI(
            "GAMEPLAY_READY: launcher=%d hitbox=%.3f,%.3f,%.3f,%.3f stations=%d",
            button.enabled && button.visible ? 1 : 0,
            button.bounds.left, button.bounds.top,
            button.bounds.right, button.bounds.bottom,
            g_config.stationSlots);
    };
    Events::shutdownGameEvent.before += []() {
        // Close the input gate before touching controller state. Queued touch
        // callbacks will then be ignored while the front-end is active.
        g_gameplayReady.store(false, std::memory_order_release);
        g_controller = RadioWheelInputController(
            g_config.stationSlots, g_config.MakeButtonConfig());
        RW_LOGI("GAMEPLAY_STOPPED: input gate closed; controller reset");
    };
    Events::restartGameEvent += []() {
        g_gameplayReady.store(false, std::memory_order_release);
        g_controller = RadioWheelInputController(
            g_config.stationSlots, g_config.MakeButtonConfig());
        RW_LOGI("GAMEPLAY_RESTARTING: input gate closed; controller reset");
    };
    Events::touchScreenEvent += [](int actionType, int trackNum, int x, int y) {
        if (!g_gameplayReady.load(std::memory_order_acquire)) return;
        ThreadSyncer::PushToMain([=]() {
            HandleTouch(actionType, trackNum, x, y);
        });
    };
    Events::drawHudEvent += []() {
        // Never infer gameplay readiness from a HUD callback: the callback
        // may also run during frontend/loading transitions on some builds.
        // Rendering is enabled only after initGameStage3Event confirms that
        // the game world is initialized.
        if (!g_gameplayReady.load(std::memory_order_acquire)) return;
        DrawRadioWheel();
        DrawLauncherButton();
    };
    Events::shutdownRwEvent += []() {
        if (JNIEnv* env = GetAmlJNI()) ReleaseSoundPlayer(env);
        g_buttonSprite.Delete();
        g_wheelSprite.Delete();
        for (auto& sprite : g_stationSprites) sprite.Delete();
        g_buttonTextureAttempted = false;
        g_wheelTextureAttempted = false;
        g_stationTextureAttempted.fill(false);
    };
}

} // namespace drezz::radio::aml
