///////////////////////////////////////////////////////////////////////////////
//  cgameobject_soundsource.cpp
//
//  The sound part of a game object: its sound set, its voice-over cues and
//  the cues it plays in the world.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "cgameobject_soundsource.h"
#include "cgameobject.h"
#include "cplayercreature.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "crules.h"

// The gender of a creature
#define GENDER_FEMALE               1

// How far above its position the voice of an object sits
#define SOUNDSOURCE_HEIGHT_OFFSET   0.5f
// The sound set mask that allows every entry
#define SOUNDSET_MASK_ALL           -1

// PC 0x004E3500
CGameObject_SoundSource::CGameObject_SoundSource()
{
    m_pSoundSet = NULL;
    m_pParent = NULL;
    m_nSoundSetPriority = 0;
    m_nSoundSetMask = SOUNDSET_MASK_ALL;
}

// PC 0x004E2A50
CGameObject_SoundSource::~CGameObject_SoundSource()
{
    if (m_pSoundSet)
    {
        g_pExoSound->UnacquireSoundSet(&m_pSoundSet);
    }
}

BOOL CGameObject_SoundSource::Load(CResGFF* pRes, CResStruct* pStruct)
{
    return TRUE;
}

BOOL CGameObject_SoundSource::Save(CResGFF* pRes, CResStruct* pStruct)
{
    return TRUE;
}

// PC 0x004E2930
void CGameObject_SoundSource::UpdatePosition()
{
    if (g_pExoSound->IsAudioStarted())
    {
        Vector vPosition = m_pParent->GetPosition();
        if (!m_pParent->AsCSoundObject())
        {
            vPosition.m_fZ += SOUNDSOURCE_HEIGHT_OFFSET;
        }
        CSoundSource::UpdatePosition(vPosition);
    }
}

// PC 0x004E2B00
void CGameObject_SoundSource::HandleMute(BOOL bUnmute)
{
    if (g_pExoSound->IsAudioStarted())
    {
        if (m_nVoice == -1)
        {
            m_bMuted = !bUnmute;
        }

        for (int i = 0; i < m_lSoundCues.num; i++)
        {
            CSoundCue* pCue = m_lSoundCues[i];
            if (pCue)
            {
                BOOL bInRange = GetCueWithinRangeOfListener(pCue);
                if (bUnmute && bInRange)
                {
                    UnMuteSoundCue(pCue);
                }
                else
                {
                    pCue->Mute();
                }
            }
        }
    }
}

// PC 0x004E2B90
CSoundCue* CGameObject_SoundSource::GetSoundCue(unsigned long nCue)
{
    if (m_lSoundCues.num <= (int)nCue)
    {
        return NULL;
    }
    if ((int)nCue < 0)
    {
        return NULL;
    }
    return m_lSoundCues[nCue];
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004E2BE0
void CGameObject_SoundSource::RemoveSoundCue(unsigned long nCue)
{
    if (m_lSoundCues.num <= (int)nCue)
    {
        EXOASSERT(FALSE);
    }
    else if ((int)nCue >= 0)
    {
        m_lSoundCues[nCue] = NULL;
    }
}

// PC 0x004E2C40
BOOL CGameObject_SoundSource::HandleNotification(const _PCSoundCue* pCue, long nNotification)
{
    if (!g_pExoSound->IsAudioStarted())
    {
        return FALSE;
    }

    for (unsigned int i = 0; i < (unsigned int)m_lSoundCues.num; i++)
    {
        CSoundCue* pSoundCue = m_lSoundCues[i];
        if (pSoundCue && pSoundCue->m_nSourceIndex == i && CheckNotication(pCue, nNotification, pSoundCue))
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x004E35B0
void CGameObject_SoundSource::PlaySoundSet(int nEntry)
{
    if (nEntry > 0 && ((1 << nEntry) & m_nSoundSetMask))
    {
        CExoString sCue;
        int nPriority;
        g_pRules->Get2DArrays()->Get2DA(TWODA_SOUNDSET)->GetCExoStringEntry(nEntry, "Name", &sCue);
        g_pRules->Get2DArrays()->Get2DA(TWODA_SOUNDSET)->GetINTEntry(nEntry, "Priority", &nPriority);
        PlaySoundSet(sCue, FALSE, nPriority);
    }
}

// PC 0x004E2CD0
void CGameObject_SoundSource::PlaySoundSet(const CExoString& sEntry, BOOL bInterrupt, int nPriority)
{
    unsigned long nResult = 0;
    if (g_pExoSound->IsAudioStarted() && (!bInterrupt || (m_nSoundSetMask & 0x80000000)))
    {
        if (sEntry.GetLength() && m_pSoundSet && m_pSoundSet->m_pSoundBank &&
            m_pSoundSet->m_pSoundBank->ActivateSoundAndWaveBanks())
        {
            int nCue = -1;
            CExoArrayList<_PCSoundCue*>* pCues = &m_pSoundSet->m_pSoundBank->GetData()->m_lCues;
            for (int i = 0; i < pCues->GetSize(); i++)
            {
                _PCSoundCue* pSoundCue = (*pCues)[i];
                if (!stricmp(pSoundCue->m_pCueData->m_sName.CStr(), sEntry.CStr()))
                {
                    nCue = i;
                    break;
                }
            }
            if (nCue == -1 || !m_pSoundSet->m_pSoundBank->SelectSoundVariation(nCue, -1))
            {
                return;
            }
            g_pExoSound->DoXACTWork();
            m_cSoundSetCue.Stop();
            CSoundCue* pCue = &m_cSoundSetCue;
            m_cSoundSetCue.Init();
            if (bInterrupt)
            {
                pCue = &m_cOneShotCue;
                m_cOneShotCue.Stop();
                m_cOneShotCue.Init();
            }
            else
            {
                if (m_cSoundSetCue.IsPlaying() && m_nSoundSetPriority > nPriority)
                {
                    return;
                }
                m_nSoundSetPriority = nPriority;
            }
            g_pExoSound->DoXACTWork();
            pCue->m_pSoundBank = m_pSoundSet->m_pSoundBank;
            pCue->m_nCue = nCue;
            pCue->m_nVariation = -1;
            if (!AssignVoice())
            {
                pCue->Init();
                return;
            }

            pCue->m_pSource = this;
            BOOL bOutOfRange = TRUE;
            UpdateMaxDistance(pCue->GetMaxDistance(&bOutOfRange));
            if (!GetCueWithinRangeOfListener(pCue))
            {
                pCue->Init();
                return;
            }

            BOOL bObstruction = g_pExoSound->GetSlowMode();
            if (bObstruction && m_pParent->AsCPlayerCreature())
            {
                bObstruction = FALSE;
            }

            _PCSoundCue* pPCCue = NULL;
            CSoundSource* pSource = m_pVoice->GetSoundSource();
            if (pSource == NULL)
            {
                Vector vPosition = m_vPosition;
                pSource = this;
                SoundLog("S3D: NULL SOURCE pSoundSource(%f,%f,%f)\n", vPosition.m_fX, vPosition.m_fZ, vPosition.m_fY);
            }

            CSoundBank* pSoundBank = pCue->m_pSoundBank;
            if (!pSoundBank->PlayCue(pSource, nCue, &pPCCue, FALSE, bObstruction, nResult))
            {
                if (pPCCue)
                {
                    pCue->Init();
                }
                return;
            }
            pCue->m_pCue = pPCCue;
            AddSoundCue(pCue);
            pCue->m_bPlaying = TRUE;
        }
    }
}

// PC 0x004E29C0
BOOL CGameObject_SoundSource::SetSoundSet(const CExoString& sSoundSet)
{
    if (m_pSoundSet && m_pSoundSet->m_pSoundBank)
    {
        BOOL bSameSet = m_pSoundSet->m_pSoundBank->m_sName == sSoundSet;
        if (bSameSet)
        {
            return bSameSet;
        }
    }

    if (m_pSoundSet)
    {
        g_pExoSound->UnacquireSoundSet(&m_pSoundSet);
    }
    g_pExoSound->AcquireSoundSet(sSoundSet, &m_pSoundSet);
}

// PC 0x004E2A10
void CGameObject_SoundSource::DisableSoundSet(unsigned long nDisable)
{
    if (m_nSoundSetMask == SOUNDSET_MASK_ALL || nDisable == SOUNDSET_MASK_ALL)
    {
        m_nSoundSetMask = nDisable;
    }
}

// PC 0x004E2A30
void CGameObject_SoundSource::UpdateMaxDistance(float fMaxDistance)
{
    if (m_fMaxDistance < fMaxDistance)
    {
        m_fMaxDistance = fMaxDistance;
    }
}

// PC 0x004E36C0
void CGameObject_SoundSource::AddSoundCue(CSoundCue* pCue)
{
    unsigned int i = 0;
    while (i < m_lSoundCues.num && m_lSoundCues[i] != NULL)
    {
        i++;
    }

    pCue->m_nSourceIndex = i;
    if (i >= m_lSoundCues.num)
    {
        m_lSoundCues.Add(pCue);
    }
    else
    {
        m_lSoundCues[i] = pCue;
    }
}

// PC 0x004E2F30
void CGameObject_SoundSource::StopAllCues(BOOL bFade)
{
    for (int i = 0; i < m_lSoundCues.num; i++)
    {
        CSoundCue* pCue = m_lSoundCues[i];
        if (pCue)
        {
            StopCue(pCue, !bFade);
        }
    }
}

// PC 0x004E2F90
void CGameObject_SoundSource::SlowModePitchShift()
{
    if (!m_pParent->AsCPlayerCreature())
    {
        for (int i = 0; i < m_lSoundCues.num; i++)
        {
            CSoundCue* pCue = m_lSoundCues[i];
            if (pCue)
            {
                float fPitch = g_pExoSound->m_fSlowModePitch;
                SetParameterControl(pCue, CExoString("Pitch"), fPitch);
            }
        }
    }
}

// PC 0x004E3020
BOOL CGameObject_SoundSource::GetCuesOutOfRangeMuted()
{
    BOOL bAnyCues = FALSE;
    BOOL bAllMuted = TRUE;
    for (int i = 0; i < m_lSoundCues.num; i++)
    {
        CSoundCue* pCue = m_lSoundCues[i];
        if (pCue)
        {
            if (!pCue->m_bMuted)
            {
                bAllMuted = FALSE;
            }
            bAnyCues = TRUE;
        }
    }
    return bAnyCues && bAllMuted;
}

// PC 0x004E3090
BOOL CGameObject_SoundSource::PlayVOCue(CVOSoundBank* pVOSoundBank, CSoundCue* pCue, const CExoString& sCue, int* pOutOfRange)
{
    *pOutOfRange = FALSE;
    CExoString sCueName;
    unsigned long nResult = 0;
    int nCue;
    BOOL bOutOfRange;
    _PCSoundCue* pPCCue;
    if (sCue.IsEmpty())
    {
        return FALSE;
    }
    if (!g_pExoSound->IsAudioStarted())
    {
        return FALSE;
    }
    if (pCue == NULL)
    {
        return FALSE;
    }
    if (pCue->m_pCue)
    {
        return FALSE;
    }
    pCue->Init();
    if (pVOSoundBank != NULL)
    {
        CSoundBank* pSoundBank = pVOSoundBank->m_pSoundBank;
        if (pSoundBank != NULL && pSoundBank->ActivateSoundAndWaveBanks())
        {
            sCueName = pVOSoundBank->m_pSoundBank->m_sName + sCue;
            sCueName = sCueName.LowerCase();

            nCue = -1;
            if (g_pAppBase->GetCampaign()->GetPlayerCreature() &&
                g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender() == GENDER_FEMALE)
            {
                CSoundBankData* pData = pSoundBank->GetData();
                for (int i = 0; i < pData->m_lCues.GetSize(); i++)
                {
                    _PCSoundCue* pSoundCue = pData->m_lCues[i];
                    if (!stricmp(pSoundCue->m_pCueData->m_sName.CStr(), (sCueName + "f").CStr()))
                    {
                        nCue = i;
                        break;
                    }
                }
            }
            if (nCue == -1)
            {
                CSoundBankData* pData = pSoundBank->GetData();
                for (int i = 0; i < pData->m_lCues.GetSize(); i++)
                {
                    _PCSoundCue* pSoundCue = pData->m_lCues[i];
                    if (!stricmp(pSoundCue->m_pCueData->m_sName.CStr(), sCueName.CStr()))
                    {
                        nCue = i;
                        break;
                    }
                }
            }

            if (nCue == -1)
            {
                return nResult;
            }
            if (pSoundBank->SelectSoundVariation(nCue, -1))
            {
                g_pExoSound->DoXACTWork();
                pCue->m_nCue = nCue;
                pCue->m_pVOSoundBank = pVOSoundBank;
                pCue->m_pSoundBank = pSoundBank;
                pCue->m_nVariation = -1;
                if (!AssignVoice())
                {
                    pCue->Init();
                    return nResult;
                }
                pCue->m_pSource = this;
                bOutOfRange = FALSE;
                UpdateMaxDistance(pCue->GetMaxDistance(&bOutOfRange));
                if (!GetCueWithinRangeOfListener(pCue))
                {
                    if (bOutOfRange)
                    {
                        *pOutOfRange = TRUE;
                    }
                    pCue->Init();
                    return nResult;
                }
                pPCCue = NULL;
                CSoundSource* pCueSource = pCue->m_pSource;
                CSoundVoice* pVoice = pCueSource->m_pVoice;
                CSoundSource* pSource = pVoice->GetSoundSource();
                if (pSource == NULL)
                {
                    pSource = this;
                    Vector vPosition = m_vPosition;
                    SoundLog("S3D: NULL SOURCE pSoundSource(%f,%f,%f)\n", vPosition.m_fX, vPosition.m_fZ, vPosition.m_fY);
                }

                BOOL bSlowMode = g_pExoSound->GetSlowMode();
                if (!pSoundBank->PlayCue(pSource, nCue, &pPCCue, FALSE, bSlowMode, nResult))
                {
                    pCue->Init();
                }
                else
                {
                    pCue->m_pCue = pPCCue;
                    SOUNDAPI_SetNotification(pPCCue->m_nNotification, -1, pPCCue, pSoundBank);
                    AddSoundCue(pCue);
                    pCue->m_bPlaying = TRUE;
                    pVOSoundBank->m_nReferences++;
                }
            }
        }
    }
    return nResult;
}

// PC 0x004E3490
void CGameObject_SoundSource::Debug_NumberCuesPlaying(unsigned long* pPlaying, unsigned long* pTotal)
{
    for (int i = 0; i < m_lSoundCues.num; i++)
    {
        CSoundCue* pCue = m_lSoundCues[i];
        if (pCue && pCue->IsPlaying())
        {
            if (pCue->m_pSoundBank->m_bActive)
            {
                (*pPlaying)++;
            }
            else
            {
                (*pTotal)++;
            }
        }
    }
}

CSoundCue* CGameObject_SoundSource::PublicGetSoundCue(unsigned long nCue)
{
    if (m_lSoundCues.num > (int)nCue)
    {
        return m_lSoundCues[nCue];
    }
    return NULL;
}

int CGameObject_SoundSource::GetNumSoundCues()
{
    return m_lSoundCues.num;
}
