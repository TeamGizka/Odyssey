#ifndef MESSAGEHANDLER_H
#define MESSAGEHANDLER_H

#include "../include/Message.h"

namespace Messages
{

namespace Private
{

class MessageHandler
{
public:
    MessageHandler() {}
    virtual ~MessageHandler() {}
    virtual bool HandleMessage(MessageReceiver* a_pReceiver, const Message& a_Message) = 0;

    MessageHandler* m_pNext;
};

template <class T, class M, bool (T::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler
{
public:
    MemberFunctionMessageHandler()
        : m_pFunction(F)
    {
    }

    virtual bool HandleMessage(MessageReceiver* a_pReceiver, const Message& a_Message)
    {
        return (static_cast<T*>(a_pReceiver)->*m_pFunction)(static_cast<const M&>(a_Message));
    }

    bool (T::*m_pFunction)(const M&);
};

}

}

#include "MessageDispatcher.h"

#endif // MESSAGEHANDLER_H
