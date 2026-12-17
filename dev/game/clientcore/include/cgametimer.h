#ifndef CGAMETIMER_H
#define CGAMETIMER_H

class IClock
{
public:
    virtual ~IClock();
    virtual void Start();
    virtual void Stop();
    virtual unsigned int GetElapsedMilliseconds() const;
};

class CGameTimer
{
public:
    unsigned char m_aTimerState[184];
    IClock*       m_pClock;
};

class LodManager
{
public:
    unsigned char m_aLodState[600];
    bool          m_bForceLowDetail;
};

CGameTimer* GetGameTimer();
LodManager* GetLodManager();

#endif // CGAMETIMER_H
