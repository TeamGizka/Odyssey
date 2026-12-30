#ifndef MESSAGEDISPATCHER_H
#define MESSAGEDISPATCHER_H

#include <deque>
#include "../Shared/BaseClasses/ECDynArray.h"
#include "MessageHandler.h"

namespace Messages
{

class MessageDispatcher
{
public:
    struct QueuedMessage
    {
        MessageReceiver* m_pReceiver;
        Message*         m_pMessage;
    };

    MessageDispatcher();

    // PC 0x004740B0
    static MessageDispatcher* GetInstance()
    {
        if (s_pInstance == NULL)
        {
            s_pInstance = new MessageDispatcher();
        }
        return s_pInstance;
    }

    void RegisterMessageType(MessageType* a_pType);
    bool HasHandler(MessageType* a_pReceiverType, MessageType* a_pMessageType);
    Private::MessageHandler* FindHandler(MessageType* a_pReceiverType, MessageType* a_pMessageType);
    bool Dispatch(MessageReceiver* a_pReceiver, const Message& a_Message);
    void AddHandler(MessageType* a_pReceiverType, MessageType* a_pMessageType, Private::MessageHandler* a_pHandler);
    void RemoveQueuedMessages(MessageReceiver* a_pReceiver);

    template <class T, class M, bool (T::*F)(const M&)>
    void RegisterHandler()
    {
        Private::MessageHandler* pHandler = new Private::MemberFunctionMessageHandler<T, M, F>();
        AddHandler(T::GetStaticType(), M::GetStaticType(), pHandler);
    }

    ECBase::ECDynArray<ECBase::ECDynArray<Private::MessageHandler*> > m_aHandlers;
    int                                                              m_nMessageTypeCount;
    std::deque<QueuedMessage>                                        m_aQueuedMessages;

    static MessageDispatcher* s_pInstance;
};

}

#endif // MESSAGEDISPATCHER_H
