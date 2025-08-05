// NetHandlerPlayClient.h
#pragma once
#include "core/java/lang/Object.h"
#include "network/Packet.h"

namespace Minecraft::Network {
    class NetHandlerPlayClient : public Java::Object {
    public:
        using Java::Object::Object;

        // Отправка пакета на сервер
        bool SendPacket(const Packet& packet) const;
        
        // Проверка соединения
        bool IsConnectionOpen() const;
        
        // Получение состояния соединения
        std::string GetConnectionState() const;
        
        // Обработка ошибок
        bool HadError() const;
        
        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 HandlerClass {
            "net/minecraft/client/network/NetHandlerPlayClient"
        };
    };
}