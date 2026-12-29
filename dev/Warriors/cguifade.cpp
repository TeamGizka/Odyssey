///////////////////////////////////////////////////////////////////////////////
//  cguifade.cpp
//
//  The full screen fade to and from a colour.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <d3d9.h>
#include "lti/dx9_state.h"
#include "cguifade.h"
#include "cguimanager.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "worldtimer.h"
#include "Lti/RenderSystem.h"

#include "Lti/RenderSystem.h"

// PC 0x0052B850
CGuiFade::CGuiFade(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    if (m_pManager == NULL)
    {
        m_pManager = g_pAppBase->GetGuiManager();
    }
    m_cExtent.m_nTop = 0;
    m_cExtent.m_nLeft = 0;
    m_cExtent.m_nWidth = m_pManager->m_nScreenWidth;
    m_cExtent.m_nHeight = m_pManager->m_nScreenHeight;
    ResetFade();
}

// PC 0x0052B3B0
void CGuiFade::ResetFade()
{
    m_fAlpha = 0.0f;
    m_vColor = Vector();
    m_fFadeStart = 0.0f;
    m_fFadeLength = 0.0f;
    m_fFadeElapsed = 0.0f;
    m_bFadeIn = FALSE;
    m_bFadeOutAndIn = FALSE;
    m_nFadeTime = (unsigned long)(g_pAppBase->GetPauseTimer()->GetSnapshotTime() / 1000);
}

// PC 0x0052B420
void CGuiFade::SetFade(BOOL bFadeIn, float fFadeStart, float fFadeLength, Vector vColor)
{
    m_vColor = vColor;
    if (fFadeLength == 0.0f)
    {
        if (bFadeIn)
        {
            SetAlpha(0.0f);
        }
        else
        {
            SetAlpha(1.0f);
        }
    }

    if (bFadeIn)
    {
        if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetPlayerCreature())
        {
            g_pAppBase->GetCampaign()->GetPlayerCreature()->UpdateHeartbeatFeedback();
        }
        SetWantsInput(FALSE);
    }
    else
    {
        if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetPlayerCreature())
        {
            g_pAppBase->GetCampaign()->GetPlayerCreature()->StopHeartbeatFeedback();
        }
        SetWantsInput(TRUE);
    }

    m_fFadeStart = fFadeStart;
    m_fFadeLength = fFadeLength;
    m_bFadeIn = bFadeIn;
    m_fFadeElapsed = 0.1f;
    m_nFadeTime = (unsigned long)(g_pAppBase->GetPauseTimer()->GetSnapshotTime() / 1000);
}

void CGuiFade::FadeOutAndIn(float fFadeStart, float fFadeLength, Vector vColor)
{
    m_bFadeOutAndIn = TRUE;
    SetFade(FALSE, fFadeStart, fFadeLength, vColor);
}

// PC 0x0052B560
BOOL CGuiFade::IsFadeDone()
{
    if (m_fFadeElapsed == 0.0f)
    {
        return TRUE;
    }
    return m_fFadeLength + m_fFadeStart < m_fFadeElapsed;
}

// PC 0x0052B5A0
void CGuiFade::Draw(float fElapsed)
{
    if (RenderSystem::r_settings.m_nAntiAliasing)
        Dx9State::SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, FALSE);

    CGuiPanel::Draw(fElapsed);

    if (RenderSystem::r_settings.m_nAntiAliasing)
        Dx9State::SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, TRUE);
}

// PC 0x0052B630
void CGuiFade::Update(float fElapsed)
{
    CGuiPanel::Update(fElapsed);

    unsigned long nTime = (unsigned long)(g_pAppBase->GetPauseTimer()->GetSnapshotTime() / 1000);
    unsigned long nDelta = nTime - m_nFadeTime;
    m_nFadeTime = nTime;

    if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_REWARD))
    {
        SetVisible(FALSE);
        m_bDrawControls = FALSE;
        return;
    }
    SetVisible(TRUE);
    m_bDrawControls = TRUE;

    float fDelta = nDelta * 0.001f;

    if (IsFadeDone())
    {
        if (m_bFadeOutAndIn)
        {
            m_bFadeOutAndIn = FALSE;
            SetFade(TRUE, 0.0f, m_fFadeLength, m_vColor);
        }
        else if (m_bFadeIn)
        {
            ResetFade();
            g_pAppBase->GetGuiManager()->EndFade();
        }
    }
    else if (m_fFadeElapsed > 0.0f)
    {
        if (fDelta < 5.0f)
        {
            m_fFadeElapsed += fDelta;
        }
        if (m_fFadeElapsed > m_fFadeStart)
        {
            float fPercent = (m_fFadeElapsed - m_fFadeStart) / m_fFadeLength;
            float fAlpha;
            if (m_bFadeIn)
            {
                fPercent = 1.0f - fPercent;
                if (0.0f > fPercent)
                {
                    fAlpha = 0.0f;
                }
                else
                {
                    fAlpha = fPercent;
                }
                if (m_fAlpha < fAlpha)
                {
                    fAlpha = m_fAlpha;
                }
            }
            else
            {
                if (1.0f < fPercent)
                {
                    fAlpha = 1.0f;
                }
                else
                {
                    fAlpha = fPercent;
                }
                if (m_fAlpha > fAlpha)
                {
                    fAlpha = m_fAlpha;
                }
            }
            SetAlpha(fAlpha);
        }
    }
}
