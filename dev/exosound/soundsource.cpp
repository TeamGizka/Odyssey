#include "exosound.h"
#include "../CommonInclude/exobase.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/cgameobject.h"
#include "../Warriors/cgameobject_soundsource.h"

// PC 0x006767A0
CSoundSource::CSoundSource()
{
    m_bMuted = FALSE;
    m_pVoice = NULL;
    m_fMaxDistance = 0.0f;
    m_nVoice = -1;
    m_pSoundCue = NULL;
    m_fObstruction = 0.0f;
    m_nObstructionFade = 0;
    m_nObstructionVolume = 0;
}

// PC 0x00676E80
CSoundSource::~CSoundSource()
{
    CleanUp();
}

// PC 0x006767F0
void CSoundSource::ClearVoice(int bStop)
{
    if (g_pExoSound != NULL && g_pExoSound->m_bAudioStarted)
    {
        StopAllCues(bStop);
        if (m_pVoice != NULL)
        {
            if (m_pVoice->m_pSoundSource != NULL)
            {
                m_pVoice->m_pSoundSource = NULL;
            }
            m_pVoice = NULL;
        }
    }
}

// PC 0x00676ED0
BOOL CSoundSource::AssignVoice()
{
    if (!g_pExoSound->m_bAudioStarted)
    {
        return FALSE;
    }
    if (m_pVoice != NULL)
    {
        if (m_pVoice->m_pSoundSource == NULL)
        {
            SoundLog("CSoundSource::AssignVoice - Already got a voice, but it's sound source wasn't set. Making it's source us\n");
            m_pVoice->m_pSoundSource = this;
        }
        else if (m_pVoice->m_pSoundSource != this)
        {
            SoundLog("CSoundSource::AssignVoice - Already got a voice, but it's sound source isn't us. Making it's source us\n");
            m_pVoice->m_pSoundSource = this;
        }
        return TRUE;
    }

    m_pVoice = g_pExoSound->GetFreeVoice();
    if (m_pVoice != NULL)
    {
        m_pVoice->m_pSoundSource = this;
        UpdatePosition(m_vPosition);
        g_pExoSound->RemoveFromMutedLoopingList(this);
        return TRUE;
    }
    return FALSE;
}

// PC 0x00676960
void CSoundSource::UpdatePosition(Vector vPosition)
{
    if (g_pExoSound->m_bAudioStarted)
    {
        m_vPosition = vPosition;
        m_vPosition.m_fZ += 0.5f;
        if (m_pVoice != NULL && m_pSoundCue != NULL && m_pSoundCue->m_pCue != NULL && m_pSoundCue->m_pCue->m_nNotification != -1)
        {
            SOUNDAPI_Set3DParam(m_pSoundCue->m_pCue->m_nNotification, SOUND_PARAM_POSITION, m_vPosition.m_fX, m_vPosition.m_fY, m_vPosition.m_fZ, 0);
        }
    }
}

// PC 0x00676830
BOOL CSoundSource::GetWithinRangeOfListener()
{
    if (!g_pExoSound->m_bAudioStarted)
    {
        return FALSE;
    }
    Vector vListener = g_pExoSound->GetListenerPosition();
    if (magnitude(vListener - m_vPosition) >= m_fMaxDistance)
    {
        return FALSE;
    }
    return TRUE;
}

// PC 0x006768B0
BOOL CSoundSource::GetCueWithinRangeOfListener(CSoundCue* pCue)
{
    if (!g_pExoSound->m_bAudioStarted)
    {
        return FALSE;
    }
    if (pCue == NULL)
    {
        return FALSE;
    }
    int bOutOfRange = TRUE;
    Vector vListener = g_pExoSound->GetListenerPosition();
    float fDistance = magnitude(vListener - m_vPosition);
    if (pCue->GetMaxDistance(&bOutOfRange) <= fDistance)
    {
        return FALSE;
    }
    return TRUE;
}

// PC 0x00676A90
void CSoundSource::AddSoundCue(CSoundCue* pCue)
{
    m_pSoundCue = pCue;
    pCue->m_nSourceIndex = 0;
}

// PC 0x00676E40
void CSoundSource::RemoveSoundCue(unsigned long nCue)
{
    m_pSoundCue = NULL;
}

// PC 0x00676F70
BOOL CSoundSource::PlayCue(CSoundCue* pCue, const CExoString& sCue, unsigned long nVariation, float fVolume, int bLoop)
{
    unsigned int nResult = 0;
    if (!g_pExoSound->m_bAudioStarted)
    {
        return FALSE;
    }
    if (pCue == NULL)
    {
        return FALSE;
    }
    if (pCue->m_pCue != NULL)
    {
        return FALSE;
    }
    if (sCue.GetLength())
    {
        CSoundCueBank* pCueBank = g_pExoSound->GetSoundCueBank(sCue);
        if (pCueBank != NULL)
        {
            if (pCueBank->m_fMaxDistance != 0.0f && !pCueBank->m_bLooping)
            {
                if (magnitude(g_pExoSound->GetListenerPosition() - m_vPosition) >= pCueBank->m_fMaxDistance)
                {
                    return FALSE;
                }
            }
            pCue->Init();
            CSoundBank* pSoundBank = g_pExoSound->GetSoundBank(pCueBank->m_nSoundBank);
            if (pSoundBank != NULL)
            {
                if (!pSoundBank->ActivateSoundAndWaveBanks())
                {
                    SoundLog("SND: CSS::PlayCue(%s) - FAILED Cannot Activate SoundAndWave Banks\n", sCue.CStr());
                    return nResult;
                }
                if (pSoundBank->SelectSoundVariation(pCueBank->m_nCue, nVariation))
                {
                    if (pCueBank->m_nNumVariations > 0)
                    {
                        unsigned int nIndex = nVariation;
                        if (nIndex == -1)
                        {
                            nIndex = 0;
                        }
                        if (nIndex >= (unsigned int)pCueBank->m_nNumVariations)
                        {
                            nIndex = 0;
                        }
                        if (pCueBank->m_pVariations[nIndex].m_pProperties->m_nLoopCount == SOUND_LOOP_FOREVER)
                        {
                            pCue->m_bStarting = TRUE;
                        }
                    }
                    BOOL bLooping = pCue->m_bStarting;
                    pCueBank->m_bLooping = bLooping;
                    g_pExoSound->DoXACTWork();
                    if (bLoop && !pCue->m_bStarting)
                    {
                        pCue->Init();
                        return nResult;
                    }
                    pCue->m_pSoundBank = pSoundBank;
                    unsigned int nCue = pCueBank->m_nCue;
                    pCue->m_nCue = nCue;
                    pCue->m_nVariation = nVariation;
                    if (!AssignVoice())
                    {
                        SoundLog("SND: CSS::PlayCue(%s) - FAILED NO VOICES\n", sCue.CStr());
                        pCue->Init();
                        return nResult;
                    }
                    pCue->m_pSource = this;
                    int bOutOfRange = TRUE;
                    float fMaxDistance = pCue->GetMaxDistance(&bOutOfRange);
                    pCueBank->m_fMaxDistance = fMaxDistance;
                    UpdateMaxDistance(fMaxDistance);
                    if (fVolume != -1.0f)
                    {
                        g_pExoSound->SetParameter(pCue, "Volume", fVolume, 0);
                    }
                    if (!GetCueWithinRangeOfListener(pCue))
                    {
                        if (!pCue->m_bStarting)
                        {
                            pCue->Init();
                            return nResult;
                        }
                        pCue->m_bMuted = TRUE;
                    }
                    if (!pCue->m_bMuted)
                    {
                        _PCSoundCue* pPCCue = NULL;
                        BOOL bSlowMode = g_pExoSound->m_bSlowMode;
                        if (bSlowMode && IsGameObject() && ((CGameObject_SoundSource*)this)->m_pParent->AsCPlayerCreature() != NULL)
                        {
                            bSlowMode = FALSE;
                        }
                        CSoundSource* pSource = pCue->m_pSource->m_pVoice->m_pSoundSource;
                        if (pSource == NULL)
                        {
                            pSource = this;
                            Vector vPosition = m_vPosition;
                            SoundLog("S3D: NULL SOURCE pSoundSource(%f,%f,%f)\n", vPosition.m_fX, vPosition.m_fZ, vPosition.m_fY);
                        }
                        CSoundBank* pBank = pCue->m_pSoundBank;
                        if (!pBank->PlayCue(pSource, pCueBank->m_nCue, &pPCCue, FALSE, bSlowMode, nResult))
                        {
                            if (pPCCue != NULL)
                            {
                                pCue->Init();
                            }
                            return nResult;
                        }
                        pCue->m_pCue = pPCCue;
                        SOUNDAPI_SetNotification(pPCCue->m_nNotification, 0, pPCCue, pSoundBank);
                        SOUNDAPI_SetNotification(pPCCue->m_nNotification, -1, pPCCue, pSoundBank);
                    }
                    AddSoundCue(pCue);
                    if (!pCue->m_bMuted)
                    {
                        pCue->m_bPlaying = TRUE;
                    }
                }
            }
        }
    }
    return nResult;
}

// PC 0x006772C0
void CSoundSource::PlayOneShotCue(const CExoString& sCue, unsigned long nVariation)
{
    unsigned int nResult = 0;
    if (g_pExoSound->m_bAudioStarted)
    {
        CSoundCueBank* pCueBank = g_pExoSound->GetSoundCueBank(sCue);
        if (pCueBank != NULL)
        {
            if (pCueBank->m_fMaxDistance != 0.0f)
            {
                Vector vListener = g_pExoSound->GetListenerPosition();
                if (magnitude(vListener - m_vPosition) >= pCueBank->m_fMaxDistance)
                {
                    return;
                }
            }
            CSoundBank* pSoundBank = g_pExoSound->GetSoundBank(pCueBank->m_nSoundBank);
            if (pSoundBank != NULL && pSoundBank->ActivateSoundAndWaveBanks() && pSoundBank->SelectSoundVariation(pCueBank->m_nCue, nVariation))
            {
                g_pExoSound->DoXACTWork();
                float fMaxDistance = 0.0f;
                if (pCueBank->m_nNumVariations > 0)
                {
                    unsigned int nIndex = nVariation;
                    if (nIndex == -1)
                    {
                        nIndex = 0;
                    }
                    if (nIndex >= (unsigned int)pCueBank->m_nNumVariations)
                    {
                        nIndex = 0;
                    }
                    CSoundProperties* pProperties = pCueBank->m_pVariations[nIndex].m_pProperties;
                    if (pProperties->m_b3D)
                    {
                        fMaxDistance = pProperties->m_fMaxDistance;
                    }
                }
                pCueBank->m_fMaxDistance = fMaxDistance;
                UpdateMaxDistance(fMaxDistance);
                if (magnitude(g_pExoSound->GetListenerPosition() - m_vPosition) >= m_fMaxDistance)
                {
                    return;
                }
                if (AssignVoice())
                {
                    BOOL bSlowMode = g_pExoSound->m_bSlowMode;
                    if (bSlowMode && IsGameObject() && ((CGameObject_SoundSource*)this)->m_pParent->AsCPlayerCreature() != NULL)
                    {
                        bSlowMode = FALSE;
                    }
                    if (m_pVoice->m_pSoundSource == NULL)
                    {
                        Vector vPosition = m_vPosition;
                        SoundLog("S3D: NULL SOURCE pSoundSource(%f,%f,%f)\n", vPosition.m_fX, vPosition.m_fZ, vPosition.m_fY);
                    }
                    pSoundBank->PlayOneShotCue(m_pVoice->m_pSoundSource, pCueBank->m_nCue, nVariation, bSlowMode, nResult);
                }
            }
        }
    }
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
// PC 0x00677740
void CSoundSource::StopCue(CSoundCue* pCue, int bImmediate)
{
    if (g_pExoSound->m_bAudioStarted && pCue != NULL && pCue->m_pSoundBank != NULL && (pCue->m_bPlaying || bImmediate))
    {
        EXOASSERT(pCue->m_pSource == this);
        if (pCue->m_nSourceIndex != -1)
        {
            if (GetSoundCue(pCue->m_nSourceIndex) != pCue)
            {
                return;
            }
            if (pCue->m_bPlaying)
            {
                _PCSoundCue* pPCCue = pCue->m_pCue;
                if (pPCCue != NULL && pPCCue->m_bDelayed)
                {
                    int nCount = g_pExoSound->m_lDelayedCues.num;
                    for (int i = 0; i < nCount; i++)
                    {
                        _PCSoundDelay* pDelay = g_pExoSound->m_lDelayedCues[i];
                        if (pDelay->m_pCue == pPCCue)
                        {
                            SoundLog("SND: Remove Delay Sound(%s)\n", pPCCue->m_pCueData->m_sName.CStr());
                            g_pExoSound->m_lDelayedCues.Remove(pDelay);
                            break;
                        }
                    }
                }
                pCue->m_pSoundBank->StopCue(pPCCue);
                pCue->m_bPlaying = FALSE;
            }
        }
        pCue->m_pCue = NULL;
        if (bImmediate)
        {
            RemoveSoundCue(pCue->m_nSourceIndex);
            pCue->Init();
        }
    }
}

// PC 0x006774E0
int CSoundSource::HandleNotification(const _PCSoundCue* pCue, long nNotification)
{
    if (!g_pExoSound->m_bAudioStarted)
    {
        return FALSE;
    }
    return CheckNotication(pCue, nNotification, GetSoundCue(0));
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
// PC 0x006769E0
BOOL CSoundSource::CheckNotication(const _PCSoundCue* pCue, long nNotification, CSoundCue* pSoundCue)
{
    if (pSoundCue == NULL)
    {
        return FALSE;
    }
    if (pSoundCue->m_pSoundBank == NULL)
    {
        return FALSE;
    }
    if (pSoundCue->m_pCue != pCue)
    {
        return FALSE;
    }
    if (nNotification == -1)
    {
        if (pSoundCue->m_pVOSoundBank != NULL)
        {
            pSoundCue->m_pVOSoundBank->RemoveReference();
        }
        if (pSoundCue->m_bMuted)
        {
            pSoundCue->m_bPlaying = FALSE;
        }
        else
        {
            unsigned int nIndex = pSoundCue->m_nSourceIndex;
            EXOASSERT(pSoundCue == GetSoundCue(nIndex));
            RemoveSoundCue(pSoundCue->m_nSourceIndex);
            pSoundCue->Init();
        }
    }
    else
    {
        pSoundCue->StartLipSync();
    }
    return TRUE;
}

// PC 0x00677890
void CSoundSource::HandleMute(int bUnmute)
{
    if (g_pExoSound->m_bAudioStarted)
    {
        if (m_nVoice == -1)
        {
            m_bMuted = !bUnmute;
        }
        CSoundCue* pCue = GetSoundCue(0);
        if (pCue != NULL)
        {
            if (!bUnmute)
            {
                pCue->Mute();
            }
            else
            {
                UnMuteSoundCue(pCue);
            }
        }
    }
}

// PC 0x00677520
void CSoundSource::UnMuteSoundCue(CSoundCue* pCue)
{
    unsigned int nResult = 0;
    if (pCue->m_bMuted)
    {
        if (pCue->m_pSoundBank != NULL)
        {
            _PCSoundCue* pPCCue = NULL;
            BOOL bSlowMode = g_pExoSound->m_bSlowMode;
            if (bSlowMode && IsGameObject() && ((CGameObject_SoundSource*)this)->m_pParent->AsCPlayerCreature() != NULL)
            {
                bSlowMode = FALSE;
            }
            unsigned int nVariation = pCue->m_nVariation;
            unsigned int nCue = pCue->m_nCue;
            CSoundBank* pSoundBank = pCue->m_pSoundBank;
            if (pSoundBank->SelectSoundVariation(nCue, nVariation) && AssignVoice())
            {
                g_pExoSound->DoXACTWork();
                if (m_pVoice->m_pSoundSource == NULL)
                {
                    Vector vPosition = m_vPosition;
                    SoundLog("S3D: NULL SOURCE pSoundSource(%f,%f,%f)\n", vPosition.m_fX, vPosition.m_fZ, vPosition.m_fY);
                }
                unsigned int nPlayCue = pCue->m_nCue;
                CSoundBank* pBank = pCue->m_pSoundBank;
                if (pBank == NULL)
                {
                    SoundLog("SND: NULL SoundBank in pSoundCue(%i)\n", nPlayCue);
                    return;
                }
                CSoundSource* pSource = m_pVoice->m_pSoundSource;
                if (!pBank->PlayCue(pSource, nPlayCue, &pPCCue, FALSE, bSlowMode, nResult))
                {
                    unsigned int nFailedCue = pCue->m_nCue;
                    const CExoString& sName = pCue->m_pSoundBank->m_pData->m_lCues[nFailedCue]->m_pCueData->m_sName;
                    SoundLog("SND: UnMuteSoundCue Failed to play %s(%i)\n", sName.CStr(), pCue->GetCue());
                    return;
                }
                pCue->m_pCue = pPCCue;
                SOUNDAPI_SetNotification(pPCCue->m_nNotification, -1, pPCCue, pCue->m_pSoundBank);
                pCue->m_bMuted = FALSE;
                pCue->m_bPlaying = TRUE;
            }
        }
    }
}

// PC 0x006778E0
void CSoundSource::StopAllCues(int bFade)
{
    StopCue(m_pSoundCue, !bFade);
}

// PC 0x00676AB0
void CSoundSource::CleanUp()
{
    g_pExoSound->RemoveFromMutedLoopingList(this);
    ClearVoice(FALSE);
}

// PC 0x006776A0
void CSoundSource::SlowModePitchShift()
{
    float fPitch = g_pExoSound->m_fSlowModePitch;
    SetParameterControl(m_pSoundCue, "Pitch", fPitch);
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
// PC 0x00676B00
void CSoundSource::SetParameterControl(CSoundCue* pCue, CExoString sParameter, float fValue)
{
    if (g_pExoSound->m_bAudioStarted && pCue != NULL)
    {
        EXOASSERT(pCue->m_pSource == this);
        if (!pCue->m_bPlaying)
            return;
        _PCSoundCue* pPCCue = pCue->m_pCue;
        if (pPCCue == NULL)
            return;

        {
            char* szParameter = sParameter.CStr();
            if (pPCCue->m_nNotification != -1)
            {
                CSoundVariation* pVariation = pPCCue->m_pVariation;
                CSoundProperties* pProperties = pVariation->m_pProperties;
                if (!_stricmp(szParameter, "Pitch"))
                {
                    if (pProperties->m_nLoopCount == SOUND_LOOP_FOREVER && pProperties->m_nPitch != 0)
                    {
                        float fPitch = g_pExoSound->m_fSlowModePitch;
                        unsigned int nFrequency = SOUNDAPI_GetParam(pPCCue->m_nNotification, SOUND_PARAM_BASE_FREQUENCY);
                        nFrequency = (int)((fPitch * (pProperties->m_nPitch / 16384.0f) + 1.0f) * nFrequency);
                        SOUNDAPI_SetParam(pPCCue->m_nNotification, SOUND_PARAM_FREQUENCY, nFrequency);
                    }
                }
                else if (!_stricmp(szParameter, "Volume"))
                {
                    int nVolume = (int)((1.0f - fValue) * SOUND_VOLUME_MUTE);
                    if (nVolume > 0)
                    {
                        nVolume = 0;
                    }
                    if (pPCCue->m_nNotification != -1)
                    {
                        if (g_bMuteAllSounds)
                        {
                            nVolume = SOUND_VOLUME_MUTE;
                        }
                        if (pPCCue->m_pVariation != NULL && pPCCue->m_pVariation->m_pProperties != NULL && pPCCue->m_pVariation->m_pProperties->m_bBoostVolume)
                        {
                            nVolume += SOUND_VOLUME_BOOST;
                        }
                        SOUNDAPI_SetParam(pPCCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
                    }
                }
                else
                {
                    SoundLog("SND: UNSUPPORTED PARAMETER CSoundSource::SetParameterControl %s\n", szParameter);
                }
            }
        }
    }
}

// PC 0x00676D00
BOOL CSoundSource::GetCuesOutOfRangeMuted()
{
    if (m_pSoundCue != NULL)
    {
        return m_pSoundCue->m_bMuted;
    }
    return FALSE;
}

// PC 0x00676D10
void CSoundSource::CalculateObstruction(int bForce)
{
    if (m_pVoice != NULL)
    {
        float fObstruction = 0.0f;
        if (bForce)
        {
            int nStep = g_pExoSound->m_nObstructionStep;
            if (m_nObstructionFade > nStep)
            {
                m_nObstructionFade += nStep / 10;
            }
            else
            {
                bForce = FALSE;
            }
        }
        else
        {
            if (m_nObstructionFade != 0)
            {
                bForce = TRUE;
                m_nObstructionFade -= g_pExoSound->m_nObstructionStep / 10;
            }
            if (g_pAppBase->IsPlayerInCombatState() && m_nObstructionFade != 0)
            {
                m_nObstructionFade = 0;
            }
        }
        if (fObstruction != m_fObstruction || bForce)
        {
            m_fObstruction = fObstruction;
            m_nObstructionVolume = m_nObstructionFade - (int)(g_pExoSound->m_nObstructionVolume * fObstruction);
            CSoundCue* pCue = GetSoundCue(0);
            if (pCue != NULL && pCue->m_pCue != NULL && pCue->m_pCue->m_nNotification != -1)
            {
                int nVolume = pCue->m_pCue->m_nVolume + m_nObstructionVolume;
                if (g_bMuteAllSounds)
                {
                    nVolume = SOUND_VOLUME_MUTE;
                }
                SOUNDAPI_SetParam(pCue->m_pCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
            }
        }
    }
}

// PC 0x00676E50
void CSoundSource::Debug_NumberCuesPlaying(unsigned int* pPlaying, unsigned int* pTotal)
{
    if (m_pSoundCue != NULL && m_pSoundCue->m_bPlaying)
    {
        if (m_pSoundCue->m_pSoundBank->m_bActive)
        {
            (*pPlaying)++;
        }
        else
        {
            (*pTotal)++;
        }
    }
}
