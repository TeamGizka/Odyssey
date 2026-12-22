#include "exobase.h"
// PC 0x00635E10 GOG 0x00635D00 Xbox 0x0014A6A0
CExoRand::CExoRand()
{
    m_pcExoRandInternal = new CExoRandInternal();
}
// PC 0x00635E80 GOG 0x00635D70 Xbox 0x0014A6D0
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
// PC 0x00635E90 GOG 0x00635D80 Xbox 0x0014A6E0
CExoRand::~CExoRand()
{
    if (m_pcExoRandInternal != 0)
    {
        delete m_pcExoRandInternal;
        m_pcExoRandInternal = 0;
    }
}
