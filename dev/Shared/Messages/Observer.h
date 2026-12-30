#ifndef OBSERVER_H
#define OBSERVER_H

#include "../BaseClasses/ECDynArray.h"

namespace Messages
{

class Message;
class IObservable;

class Observer
{
public:
    Observer();

    virtual void Notify(Message* a_pMessage) = 0;
    virtual void OnStopObserving(IObservable* a_pObservable)
    {
    }
    virtual ~Observer();

    void Observe(IObservable* a_pObservable);
    void Unobserve(IObservable* a_pObservable);
    void StopObserving(IObservable* a_pObservable);
    void StopObservingAll();

protected:
    ECBase::ECDynArray<IObservable*> m_aObservables;
};

}

#endif // OBSERVER_H
