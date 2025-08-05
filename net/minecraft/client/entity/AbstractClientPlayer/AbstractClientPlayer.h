// AbstractClientPlayer.h
#pragma once
#include "entity/player/EntityPlayer.h"

namespace Minecraft::Client {
    class AbstractClientPlayer : public EntityPlayer {
    public:
        using EntityPlayer::EntityPlayer;
        
        // Проверка валидности объекта
        bool IsValid() const { return GetInstance() != nullptr; }
        
    protected:
        inline static Java::ClassV2 PlayerClass {
            "net/minecraft/client/entity/AbstractClientPlayer"
        };
    };
}