#include "exobase.h"
// PC 0x005EA420  Xbox 0x00136200
CExoRand::CExoRand()
{
    m_pcExoRandInternal = new CExoRandInternal();
}
// PC 0x005EA490  Xbox 0x00136270
unsigned long CExoRand::Rand()
{
    return m_pcExoRandInternal->Rand();
}
// Dead code: not in the PC executable
CExoString CExoRand::GetString(unsigned short nLength)
{
    return m_pcExoRandInternal->GetString(nLength);
}
// Dead code: not in the PC executable
void CExoRand::SignalEvent()
{
    m_pcExoRandInternal->SignalEvent();
}
// Dead code: not in the PC executable
void CExoRand::SignalEvent(unsigned long nEvent)
{
    m_pcExoRandInternal->SignalEvent(nEvent);
}
// PC 0x005EA4A0  Xbox 0x00136280
CExoRand::~CExoRand()
{
    if (m_pcExoRandInternal != 0)
    {
        delete m_pcExoRandInternal;
        m_pcExoRandInternal = 0;
    }
}
