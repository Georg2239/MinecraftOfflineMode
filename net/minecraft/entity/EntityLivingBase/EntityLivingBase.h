// EntityLivingBase.h
#pragma once
#include "entity/Entity.h"
#include "util/PotionEffect.h"

namespace Minecraft::Entity {
    class EntityLivingBase : public Entity {
    public:
        using Entity::Entity;

        // Жизненные показатели
        float GetHealth() const;
        float GetMaxHealth() const;
        void SetHealth(float health) const;
        
        // Эффекты
        bool HasPotionEffect(int effectId) const;
        PotionEffect GetActivePotionEffect(int effectId) const;
        void AddPotionEffect(const PotionEffect& effect) const;
        void RemovePotionEffect(int effectId) const;
        
        // Состояние
        bool IsSwinging() const;
        int GetSwingProgress() const;
        bool IsChild() const;
        
        // Анимации
        void SwingArm() const;
        
        // Позиционирование
        void SetPositionAndUpdate(const Vector3d& position) const override;
        
        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 LivingBaseClass {
            "net/minecraft/entity/EntityLivingBase"
        };
    };
}