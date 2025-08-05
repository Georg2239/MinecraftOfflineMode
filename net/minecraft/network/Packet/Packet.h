// Packet.h
#pragma once
#include "core/java/lang/Object.h"
#include <vector>
#include <memory>

namespace Minecraft::Network {
    class Packet : public Java::Object {
    public:
        using Java::Object::Object;

        // Типы пакетов
        enum class PacketType {
            CLIENTBOUND,
            SERVERBOUND,
            UNKNOWN
        };

        // Базовые операции
        virtual PacketType GetType() const = 0;
        virtual std::string GetName() const = 0;
        virtual bool Process() const = 0;
        
        // Сериализация
        virtual std::vector<uint8_t> Serialize() const;
        virtual bool Deserialize(const std::vector<uint8_t>& data);
        
        // Фабрика пакетов
        static std::unique_ptr<Packet> Create(JNIEnv* env, jobject packetObj);
        
        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 BasePacketClass {
            "net/minecraft/network/Packet"
        };
    };

    // Шаблон для конкретных типов пакетов
    template<typename T>
    class TypedPacket : public Packet {
    public:
        using Packet::Packet;
        
        PacketType GetType() const override {
            return T::TYPE;
        }
        
        std::string GetName() const override {
            return T::PACKET_NAME;
        }
        
        bool Process() const override {
            if (!IsValid()) return false;
            // Реализация обработки для конкретного типа пакета
            return T::ProcessImpl(*this);
        }
    };
}