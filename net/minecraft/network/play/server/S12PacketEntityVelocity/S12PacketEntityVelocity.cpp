// S12PacketEntityVelocity.cpp
#include "S12PacketEntityVelocity.h"

namespace Minecraft::Network::Packets {
    Vector3d S12PacketEntityVelocity::GetMotion() const {
        if (!IsValid()) return Vector3d();
        return Vector3d(
            GetEnv()->GetIntField(GetInstance(), PacketClass.GetFieldID("motionX")),
            GetEnv()->GetIntField(GetInstance(), PacketClass.GetFieldID("motionY")),
            GetEnv()->GetIntField(GetInstance(), PacketClass.GetFieldID("motionZ"))
        );
    }

    void S12PacketEntityVelocity::SetMotion(const Vector3d& motion) const {
        if (!IsValid()) return;
        GetEnv()->SetIntField(GetInstance(), PacketClass.GetFieldID("motionX"), static_cast<jint>(motion.x));
        GetEnv()->SetIntField(GetInstance(), PacketClass.GetFieldID("motionY"), static_cast<jint>(motion.y));
        GetEnv()->SetIntField(GetInstance(), PacketClass.GetFieldID("motionZ"), static_cast<jint>(motion.z));
    }

    S12PacketEntityVelocity S12PacketEntityVelocity::Create(int entityId, const Vector3d& motion, JNIEnv* env) {
        if (!env) env = Java::GetEnv();
        
        jobject packetObj = env->NewObject(
            PacketClass.GetJClass(env),
            PacketClass.GetMethodID("<init>"),
            static_cast<jint>(entityId),
            static_cast<jint>(motion.x),
            static_cast<jint>(motion.y),
            static_cast<jint>(motion.z)
        );
        
        return S12PacketEntityVelocity(packetObj, env);
    }

    int S12PacketEntityVelocity::GetEntityId() const {
        if (!IsValid()) return 0;
        return GetEnv()->GetIntField(
            GetInstance(), 
            PacketClass.GetFieldID("entityID")
        );
    }
}