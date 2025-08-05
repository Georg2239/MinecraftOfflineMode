// Chunk.cpp
#include "Chunk.h"

IBlockState Chunk::getBlockState(const BlockPos& blockPos)
{
    if (!instance)
        return IBlockState(env);
    
    return IBlockState
    (
        env->CallObjectMethod
        (
            instance,
            IBlockAccessClass.getMethodID("getBlockState"), 
            blockPos.getInstance()
        ), 
        env
    );
}

bool Chunk::isEmpty() const
{
    if (!instance) 
        return true;
    
    return env->CallBooleanMethod(
        instance, 
        ChunkClass.getMethodID("isEmpty")
    );
}

List Chunk::getEntityLists()
{
    if (!instance) 
        return {};
        
    return List(
        env->GetObjectField(instance, ChunkClass.getFieldID("entityLists")), 
        env
    );
}