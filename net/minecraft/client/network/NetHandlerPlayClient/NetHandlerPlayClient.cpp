// NetHandlerPlayClient.cpp
#include "NetHandlerPlayClient.h"

namespace Minecraft::Network {
    bool NetHandlerPlayClient::SendPacket(const Packet& packet) const {
        if (!IsValid() || !packet.IsValid()) {
            return false;
        }

        try {
            GetEnv()->CallVoidMethod(
                GetInstance(),
                HandlerClass.GetMethodID("addToSendQueue"),
                packet.GetInstance()
            );
            return true;
        } 
        catch (...) {
            // Обработка JNI исключений
            return false;
        }
    }

    bool NetHandlerPlayClient::IsConnectionOpen() const {
        if (!IsValid()) return false;
        
        return GetEnv()->CallBooleanMethod(
            GetInstance(),
            HandlerClass.GetMethodID("isConnectionOpen")
        );
    }
    
    // Реализации остальных методов...
}