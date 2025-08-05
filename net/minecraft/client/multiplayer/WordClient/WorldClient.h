// WorldClient.h
#pragma once
#include "world/World.h"
#include "core/java/util/List.h"

namespace Minecraft::Client {
    class WorldClient : public World {
    public:
        using World::World;
        
        // Получение списка игроков
        Java::List GetPlayerList() const override;
        
        // Дополнительные методы
        Java::List GetLoadedEntities() const;
        bool IsChunkLoaded(int chunkX, int chunkZ) const;
        
        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 WorldClientClass {
            "net/minecraft/client/multiplayer/WorldClient"
        };
    };
}