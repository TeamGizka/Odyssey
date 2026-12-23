#include "guiingame.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientexoappinternal.h"
#include "serverexoapp.h"
#include "nwcanimbase.h"
#include "exotlktable.h"
#include "nwtlktable.h"
#include "guiingame.h"
#include "swparty.h"
#include "nwsplayer.h"
#include "nwccreature.h"
#include "nwcobject.h"
#include "worldtimer.h"
#ifdef _XBOX
#include "exoinput.h"
#endif
#include "nwcmodule.h"
#include "nwcarea.h"
#include "nwsarea.h"

#define BARK_MIN_SOUND_HEIGHT 0.5f
#define BARK_MAX_TIME_STEP 1.5f

// PC 0x00712BA0 GOG 0x00712460 Xbox 0x000EA150
CSWGuiBarkBubble::CSWGuiBarkBubble(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("barkbubble_x");
#else
    {
        CResRef cLayout("barkbubble_p");
        StartLoadFromLayout(cLayout);
    }
#endif
    InitControl(m_lblBarkText, "LBL_BARKTEXT", TRUE);
    StopLoadFromLayout();

    m_cInitialExtent = m_cExtent;
    m_fTimeLeft = 0.0f;
    m_pSoundSource = NULL;
    m_bSoundStarted = FALSE;
    m_bForceVisible = 0;
    m_nStartTime = 0;
    m_nBarkX = -1;
    m_nBarkY = -1;
}

// PC 0x00712CC0 GOG 0x00712580 Xbox 0x000EA0D0
CSWGuiBarkBubble::~CSWGuiBarkBubble()
{
    if (m_pSoundSource != NULL)
    {
        m_pSoundSource->Stop();
        delete m_pSoundSource;
        m_pSoundSource = NULL;
    }
}

// PC 0x00712D50 GOG 0x00712610 Xbox 0x000E98F0
void CSWGuiBarkBubble::SetBark(OBJECT_ID oidSpeaker,
                               const CExoString& sBarkText,
                               const CResRef& cSound, BOOL bForceVisible)
{
    SetExtent(m_cInitialExtent);
    OBJECT_ID oidPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
    CSWSPlayer* pPlayer =
        g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayer);
    OBJECT_ID oidPC = pPlayer->m_oidPCObject;
    OBJECT_ID oidClientPC =
        g_pAppManager->GetClientExoApp()->ServerToClientObjectId(oidPC);
    CSWCObject* pPlayerObject =
        g_pAppManager->GetClientExoApp()->GetGameObject(oidClientPC);
    CExoString sText(sBarkText);

    g_pSWTlkTable->ParseStr(sText, pPlayerObject, 0, 0);
    m_lblBarkText.m_cText.m_cParams.SetText(sText.CStr());

    int nBorderDim = m_lblBarkText.m_cBorder.m_cParams.GetBorderDim();
    int nHeight = m_lblBarkText.m_cText.GetIdealHeight() + nBorderDim * 2 + 10;
    CSWGuiExtent cExtent = m_cExtent;
    cExtent.m_nHeight = nHeight;
    if (m_nBarkX != -1)
        cExtent.m_nLeft = m_nBarkX;
    if (m_nBarkY != -1)
        cExtent.m_nTop = m_nBarkY;
#ifndef _XBOX
    float fScaleX = 1.0f;
    float fScaleY = 1.0f;
    if (g_pAppManager->GetClientExoApp()->GetSWGuiManager() != NULL)
    {
        fScaleX = (float)g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth / (float)g_nGUIWidth;
        fScaleY = (float)g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight / (float)g_nGUIHeight;
    }
    cExtent.m_nLeft = (int)(cExtent.m_nLeft * fScaleX);
    cExtent.m_nTop = (int)(cExtent.m_nTop * fScaleY);
#endif
    SetExtent(cExtent);

    m_bDeferredRemoval = 0;
    m_nExitState = 0;
    m_oidSpeaker = oidSpeaker;
    m_bForceVisible = bForceVisible;
    m_fTimeLeft = sText.GetLength() * 0.11f + 1.0f;

    if (m_pSoundSource != NULL)
    {
        m_pSoundSource->Stop();
        delete m_pSoundSource;
        m_pSoundSource = NULL;
    }
#ifdef _XBOX
    m_pSoundSource = new CExoStreamingSoundSource();
#else
    m_pSoundSource = new CExoStreamingSoundSource(TRUE);
#endif
    if (oidSpeaker != OBJECT_INVALID)
    {
        Vector vPosition = g_pAppManager->GetClientExoApp()
                               ->GetGameObject(oidSpeaker)
                               ->AsSWCObject()
                               ->m_vPosition;
        CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
        if (pModule != NULL && pModule->GetArea() != NULL)
        {
            CSWSArea* pServerArea = pModule->GetArea()->GetServerArea();
            if (pServerArea != NULL)
            {
                float fHeight = g_pAppManager->GetServerExoApp()->ComputeHeight(
                    pServerArea->GetResRef(), vPosition, FALSE);
                if (vPosition.m_fZ - fHeight < BARK_MIN_SOUND_HEIGHT)
                    vPosition.m_fZ = fHeight + BARK_MIN_SOUND_HEIGHT;
            }
        }
        m_pSoundSource->Set3D(TRUE);
        m_pSoundSource->SetReverbEnabled(FALSE);
        m_pSoundSource->SetPosition(vPosition);
    }
    m_pSoundSource->SetPriorityGroup(26);
    m_pSoundSource->SetVolume(CExoSound::CMAX_VOLUME);
#ifdef _XBOX
    m_bSoundStarted = m_pSoundSource->Play(cSound, 11, TRUE, 0, FALSE);
    if (!m_bSoundStarted)
        m_bSoundStarted = m_pSoundSource->Play(cSound, 4, TRUE, 0, FALSE);

    int nDebugOption = g_pExoInput->GetDebugOption();
    if (nDebugOption == 3)
    {
        m_pSoundSource->SetFixedVariance(1.5f);
    }
    else if (nDebugOption == 1)
    {
        m_pSoundSource->SetFixedVariance(0.75f);
    }
#else
    m_bSoundStarted = m_pSoundSource->Play(cSound, 8, TRUE, FALSE, FALSE);
    if (!m_bSoundStarted)
        m_bSoundStarted = m_pSoundSource->Play(cSound, 4, TRUE, FALSE, FALSE);
#endif
}

// PC 0x00712710 GOG 0x007129B0 Xbox 0x000E9C40
void CSWGuiBarkBubble::Pause()
{
    if (m_fTimeLeft > 0.0f || m_pSoundSource != NULL)
    {
        if (m_pSoundSource != NULL)
        {
            m_pSoundSource->Pause();
        }
        SetToBeRemoved(FALSE);
    }
}
// PC 0x00712770 GOG 0x00712A10 Xbox 0x000E9CA0
void CSWGuiBarkBubble::Resume()
{
    if (m_fTimeLeft > 0.0f || m_pSoundSource != NULL)
    {
        if (m_pSoundSource != NULL)
        {
            m_pSoundSource->Resume();
        }
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(this, 0, TRUE);
#else
        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(this, SWGUI_PANEL_MODE_OVERLAY, TRUE);
#endif
    }
}
// PC 0x007127C0 GOG 0x00712A60 Xbox 0x000E9CF0
void CSWGuiBarkBubble::StopBark(BOOL bStopSound)
{
    if (bStopSound)
    {
        if (m_pSoundSource != NULL)
        {
            m_pSoundSource->Stop();
            delete m_pSoundSource;
            m_pSoundSource = NULL;
        }
    }
    m_fTimeLeft = 0.0f;
    SetToBeRemoved(FALSE);
}
// PC 0x00712840 GOG 0x00712AE0 Xbox 0x000E9D70
void CSWGuiBarkBubble::Draw(float fElapsed)
{
    CSWGuiExtent cExtent = m_cInitialExtent;
    cExtent.m_nHeight = m_cExtent.m_nHeight;
    if (!g_pAppManager->GetClientExoApp()->GetInGameGui()->GetMiniMapVisible())
    {
        int nMarginX, nMarginY;
        m_pManager->GetSafeMargin(nMarginX, nMarginY);
        cExtent.m_nWidth = m_pManager->m_nWidth - 2 * nMarginX;
    }
    if (m_nBarkX != -1)
        cExtent.m_nLeft = m_nBarkX;
    if (m_nBarkY != -1)
        cExtent.m_nTop = m_nBarkY;
    if (g_pAppManager->GetClientExoApp()->GetCombatMode())
    {
        cExtent.m_nTop +=
            g_pAppManager->GetClientExoApp()->GetInGameGui()->GetInterfaceOffset();
    }
    SetExtent(cExtent);

    BOOL bShowBark = TRUE;
    if (m_oidSpeaker != OBJECT_INVALID)
    {
        CSWCCreature* pCharacter =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
        if (pCharacter != NULL)
        {
            Vector vPosition = pCharacter->m_vPosition;
            CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
            CSWCObject* pSpeaker = pClientExoApp->GetGameObject(m_oidSpeaker);
            if (pSpeaker == NULL || pSpeaker->AsSWCObject() == NULL)
            {
                bShowBark = FALSE;
            }
            else if (!m_bForceVisible)
            {
                Vector vDifference = vPosition - pSpeaker->AsSWCObject()->m_vPosition;
                bShowBark = vDifference * vDifference < BARK_DISTANCE_SQUARED;
            }
        }
    }

    if (m_pSoundSource != NULL && m_pSoundSource->IsPlaying())
    {
        if (bShowBark)
        {
            CSWGuiPanel::Draw(fElapsed);
            if (m_pManager->m_fGuiScale < BARK_MAX_TIME_STEP)
            {
                m_fTimeLeft -= m_pManager->m_fGuiScale;
            }
        }
        else
        {
            SetToBeRemoved(FALSE);
        }
    }
    else if (m_pSoundSource != NULL &&
             (m_pSoundSource->GetPlayFailed() || !m_bSoundStarted))
    {
        if (m_fTimeLeft > 0.0f && bShowBark)
        {
            CSWGuiPanel::Draw(fElapsed);
            if (m_pManager->m_fGuiScale < BARK_MAX_TIME_STEP)
            {
                m_fTimeLeft -= m_pManager->m_fGuiScale;
            }
        }
        else
        {
            SetToBeRemoved(FALSE);
        }
    }
    else
    {
        if (m_pSoundSource != NULL)
        {
            m_pSoundSource->Stop();
            delete m_pSoundSource;
            m_pSoundSource = NULL;
        }
        SetToBeRemoved(FALSE);
    }

    if (g_pAppManager->GetClientExoApp()->GetCombatMode())
    {
        m_cExtent.m_nTop -=
            g_pAppManager->GetClientExoApp()->GetInGameGui()->GetInterfaceOffset();
    }
}
// PC 0x00712B10 GOG 0x00712DB0 Xbox 0x000EA050
void CSWGuiBarkBubble::OnPanelAdded()
{
    m_nStartTime = (__int64)g_pAppManager->m_pClientExoApp->m_pcExoAppInternal
                       ->m_pPauseTimer->GetSnapshotTime() /
                   1000;
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}
// PC 0x00712B50 GOG 0x00712DF0 Xbox 0x000EA080
void CSWGuiBarkBubble::SetExtent(const CSWGuiExtent& cExtent)
{
    CSWGuiExtent cTextExtent;

    cTextExtent.m_nLeft = 5;
    cTextExtent.m_nTop = 5;
    cTextExtent.m_nWidth = cExtent.m_nWidth - 10;
    cTextExtent.m_nHeight = cExtent.m_nHeight - 10;
    m_lblBarkText.SetExtent(cTextExtent);
    CSWGuiPanel::SetExtent(cExtent);
}
