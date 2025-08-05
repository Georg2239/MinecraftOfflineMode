// WorldClient.cpp
#include "WorldClient.h"

namespace Minecraft::Client {
    Java::List WorldClient::GetPlayerList() const {
        if (!IsValid()) return Java::List(nullptr, GetEnv());
        
        // Обработка разных версий Minecraft
        const char* fieldName = 
            (GameVersion::Current() >= GameVersion::V1_16) ? 
            "players" : "playerEntities";
            
        return Java::List(
            GetEnv()->GetObjectField(
                GetInstance(),
                WorldClientClass.GetFieldID(fieldName)
            ),
            GetEnv()
        );
    }
    
    // Реализации остальных методов...
}