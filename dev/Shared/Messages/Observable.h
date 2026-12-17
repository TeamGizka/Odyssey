#ifndef OBSERVABLE_H
#define OBSERVABLE_H

#include "../BaseClasses/ECDynArray.h"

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

}

#endif // OBSERVABLE_H
