// PlayerControllerMP.h
#pragma once
#include "core/java/lang/Object.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/Entity.h"

namespace Minecraft::Client {
    class PlayerControllerMP : public Java::Object {
    public:
        using Java::Object::Object;
        
        // Атака сущности
        void AttackEntity(const EntityPlayer& attacker, const Entity& target) const;
        
        // Взаимодействие с блоками
        void ClickBlock(const BlockPos& pos, int facing) const;
        void ReleaseUseItem() const;
        
        // Режим игры
        bool IsInCreativeMode() const;
        bool IsSpectatorMode() const;
        
        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 ControllerClass {
            "net/minecraft/client/multiplayer/PlayerControllerMP"
        };
    };
}