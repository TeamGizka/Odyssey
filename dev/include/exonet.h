#ifndef EXONET_H
#define EXONET_H

typedef int BOOL;

#define CEXONET_MAX_MESSAGE_LENGTH 960

class CExoNet
{
public:
    static const unsigned long CONNECTIONID_INVALIDID;
    static const unsigned long CONNECTIONID_BROADCAST;
    static const int CONNECTIONS_MAXIMUM;
    static const unsigned long PROTOCOL_UDP;
    static const unsigned long PROTOCOL_ADDRTRANSLATE;
    static const unsigned long MAX_MESSAGE_LENGTH;
    static const unsigned long MIN_DESIRED_MESSAGE_LENGTH;
    static const unsigned long FRAME_HEADER_LENGTH;
    static const unsigned long FRAME_CRC_INCREMENT;
    static const unsigned long MESSAGETYPE_DATA;
    static const unsigned long MESSAGETYPE_ACK;
    static const unsigned long MESSAGETYPE_NAK;
    static const unsigned long MAX_NETADDRESS_CLEARTIME;
    static const unsigned long PORT_INVALIDPORT;
    static const unsigned long ADDRESS_TRANSLATION_PENDING;
    static const unsigned long INSTANCE_CLIENT;
    static const unsigned long INSTANCE_SERVER;
};

#endif
