// C03PacketPlayer.h
#pragma once
#include "network/Packet.h"
#include "math/Vector3d.h"
#include "math/Vector2d.h"

namespace Minecraft::Network::Packets {
    class C03PacketPlayer : public Packet {
    public:
        using Packet::Packet;

        // Фабричный метод
        static C03PacketPlayer Create(bool onGround, JNIEnv* env = nullptr);
        
        // Позиция
        Vector3d GetPosition() const;
        void SetPosition(const Vector3d& position) const;
        
        // Вращение
        Vector2d GetRotation() const;
        void SetRotation(const Vector2d& yawPitch) const;
        
        // Состояние
        bool IsOnGround() const;
        void SetOnGround(bool onGround) const;
        
        // Флаги движения
        bool IsMoving() const;
        bool IsRotating() const;
        void SetMoving(bool moving) const;
        void SetRotating(bool rotating) const;
        
        // Комбинированные методы
        void SetPositionAndRotation(const Vector3d& position, const Vector2d& rotation) const;
        
        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 PacketClass {
            "net/minecraft/network/play/client/C03PacketPlayer"
        };
    };
}