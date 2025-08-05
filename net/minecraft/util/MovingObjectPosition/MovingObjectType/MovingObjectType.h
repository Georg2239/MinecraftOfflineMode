// MovingObjectType.h
#pragma once
#include "../../../../java/lang/Object/Object.h"
#include <string>

class MovingObjectType : public Object
{
public:
    using Object::Object;
    
    // Статические типы (enum values)
    static MovingObjectType MISS();
    static MovingObjectType BLOCK();
    static MovingObjectType ENTITY();
    
    // Проверка типов
    bool isMiss() const;
    bool isBlock() const;
    bool isEntity() const;
    
    // Сравнение
    bool equals(const MovingObjectType& other) const;
    
    // Получение имени типа
    std::string toString() const;
    
protected:
    inline static Ripterms::JavaClassV2 MovingObjectTypeClass{ "net/minecraft/util/MovingObjectPosition$MovingObjectType" };
};