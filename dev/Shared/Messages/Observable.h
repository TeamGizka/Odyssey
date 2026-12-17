#ifndef OBSERVABLE_H
#define OBSERVABLE_H

#include "../BaseClasses/ECDynArray.h"
#include "Observer.h"

namespace Messages
{

class Message;
class Observer;

class IObservable
{
public:
    virtual ~IObservable()
    {
    }
    virtual void AddObserver(Observer* a_pObserver) = 0;
    virtual void RemoveObserver(Observer* a_pObserver) = 0;
    virtual void NotifyObservers(Message* a_pMessage) = 0;
};

class Observable : public IObservable
{
public:
    Observable()
        : m_pObservers(NULL)
    {
    }
    virtual ~Observable();

    virtual void AddObserver(Observer* a_pObserver);
    virtual void RemoveObserver(Observer* a_pObserver);
    virtual void NotifyObservers(Message* a_pMessage);

private:
    ECBase::ECDynArray<Observer*>* m_pObservers;
};

struct MessageType;

class MessageReceiver
{
public:
    virtual MessageType* GetType() const;
    virtual MessageReceiver* Clone() const;
    virtual void RegisterType();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();

private:
    void* m_pHandlers;
};

class MessageObserver : public MessageReceiver, public Observer
{
public:
    virtual ~MessageObserver();
    virtual void Notify(Message* a_pMessage);
};

}

#endif // OBSERVABLE_H
