///////////////////////////////////////////////////////////////////////////////
//  careaambients.cpp
//
//  The ambient sound cues of an area: those of the whole area play from the
//  start, those of a room's sound environment while the player is in it.
///////////////////////////////////////////////////////////////////////////////

#include "careaambients.h"
#include "carea.h"
#include "cresarea.h"
#include "../exosound/exosound.h"

// PC 0x004B5700
CAreaAmbients::CAreaAmbients(CArea* pArea)
{
    m_pArea = pArea;
    m_pRoomCues = NULL;
    m_ppRoomCueBanks = NULL;
    m_pbRoomCueKept = NULL;
    m_nAreaCues = 0;

    // The first sound environment is the area's own
    CSoundEnvironment* pEnvironment = pArea->GetSoundEnvironment(0);
    if (pEnvironment)
    {
        m_nAreaCues = pEnvironment->m_nAmbientSounds;
        if (m_nAreaCues)
        {
            m_pAreaCues = new CSoundCue[m_nAreaCues];
            for (unsigned int nCue = 0; nCue < m_nAreaCues; nCue++)
            {
                if (pEnvironment->GetAmbientSound(nCue)->m_bActive)
                {
                    g_pExoSound->Play2DCue(&m_pAreaCues[nCue], pEnvironment->GetAmbientSound(nCue)->GetSoundCue(), 0xFFFFFFFF, FALSE, FALSE);
                }
            }
        }
    }

    m_nRoomCues = 0;
    for (int nEnvironment = 1; nEnvironment < m_pArea->GetNumberEnvironments(); nEnvironment++)
    {
        pEnvironment = m_pArea->GetSoundEnvironment(nEnvironment);
        if (pEnvironment)
        {
            int nAmbientSounds = pEnvironment->m_nAmbientSounds;
            m_nRoomCues = (m_nRoomCues > (unsigned int)nAmbientSounds) ? m_nRoomCues : nAmbientSounds;
        }
    }
    if (m_nRoomCues)
    {
        m_pRoomCues = new CSoundCue[m_nRoomCues];
        m_ppRoomCueBanks = (CSoundCueBank**)operator new(m_nRoomCues * sizeof(CSoundCueBank*));
        m_pbRoomCueKept = (int*)operator new(m_nRoomCues * sizeof(int));
    }
}

// PC 0x004B5980
CAreaAmbients::~CAreaAmbients()
{
    unsigned int nCue;
    if (m_pAreaCues)
    {
        for (nCue = 0; nCue < m_nAreaCues; nCue++)
        {
            m_pAreaCues[nCue].Stop(TRUE);
        }
        delete[] m_pAreaCues;
    }
    if (m_pRoomCues)
    {
        for (nCue = 0; nCue < m_nRoomCues; nCue++)
        {
            m_pRoomCues[nCue].Stop(TRUE);
        }
        delete[] m_pRoomCues;
    }
    if (m_ppRoomCueBanks)
    {
        operator delete(m_ppRoomCueBanks);
    }
    if (m_pbRoomCueKept)
    {
        operator delete(m_pbRoomCueKept);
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
// PC 0x004B5A40
void CAreaAmbients::StartAmbients(unsigned int nEnvironment)
{
    CSoundEnvironment* pRoomEnvironment = NULL;
    if (nEnvironment)
    {
        pRoomEnvironment = m_pArea->GetSoundEnvironment(nEnvironment);
        if (!pRoomEnvironment)
        {
            return;
        }
    }

    // The area's own cues take the attenuation of its environment
    unsigned int nCue;
    CSoundEnvironment* pAreaEnvironment = m_pArea->GetSoundEnvironment(0);
    if (pAreaEnvironment)
    {
        float fAttenuation = pAreaEnvironment->m_fAttenuation;
        for (nCue = 0; nCue < m_nAreaCues; nCue++)
        {
            CAmbientSound* pSound = pAreaEnvironment->GetAmbientSound(nCue);
            if (pSound->m_bAttenuate)
            {
                g_pExoSound->SetParameter(&m_pAreaCues[nCue], "Volume", fAttenuation, 1500);
            }
        }
    }

    for (nCue = 0; nCue < m_nRoomCues; nCue++)
    {
        CAmbientSound* pSound;
        if (pRoomEnvironment && (pSound = pRoomEnvironment->GetAmbientSound(nCue)) != NULL && pSound->m_bActive)
        {
            m_ppRoomCueBanks[nCue] = g_pExoSound->GetSoundCueBank(pSound->GetSoundCue());
        }
        else
        {
            m_ppRoomCueBanks[nCue] = NULL;
        }
    }
    memset(m_pbRoomCueKept, 0, m_nRoomCues * sizeof(int));

    // A cue already playing that the new environment also has keeps playing
    unsigned int nPlaying;
    for (nPlaying = 0; nPlaying < m_nRoomCues; nPlaying++)
    {
        CSoundCue* pCue = &m_pRoomCues[nPlaying];
        BOOL bKept = FALSE;
        if (pCue->m_bPlaying)
        {
            if (pRoomEnvironment)
            {
                for (nCue = 0; !bKept; nCue++)
                {
                    if (nCue >= (unsigned int)pRoomEnvironment->m_nAmbientSounds)
                    {
                        pCue->Stop(TRUE);
                        break;
                    }
                    CSoundCueBank* pCueBank = m_ppRoomCueBanks[nCue];
                    if (pCueBank && pCue->m_nCue == pCueBank->m_nCue)
                    {
                        CSoundBank* pSoundBank = g_pExoSound->GetSoundBank(pCueBank->m_nSoundBank);
                        if (pSoundBank && pSoundBank == pCue->m_pSoundBank)
                        {
                            bKept = TRUE;
                            m_pbRoomCueKept[nCue] = TRUE;
                        }
                    }
                }
            }
            else
            {
                pCue->Stop(TRUE);
            }
        }
    }

    // The new environment's other cues start in free slots
    unsigned int nSlot = 0;
    if (pRoomEnvironment)
    {
        for (nCue = 0; nCue < (unsigned int)pRoomEnvironment->m_nAmbientSounds; nCue++)
        {
            if (pRoomEnvironment->m_pAmbientSounds[nCue].m_bActive && !m_pbRoomCueKept[nCue])
            {
                while (m_pRoomCues[nSlot].m_bPlaying)
                {
                    nSlot++;
                    EXOASSERT(nSlot < (unsigned int)pRoomEnvironment->m_nAmbientSounds);
                }
                g_pExoSound->Play2DCue(&m_pRoomCues[nSlot], pRoomEnvironment->m_pAmbientSounds[nCue].GetSoundCue(), 0xFFFFFFFF, FALSE, FALSE);
            }
        }
    }
}
