#include "Observer.h"
#include "Observable.h"

namespace Messages
{

// PC 0x004E96B0
void Observer::Unobserve(IObservable* a_pObservable)
{
    if (a_pObservable != NULL)
    {
        m_aObservables.Remove(a_pObservable);
        a_pObservable->RemoveObserver(this);
    }
}

// PC 0x004E96E0
void Observer::StopObserving(IObservable* a_pObservable)
{
    m_aObservables.Remove(a_pObservable);
    OnStopObserving(a_pObservable);
}

// PC 0x004E9710
Observer::Observer()
{
}

// PC 0x004E9730
void Observer::Observe(IObservable* a_pObservable)
{
    if (a_pObservable != NULL)
    {
        a_pObservable->AddObserver(this);
        if (m_aObservables.Find(a_pObservable) == -1)
        {
            m_aObservables.push_back(a_pObservable);
        }
    }
}

// PC 0x004E9860
Observer::~Observer()
{
    StopObservingAll();
}

}
