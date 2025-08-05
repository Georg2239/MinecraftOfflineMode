// GameSettings.cpp
#include "GameSettings.h"

float GameSettings::getGammaSetting()
{
    if (!instance) return 0.0f;
    return env->GetFloatField(instance, GameSettingsClass.getFieldID("gammaSetting"));
}

int GameSettings::getFov()
{
    if (!instance) return 70; // Default FOV value
    return env->GetIntField(instance, GameSettingsClass.getFieldID("fov"));
}

bool GameSettings::isViewBobbing()
{
    if (!instance) return false;
    return env->GetBooleanField(instance, GameSettingsClass.getFieldID("viewBobbing"));
}