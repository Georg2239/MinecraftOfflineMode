// NetworkManager.cpp
#include "NetworkManager.h"

namespace Minecraft::Network {
    bool NetworkManager::SendPacket(const Packet& packet) const {
        if (!IsValid() || !packet.IsValid()) return false;
        
        try {
            GetEnv()->CallVoidMethod(
                GetInstance(),
                ManagerClass.GetMethodID("sendPacket"),
                packet.GetInstance()
            );
            return true;
        }
        catch (...) {
            return false;
        }
    }

    ConnectionState NetworkManager::GetConnectionState() const {
        if (!IsValid()) return ConnectionState::HANDSHAKING;
        
        JNIEnv* env = GetEnv();
        Java::Object stateObj(
            env->GetObjectField(
                GetInstance(),
                ManagerClass.GetFieldID("connectionState")
            ),
            env
        );
        
        // Анализ состояния соединения
        // ...
    }

    void NetworkManager::ProcessPacket(ChannelHandlerContext& context, const Packet& packet) const {
        if (!IsValid() || !context.IsValid() || !packet.IsValid()) return;
        
        GetEnv()->CallVoidMethod(
            GetInstance(),
            ManagerClass.GetMethodID("channelRead0"),
            context.GetInstance(),
            packet.GetInstance()
        );
    }

    // Реализации остальных методов...
}