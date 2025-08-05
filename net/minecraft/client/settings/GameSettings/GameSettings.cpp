// GameSettings.cpp
#include "GameSettings.h"

namespace Minecraft::Client {
    double GameSettings::GetGamma() const {
        if (!IsValid()) return 0.0;

        JNIEnv* env = GetEnv();
        if (GameVersion::Current() >= GameVersion::V1_17) {
            OptionInstance<double> gammaOption(
                env->GetObjectField(
                    GetInstance(),
                    SettingsClass.GetFieldID("gamma")
                ),
                env
            );
            return gammaOption.GetValue().value_or(0.0);
        }
        else {
            return env->GetFloatField(
                GetInstance(),
                SettingsClass.GetFieldID("gammaSetting")
            );
        }
    }

    void GameSettings::SetGamma(double value) const {
        if (!IsValid()) return;

        JNIEnv* env = GetEnv();
        if (GameVersion::Current() >= GameVersion::V1_17) {
            OptionInstance<double> gammaOption(
                env->GetObjectField(
                    GetInstance(),
                    SettingsClass.GetFieldID("gamma")
                ),
                env
            );
            gammaOption.SetValue(value);
        }
        else {
            env->SetFloatField(
                GetInstance(),
                SettingsClass.GetFieldID("gammaSetting"),
                static_cast<jfloat>(value)
            );
        }
    }

    KeyBinding GameSettings::GetSneakKey() const {
        if (!IsValid()) return KeyBinding(nullptr, GetEnv());
        return KeyBinding(
            GetEnv()->GetObjectField(
                GetInstance(),
                SettingsClass.GetFieldID("keyBindSneak")
            ),
            GetEnv()
        );
    }

    // Реализации остальных методов...
}