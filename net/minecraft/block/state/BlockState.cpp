// BlockState.cpp
#include "BlockState.h"

namespace Minecraft {
    Block BlockState::getBlock() const {
        if (!isValid()) return Block(env);
        return Block(
            env->CallObjectMethod(instance, BlockStateClass.getMethodID("getBlock")),
            env
        );
    }
}