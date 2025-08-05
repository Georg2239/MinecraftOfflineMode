// ClientboundSetEntityDataPacket.cpp
#include "ClientboundSetEntityDataPacket.h"

int ClientboundSetEntityDataPacket::getEntityId() const
{
    if (!instance) return 0;
    return env->GetIntField(instance, ClientboundSetEntityDataPacketClass.getFieldID("entityId"));
}

jobject ClientboundSetEntityDataPacket::getDataItems() const
{
    if (!instance) return nullptr;
    return env->GetObjectField(instance, ClientboundSetEntityDataPacketClass.getFieldID("dataItems"));
}