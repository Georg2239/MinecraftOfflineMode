// EntityPlayerSP.h
#pragma once
#include "AbstractClientPlayer.h"
#include "network/NetHandlerPlayClient.h"

namespace Minecraft::Client {
    class EntityPlayerSP : public AbstractClientPlayer {
    public:
        using AbstractClientPlayer::AbstractClientPlayer;
        
        // Получение сетевого обработчика
        NetHandlerPlayClient GetNetworkHandler() const;
        
        // Дополнительные методы управления игроком
        void SendChatMessage(const std::string& message) const;
        void SwingArm() const;
        
    protected:
        inline static Java::ClassV2 PlayerSPClass {
            "net/minecraft/client/entity/EntityPlayerSP"
        };
        
        inline static Java::ClassV2 LegacyPlayerClass { // Для 1.7.10
            "net/minecraft/client/entity/EntityClientPlayerMP"
        };
    };
}