#include "S19PacketEntityVelocity.h"

int S19PacketEntityVelocity::getEntityId() const
{
    if (!instance) return 0;
    return env->GetIntField(instance, S19PacketEntityVelocityClass.getFieldID("entityId"));
}

short S19PacketEntityVelocity::getVelocityX() const
{
    if (!instance) return 0;
    return env->GetShortField(instance, S19PacketEntityVelocityClass.getFieldID("motionX"));
}

short S19PacketEntityVelocity::getVelocityY() const
{
    if (!instance) return 0;
    return env->GetShortField(instance, S19PacketEntityVelocityClass.getFieldID("motionY"));
}

short S19PacketEntityVelocity::getVelocityZ() const
{
    if (!instance) return 0;
    return env->GetShortField(instance, S19PacketEntityVelocityClass.getFieldID("motionZ"));
}