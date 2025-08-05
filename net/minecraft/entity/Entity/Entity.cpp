// Entity.cpp
#include "Entity.h"

namespace Minecraft::Entity {
    Vector3d Entity::GetPosition() const {
        if (!IsValid()) return Vector3d();
        
        JNIEnv* env = GetEnv();
        if (GameVersion::Current() >= GameVersion::V1_12) {
            Java::Object posVec(
                env->GetObjectField(GetInstance(), 
                EntityClass.GetFieldID("positionVec")),
                env
            );
            return Vector3d::FromJavaObject(posVec);
        }
        else {
            return Vector3d(
                env->GetDoubleField(GetInstance(), EntityClass.GetFieldID("posX")),
                env->GetDoubleField(GetInstance(), EntityClass.GetFieldID("posY")),
                env->GetDoubleField(GetInstance(), EntityClass.GetFieldID("posZ"))
            );
        }
    }

    Vector3d Entity::GetInterpolatedPosition(float partialTicks) const {
        return GetLastTickPosition() + (GetPosition() - GetLastTickPosition()) * partialTicks;
    }

    void Entity::SetMotion(const Vector3d& motion) const {
        if (!IsValid()) return;
        
        JNIEnv* env = GetEnv();
        if (GameVersion::Current() >= GameVersion::V1_12) {
            Java::Object motionObj(
                env->GetObjectField(GetInstance(), 
                EntityClass.GetFieldID("motion")),
                env
            );
            Vector3d::ToJavaObject(motion, motionObj);
        }
        else {
            env->SetDoubleField(GetInstance(), EntityClass.GetFieldID("motionX"), motion.x);
            env->SetDoubleField(GetInstance(), EntityClass.GetFieldID("motionY"), motion.y);
            env->SetDoubleField(GetInstance(), EntityClass.GetFieldID("motionZ"), motion.z);
        }
    }

    // Реализации остальных методов...
}