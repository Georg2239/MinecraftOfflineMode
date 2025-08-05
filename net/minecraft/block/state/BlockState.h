// BlockState.h
#pragma once
#include "java/lang/Object.h"
#include "Block.h"

namespace Minecraft {
    class BlockState : public Java::Object {
    public:
        using Java::Object::Object;
        
        // Получение блока этого состояния
        Block getBlock() const;
        
        // Проверка валидности объекта
        bool isValid() const { return instance != nullptr; }

    protected:
        inline static Java::Class BlockStateClass {"net/minecraft/block/state/IBlockState"};
    };
}