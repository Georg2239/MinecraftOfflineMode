// S14PacketEntity.cpp
#include "S14PacketEntity.h"

namespace Minecraft::Network::Packets {
    int S14PacketEntity::GetEntityId() const {
        if (!IsValid()) return 0;
        return GetEnv()->GetIntField(
            GetInstance(), 
            PacketClass.GetFieldID("entityId")
        );
    }

    Vector3d S14PacketEntity::GetPositionDelta() const {
        if (!IsValid()) return Vector3d();
        
        if (GameVersion::Current() >= GameVersion::V1_16_5) {
            return GetPositionDeltaModern();
        }
        return GetPositionDeltaLegacy();
    }

    Vector3d S14PacketEntity::GetPositionDeltaModern() const {
        return Vector3d(
            static_cast<double>(GetEnv()->GetShortField(GetInstance(), PacketClass.GetFieldID("xa"))) / 4096.0,
            static_cast<double>(GetEnv()->GetShortField(GetInstance(), PacketClass.GetFieldID("ya"))) / 4096.0,
            static_cast<double>(GetEnv()->GetShortField(GetInstance(), PacketClass.GetFieldID("za"))) / 4096.0
        );
    }

    Vector2d S14PacketEntity::GetRotationDelta() const {
        if (!IsValid() || !HasRotation()) return Vector2d();
        
        return Vector2d(
            static_cast<float>(GetEnv()->GetByteField(GetInstance(), PacketClass.GetFieldID("yaw"))) * (360.0f / 256.0f),
            static_cast<float>(GetEnv()->GetByteField(GetInstance(), PacketClass.GetFieldID("pitch"))) * (360.0f / 256.0f)
        );
    }

    S14PacketEntity S14PacketEntity::Create(int entityId, const Vector3d& posDelta, const Vector2d& rotDelta, bool onGround, JNIEnv* env) {
        if (!env) env = Java::GetEnv();
        
        // Реализация создания пакета в зависимости от версии
        // ...
    }
}