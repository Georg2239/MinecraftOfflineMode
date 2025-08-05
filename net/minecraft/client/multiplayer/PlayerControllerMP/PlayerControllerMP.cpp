// PlayerControllerMP.cpp
#include "PlayerControllerMP.h"

namespace Minecraft::Client {
    void PlayerControllerMP::AttackEntity(const EntityPlayer& attacker, const Entity& target) const {
        if (!IsValid() || !attacker.IsValid() || !target.IsValid()) return;
        
        GetEnv()->CallVoidMethod(
            GetInstance(),
            ControllerClass.GetMethodID("attackEntity"),
            attacker.GetInstance(),
            target.GetInstance()
        );
    }

    bool PlayerControllerMP::IsInCreativeMode() const {
        if (!IsValid()) return false;
        return GetEnv()->CallBooleanMethod(
            GetInstance(),
            ControllerClass.GetMethodID("isInCreativeMode")
        );
    }
    
    // Реализации остальных методов...
}