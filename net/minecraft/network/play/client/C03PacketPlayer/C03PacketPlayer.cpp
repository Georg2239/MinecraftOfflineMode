// C03PacketPlayer.cpp
#include "C03PacketPlayer.h"

namespace Minecraft::Network::Packets {
    C03PacketPlayer C03PacketPlayer::Create(bool onGround, JNIEnv* env) {
        if (!env) env = Java::GetEnv();
        return C03PacketPlayer(
            env->NewObject(
                PacketClass.GetJClass(env),
                PacketClass.GetMethodID("<init>"),
                onGround ? JNI_TRUE : JNI_FALSE
            ),
            env
        );
    }

    Vector3d C03PacketPlayer::GetPosition() const {
        if (!IsValid()) return Vector3d();
        return Vector3d(
            GetEnv()->GetDoubleField(GetInstance(), PacketClass.GetFieldID("x")),
            GetEnv()->GetDoubleField(GetInstance(), PacketClass.GetFieldID("y")),
            GetEnv()->GetDoubleField(GetInstance(), PacketClass.GetFieldID("z"))
        );
    }

    void C03PacketPlayer::SetPositionAndRotation(const Vector3d& position, const Vector2d& rotation) const {
        if (!IsValid()) return;
        SetPosition(position);
        SetRotation(rotation);
        SetMoving(true);
        SetRotating(true);
    }

    bool C03PacketPlayer::IsMoving() const {
        if (!IsValid()) return false;
        return GetEnv()->GetBooleanField(
            GetInstance(), 
            PacketClass.GetFieldID("moving")
        ) == JNI_TRUE;
    }

    // Реализации остальных методов...
}