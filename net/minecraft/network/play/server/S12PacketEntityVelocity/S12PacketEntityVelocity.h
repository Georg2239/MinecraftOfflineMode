// S12PacketEntityVelocity.h
#pragma once
#include "network/Packet.h"
#include "math/Vector3d.h"

namespace Minecraft::Network::Packets {
    class S12PacketEntityVelocity : public Packet {
    public:
        using Packet::Packet;

        // Получение данных
        int GetEntityId() const;
        Vector3d GetMotion() const;
        
        // Установка данных
        void SetEntityId(int entityId) const;
        void SetMotion(const Vector3d& motion) const;
        void SetMotion(int motionX, int motionY, int motionZ) const;
        
        // Фабричный метод
        static S12PacketEntityVelocity Create(int entityId, const Vector3d& motion, JNIEnv* env = nullptr);
        
        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 PacketClass {
            "net/minecraft/network/play/server/S12PacketEntityVelocity"
        };
    };
}