///////////////////////////////////////////////////////////////////////////////
//  chint.cpp
//
//  A hint posted to the hint system.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "chint.h"
#include "chintsystem.h"

// PC 0x00459390
CHint::CHint()
{
    m_nStrRef = 0;
    m_fDelay = 0.0f;
}

// PC 0x004593A0
CHint::~CHint()
{
    CHintSystem cHintSystem;
    cHintSystem.RemoveFromQueue(this);
}

// PC 0x00459400
void CHint::Post(float fDelay)
{
    m_fDelay = fDelay;
    CHintSystem cHintSystem;
    cHintSystem.AddToQueue(this);
}
