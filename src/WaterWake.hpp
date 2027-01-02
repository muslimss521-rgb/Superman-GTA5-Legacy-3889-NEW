#pragma once

// C++17, ScriptHookV, GTA V Legacy. Use on the script thread only.
// The SDK include directory must provide natives.h with the modern native names.
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#ifdef BW_EMBEDDED_WATER_WAKE
namespace BW::Wake {
#else
#include <Windows.h>
#include "natives.h"
#endif

struct WaterWakeConfig {
    bool  Enabled             = true;
    float MaxHeightAboveWater = 5.0f;    // metres above the current wave
    float MinFlySpeed         = 12.0f;   // horizontal m/s, exclusive
    float MaxScaleSpeed       = 200.0f;  // horizontal m/s
    float BaseWaveRadius      = 1.5f;
    float MaxAddedWaveRadius  = 5.0f;
    float WaveDepth           = 0.26f;   // positive magnitude in metres
    float BasePtfxScale       = 0.35f;
    float MaxAddedPtfxScale   = 1.65f;
    float BowRotOffsetZ       = 0.0f;    // degrees
    float WashRotOffsetZ      = 0.0f;
    bool  SoundEnabled        = true;

    static WaterWakeConfig Load(const char* absolutePath) {
        WaterWakeConfig c;
        if (!absolutePath || !*absolutePath) return c;
        constexpr const char* section = "WaterWakeEffect";

        const auto flag = [&](const char* key, bool fallback) {
            // Accept numeric flags as well as existing true/false profiles.
            char text[16]{};
            GetPrivateProfileStringA(section, key, "", text, sizeof text, absolutePath);
            if (_stricmp(text, "true") == 0) return true;
            if (_stricmp(text, "false") == 0) return false;
            if (text[0] != '0' && text[0] != '1') return fallback;
            if (text[1] && text[1] != ' ' && text[1] != '\t' &&
                text[1] != ';' && text[1] != '#') return fallback;
            return GetPrivateProfileIntA(section, key, fallback ? 1 : 0, absolutePath) != 0;
        };
        const auto number = [&](const char* key, float fallback, float low, float high) {
            char buffer[64]{};
            const DWORD n = GetPrivateProfileStringA(
                section, key, "", buffer, sizeof buffer, absolutePath);
            if (!n || n >= sizeof buffer - 1) return fallback;
            const char* p = buffer;
            const char* end = buffer + n;
            while (p != end && (*p == ' ' || *p == '\t')) ++p;
            char* next = nullptr;
            const float v = static_cast<float>(std::strtod(p, &next));
            if (p == next || !std::isfinite(v)) return fallback;
            p = next;
            while (p != end && (*p == ' ' || *p == '\t')) ++p;
            if (p != end && *p != ';' && *p != '#') return fallback;
            return (v >= low && v <= high) ? v : fallback;
        };

        c.Enabled = flag("Enabled", c.Enabled);
        c.SoundEnabled = flag("SoundEnabled", c.SoundEnabled);
        c.MaxHeightAboveWater = number("MaxHeightAboveWater", c.MaxHeightAboveWater, 0.1f, 100.0f);
        c.MinFlySpeed = number("MinFlySpeed", c.MinFlySpeed, 0.0f, 5000.0f);
        c.MaxScaleSpeed = number("MaxScaleSpeed", c.MaxScaleSpeed, 0.1f, 10000.0f);
        if (c.MaxScaleSpeed <= c.MinFlySpeed) c.MaxScaleSpeed = c.MinFlySpeed + 1.0f;
        c.BaseWaveRadius = number("BaseWaveRadius", c.BaseWaveRadius, 0.05f, 50.0f);
        c.MaxAddedWaveRadius = number("MaxAddedWaveRadius", c.MaxAddedWaveRadius, 0.0f, 100.0f);
        c.WaveDepth = number("WaveDepth", c.WaveDepth, 0.0f, 3.0f);
        c.BasePtfxScale = number("BasePtfxScale", c.BasePtfxScale, 0.01f, 10.0f);
        c.MaxAddedPtfxScale = number("MaxAddedPtfxScale", c.MaxAddedPtfxScale, 0.0f, 20.0f);
        c.BowRotOffsetZ = number("BowRotOffsetZ", c.BowRotOffsetZ, -360.0f, 360.0f);
        c.WashRotOffsetZ = number("WashRotOffsetZ", c.WashRotOffsetZ, -360.0f, 360.0f);
        return c;
    }
};

class WaterWake final {
public:
    // Create as a local in ScriptMain. Pin the absolute path before any reload.
    explicit WaterWake(const char* path = ".\\Superman.ini") {
        if (!path || !*path) return;
        const DWORD n = GetFullPathNameA(path, sizeof path_, path_, nullptr);
        if (!n || n >= sizeof path_) path_[0] = '\0';
        cfg_ = WaterWakeConfig::Load(path_);
    }

    WaterWake(const WaterWake&) = delete;
    WaterWake& operator=(const WaterWake&) = delete;
    ~WaterWake() { Shutdown(); }

    const WaterWakeConfig& Config() const noexcept { return cfg_; }
    float Intensity() const noexcept { return intensity_; }
    bool Active() const noexcept { return owner_ != 0; }
    int EmitterCount() const noexcept { return int(wash_.handle > 0) + int(bow_.handle > 0); }
    bool HasSoundSlot() const noexcept { return soundId_ >= 0; }

    // Call once on a reload key edge, outside OnTick.
    void Reload() {
        cfg_ = WaterWakeConfig::Load(path_);
        if (!cfg_.Enabled) Shutdown();
        else if (!cfg_.SoundEnabled) StopAudio();
    }

    // Always call, including the first frame after flight has ended.
    void OnTick(Ped ped, bool isFlying, bool allowSound = true) {
        if (!cfg_.Enabled || !isFlying || !ped || !ENTITY::DOES_ENTITY_EXIST(ped)) {
            Stop();
            return;
        }

        const auto vel = ENTITY::GET_ENTITY_VELOCITY(ped);
        const float speed = std::sqrt(vel.x * vel.x + vel.y * vel.y);
        if (!std::isfinite(speed) || speed <= cfg_.MinFlySpeed) {
            Stop();
            return;
        }

        const auto pos = ENTITY::GET_ENTITY_COORDS(ped, true);
        float waterZ = 0.0f;
        if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z) ||
            !WATER::GET_WATER_HEIGHT(pos.x, pos.y, pos.z, &waterZ) || !std::isfinite(waterZ)) {
            Stop();
            return;
        }

        const float heightAboveWater = pos.z - waterZ;
        if (heightAboveWater < -0.5f || heightAboveWater > cfg_.MaxHeightAboveWater) {
            Stop();
            return;
        }

        if (owner_ && owner_ != ped) Stop();
        const bool entering = !owner_;
        owner_ = ped;

        const float nearWater = Unit(1.0f - heightAboveWater / cfg_.MaxHeightAboveWater);
        const float proximity = 0.10f + 0.90f * nearWater * nearWater * (3.0f - 2.0f * nearWater);
        const float speedFactor = Unit((speed - cfg_.MinFlySpeed) /
                                       (cfg_.MaxScaleSpeed - cfg_.MinFlySpeed));
        intensity_ = Unit(proximity * speedFactor);
        const float radius = cfg_.BaseWaveRadius + cfg_.MaxAddedWaveRadius * intensity_;
        const float depth = cfg_.WaveDepth * intensity_;
        if (depth > 0.0f) WATER::MODIFY_WATER(pos.x, pos.y, radius, -depth);

        const float spawnX = pos.x + vel.x * 0.04f;
        const float spawnY = pos.y + vel.y * 0.04f;
        const float yaw = ::atan2f(-vel.x, vel.y) * 57.29577951308232f;
        const float scale = cfg_.BasePtfxScale + cfg_.MaxAddedPtfxScale * intensity_;
        const ULONGLONG now = GetTickCount64();

        if (!coreRequested_) {
            STREAMING::REQUEST_NAMED_PTFX_ASSET("core");
            coreRequested_ = true;
        }
        if (STREAMING::HAS_NAMED_PTFX_ASSET_LOADED("core")) {
            wash_.Update("water_boat_wash", spawnX, spawnY, waterZ,
                         yaw + cfg_.WashRotOffsetZ, scale, now);
            bow_.Update("water_boat_bow", spawnX, spawnY, waterZ,
                        yaw + cfg_.BowRotOffsetZ, scale, now);
        }
        if (cfg_.SoundEnabled && allowSound) UpdateAudio(entering, pos.x, pos.y, waterZ, now);
        else StopAudio();
    }

    // Leave the zone. Keep the shared core asset until shutdown.
    void Stop() {
        wash_.Stop();
        bow_.Stop();
        StopAudio();
        owner_ = 0;
        intensity_ = 0.0f;
    }

    // Run before unregistering the script. Safe to repeat on the script thread.
    void Shutdown() {
        Stop();
        if (coreRequested_) {
            STREAMING::REMOVE_NAMED_PTFX_ASSET("core");
            coreRequested_ = false;
        }
    }

private:
    static float Unit(float v) noexcept { return std::clamp(v, 0.0f, 1.0f); }

    struct Emitter {
        int handle = 0;
        ULONGLONG retryAt = 0;

        void Update(const char* name, float x, float y, float z, float yaw,
                    float scale, ULONGLONG now) {
            if (handle > 0 && !GRAPHICS::DOES_PARTICLE_FX_LOOPED_EXIST(handle)) handle = 0;
            if (handle <= 0) {
                if (now < retryAt) return;
                // This selector is consumed by the next spawn. Set it for each emitter.
                GRAPHICS::USE_PARTICLE_FX_ASSET("core");
                handle = GRAPHICS::START_PARTICLE_FX_LOOPED_AT_COORD(
                    name, x, y, z, 0.0f, 0.0f, yaw, scale, false, false, false, false);
                if (handle <= 0) {
                    retryAt = now + 250;
                    return;
                }
            }
            GRAPHICS::SET_PARTICLE_FX_LOOPED_OFFSETS(handle, x, y, z, 0.0f, 0.0f, yaw);
            GRAPHICS::SET_PARTICLE_FX_LOOPED_SCALE(handle, scale);
        }

        void Stop() {
            if (handle > 0 && GRAPHICS::DOES_PARTICLE_FX_LOOPED_EXIST(handle))
                GRAPHICS::STOP_PARTICLE_FX_LOOPED(handle, false);
            handle = 0;
            retryAt = 0;
        }
    };

    // A bank and a sound set are distinct resources, even when named alike.
    // These are the requested identifiers. Their availability depends on the game audio data.
    static constexpr const char* bank_ = "FAMILY1_BOAT";
    static constexpr const char* soundSet_ = "FAMILY1_BOAT";

    void UpdateAudio(bool entering, float x, float y, float z, ULONGLONG now) {
        if (entering) {
            // -1 is a one-shot managed by the engine. Only the loop owns a sound ID.
            AUDIO::PLAY_SOUND_FROM_COORD(-1, "WATER_SPLASH_GENERIC", x, y, z,
                                         nullptr, false, 0, false);
        }

        if (soundId_ >= 0 && AUDIO::HAS_SOUND_FINISHED(soundId_)) {
            ReleaseLoop();
            retryAudioAt_ = now + 1000;
        }
        if (soundId_ < 0) {
            if (now < retryAudioAt_) return;
            if (!bankReady_) {
                bankReady_ = AUDIO::REQUEST_SCRIPT_AUDIO_BANK(bank_, false, 0) != 0;
                if (!bankReady_) {
                    retryAudioAt_ = now + 250;
                    return;
                }
            }
            soundId_ = AUDIO::GET_SOUND_ID();
            if (soundId_ < 0) {
                retryAudioAt_ = now + 250;
                return;
            }
            AUDIO::PLAY_SOUND_FROM_ENTITY(soundId_, "BOAT_WATER_LOOP", owner_,
                                          soundSet_, false, 0);
        }
        AUDIO::SET_VARIABLE_ON_SOUND(soundId_, "Volume", intensity_);
        AUDIO::SET_VARIABLE_ON_SOUND(soundId_, "Speed", intensity_);
    }

    void ReleaseLoop() {
        if (soundId_ < 0) return;
        AUDIO::STOP_SOUND(soundId_);
        AUDIO::RELEASE_SOUND_ID(soundId_);
        soundId_ = -1;
    }

    void StopAudio() {
        ReleaseLoop();
        if (bankReady_) AUDIO::RELEASE_NAMED_SCRIPT_AUDIO_BANK(bank_);
        bankReady_ = false;
        retryAudioAt_ = 0;
    }

    char path_[1024]{};
    WaterWakeConfig cfg_;
    Ped owner_ = 0;
    float intensity_ = 0.0f;
    Emitter wash_, bow_;
    bool coreRequested_ = false;
    bool bankReady_ = false;
    int soundId_ = -1; // zero is a valid sound slot
    ULONGLONG retryAudioAt_ = 0;
};

#ifdef BW_EMBEDDED_WATER_WAKE
} // namespace BW::Wake
#endif
