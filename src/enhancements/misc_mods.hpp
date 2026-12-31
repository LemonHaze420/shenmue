#pragma once
#include "shenmue.h"
#define SHENMUE_MODS_ENABLED (!SHENMUE_TARGET_ORIGINAL && SHENMUE_IS_PC && (SHENMUE_IS_S1 || SHENMUE_IS_S2))
#if SHENMUE_MODS_ENABLED
#include <array>
#include <cstdint>
#include <span>
#include "common/math.hpp"

struct cJSON;
struct nk_context;
namespace Json { class Value; }
namespace shenmue::mods {
enum class Id : std::uint8_t {
    FrameRate,
    WidescreenSky,
    PerspectiveSky,
    EnemyGauge,
    Cassettes,
    Crouch,
    DrawDistance,
    Widescreen,
    FirstPerson,
    PhotoMode,
    HideHud,
    FreezeTime,
    TimeSpeed,
    NoBedtime,
    DisableWeather,
    RainDensity,
    RainOpacity,
    CloudLevel,
    RainLevel,
    SnowLevel,
    SkipSplash,
    SkipCutscenes,
    QteSuccess,
    InfiniteStamina,
    FullShadows,
    SunLatitude,
    CrateArrows,
    CameraDistance,
    MapSeams,
    WeatherOverride,
    TaiChi,
    DisableEnhancements, HideQtePrompts, ModernControls, CameraMoveSpeed, CameraRotationSpeed, PhotoFov, VmuDisplay, NextGame, LocalBattle, CameraTransitionDistance, AlwaysAllowed70MB, HideClockUi, HideActionSelectorUi, MinimalUi, HideCameraIcon,
#if SHENMUE_IS_S2 && SHENMUE_ENHANCEMENT_S2_SITTING
    Sitting,
#endif
    DreamcastNotebook,
    DreamcastLoading,
    Count
};
enum class Kind : std::uint8_t { Toggle, List, Slider };
enum class Category : std::uint8_t {
#define SHEN_MOD_CATEGORY(id, label) id,
#include "enhancements/misc_mods_categories.def"
#undef SHEN_MOD_CATEGORY
    Count
};
inline constexpr std::array<const char *, static_cast<std::size_t>(Category::Count)> categoryLabels{
#define SHEN_MOD_CATEGORY(id, label) label,
#include "enhancements/misc_mods_categories.def"
#undef SHEN_MOD_CATEGORY
};
struct Option {
    Id id;
    Kind kind;
    Category category;
    const char *key;
    const char *label;
    const char *description;
    float initial;
    float minimum;
    float maximum;
};
std::span<const Option> Options();
const Option &Spec(Id id);
float Get(Id id);
float Configured(Id id);
bool EnhancementsEnabled();
bool ClockHidden();
bool ActionSelectorHidden();
bool CameraIconHidden();
#if SHENMUE_IS_S2 && SHENMUE_ENHANCEMENT_MISC_MODS_QTE
bool QtePromptsHidden();
#endif
#if SHENMUE_ENHANCEMENT_MISC_MODS_MODERN_CONTROLS
std::int32_t MovementCameraYaw(std::int32_t nativeYaw, std::uint32_t area);
void UpdateMovementCameraYaw(std::int32_t nativeYaw, std::int8_t stick, float seconds, std::uint32_t area);
#endif
void FormatSlider(Id id, float value, char *buffer, std::size_t size);
bool Enabled(Id id);
void Set(Id id, float value);
const char *ChoiceLabel(Id id, std::int32_t index);
std::int32_t ChoiceValue(Id id, std::int32_t index);
void Reset();
void Read(const Json::Value &settings);
void Write(Json::Value &settings);
void ReadCJson(const cJSON *settings);
cJSON *WriteCJson();
bool Changed();
void Record();
void Revert();
void Defaults();
#if SHENMUE_MODS_ENABLED && SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA
struct PhotoController {
    float leftX{}, leftY{}, rightX{}, rightY{}, leftTrigger{}, rightTrigger{};
    std::uint32_t buttons{}, pressed{};
};
void SetPhotoController(const PhotoController &input);
const PhotoController &GetPhotoController();
bool PhotoToggleHeld();
struct PhotoView {
    Vector3 position{}, targetPosition{};
    float yaw{}, pitch{}, targetYaw{};
    std::uintptr_t target{};
    char targetName[5]{};
    bool locked{}, follow{}, localStep{}, visible{}, editing{};
};
enum class PhotoAction { Refresh, Next, Previous, Visibility, Restore };
using PhotoTargetCallback = bool (*)(PhotoAction action, PhotoView &view);
void SetPhotoTargetCallback(PhotoTargetCallback callback);
PhotoView &PhotoCamera();
void ClosePhotoMode();
void PhotoTarget(PhotoAction action);
void FocusPhotoTarget();
using CameraKey = bool (*)(std::uint32_t key);
bool AdjustCamera(bool allowed, float seconds, std::uint32_t area, CameraKey key, Vector3 &eye, Vector3 &target);
void ResetCamera();
bool FreeCameraActive();
bool FirstPersonActive();
#endif
}
#endif
