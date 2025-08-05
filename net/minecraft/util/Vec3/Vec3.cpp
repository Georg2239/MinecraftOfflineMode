// Vec3.cpp
#include "Vec3.h"
#include <cmath>

Ripterms::Maths::Vector3d Vec3::getVector() const
{
    if (!instance) return {};
    return {
        env->GetDoubleField(instance, Vec3Class.getFieldID("xCoord")),
        env->GetDoubleField(instance, Vec3Class.getFieldID("yCoord")),
        env->GetDoubleField(instance, Vec3Class.getFieldID("zCoord"))
    };
}

void Vec3::setVector(const Ripterms::Maths::Vector3d& vector)
{
    if (!instance) return;
    env->SetDoubleField(instance, Vec3Class.getFieldID("xCoord"), vector.x);
    env->SetDoubleField(instance, Vec3Class.getFieldID("yCoord"), vector.y);
    env->SetDoubleField(instance, Vec3Class.getFieldID("zCoord"), vector.z);
}

double Vec3::distanceTo(const Vec3& other) const 
{
    if (!instance || !other.instance) return 0.0;
    auto thisVec = getVector();
    auto otherVec = other.getVector();
    return std::sqrt(
        std::pow(thisVec.x - otherVec.x, 2) +
        std::pow(thisVec.y - otherVec.y, 2) + 
        std::pow(thisVec.z - otherVec.z, 2)
    );
}

Vec3 Vec3::addVector(double x, double y, double z) const
{
    if (!instance) return Vec3(env);
    jobject newVec = env->NewObject(
        Vec3Class.getClass(), 
        Vec3Class.getMethodID("<init>", "(DDD)V"),
        env->GetDoubleField(instance, Vec3Class.getFieldID("xCoord")) + x,
        env->GetDoubleField(instance, Vec3Class.getFieldID("yCoord")) + y,
        env->GetDoubleField(instance, Vec3Class.getFieldID("zCoord")) + z
    );
    return Vec3(newVec, env);
}

double Vec3::length() const
{
    if (!instance) return 0.0;
    auto vec = getVector();
    return std::sqrt(vec.x*vec.x + vec.y*vec.y + vec.z*vec.z);
}

Vec3 Vec3::normalize() const
{
    double len = length();
    if (len == 0.0) return Vec3(env);
    return addVector(-getVector().x, -getVector().y, -getVector().z);
}

bool Vec3::operator==(const Vec3& other) const
{
    if (!instance || !other.instance) return false;
    auto thisVec = getVector();
    auto otherVec = other.getVector();
    return thisVec.x == otherVec.x && 
           thisVec.y == otherVec.y && 
           thisVec.z == otherVec.z;
}

bool Vec3::operator!=(const Vec3& other) const
{
    return !(*this == other);
}