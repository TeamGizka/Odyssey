///////////////////////////////////////////////////////////////////////////////
//  cpanelstyleflash.cpp
//
//  The flash that shows the style the player just took.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpanelstyleflash.h"
#include "cguimanager.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "ccreatureappearance.h"
#include "canimbase.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurcamera.h"

#define STYLE_FLASH_SIZE            100
#define STYLE_FLASH_MOVE_TIME       0.5f

// PC 0x00586730
CPanelStyleFlash::CPanelStyleFlash(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("styleflash");
    StopLoadFromLayout();
}

// PC 0x00586820
void CPanelStyleFlash::Flash(CResRef cIcon, CGuiExtent cExtent)
{
    BOOL bVisible = FALSE;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    Vector vPosition = pPlayer->m_cPositional.m_vPosition;
    vPosition.m_fZ += pPlayer->m_pAppearance->GetHeight();

    Vector vLook = g_pAppBase->GetCampaign()->m_pCamera->GetLookDir();
    Vector vDirection = vPosition - g_pAppBase->GetCampaign()->m_pCamera->GetPosition();
    if (vLook * vDirection >= 0.0f)
    {
        CAnimBase* pAnimBase = pPlayer->GetAnimBase();
        if (pAnimBase != NULL)
        {
            Gob* pModel = pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
            if (pModel != NULL)
            {
                CAurScene* pScene = pModel->GetScene();
                if (pScene != NULL)
                {
                    CHitInfo cHitInfo(CHitInfo::HIT_STATIC, 0);
                    if (!pScene->HitCheck(g_pAppBase->GetCampaign()->m_pCamera->GetPosition(), vPosition, NULL, &cHitInfo))
                    {
                        bVisible = TRUE;
                    }
                }
            }
        }
    }

    if (bVisible)
    {
        CCampaign* pCampaign = g_pAppBase->GetCampaign();
        vPosition = pCampaign->m_pCamera->MapToScreen(vPosition, TRUE);
        vPosition.m_fX *= GUI_SCREEN_WIDTH;
        vPosition.m_fY *= GUI_SCREEN_HEIGHT;
        CGuiExtent cTarget;
        cTarget.m_nLeft = (int)(vPosition.m_fX - STYLE_FLASH_SIZE / 2);
        cTarget.m_nTop = (int)(vPosition.m_fY - STYLE_FLASH_SIZE / 2);
        cTarget.m_nWidth = STYLE_FLASH_SIZE;
        cTarget.m_nHeight = STYLE_FLASH_SIZE;
        m_cEventScheduler.AddEventMove(cExtent, cTarget, STYLE_FLASH_MOVE_TIME, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_cEventScheduler.AddEventFade(0.5f, 0.5f, 0.5f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_cEventScheduler.AddEventFade(0.5f, 0.1f, 0.05f, 0.3f, 0.2f, GUI_EVENT_TYPE_APPEND);
        m_fAlpha = 0.5f;
        SetBackground(cIcon);
    }
    else
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_STYLE_FLASH);
    }
}
