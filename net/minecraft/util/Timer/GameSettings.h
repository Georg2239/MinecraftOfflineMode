// GameSettings.h
#pragma once
#include "../../../../java/lang/Object/Object.h"

class GameSettings : public Object {
public:
    using Object::Object;
    
    float getGammaSetting();
    int getFov();
    bool isViewBobbing();
    
protected:
    inline static Ripterms::JavaClassV2 GameSettingsClass{ "net/minecraft/client/settings/GameSettings" };
};