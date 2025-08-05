
#pragma once
#include "java/lang/Object.h"
#include "java/lang/String.h"

namespace Minecraft {
    class Block : public Java::Object {
    public:
        using Java::Object::Object;
        
        // Получение строкового представления блока
        Java::String toString() const;
        
        // Получение имени блока (унифицированное)
        std::string getName() const;
        
        // Проверка валидности объекта
        bool isValid() const { return instance != nullptr; }

    protected:
        inline static Java::Class BlockClass {"net/minecraft/block/Block"};
    };
}