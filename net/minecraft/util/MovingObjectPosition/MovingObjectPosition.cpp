// MovingObjectPosition.cpp
#include "MovingObjectPosition.h"

MovingObjectType MovingObjectPosition::getType() const
{
    if (!instance) return MovingObjectType(nullptr, env);
    
    if (Ripterms::version.type == Ripterms::Version::MAJOR_1_16_5 || 
        Ripterms::version.type == Ripterms::Version::MAJOR_1_19_4)
    {
        return MovingObjectType(
            env->CallObjectMethod(instance, MovingObjectPositionClass.getMethodID("getType")), 
            env
        );
    }
    return MovingObjectType(
        env->GetObjectField(instance, MovingObjectPositionClass.getFieldID("typeOfHit")), 
        env
    );
}

Ripterms::Maths::Vector3d MovingObjectPosition::getHitVec() const
{
    if (!instance) return Ripterms::Maths::Vector3d();
    
    jobject vecObj = env->GetObjectField(instance, MovingObjectPositionClass.getFieldID("hitVec"));
    if (!vecObj) return Ripterms::Maths::Vector3d();
    
    jclass vecClass = env->GetObjectClass(vecObj);
    jfieldID xField = env->GetFieldID(vecClass, "xCoord", "D");
    jfieldID yField = env->GetFieldID(vecClass, "yCoord", "D");
    jfieldID zField = env->GetFieldID(vecClass, "zCoord", "D");
    
    Ripterms::Maths::Vector3d result(
        env->GetDoubleField(vecObj, xField),
        env->GetDoubleField(vecObj, yField),
        env->GetDoubleField(vecObj, zField)
    );
    
    env->DeleteLocalRef(vecObj);
    env->DeleteLocalRef(vecClass);
    return result;
}

BlockPos MovingObjectPosition::getBlockPos() const
{
    if (!instance) return BlockPos(env);
    
    if (Ripterms::version.type == Ripterms::Version::MAJOR_1_16_5 || 
        Ripterms::version.type == Ripterms::Version::MAJOR_1_19_4)
    {
        return BlockPos(
            env->CallObjectMethod(instance, MovingObjectPositionClass.getMethodID("getBlockPos")), 
            env
        );
    }
    return BlockPos(
        env->GetObjectField(instance, MovingObjectPositionClass.getFieldID("blockPos")), 
        env
    );
}

int MovingObjectPosition::getSideHit() const
{
    if (!instance) return -1;
    
    if (Ripterms::version.type == Ripterms::Version::MAJOR_1_16_5 || 
        Ripterms::version.type == Ripterms::Version::MAJOR_1_19_4)
    {
        return env->CallIntMethod(instance, MovingObjectPositionClass.getMethodID("getSide"));
    }
    return env->GetIntField(instance, MovingObjectPositionClass.getFieldID("sideHit"));
}

jobject MovingObjectPosition::getEntity() const
{
    if (!instance) return nullptr;
    
    if (Ripterms::version.type == Ripterms::Version::MAJOR_1_16_5 || 
        Ripterms::version.type == Ripterms::Version::MAJOR_1_19_4)
    {
        return env->CallObjectMethod(instance, MovingObjectPositionClass.getMethodID("getEntity"));
    }
    return env->GetObjectField(instance, MovingObjectPositionClass.getFieldID("entityHit"));
}

bool MovingObjectPosition::isBlock() const
{
    MovingObjectType type = getType();
    return type.isValid() && type.isBlock();
}

bool MovingObjectPosition::isEntity() const
{
    MovingObjectType type = getType();
    return type.isValid() && type.isEntity();
}

bool MovingObjectPosition::isMiss() const
{
    MovingObjectType type = getType();
    return type.isValid() && type.isMiss();
}