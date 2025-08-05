// GameSettings.h
#pragma once
#include "core/java/lang/Object.h"
#include "client/settings/KeyBinding.h"
#include "client/settings/OptionInstance.h"

namespace Minecraft::Client {
    class GameSettings : public Java::Object {
    public:
        using Java::Object::Object;

        // Яркость (гамма)
        double GetGamma() const;
        void SetGamma(double value) const;

        // Управление
        KeyBinding GetSneakKey() const;
        KeyBinding GetSprintKey() const;
        KeyBinding GetAttackKey() const;
        KeyBinding GetUseKey() const;

        // Настройки графики
        int GetRenderDistance() const;
        void SetRenderDistance(int distance) const;

        // Настройки звука
        float GetMasterVolume() const;
        void SetMasterVolume(float volume) const;

        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 SettingsClass {
            "net/minecraft/client/settings/GameSettings"
        };
    };
}