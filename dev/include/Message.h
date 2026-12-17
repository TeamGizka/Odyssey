#ifndef MESSAGE_H
#define MESSAGE_H

#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/Messages/Observable.h"

namespace Messages
{


struct MessageType
{
    MessageType(MessageType* a_pBase = NULL)
        : m_pBase(a_pBase)
    {
    }

    int          m_nId;
    MessageType* m_pBase;
};

inline MessageType* MessageObserver::GetStaticType()
{
    static MessageType s_Type(MessageReceiver::GetStaticType());
    return &s_Type;
}

// PC 0x00402A90
inline void MessageObserver::RegisterType()
{
    if (GetStaticType()->m_nId == -1)
    {
        MessageReceiver::RegisterType();
        MessageObserver::RegisterMessageHandlers();
    }
}

class Message
{
public:
    Message();
    Message(const Message& a_Message);
    virtual MessageType* GetType() const;
    virtual Message* Clone() const = 0;
    virtual void RegisterType() const {}
    virtual void OnDispatched() {}
    virtual ~Message();
    virtual bool IsDuplicate(const Message* a_pMessage) const { return false; }

    static MessageType* GetStaticType()
    {
        return &s_Type;
    }

    static int s_nMessageCount;
    static MessageType s_Type;
};

class GameMessage : public Message
{
public:
    static MessageType* GetStaticType()
    {
        static MessageType s_Type(Message::GetStaticType());
        return &s_Type;
    }

    virtual void RegisterType() const
    {
        if (GetStaticType()->m_nId == -1)
        {
            Message::RegisterType();
        }
    }
    virtual const ECBase::ECString& GetName() const = 0;
};

bool Send(const Message& a_Message, MessageReceiver* a_pReceiver);

}

#endif // MESSAGE_H
