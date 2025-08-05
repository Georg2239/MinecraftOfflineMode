// MovingObjectPosition.h
#pragma once
#include "../../../../java/lang/Object/Object.h"
#include "MovingObjectType/MovingObjectType.h"
#include "../../block/BlockPos/BlockPos.h"
#include "../../../../Ripterms/Maths/Maths.h"

class MovingObjectPosition : public Object
{
public:
    using Object::Object;
    
    // Получение типа пересечения
    MovingObjectType getType() const;
    
    // Получение позиции пересечения
    Ripterms::Maths::Vector3d getHitVec() const;
    
    // Получение блочной позиции (для BLOCK типа)
    BlockPos getBlockPos() const;
    
    // Получение стороны блока (для BLOCK типа)
    int getSideHit() const;
    
    // Получение информации о сущности (для ENTITY типа)
    jobject getEntity() const;
    
    // Проверка типа
    bool isBlock() const;
    bool isEntity() const;
    bool isMiss() const;
    
protected:
    inline static Ripterms::JavaClassV2 MovingObjectPositionClass{ "net/minecraft/util/MovingObjectPosition" };
};