// EntityPlayer.cpp
#include "EntityPlayer.h"

namespace Minecraft::Entity {
    PlayerInventory EntityPlayer::GetInventory() const {
        if (!IsValid()) return PlayerInventory(nullptr, GetEnv());
        return PlayerInventory(
            GetEnv()->GetObjectField(
                GetInstance(),
                PlayerClass.GetFieldID("inventory")
            ),
            GetEnv()
        );
    }

    GameType EntityPlayer::GetGameType() const {
        if (!IsValid()) return GameType::SURVIVAL;
        return static_cast<GameType>(
            GetEnv()->CallIntMethod(
                GetInstance(),
                PlayerClass.GetMethodID("getGameType")
            )
        );
    }

    bool EntityPlayer::IsCreative() const {
        return GetGameType() == GameType::CREATIVE;
    }

    ItemStack EntityPlayer::GetHeldItem() const {
        if (!IsValid()) return ItemStack(nullptr, GetEnv());
        return ItemStack(
            GetEnv()->CallObjectMethod(
                GetInstance(),
                PlayerClass.GetMethodID("getHeldItem")
            ),
            GetEnv()
        );
    }

    // Реализации остальных методов...
}