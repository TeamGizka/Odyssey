///////////////////////////////////////////////////////////////////////////////
//  cfloatyprogressbar.cpp
//
//  The floating health and chi bar over an object.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurrenderdx.h"
#include "cfloatyobjects.h"
#include "cfloatyconfig.h"
#include "cguimanager.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccreature.h"
#include "cplayercreature.h"
#include "artplaceable.h"
#include "artplaceablemesh.h"
#include "canimbase.h"
#include "resartplaceable.h"
#include "ccombat.h"
#include "ccombatstyles.h"

// The part of its model's scale a bar over a large creature is lifted by.
#define FLOATY_LARGE_MODEL_SCALE    0.8f
#define FLOATY_BAR_CHANGE_TIME      0.1f

// PC 0x0051A920
CFloatyProgressBarObject::CFloatyProgressBarObject(CFloatyProgressBar& cConfig)
    : CFloatyObject(cConfig.m_pObject)
{
    m_pProgressBar = new CPanelOneProgressBar(g_pAppBase->GetGuiManager());
    g_pAppBase->GetGuiManager()->AddPanel(m_pProgressBar, 0, TRUE);
    Config(cConfig);
    if (m_pObject->AsCCreature())
    {
        m_pProgressBar->SetCurValue(m_pObject->AsCCreature()->GetHealth(), 0.0f);
    }
}

// PC 0x0051A2D0
CFloatyProgressBarObject::~CFloatyProgressBarObject()
{
    g_pAppBase->GetGuiManager()->RemovePanel(m_pProgressBar);
    delete m_pProgressBar;
}

// PC 0x0051A350
void CFloatyProgressBarObject::Config(CFloatyProgressBar& cConfig)
{
    if (m_pObject->AsCCreature())
    {
        m_pProgressBar->SetMaxValue(m_pObject->AsCCreature()->GetHealthBase());
        m_pProgressBar->m_pbChi.SetMaxValue(m_pObject->AsCCreature()->GetChiBase());
    }
    else if (m_pObject->AsCArtPlaceable())
    {
        int nHitPoints = ((CResArtPlaceable*)m_pObject->AsCArtPlaceable()->m_pStaticCResObject)->m_nHitPoints;
        m_pProgressBar->SetMaxValue(nHitPoints);
    }
    m_fHeight = cConfig.GetStartHeight();
    if (m_pObject->AsCCreature())
    {
        if (m_pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetAnimationScale() > 1.0f)
        {
            m_fHeight = m_pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetAnimationScale() * m_fHeight * FLOATY_LARGE_MODEL_SCALE;
        }
        else
        {
            m_fHeight = m_pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetAnimationScale() * m_fHeight;
        }
    }
    SetHook(cConfig.GetHook());
}

// PC 0x0051A4C0
void CFloatyProgressBarObject::Update(unsigned __int64 nTime)
{
    Vector vPosition = m_pObject->GetCGameObject_Positional()->GetPosition();
    vPosition.m_fZ += m_fHeight;
    if (m_pObject->AsCCreature())
    {
        if (m_pObject->GetAnimBase())
        {
            m_pObject->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(GetHook().CStr(), &vPosition, NULL);
        }
        else
        {
            SetVisible(FALSE);
        }
    }

    Vector vScreen;
    Vector vLookDir = g_pAppBase->GetCampaign()->GetCamera()->GetLookDir();
    if ((vPosition - g_pAppBase->GetCampaign()->GetCamera()->GetPosition()) * vLookDir >= 0.0f)
    {
        vScreen = g_pAppBase->GetCampaign()->GetCamera()->MapToScreen(vPosition, true);
        vScreen.m_fX *= GUI_SCREEN_WIDTH;
        vScreen.m_fY *= GUI_SCREEN_HEIGHT;
    }
    else
    {
        vScreen.m_fX = (float)(2 * g_nScreenWidth);
    }
    CGuiExtent cExtent = m_pProgressBar->m_cExtent;
    cExtent.m_nLeft = (int)(vScreen.m_fX - cExtent.m_nWidth / 2);
    cExtent.m_nTop = (int)(vScreen.m_fY - cExtent.m_nHeight);
    m_pProgressBar->SetExtent(cExtent);

    if (m_pObject->AsCCreature())
    {
        m_pProgressBar->SetCurValue(m_pObject->AsCCreature()->GetHealth(), FLOATY_BAR_CHANGE_TIME);
        m_pProgressBar->SetMaxValue(m_pObject->AsCCreature()->GetHealthBase());
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        CStyleTreeStorage& cStyleTree = g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
        if (cStyleTree.GetShowOpponentChi(pPlayer->GetCurrentStyle()))
        {
            m_pProgressBar->GetChiBar()->SetEnabledFlag(TRUE);
            m_pProgressBar->m_pbChi.SetCurValue(m_pObject->AsCCreature()->GetChi(), FLOATY_BAR_CHANGE_TIME);
            m_pProgressBar->m_pbChi.SetMaxValue(m_pObject->AsCCreature()->GetChiBase());
            m_pProgressBar->m_pBackground->GetParams().SetFillImage("ui_ex_chbk2", FALSE);
        }
        else
        {
            m_pProgressBar->GetChiBar()->SetEnabledFlag(FALSE);
            m_pProgressBar->m_pBackground->GetParams().SetFillImage("ui_ex_chbk", FALSE);
        }
    }
    else if (m_pObject->AsCArtPlaceable())
    {
        CArtPlaceable* pArtPlaceable = m_pObject->AsCArtPlaceable();
        m_pProgressBar->SetCurValue(pArtPlaceable->m_nHealth, FLOATY_BAR_CHANGE_TIME);
        m_pProgressBar->SetHealthBarImage("green");
        m_pProgressBar->GetChiBar()->SetEnabledFlag(FALSE);
    }
}

// PC 0x0051A8F0
void CFloatyProgressBarObject::SetVisible(BOOL bVisible)
{
    if (m_pProgressBar)
    {
        m_pProgressBar->SetVisible(bVisible);
    }
}

// PC 0x0051A910
CGuiExtent& CFloatyProgressBarObject::GetExtent()
{
    return m_pProgressBar->m_cExtent;
}
