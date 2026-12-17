#include "Message.h"
#include "MessageDispatcher.h"
#include "Logging.h"

namespace Messages
{

// PC 0x004D1FC0
ECBase::ECString GetMessageClassName(const ECBase::ECString& a_sName)
{
    ECBase::ECString sClassName(a_sName);
    if (sClassName.Right(7) != L"Message")
    {
        sClassName += L"Message";
    }
    return sClassName;
}

// PC 0x004D2070
Message::Message()
{
    s_nMessageCount++;
}

// PC 0x004D2080
Message::Message(const Message& a_Message)
{
    s_nMessageCount++;
}

// PC 0x004D20A0
Message::~Message()
{
    s_nMessageCount--;
}

// PC 0x004D20B0
MessageType* Message::GetType() const
{
    return &s_Type;
}
//
//
//
//
//
//
// PC 0x004D20C0
bool Send(const Message& a_Message, MessageReceiver* a_pReceiver)
{
    if (a_pReceiver != NULL)
    {
        return MessageDispatcher::GetInstance()->Dispatch(a_pReceiver, a_Message);
    }
    EC_LOG(EC::LogType_Error, L"SendMessage - target receiver is NULL");
    return false;
}

}
