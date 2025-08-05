// EntityPlayer.h
#pragma once
#include "entity/EntityLivingBase.h"
#include "inventory/PlayerInventory.h"
#include "world/GameType.h"

namespace Minecraft::Entity {
    class EntityPlayer : public EntityLivingBase {
    public:
        using EntityLivingBase::EntityLivingBase;

        // Инвентарь и экипировка
        PlayerInventory GetInventory() const;
        ItemStack GetHeldItem() const;
        ItemStack GetItemInOffhand() const;
        ItemStack GetArmorInSlot(int slot) const;

        // Игровые режимы
        GameType GetGameType() const;
        bool IsCreative() const;
        bool IsSurvival() const;
        bool IsSpectator() const;

        // Опыт и уровни
        int GetExperienceLevel() const;
        float GetExperienceProgress() const;
        void AddExperience(int amount) const;

        // Статистика
        int GetFoodLevel() const;
        float GetSaturation() const;
        float GetExhaustion() const;

        // Состояние игрока
        bool IsSleeping() const;
        bool IsBlocking() const;
        bool IsUsingItem() const;
        int GetItemInUseCount() const;
        ItemStack GetItemInUse() const;

        // Действия
        void OpenInventory() const;
        void CloseInventory() const;
        void Respawn() const;

        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 PlayerClass {
            "net/minecraft/entity/player/EntityPlayer"
        };
    };
}