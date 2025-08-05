// Entity.h
#pragma once
#include "core/java/lang/Object.h"
#include "math/Vector3d.h"
#include "math/Vector2d.h"
#include "world/AxisAlignedBB.h"

namespace Minecraft::Entity {
    class Entity : public Java::Object {
    public:
        using Java::Object::Object;

        // Позиция и движение
        Vector3d GetPosition() const;
        Vector3d GetLastTickPosition() const;
        Vector3d GetInterpolatedPosition(float partialTicks) const;
        Vector3d GetMotion() const;
        
        // Вращение
        Vector2d GetRotation() const;
        Vector2d GetPrevRotation() const;
        Vector2d GetInterpolatedRotation(float partialTicks) const;
        
        // Состояние
        bool IsOnGround() const;
        bool IsSprinting() const;
        bool IsRiding() const;
        bool IsBurning() const;
        bool IsInvisible() const;
        
        // Характеристики
        float GetEyeHeight() const;
        int GetEntityId() const;
        int GetTicksExisted() const;
        int GetHurtResistantTime() const;
        AxisAlignedBB GetBoundingBox() const;
        
        // Связанные сущности
        Entity GetRidingEntity() const;
        Entity GetVehicle() const;
        
        // Управление состоянием
        void SetPosition(const Vector3d& position) const;
        void SetPositionAndUpdate(const Vector3d& position) const;
        void SetRotation(const Vector2d& yawPitch) const;
        void SetMotion(const Vector3d& motion) const;
        void SetSprinting(bool sprinting) const;
        void SetInvisible(bool invisible) const;
        void SetBoundingBox(const AxisAlignedBB& aabb) const;
        void SetRidingEntity(const Entity& entity) const;

        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 EntityClass {
            "net/minecraft/entity/Entity"
        };
    };
}