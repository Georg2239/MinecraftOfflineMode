// Minecraft.cpp
#include "Minecraft.h"

namespace Minecraft::Client {
    Minecraft Minecraft::GetInstance(JNIEnv* env) {
        if (!env) env = Java::GetEnv();
        return Minecraft(
            env->GetStaticObjectField(
                MinecraftClass.GetJClass(env),
                MinecraftClass.GetFieldID("theMinecraft")
            ),
            env
        );
    }

    EntityPlayerSP Minecraft::GetPlayer() const {
        if (!IsValid()) return EntityPlayerSP(nullptr, GetEnv());
        return EntityPlayerSP(
            GetEnv()->GetObjectField(
                GetInstance(),
                MinecraftClass.GetFieldID("thePlayer")
            ),
            GetEnv()
        );
    }

    void Minecraft::PerformLeftClick() const {
        if (!IsValid()) return;
        GetEnv()->CallVoidMethod(
            GetInstance(),
            MinecraftClass.GetMethodID("clickMouse")
        );
    }

    WorldClient Minecraft::GetWorld() const {
        if (!IsValid()) return WorldClient(nullptr, GetEnv());
        return WorldClient(
            GetEnv()->GetObjectField(
                GetInstance(),
                MinecraftClass.GetFieldID("theWorld")
            ),
            GetEnv()
        );
    }

    bool Minecraft::IsInGame() const {
        return IsValid() && 
               GetWorld().IsValid() && 
               GetPlayer().IsValid();
    }

    // Реализации остальных методов...
    MovingObjectPosition Minecraft::GetMouseOver() const {
        if (!IsValid()) return MovingObjectPosition(nullptr, GetEnv());
        return MovingObjectPosition(
            GetEnv()->GetObjectField(
                GetInstance(),
                MinecraftClass.GetFieldID("objectMouseOver")
            ),
            GetEnv()
        );
    }
}