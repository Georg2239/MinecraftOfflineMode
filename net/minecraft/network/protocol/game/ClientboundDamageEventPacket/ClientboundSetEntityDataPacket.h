// ClientboundSetEntityDataPacket.h
#pragma once
#include "../../../Packet/Packet.h"

class ClientboundSetEntityDataPacket : public Packet //1.19+ only
{
public:
    using Packet::Packet;

    int getEntityId() const;
    jobject getDataItems() const;

protected:
    inline static Ripterms::JavaClassV2 ClientboundSetEntityDataPacketClass{ "net/minecraft/network/protocol/game/ClientboundSetEntityDataPacket" };
};