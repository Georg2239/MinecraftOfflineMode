// EntityLivingBase.cpp
#include "EntityLivingBase.h"

namespace Minecraft::Entity {
    float EntityLivingBase::GetHealth() const {
        if (!IsValid()) return 0.0f;
        return GetEnv()->GetFloatField(
            GetInstance(),
            LivingBaseClass.GetFieldID("health")
        );
    }

    void EntityLivingBase::SetPositionAndUpdate(const Vector3d& position) const {
        if (!IsValid()) return;
        
        JNIEnv* env = GetEnv();
        if (GameVersion::Current() == GameVersion::V1_7_10) {
            env->CallVoidMethod(
                GetInstance(),
                LivingBaseClass.GetMethodID("setPositionAndUpdate"),
                (jdouble)position.x,
                (jdouble)position.y,
                (jdouble)position.z
            );
        }
        else {
            Entity::SetPositionAndUpdate(position);
        }
    }

    void EntityLivingBase::SwingArm() const {
        if (!IsValid()) return;
        GetEnv()->CallVoidMethod(
            GetInstance(),
            LivingBaseClass.GetMethodID("swingArm")
        );
    }

    bool EntityLivingBase::HasPotionEffect(int effectId) const {
        if (!IsValid()) return false;
        return GetEnv()->CallBooleanMethod(
            GetInstance(),
            LivingBaseClass.GetMethodID("isPotionActive"),
            effectId
        ) == JNI_TRUE;
    }

    // Реализации остальных методов...
}