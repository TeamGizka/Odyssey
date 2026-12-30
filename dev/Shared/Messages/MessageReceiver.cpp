#include "Observable.h"
#include "MessageDispatcher.h"

namespace Messages
{

// PC 0x004E98C0
MessageReceiver::MessageReceiver()
    : m_bEnabled(true)
{
}

// PC 0x004E98D0
MessageReceiver::MessageReceiver(const MessageReceiver& a_Receiver)
{
}

// PC 0x004E98E0
MessageType* MessageReceiver::GetType() const
{
    return GetStaticType();
}

// PC 0x004E98F0
MessageReceiver::~MessageReceiver()
{
    MessageDispatcher::GetInstance()->RemoveQueuedMessages(this);
}

}
