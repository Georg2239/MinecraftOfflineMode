// S14PacketEntity.h
#pragma once
#include "network/Packet.h"
#include "math/Vector3d.h"
#include "math/Vector2d.h"

namespace Minecraft::Network::Packets {
    class S14PacketEntity : public Packet {
    public:
        using Packet::Packet;

        // Основные методы
        int GetEntityId() const;
        
        // Позиция и движение
        Vector3d GetPositionDelta() const;
        Vector2d GetRotationDelta() const;
        
        // Состояние
        bool IsOnGround() const;
        bool HasRotation() const;
        bool HasPosition() const;
        
        // Версия-зависимые методы
        Vector3d GetPositionDeltaLegacy() const; // Для версий < 1.16.5
        Vector3d GetPositionDeltaModern() const; // Для версий 1.16.5+
        
        // Фабричный метод
        static S14PacketEntity Create(
            int entityId, 
            const Vector3d& posDelta,
            const Vector2d& rotDelta,
            bool onGround,
            JNIEnv* env = nullptr
        );
        
        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 PacketClass {
            "net/minecraft/network/play/server/S14PacketEntity"
        };
    };
}