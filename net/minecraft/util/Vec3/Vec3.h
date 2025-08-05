// Vec3.h
#pragma once
#include "../../../../java/lang/Object/Object.h"
#include "../../../../Ripterms/Maths/Maths.h"

class Vec3 : public Object {
public:
    using Object::Object;
    
    // Основные методы доступа
    Ripterms::Maths::Vector3d getVector() const;
    void setVector(const Ripterms::Maths::Vector3d& vector);
    
    // Новые полезные методы
    double distanceTo(const Vec3& other) const;
    Vec3 addVector(double x, double y, double z) const;
    Vec3 normalize() const;
    double length() const;
    
    // Операторы
    bool operator==(const Vec3& other) const;
    bool operator!=(const Vec3& other) const;

protected:
    inline static Ripterms::JavaClassV2 Vec3Class{ "net/minecraft/util/Vec3" };
};