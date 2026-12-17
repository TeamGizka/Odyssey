#include "MessageDispatcher.h"
#include "Logging.h"

namespace Messages
{

MessageDispatcher* MessageDispatcher::s_pInstance = NULL;

// PC 0x004D7F20
void MessageDispatcher::RegisterMessageType(MessageType* a_pType)
{
    if (a_pType->m_nId == -1)
    {
        a_pType->m_nId = m_nMessageTypeCount++;
    }
}

// PC 0x004D8230
bool MessageDispatcher::HasHandler(MessageType* a_pReceiverType, MessageType* a_pMessageType)
{
    if (a_pReceiverType->m_nId >= 0 && a_pMessageType->m_nId >= 0)
    {
        if ((unsigned int)a_pReceiverType->m_nId < m_aHandlers.GetSize() &&
            (unsigned int)a_pMessageType->m_nId < m_aHandlers.GetAt(a_pReceiverType->m_nId).GetSize() &&
            m_aHandlers.GetAt(a_pReceiverType->m_nId).GetAt(a_pMessageType->m_nId) != NULL)
        {
            return true;
        }
    }
    return false;
}

// PC 0x004D82A0
Private::MessageHandler* MessageDispatcher::FindHandler(MessageType* a_pReceiverType, MessageType* a_pMessageType)
{
    for (MessageType* pMessageType = a_pMessageType; pMessageType != NULL; pMessageType = pMessageType->m_pBase)
    {
        for (MessageType* pReceiverType = a_pReceiverType; pReceiverType != NULL; pReceiverType = pReceiverType->m_pBase)
        {
            if (HasHandler(pReceiverType, pMessageType))
            {
                return m_aHandlers[pReceiverType->m_nId][pMessageType->m_nId];
            }
        }
    }
    return NULL;
}

// PC 0x004D8330
bool MessageDispatcher::Dispatch(MessageReceiver* a_pReceiver, const Message& a_Message)
{
    MessageType* pReceiverType = a_pReceiver->GetType();
    MessageType* pMessageType = a_Message.GetType();
    if (a_pReceiver->IsEnabled())
    {
        Private::MessageHandler* pHandler = FindHandler(pReceiverType, pMessageType);
        if (pHandler != NULL)
        {
            return pHandler->HandleMessage(a_pReceiver, a_Message);
        }
    }
    return false;
}

// PC 0x004D9170
MessageDispatcher::MessageDispatcher()
    : m_nMessageTypeCount(0)
{
}

// PC 0x004D9190
void MessageDispatcher::AddHandler(MessageType* a_pReceiverType, MessageType* a_pMessageType, Private::MessageHandler* a_pHandler)
{
    if (a_pReceiverType->m_nId == -1)
    {
        m_aHandlers.Add(ECBase::ECDynArray<Private::MessageHandler*>());
        a_pReceiverType->m_nId = m_aHandlers.GetSize() - 1;
    }
    RegisterMessageType(a_pMessageType);
    ECBase::ECDynArray<Private::MessageHandler*>& aHandlers = m_aHandlers[a_pReceiverType->m_nId];
    if ((unsigned int)a_pMessageType->m_nId >= aHandlers.GetSize())
    {
        aHandlers.SetSize(a_pMessageType->m_nId + 1);
    }
    if (aHandlers[a_pMessageType->m_nId] == NULL)
    {
        aHandlers[a_pMessageType->m_nId] = a_pHandler;
    }
    else
    {
        EC_LOG(EC::LogType_Error, L"MessageDispatcher - Handler already registered!");
    }
}

}
