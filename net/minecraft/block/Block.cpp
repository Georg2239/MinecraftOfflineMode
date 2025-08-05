// Block.cpp
#include "Block.h"

namespace Minecraft {
    Java::String Block::toString() const {
        if (!isValid()) return Java::String(env);
        return Java::String(
            env->CallObjectMethod(instance, ObjectClass.getMethodID("toString")), 
            env
        );
    }

    std::string Block::getName() const {
        if (!isValid()) return "invalid_block";
        
        if (MinecraftVersion::Current() == MinecraftVersion::V1_7_10) {
            Java::String name(
                env->GetObjectField(instance, BlockClass.getFieldID("unlocalizedName")),
                env
            );
            std::string result = name.toStdString();
            std::transform(result.begin(), result.end(), result.begin(), ::tolower);
            return result;
        }
        return toString().toStdString();
    }
}