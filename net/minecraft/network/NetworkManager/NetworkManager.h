// NetworkManager.h
#pragma once
#include "core/java/lang/Object.h"
#include "network/Packet.h"
#include "io/netty/ChannelHandlerContext.h"

namespace Minecraft::Network {
    class NetworkManager : public Java::Object {
    public:
        using Java::Object::Object;

        // Основные сетевые операции
        bool SendPacket(const Packet& packet) const;
        bool ReceivePacket(Packet& packet) const;
        
        // Состояние соединения
        bool IsChannelOpen() const;
        bool IsEncrypted() const;
        ConnectionState GetConnectionState() const;
        
        // Управление соединением
        void Disconnect(const std::string& reason) const;
        void EnableEncryption(const std::vector<uint8_t>& key) const;
        
        // Обработка пакетов
        void ProcessPacket(ChannelHandlerContext& context, const Packet& packet) const;
        
        // Статистика
        size_t GetSentPacketsCount() const;
        size_t GetReceivedPacketsCount() const;
        size_t GetDroppedPacketsCount() const;
        
        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 ManagerClass {
            "net/minecraft/network/NetworkManager"
        };

        enum class ConnectionState {
            HANDSHAKING,
            LOGIN,
            PLAY,
            STATUS
        };
    };
}