// BlockPos.cpp
#include "BlockPos.h"

BlockPos BlockPos::newObject(const Ripterms::Maths::Vector3d& vector, JNIEnv* env)
{
    if (!env) return BlockPos(nullptr, env);
    
    if (Ripterms::version.type == Ripterms::Version::MAJOR_1_19_4)
    {
        return BlockPos
        (
            env->NewObject
            (
                BlockPosClass.get_jclass(env),
                BlockPosClass.getMethodID("<init>"),
                (jint)std::floor(vector.x),
                (jint)std::floor(vector.y),
                (jint)std::floor(vector.z)
            ), env
        );
    }
    return BlockPos
    (
        env->NewObject
        (
            BlockPosClass.get_jclass(env),
            BlockPosClass.getMethodID("<init>"),
            (jdouble)vector.x,
            (jdouble)vector.y,
            (jdouble)vector.z
        ), env
    );
}

BlockPos BlockPos::newObject(int x, int y, int z, JNIEnv* env)
{
    if (!env) return BlockPos(nullptr, env);
    
    return BlockPos
    (
        env->NewObject
        (
            BlockPosClass.get_jclass(env),
            BlockPosClass.getMethodID("<init>"),
            (jint)x,
            (jint)y,
            (jint)z
        ), env
    );
}

int BlockPos::getX() const
{
    if (!instance) return 0;
    return env->CallIntMethod(instance, BlockPosClass.getMethodID("getX"));
}

int BlockPos::getY() const
{
    if (!instance) return 0;
    return env->CallIntMethod(instance, BlockPosClass.getMethodID("getY"));
}

int BlockPos::getZ() const
{
    if (!instance) return 0;
    return env->CallIntMethod(instance, BlockPosClass.getMethodID("getZ"));
}

BlockPos BlockPos::add(int x, int y, int z) const
{
    if (!instance) return BlockPos(env);
    return BlockPos(
        env->CallObjectMethod(
            instance,
            BlockPosClass.getMethodID("add"),
            (jint)x,
            (jint)y,
            (jint)z
        ),
        env
    );
}

BlockPos BlockPos::up(int n) const { return add(0, n, 0); }
BlockPos BlockPos::down(int n) const { return add(0, -n, 0); }
BlockPos BlockPos::north(int n) const { return add(0, 0, -n); }
BlockPos BlockPos::south(int n) const { return add(0, 0, n); }
BlockPos BlockPos::east(int n) const { return add(n, 0, 0); }
BlockPos BlockPos::west(int n) const { return add(-n, 0, 0); }

Ripterms::Maths::Vector3d BlockPos::toVector3d() const
{
    return Ripterms::Maths::Vector3d(
        static_cast<double>(getX()),
        static_cast<double>(getY()),
        static_cast<double>(getZ())
    );
}

bool BlockPos::equals(const BlockPos& other) const
{
    if (!instance || !other.instance) return false;
    return getX() == other.getX() && 
           getY() == other.getY() && 
           getZ() == other.getZ();
}