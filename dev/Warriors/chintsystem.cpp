///////////////////////////////////////////////////////////////////////////////
//  chintsystem.cpp
//
//  The hints that wait to be shown, one after the other.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "chintsystem.h"
#include "chint.h"
#include "cpanelhint.h"
#include "cguimanager.h"
#include "cappbase.h"

// The hint panel fades in and out over this many seconds.
#define HINT_FADE_TIME      0.75f

CExoArrayList<CHint*> CHintSystem::m_HintQueue;

// PC 0x00459460
CHintSystem::CHintSystem()
{
}

// PC 0x00459470
CHintSystem::~CHintSystem()
{
}

// PC 0x00459630
void CHintSystem::Clean()
{
    if (m_HintQueue.num > 0)
    {
        while (m_HintQueue.num > 0)
        {
            CHint* pHint = m_HintQueue.element[0];
            m_HintQueue.DelIndex(0);
            delete pHint;
        }
        Update(0.0f);
    }
}

// PC 0x004594A0
void CHintSystem::Update(float fElapsed)
{
    CPanelHint* pPanel = (CPanelHint*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_HINT);
    if (m_HintQueue.num <= 0)
    {
        if (pPanel)
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_HINT);
        }
        return;
    }
    CHint* pHint = m_HintQueue.element[0];
    float fBefore = pHint->m_fDelay;
    float fDelay = fBefore - fElapsed;
    pHint->m_fDelay = fDelay;
    if (fDelay < 0.0f)
    {
        delete pHint;
        return;
    }
    if (!pPanel)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_HINT, 0);
        pPanel = (CPanelHint*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_HINT);
        pPanel->Fade(TRUE, HINT_FADE_TIME);
    }
    pPanel->SetHintText(pHint->m_nStrRef);
    if (fBefore > HINT_FADE_TIME && fDelay < HINT_FADE_TIME && m_HintQueue.num == 1)
    {
        pPanel->Fade(FALSE, HINT_FADE_TIME);
    }
}

// PC 0x004596F0
void CHintSystem::AddToQueue(CHint* pHint)
{
    if (pHint)
    {
        m_HintQueue.Add(pHint);
    }
}

// PC 0x00459710
void CHintSystem::RemoveFromQueue(CHint* pHint)
{
    if (pHint)
    {
        m_HintQueue.Remove(pHint);
    }
}
