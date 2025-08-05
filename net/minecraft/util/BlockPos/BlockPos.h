// BlockPos.h
#pragma once
#include "../../../../java/lang/Object/Object.h"
#include "../../../../Ripterms/Maths/Maths.h"

class BlockPos : public Object
{
public:
    using Object::Object;
    
    // Создание новых объектов
    static BlockPos newObject(const Ripterms::Maths::Vector3d& vector, JNIEnv* env = Ripterms::p_env);
    static BlockPos newObject(int x, int y, int z, JNIEnv* env = Ripterms::p_env);
    
    // Получение координат
    int getX() const;
    int getY() const;
    int getZ() const;
    
    // Операции с позициями
    BlockPos add(int x, int y, int z) const;
    BlockPos up(int n = 1) const;
    BlockPos down(int n = 1) const;
    BlockPos north(int n = 1) const;
    BlockPos south(int n = 1) const;
    BlockPos east(int n = 1) const;
    BlockPos west(int n = 1) const;
    
    // Преобразования
    Ripterms::Maths::Vector3d toVector3d() const;
    
    // Сравнение
    bool equals(const BlockPos& other) const;
    
protected:
    inline static Ripterms::JavaClassV2 BlockPosClass{ "net/minecraft/util/BlockPos" };
};