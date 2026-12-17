#ifndef COPTIONS_H
#define COPTIONS_H

#include "../SmartData/Attribute.h"

class CClientOptions
{
public:
    unsigned char m_aOptions[216];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrShowPartyDamageNumbers;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrShowHostileDamageNumbers;
    unsigned char m_aOptionsMiddle[32];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrLocale;
    unsigned char m_aOptionsAfterLocale[1332];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrShowStrRefs;
    unsigned char m_aOptionsTail[700];
};

extern CClientOptions* g_pClientOptions;

#endif // COPTIONS_H
