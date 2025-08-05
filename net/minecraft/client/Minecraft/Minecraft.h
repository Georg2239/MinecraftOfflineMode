// Minecraft.h
#pragma once
#include "core/java/lang/Object.h"
#include "client/entity/EntityPlayerSP.h"
#include "client/world/WorldClient.h"
#include "client/settings/GameSettings.h"
#include "core/util/MovingObjectPosition.h"
#include "core/util/Timer.h"
#include "client/multiplayer/PlayerControllerMP.h"
#include "client/gui/GuiScreen.h"

namespace Minecraft::Client {
    class Minecraft : public Java::Object {
    public:
        using Java::Object::Object;

        // Singleton access
        static Minecraft GetInstance(JNIEnv* env = nullptr);
        
        // Player access
        EntityPlayerSP GetPlayer() const;
        
        // World access
        WorldClient GetWorld() const;
        
        // Input control
        void PerformLeftClick() const;
        void PerformRightClick() const;
        void SetClickDelay(int delayTicks) const;
        int GetClickDelay() const;
        
        // Game state
        GameSettings GetSettings() const;
        PlayerControllerMP GetPlayerController() const;
        GuiScreen GetCurrentScreen() const;
        
        // Rendering information
        MovingObjectPosition GetMouseOver() const;
        Entity GetTargetedEntity() const;
        Entity GetCameraEntity() const;
        
        // Timing control
        Timer GetTimer() const;
        
        // Utility methods
        bool IsGamePaused() const;
        bool IsInGame() const;
        bool IsGuiOpen() const;

    protected:
        inline static Java::ClassV2 MinecraftClass {
            "net/minecraft/client/Minecraft"
        };
    };
}