#include "exosound.h"
#include "../CommonInclude/exoresman.h"
#include "../CommonInclude/lip.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/ccampaign.h"
#include "../Warriors/CCreature.h"
// The memory manager's mark of a freed block
#define FREED_MEMORY 0xFEEEFEEE

// PC 0x006763C0
CSoundCue::CSoundCue()
{
    m_nSpeakerId = CObjectId::INVALID_OID.GetId();
    m_sLip = "";
    m_nLanguage = 0;
    m_pNextLip = NULL;
    m_pNextBip = NULL;
    m_bNextLip = FALSE;
    Init();
}

// PC 0x006766E0
CSoundCue::~CSoundCue()
{
    Stop(TRUE);
    delete m_pLip;
    delete m_pBip;
    if (m_bNextLip)
    {
        delete m_pNextLip;
        delete m_pNextBip;
    }
}

// PC 0x00676110
void CSoundCue::Init()
{
    m_pSource = NULL;
    m_pSoundBank = NULL;
    m_pCue = NULL;
    m_nCue = -1;
    m_bStarting = FALSE;
    m_bMuted = FALSE;
    m_bPlaying = FALSE;
    m_nSourceIndex = -1;
    m_pVOSoundBank = NULL;
    m_fVolume = 0.0f;
    m_nVariation = -1;
    m_bCutsceneNotification = FALSE;
    m_nCutsceneLip = -1;
    m_pLip = NULL;
    m_pBip = NULL;
}

// PC 0x00676460
void CSoundCue::Stop(BOOL bImmediate)
{
    m_nSpeakerId = CObjectId::INVALID_OID.GetId();
    m_sLip = "";
    m_nLanguage = 0;
    DeleteLip();
    if (g_pExoSound != NULL && g_pExoSound->IsAudioStarted())
    {
        if (m_bCutsceneNotification)
        {
            m_pSoundBank->UnRegisterCutsceneNotification(m_nCue);
            m_bCutsceneNotification = FALSE;
        }
        if (m_pSource != NULL)
        {
            m_pSource->StopCue(this, bImmediate);
        }
        else
        {
            if (m_pVOSoundBank != NULL)
            {
                m_pVOSoundBank->RemoveReference();
            }
            g_pExoSound->Stop2DCue(this, TRUE);
        }
    }
}

// PC 0x00676150
void CSoundCue::SetPosition(Vector vPosition)
{
    if (g_pExoSound->IsAudioStarted() && m_pSource != NULL)
    {
        m_pSource->UpdatePosition(vPosition);
    }
}

// PC 0x00676520
float CSoundCue::GetMaxDistance(BOOL* pOutOfRange)
{
    *pOutOfRange = TRUE;
    if (g_pExoSound->IsAudioStarted() && m_pSoundBank != NULL && m_pSoundBank->GetData() != NULL && (unsigned long)m_pSoundBank->GetData() != FREED_MEMORY)
    {
        int nCue = m_nCue;
        _PCSoundCue* pCue = m_pSoundBank->GetData()->m_lCues[nCue];
        if (pCue != NULL && pCue->m_pCueData != NULL && pCue->m_pCueData->m_nNumVariations != 0)
        {
            CSoundProperties* pProperties = pCue->m_pCueData->m_pVariations->m_pProperties;
            if (pProperties != NULL && pProperties->m_b3D)
            {
                return pProperties->m_fMaxDistance;
            }
        }
        *pOutOfRange = FALSE;
    }
    return -1.0f;
}

// PC 0x006765A0
void CSoundCue::Mute()
{
    if (m_bStarting)
    {
        m_bMuted = TRUE;
    }
    if (m_bPlaying)
    {
        Stop(FALSE);
    }
}

// PC 0x00676190
BOOL CSoundCue::LoadLip(BOOL bNext)
{
    CExoString sLip(m_sLip);
    if (bNext)
    {
        if (m_pNextLip != NULL)
        {
            delete m_pNextLip;
            m_pNextLip = NULL;
        }
        if (m_pNextBip != NULL)
        {
            delete m_pNextBip;
            m_pNextBip = NULL;
        }
        m_bNextLip = TRUE;
        return g_pExoSound->LoadLip(sLip, m_nLanguage, &m_pNextLip, &m_pNextBip);
    }

    if (m_pLip != NULL)
    {
        delete m_pLip;
        m_pLip = NULL;
    }
    if (m_pBip != NULL)
    {
        delete m_pBip;
        m_pBip = NULL;
    }
    if (!m_sLip.GetLength())
    {
        return FALSE;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetCreature(m_nSpeakerId);
    if (pObject == NULL)
    {
        return FALSE;
    }
    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature == NULL)
    {
        return FALSE;
    }
    BOOL bLoaded = g_pExoSound->LoadLip(sLip, m_nLanguage, &m_pLip, &m_pBip);
    if (m_bNextLip)
    {
        if (m_pNextLip != NULL)
        {
            delete m_pNextLip;
            m_pNextLip = NULL;
        }
        if (m_pNextBip != NULL)
        {
            delete m_pNextBip;
            m_pNextBip = NULL;
        }
        m_bNextLip = FALSE;
    }
    return bLoaded;
}

// PC 0x006765C0
void CSoundCue::GetNextCutsceneLip()
{
    if (m_pLip != NULL)
    {
        delete m_pLip;
        m_pLip = NULL;
    }
    if (m_pBip != NULL)
    {
        delete m_pBip;
        m_pBip = NULL;
    }

    CExoString sSpeaker;
    g_pExoSound->GetCutsceneLip(m_nCutsceneLip, &m_pLip, &m_pBip, &sSpeaker);
    if (m_pBip == NULL && m_pLip == NULL)
    {
        m_nSpeakerId = CObjectId::INVALID_OID.GetId();
    }
    else
    {
        CCampaign* pCampaign = g_pAppBase->GetCampaign();
        CGameObject* pObject = pCampaign->GetObjectByTag(sSpeaker.CStr(), pCampaign->m_oidActiveArea.GetIndex(), OBJECT_TYPE_CREATURE);
        if (pObject != NULL && pObject->AsCCreature() != NULL)
        {
            m_nSpeakerId = pObject->GetId().GetId();
        }
        else
        {
            m_nSpeakerId = CObjectId::INVALID_OID.GetId();
        }
    }
}

// PC 0x00676320
void CSoundCue::StartLipSync()
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetCreature(m_nSpeakerId);
    if (pObject != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature != NULL)
        {
            m_nCutsceneLip++;
            pCreature->LipSync(&m_pLip, &m_pBip);
        }
    }
}

// PC 0x00676370
void CSoundCue::DeleteLip()
{
    delete m_pBip;
    delete m_pLip;
    m_pBip = NULL;
    m_pLip = NULL;
    delete m_pNextLip;
    delete m_pNextBip;
    m_pNextLip = NULL;
    m_pNextBip = NULL;
}
