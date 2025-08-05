// Chunk.h
#pragma once
#include "../../../../java/lang/Object/Object.h"
#include "../../../../java/util/List/List.h"
#include "../../block/state/IBlockState.h"
#include "../../util/BlockPos/BlockPos.h"
#include "../../../../Ripterms/Maths/Maths.h"

class Chunk : public Object
{
public:
    using Object::Object;
    
    IBlockState getBlockState(const BlockPos& blockPos);
    bool isEmpty() const;
    List getEntityLists();
    
protected:
    inline static Ripterms::JavaClassV2 ChunkClass{ "net/minecraft/world/chunk/Chunk" };
    inline static Ripterms::JavaClassV2 IBlockAccessClass{ "net/minecraft/world/IBlockAccess" };
};