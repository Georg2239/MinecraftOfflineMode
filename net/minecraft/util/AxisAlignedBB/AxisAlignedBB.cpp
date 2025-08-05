// AxisAlignedBB.cpp
#include "AxisAlignedBB.h"
#include <algorithm>

// ... (существующие методы get/set остаются без изменений)

double AxisAlignedBB::getXWidth() const
{
    return getMaxX() - getMinX();
}

double AxisAlignedBB::getZWidth() const
{
    return getMaxZ() - getMinZ();
}

double AxisAlignedBB::getHeight() const
{
    return getMaxY() - getMinY();
}

double AxisAlignedBB::getVolume() const
{
    return getXWidth() * getHeight() * getZWidth();
}

Ripterms::Maths::Vector3d AxisAlignedBB::getCenter() const
{
    return {
        (getMinX() + getMaxX()) / 2.0,
        (getMinY() + getMaxY()) / 2.0,
        (getMinZ() + getMaxZ()) / 2.0
    };
}

Ripterms::Maths::Vector3d AxisAlignedBB::getDimensions() const
{
    return {
        getXWidth(),
        getHeight(),
        getZWidth()
    };
}

bool AxisAlignedBB::contains(const Ripterms::Maths::Vector3d& point) const
{
    return point.x >= getMinX() && point.x <= getMaxX() &&
           point.y >= getMinY() && point.y <= getMaxY() &&
           point.z >= getMinZ() && point.z <= getMaxZ();
}

bool AxisAlignedBB::intersects(const AxisAlignedBB& other) const
{
    if (!instance || !other.instance) return false;
    
    return getMinX() <= other.getMaxX() && getMaxX() >= other.getMinX() &&
           getMinY() <= other.getMaxY() && getMaxY() >= other.getMinY() &&
           getMinZ() <= other.getMaxZ() && getMaxZ() >= other.getMinZ();
}

AxisAlignedBB AxisAlignedBB::expand(double x, double y, double z) const
{
    if (!instance) return AxisAlignedBB(env);
    
    jobject newAABB = env->NewObject(
        AxisAlignedBBClass.getClass(),
        AxisAlignedBBClass.getMethodID("<init>", "(DDDDDD)V"),
        getMinX() - x, getMinY() - y, getMinZ() - z,
        getMaxX() + x, getMaxY() + y, getMaxZ() + z
    );
    return AxisAlignedBB(newAABB, env);
}

AxisAlignedBB AxisAlignedBB::contract(double x, double y, double z) const
{
    return expand(-x, -y, -z);
}

AxisAlignedBB AxisAlignedBB::offset(double x, double y, double z) const
{
    if (!instance) return AxisAlignedBB(env);
    
    jobject newAABB = env->NewObject(
        AxisAlignedBBClass.getClass(),
        AxisAlignedBBClass.getMethodID("<init>", "(DDDDDD)V"),
        getMinX() + x, getMinY() + y, getMinZ() + z,
        getMaxX() + x, getMaxY() + y, getMaxZ() + z
    );
    return AxisAlignedBB(newAABB, env);
}