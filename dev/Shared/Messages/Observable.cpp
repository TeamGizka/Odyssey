#include "Observable.h"
#include "Observer.h"

namespace Messages
{

// PC 0x004C4E40
Observable::~Observable()
{
    if (m_pObservers != NULL)
    {
        for (unsigned int i = 0; i != m_pObservers->size(); i++)
        {
            (*m_pObservers)[i]->StopObserving(this);
        }
        delete m_pObservers;
        m_pObservers = NULL;
    }
}

// PC 0x004C4F10
void Observable::RemoveObserver(Observer* a_pObserver)
{
    if (m_pObservers != NULL)
    {
        m_pObservers->Remove(a_pObserver);
    }
}

// PC 0x004C4F30
void Observable::NotifyObservers(Message* a_pMessage)
{
    if (m_pObservers != NULL)
    {
        ECBase::ECDynArray<Observer*> aObservers(*m_pObservers);
        for (unsigned int i = 0; i != aObservers.size(); i++)
        {
            aObservers[i]->Notify(a_pMessage);
        }
    }
}

// PC 0x004C4FE0
void Observable::AddObserver(Observer* a_pObserver)
{
    if (a_pObserver != NULL)
    {
        if (m_pObservers == NULL)
        {
            m_pObservers = new ECBase::ECDynArray<Observer*>();
        }
        ECBase::ECDynArray<Observer*>* pObservers = m_pObservers;
        if (pObservers->Find(a_pObserver) == -1)
        {
            pObservers->push_back(a_pObserver);
        }
    }
}

}
