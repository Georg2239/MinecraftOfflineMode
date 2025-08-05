// AxisAlignedBB.h
#pragma once
#include "../../../../java/lang/Object/Object.h"
#include "../../../../Ripterms/Maths/Maths.h"

class AxisAlignedBB : public Object
{
public:
    using Object::Object;
    
    // Основные методы доступа
    double getMinX() const;
    double getMinY() const;
    double getMinZ() const;
    double getMaxX() const;
    double getMaxY() const;
    double getMaxZ() const;

    void setMinX(double value);
    void setMinY(double value);
    void setMinZ(double value);
    void setMaxX(double value);
    void setMaxY(double value);
    void setMaxZ(double value);

    // Геометрические расчеты
    double getXWidth() const;
    double getZWidth() const;
    double getHeight() const;
    double getVolume() const;
    Ripterms::Maths::Vector3d getCenter() const;
    Ripterms::Maths::Vector3d getDimensions() const;

    // Операции с AABB
    bool contains(const Ripterms::Maths::Vector3d& point) const;
    bool intersects(const AxisAlignedBB& other) const;
    AxisAlignedBB expand(double x, double y, double z) const;
    AxisAlignedBB contract(double x, double y, double z) const;
    AxisAlignedBB offset(double x, double y, double z) const;

protected:
    inline static Ripterms::JavaClassV2 AxisAlignedBBClass{ "net/minecraft/util/AxisAlignedBB" };
};