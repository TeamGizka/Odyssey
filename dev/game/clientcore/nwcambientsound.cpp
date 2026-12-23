#include "exobase.h"
#include "exoresman.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientoptions.h"
#include "nwcmodule.h"
#include "worldtimer.h"
#include "nwmessage.h"
#include "nwcambientsound.h"
#include "nwcanimbase.h"
#include "nwrules.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include <stdlib.h>
#ifdef _XBOX

#define RESTYPE_BMU 11
#define RESTYPE_MP3 11
#endif

const int CSWCAmbientSound::BATTLE_DELAY = 1000;
const int CSWCAmbientSound::MUSIC_FADE_DURATION = 800;
const unsigned long CSWCAmbientSound::BATTLE_FADE_DURATION = 800;
const int CSWCAmbientSound::AMBIENT_FADE_DURATION = 6000;
const int CSWCAmbientSound::TRUNCATED_FADE_DURATION = 1000;
const int CSWCAmbientSound::STREAM_DOESNT_EXIST_DELAY = 10000;
const CExoString CSWCAmbientSound::THUNDER1("as_wt_thundercl1");
const CExoString CSWCAmbientSound::THUNDER2("as_wt_thundercl2");
const CExoString CSWCAmbientSound::THUNDER_ROLLING1("as_wt_thunderds1");
const CExoString CSWCAmbientSound::THUNDER_ROLLING2("as_wt_thunderds2");
// PC 0x006E6780 GOG 0x006E6440
inline CSWCAmbientSoundTrack::CSWCAmbientSoundTrack()
{
}
// PC 0x006E67E0 GOG 0x006E64A0
inline CSWCAmbientSoundTrack::~CSWCAmbientSoundTrack()
{
}
// PC 0x006E6850 GOG 0x006E6510 Xbox 0x000B5740
void CSWCAmbientSound::StartSounds()
{
    m_bSoundsStarted = TRUE;
    m_bSoundEnabled =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nAmbientSoundOptions &
        CClientOptions::AMBIENT_SOUND_OPTION_MASK;

    if (m_bStarted)
    {
        if (m_bBattlePlaying)
        {
            PlayBattleMusic(TRUE);
        }
        else
        {
            PlayMusic(m_bMusicPlaying);
        }
    }

    if (m_bAmbientEnabled)
    {
        PlayAmbientSound(m_bSoundPlaying);
    }
}
// PC 0x006E68C0 GOG 0x006E6580 Xbox 0x000B57B0
void CSWCAmbientSound::SetMusicDelay(int nDelay)
{
    if (nDelay > 0)
    {
        m_MusicDelay = nDelay;
    }
}

// Dead code: not in the PC executable
void CSWCAmbientSound::SetMusicVolume(unsigned char nVolume)
{
    if (nVolume >= CExoSound::CMAX_VOLUME)
    {
        nVolume = CExoSound::CMAX_VOLUME;
    }
    m_pMusicSource->SetVolume(nVolume);
}
// PC 0x006E68E0 GOG 0x006E65A0 Xbox 0x000B57D0
void CSWCAmbientSound::SetAmbientDayVolume(int nVolume)
{
    CExoString sPlayingFile;

    m_pAmbientSource->GetFilePlaying().CopyToString(sPlayingFile);

    if (m_nDayVolume != nVolume)
    {
        if (m_pAmbientSource->IsPlaying() &&
            sPlayingFile.CompareNoCase(m_AmbientDay.m_sSound))
        {
            m_pAmbientSource->SetVolume(nVolume);
        }
        m_nDayVolume = nVolume;
    }
}
// PC 0x006E6990 GOG 0x006E6650 Xbox 0x000B5850
void CSWCAmbientSound::SetAmbientNightVolume(int nVolume)
{
    CExoString sPlayingFile;

    m_pAmbientSource->GetFilePlaying().CopyToString(sPlayingFile);

    if (m_nNightVolume != nVolume)
    {
        if (m_pAmbientSource->IsPlaying() &&
            sPlayingFile.CompareNoCase(m_AmbientNight.m_sSound))
        {
            m_pAmbientSource->SetVolume(nVolume);
        }
        m_nNightVolume = nVolume;
    }
}
// PC 0x006E6A40 GOG 0x006E6700 Xbox 0x000B58D0
void CSWCAmbientSound::Thunder(BOOL bRolling)
{
    if (!m_bSoundPlaying)
    {
        return;
    }
    if (bRolling)
    {
        if (rand() % 2)
        {
            CResRef cSound(THUNDER_ROLLING2);
            g_pExoSound->PlayOneShotSound(
                cSound, CExoSound::PRIORITY_GROUP_POWERED_ITEM, 0, 0, 0.0f, 0.0f);
            return;
        }
        CResRef cSound(THUNDER_ROLLING1);
        g_pExoSound->PlayOneShotSound(
            cSound, CExoSound::PRIORITY_GROUP_POWERED_ITEM, 0, 0, 0.0f, 0.0f);
    }
    else
    {
        if (rand() % 2)
        {
            CResRef cSound(THUNDER2);
            g_pExoSound->PlayOneShotSound(
                cSound, CExoSound::PRIORITY_GROUP_POWERED_ITEM, 0, 0, 0.0f, 0.0f);
            return;
        }
        CResRef cSound(THUNDER1);
        g_pExoSound->PlayOneShotSound(
            cSound, CExoSound::PRIORITY_GROUP_POWERED_ITEM, 0, 0, 0.0f, 0.0f);
    }
}
// PC 0x006E6B10 GOG 0x006E67D0 Xbox 0x000B59A0
void CSWCAmbientSound::UpdateTimeOfDay()
{
    CExoString sMusicFile;
    CExoString sAmbientFile;

    m_pMusicSource->GetFilePlaying().CopyToString(sMusicFile);
    m_pAmbientSource->GetFilePlaying().CopyToString(sAmbientFile);

    switch (g_pAppManager->GetClientExoApp()->GetModule()->m_nTimeOfDayState)
    {
    case CSWCModule::TIME_DEFAULT:
    case CSWCModule::TIME_DAY:
    case CSWCModule::TIME_DAWN:
        if (m_bDaytime != TRUE)
        {
            if (sMusicFile.CompareNoCase(m_MusicNight.m_sSound) ||
                (m_bSoundEnabled &&
                 sMusicFile.CompareNoCase(m_AmbientNight.m_sSound)))
            {
                PlayMusic(FALSE);
                PlayMusic(TRUE);
            }
            if (sAmbientFile.CompareNoCase(m_AmbientNight.m_sSound))
            {
                PlayAmbientSound(FALSE);
                PlayAmbientSound(TRUE);
            }
        }
        m_bDaytime = TRUE;
        break;

    case CSWCModule::TIME_NIGHT:
    case CSWCModule::TIME_DUSK:
        if (m_bDaytime)
        {
            if (sMusicFile.CompareNoCase(m_MusicDay.m_sSound) ||
                (m_bSoundEnabled &&
                 sMusicFile.CompareNoCase(m_AmbientDay.m_sSound)))
            {
                PlayMusic(FALSE);
                PlayMusic(TRUE);
            }
            if (sAmbientFile.CompareNoCase(m_AmbientDay.m_sSound))
            {
                PlayAmbientSound(FALSE);
                PlayAmbientSound(TRUE);
            }
        }
        m_bDaytime = FALSE;
        break;
    }
}
// PC 0x006E7690 GOG 0x006E7350 Xbox 0x000B64E0
void CSWCAmbientSound::PlayMusic(BOOL bPlay)
{
    if (m_bSoundsStarted)
    {
        if (m_bSoundEnabled)
        {
            PlayTruncated(bPlay, AMBIENT_SOUND_PRIORITY_MUSIC);
        }
        else if (!bPlay)
        {
            m_pMusicSource->FadeAndStop(MUSIC_FADE_DURATION);
            m_bMusicPlaying = FALSE;
        }
        else if (m_bStarted)
        {
            if (!m_pMusicSource->IsPlaying())
            {
                m_nTimeRemaining = 0;
                m_pMusicSource->SetPriorityGroup(
                    CExoStreamingSoundSource::PRIORITY_GROUP_MUSIC);
#ifndef _XBOX
                if (m_bDaytime)
                {
                    CExoStreamingSoundSource* pSource =
                        g_pAppManager->GetClientExoApp()->AquireLoadMusic(m_MusicDay.m_sSound);
                    if (pSource != NULL)
                    {
                        delete m_pMusicSource;
                        m_pMusicSource = pSource;
                        m_pMusicSource->SetLooping(FALSE);
                        m_pMusicSource->SetPriorityGroup(
                            CExoStreamingSoundSource::PRIORITY_GROUP_MUSIC);
                    }
                    else if (!m_pMusicSource->Play(m_MusicDay.m_sSound, RESTYPE_BMU, FALSE, TRUE, FALSE))
                    {
                        m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
                    }
                }
                else
                {
                    CExoStreamingSoundSource* pSource =
                        g_pAppManager->GetClientExoApp()->AquireLoadMusic(m_MusicNight.m_sSound);
                    if (pSource != NULL)
                    {
                        delete m_pMusicSource;
                        m_pMusicSource = pSource;
                        m_pMusicSource->SetLooping(FALSE);
                        m_pMusicSource->SetPriorityGroup(
                            CExoStreamingSoundSource::PRIORITY_GROUP_MUSIC);
                    }
                    else if (!m_pMusicSource->Play(m_MusicNight.m_sSound, RESTYPE_BMU, FALSE, TRUE, FALSE))
                    {
                        m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
                    }
                }
#else
                if (m_bDaytime)
                {
                    if (m_pMusicSource->GetStreamingMusicForMovie())
                    {
                        CExoString sFileName;
                        sFileName.Format("HD0:STREAMMUSIC\\%s", m_MusicDay.m_sSound.CStr());
                        if (!m_pMusicSource->Play(g_pExoResMan->CacheResource(sFileName, RESTYPE_BMU),
                                                  RESTYPE_BMU, FALSE, 1, FALSE))
                        {
                            m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
                        }
                    }
                    else
                    {
                        CExoStreamingSoundSource* pSource =
                            g_pAppManager->GetClientExoApp()->AquireLoadMusic(m_MusicDay.m_sSound);
                        if (pSource != NULL)
                        {
                            delete m_pMusicSource;
                            m_pMusicSource = pSource;
                            m_pMusicSource->SetLooping(FALSE);
                            m_pMusicSource->SetPriorityGroup(
                                CExoStreamingSoundSource::PRIORITY_GROUP_MUSIC);
                        }
                        else if (!m_pMusicSource->Play(m_MusicDay.m_sSound, RESTYPE_BMU, FALSE, 1, FALSE))
                        {
                            m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
                        }
                    }
                }
                else
                {
                    if (m_pMusicSource->GetStreamingMusicForMovie())
                    {
                        CExoString sFileName;
                        sFileName.Format("HD0:STREAMMUSIC\\%s", m_MusicNight.m_sSound.CStr());
                        if (!m_pMusicSource->Play(g_pExoResMan->CacheResource(sFileName, RESTYPE_BMU),
                                                  RESTYPE_BMU, FALSE, 1, FALSE))
                        {
                            m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
                        }
                    }
                    else
                    {
                        CExoStreamingSoundSource* pSource =
                            g_pAppManager->GetClientExoApp()->AquireLoadMusic(m_MusicNight.m_sSound);
                        if (pSource != NULL)
                        {
                            delete m_pMusicSource;
                            m_pMusicSource = pSource;
                            m_pMusicSource->SetLooping(FALSE);
                            m_pMusicSource->SetPriorityGroup(
                                CExoStreamingSoundSource::PRIORITY_GROUP_MUSIC);
                        }
                        else if (!m_pMusicSource->Play(m_MusicNight.m_sSound, RESTYPE_BMU, FALSE, 1, FALSE))
                        {
                            m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
                        }
                    }
                }
#endif
            }
            m_bMusicPlaying = TRUE;
        }
    }
}
// PC 0x006E7980 GOG 0x006E7640 Xbox 0x000B6920
void CSWCAmbientSound::SetMusicDayTrack(int nTrack,
                                        BOOL bStreamingMusicForMovie)
{
    CExoString sPlayingFile;

    m_pMusicSource->GetFilePlaying().CopyToString(sPlayingFile);
    m_pMusicSource->SetStreamingMusicForMovie(bStreamingMusicForMovie);
    if (m_pMusicSource->IsPlaying() &&
        sPlayingFile.CompareNoCase(m_MusicDay.m_sSound))
    {
        PlayMusic(FALSE);
    }
    ReadInfo(TRUE, nTrack, &m_MusicDay);
    m_nMusicDayTrack = nTrack;
    PlayMusic(TRUE);
    m_nTimeRemaining = 1;
}
// PC 0x006E7A50 GOG 0x006E7710 Xbox 0x000B69C0
void CSWCAmbientSound::SetMusicNightTrack(int nTrack,
                                        BOOL bStreamingMusicForMovie)
{
    CExoString sPlayingFile;

    m_pMusicSource->GetFilePlaying().CopyToString(sPlayingFile);
    m_pMusicSource->SetStreamingMusicForMovie(bStreamingMusicForMovie);
    if (m_pMusicSource->IsPlaying() &&
        sPlayingFile.CompareNoCase(m_MusicNight.m_sSound))
    {
        PlayMusic(FALSE);
    }
    ReadInfo(TRUE, nTrack, &m_MusicNight);
    m_nMusicNightTrack = nTrack;
    PlayMusic(TRUE);
    m_nTimeRemaining = 1;
}
// PC 0x006E7B20 GOG 0x006E77E0 Xbox 0x000B6A60
void CSWCAmbientSound::PlayBattleMusic(BOOL bPlay)
{
    CResRef cResRef;
    CExoString sPlayingFile;

    if (m_bSoundEnabled)
    {
        PlayTruncated(bPlay, AMBIENT_SOUND_PRIORITY_BATTLE);
    }
    else if (!bPlay)
    {
        if (m_bBattlePlaying)
        {
            m_pMusicSource->SetLooping(FALSE);
            m_pMusicSource->FadeAndStop(BATTLE_FADE_DURATION);
            if (m_bStarted)
            {
                PlayStinger(&m_BattleMusic);
                PlayMusic(TRUE);
            }
            m_bBattlePlaying = FALSE;
        }
    }
    else if (m_bStarted && m_bSoundsStarted &&
             m_BattleMusic.m_sSound != "")
    {
        m_bBattlePlaying = TRUE;
        if (m_pMusicSource->IsPlaying())
        {
            m_pMusicSource->GetFilePlaying().CopyToString(sPlayingFile);
            if (!sPlayingFile.CompareNoCase(m_BattleMusic.m_sSound))
            {
                m_pMusicSource->FadeAndStop(BATTLE_FADE_DURATION);
                m_bMusicPlaying = FALSE;
                m_nTimeRemaining = 10;
                ResetLastUpdate();
            }
        }
        else
        {
            m_pMusicSource->SetPriorityGroup(2);
#ifdef _XBOX
            m_pMusicSource->SetLooping(TRUE);
#endif
#ifdef _XBOX
            if (!m_pMusicSource->Play(m_BattleMusic.m_sSound, RESTYPE_BMU, FALSE, 1, FALSE))
#else
            CResRef cBattleResRef(m_BattleMusic.m_sSound);
            if (!m_pMusicSource->Play(cBattleResRef, RESTYPE_BMU, FALSE, TRUE, FALSE))
#endif
            {
                m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
            }
            else
            {
                m_nTimeRemaining = 0;
            }
        }
    }
}
// PC 0x006E7E60 GOG 0x006E7B20 Xbox 0x000B6DB0
void CSWCAmbientSound::SetBattleMusicTrack(int nTrack)
{
    CExoString sPlayingFile;
    BOOL bPlaying;

    m_pMusicSource->GetFilePlaying().CopyToString(sPlayingFile);
    bPlaying = m_pMusicSource->IsPlaying() &&
        sPlayingFile.CompareNoCase(m_BattleMusic.m_sSound);
    if (bPlaying)
    {
        PlayBattleMusic(FALSE);
    }
    ReadInfo(TRUE, nTrack, &m_BattleMusic);
    m_nBattleTrack = nTrack;
    if (bPlaying)
    {
        PlayBattleMusic(TRUE);
    }
}
// PC 0x006E7F30 GOG 0x006E7BF0 Xbox 0x000B6E50
void CSWCAmbientSound::PlayAmbientSound(BOOL bPlay)
{
    if (m_bSoundsStarted)
    {
        if (m_bSoundEnabled)
        {
            PlayTruncated(bPlay, AMBIENT_SOUND_PRIORITY_AMBIENT);
        }
        else if (!bPlay)
        {
            m_pAmbientSource->FadeAndStop(AMBIENT_FADE_DURATION);
            m_bSoundPlaying = FALSE;
            m_bAmbientFallback = FALSE;
        }
        else if (m_bAmbientEnabled)
        {
            if (!m_pAmbientSource->IsPlaying())
            {
#ifdef _XBOX
                if (m_bDaytime)
                {
                    m_pAmbientSource->SetVolume(m_nDayVolume);
                    m_pAmbientSource->SetPriorityGroup(SOUND_PRIORITY_GROUP_AMBIENT);
                    m_bAmbientFallback =
                        !m_pAmbientSource->Play(m_AmbientDay.m_sSound, RESTYPE_MP3, FALSE, 1, FALSE);
                    if (m_bAmbientFallback)
                    {
                        m_bAmbientFallback =
                            !m_pAmbientSource->Play(m_AmbientDay.m_sSound, RESTYPE_WAV, FALSE, 1, FALSE);
                    }
                }
                else
                {
                    m_pAmbientSource->SetVolume(m_nNightVolume);
                    m_pAmbientSource->SetPriorityGroup(SOUND_PRIORITY_GROUP_AMBIENT);
                    m_bAmbientFallback =
                        !m_pAmbientSource->Play(m_AmbientNight.m_sSound, RESTYPE_MP3, FALSE, 1, FALSE);
                    if (m_bAmbientFallback)
                    {
                        m_bAmbientFallback =
                            !m_pAmbientSource->Play(m_AmbientNight.m_sSound, RESTYPE_WAV, FALSE, 1, FALSE);
                    }
                }
#else
                if (m_bDaytime)
                {
                    m_pAmbientSource->SetVolume(m_nDayVolume);
                    m_pAmbientSource->SetPriorityGroup(SOUND_PRIORITY_GROUP_AMBIENT);
                    {
                        CResRef cResRef(m_AmbientDay.m_sSound);
                        m_bAmbientFallback =
                            !m_pAmbientSource->Play(cResRef, RESTYPE_MP3, FALSE, TRUE, FALSE);
                    }
                    if (m_bAmbientFallback)
                    {
                        CResRef cResRef(m_AmbientDay.m_sSound);
                        m_bAmbientFallback =
                            !m_pAmbientSource->Play(cResRef, RESTYPE_WAV, FALSE, TRUE, FALSE);
                    }
                }
                else
                {
                    m_pAmbientSource->SetVolume(m_nNightVolume);
                    m_pAmbientSource->SetPriorityGroup(SOUND_PRIORITY_GROUP_AMBIENT);
                    {
                        CResRef cResRef(m_AmbientNight.m_sSound);
                        m_bAmbientFallback =
                            !m_pAmbientSource->Play(cResRef, RESTYPE_MP3, FALSE, TRUE, FALSE);
                    }
                    if (m_bAmbientFallback)
                    {
                        CResRef cResRef(m_AmbientNight.m_sSound);
                        m_bAmbientFallback =
                            !m_pAmbientSource->Play(cResRef, RESTYPE_WAV, FALSE, TRUE, FALSE);
                    }
                }
#endif
            }
            m_bSoundPlaying = TRUE;
        }
    }
}
// PC 0x006E8220 GOG 0x006E7EE0 Xbox 0x000B7140
void CSWCAmbientSound::SetAmbientDayTrack(int nTrack)
{
    CExoString sPlayingFile;

    m_pAmbientSource->GetFilePlaying().CopyToString(sPlayingFile);
    if (m_pAmbientSource->IsPlaying() &&
        sPlayingFile.CompareNoCase(m_AmbientDay.m_sSound))
    {
        PlayAmbientSound(FALSE);
    }
    ReadInfo(FALSE, nTrack, &m_AmbientDay);
    m_nSoundDayTrack = nTrack;
    PlayAmbientSound(TRUE);
}
// PC 0x006E82E0 GOG 0x006E7FA0 Xbox 0x000B71D0
void CSWCAmbientSound::SetAmbientNightTrack(int nTrack)
{
    CExoString sPlayingFile;

    m_pAmbientSource->GetFilePlaying().CopyToString(sPlayingFile);
    if (m_pAmbientSource->IsPlaying() &&
        sPlayingFile.CompareNoCase(m_AmbientNight.m_sSound))
    {
        PlayAmbientSound(FALSE);
    }
    ReadInfo(FALSE, nTrack, &m_AmbientNight);
    m_nSoundNightTrack = nTrack;
    PlayAmbientSound(TRUE);
}
// PC 0x006E83A0 GOG 0x006E8060 Xbox 0x000B7260
void CSWCAmbientSound::LoadFromMessage(CSWCMessage* pMessage)
{
    m_bMusicPlaying = pMessage->ReadBOOL();
    m_bBattlePlaying = pMessage->ReadBOOL();
    m_bSoundPlaying = pMessage->ReadBOOL();
    m_MusicDelay = pMessage->ReadINT(32);
    m_MusicDelay = m_MusicDelay > 1 ? m_MusicDelay : 1;
    m_nMusicDayTrack = pMessage->ReadINT(32);
    m_nMusicNightTrack = pMessage->ReadINT(32);
    m_nBattleTrack = pMessage->ReadINT(32);
    m_nSoundDayTrack = pMessage->ReadINT(32);
    m_nSoundNightTrack = pMessage->ReadINT(32);
    m_nDayVolume = pMessage->ReadBYTE(8);
    m_nNightVolume = pMessage->ReadBYTE(8);

    ReadInfo(TRUE, m_nMusicDayTrack, &m_MusicDay);
    ReadInfo(TRUE, m_nMusicNightTrack, &m_MusicNight);
    ReadInfo(TRUE, m_nBattleTrack, &m_BattleMusic);
    ReadInfo(FALSE, m_nSoundDayTrack, &m_AmbientDay);
    ReadInfo(FALSE, m_nSoundNightTrack, &m_AmbientNight);
}
// PC 0x006E6CE0 GOG 0x006E69A0 Xbox 0x000B5B40
void CSWCAmbientSound::ReadInfo(BOOL bMusic, int nRow,
                              CSWCAmbientSoundTrack* pTrack)
{
    CExoString sResource;

    if (bMusic)
    {
        CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(pArrays->m_pAmbientMusic);
        C2DA* pMusic = pArrays->m_pAmbientMusic;

        if (pMusic->GetCExoStringEntry(nRow, "Resource", &sResource))
        {
            pTrack->m_sSound = sResource.UpperCase();
        }
        else
        {
            pTrack->m_sSound = "";
        }

        if (pMusic->GetCExoStringEntry(nRow, "Stinger1", &sResource))
        {
            pTrack->m_sStinger1 = sResource.UpperCase();
        }
        else
        {
            pTrack->m_sStinger1 = "";
        }

        if (pMusic->GetCExoStringEntry(nRow, "Stinger2", &sResource))
        {
            pTrack->m_sStinger2 = sResource.UpperCase();
        }
        else
        {
            pTrack->m_sStinger2 = "";
        }

        if (pMusic->GetCExoStringEntry(nRow, "Stinger3", &sResource))
        {
            pTrack->m_sStinger3 = sResource.UpperCase();
        }
        else
        {
            pTrack->m_sStinger3 = "";
        }
    }
    else
    {
        CTwoDimArrays* pSoundArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(pSoundArrays->m_pAmbientSound);
        C2DA* pSound = pSoundArrays->m_pAmbientSound;

        if (pSound->GetCExoStringEntry(nRow, "Resource", &sResource))
        {
            pTrack->m_sSound = sResource.UpperCase();
            m_bAmbientFallback = FALSE;
        }
        else
        {
            pTrack->m_sSound = "";
        }
    }
}

static void DeleteStreamingSource(CExoStreamingSoundSource* pSource)
{
    delete pSource;
}
// PC 0x006E6FB0 GOG 0x006E6C70 Xbox 0x000B5DC0
void CSWCAmbientSound::PlayStinger(CSWCAmbientSoundTrack* pTrack)
{
    CResRef cStinger;

    if (m_bSoundsStarted)
    {
        if (pTrack->m_sStinger1 != "")
        {
            int nStingers = 1;
            if (pTrack->m_sStinger2 != "")
            {
                nStingers = 2;
                if (pTrack->m_sStinger3 != "")
                {
                    nStingers = 3;
                }
            }

            switch (rand() % nStingers)
            {
            case 0:
                cStinger = pTrack->m_sStinger1;
                break;
            case 1:
                cStinger = pTrack->m_sStinger2;
                break;
            case 2:
                cStinger = pTrack->m_sStinger3;
                break;
            }

            delete m_pStingerSource;
            m_pStingerSource = new CExoStreamingSoundSource(TRUE);
            m_pStingerSource->SetPriorityGroup(
                CExoStreamingSoundSource::PRIORITY_GROUP_STINGER);
            if (!m_pStingerSource->Play(cStinger, RESTYPE_BMU, FALSE, TRUE, FALSE))
            {
                if (!m_pStingerSource->Play(cStinger, RESTYPE_WAV, FALSE, FALSE, FALSE))
                {
                    delete m_pStingerSource;
                    m_pStingerSource = NULL;
                }
            }
        }
    }
}
// PC 0x006E7130 GOG 0x006E6DF0 Xbox 0x000B5F30
void CSWCAmbientSound::ResetLastUpdate()
{
    CClientExoApp* pClientExoApp;

    pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetPauseTimer()->GetWorldTime(
        &m_nLastUpdateLow, &m_nLastUpdateHigh);
}
// PC 0x006E84A0 GOG 0x006E8160 Xbox 0x000B7360
void CSWCAmbientSound::Update()
{

#ifdef _XBOX
    if (!m_pMusicSource->IsPlaying())
#else
    if (!m_pMusicSource->IsPlaying() &&
        g_pExoSound->GetSoundMode() != CExoSound::CEXOSOUND_MODE_PAUSE_ALL &&
        !g_pExoSound->GetLostFocusPaused())
#endif
    {
        if (m_nTimeRemaining > 0)
        {
            unsigned long nTimeDiff = GetTimeDiff();
            if (nTimeDiff >= m_nTimeRemaining)
            {
                m_nTimeRemaining = 0;
                if (!m_bSoundEnabled)
                {
                    if (m_bBattlePlaying)
                    {
                        PlayBattleMusic(TRUE);
                    }
                    else
                    {
                        PlayMusic(TRUE);
                    }
                }
                else
                {
                    PlayTruncated(TRUE, AMBIENT_SOUND_PRIORITY_LOW);
                }
            }
            else
            {
                m_nTimeRemaining -= nTimeDiff;
                ResetLastUpdate();
            }
        }
        else if (m_bMusicPlaying || m_bBattlePlaying)
        {
            if (!m_bSoundEnabled)
            {
                if (m_bBattlePlaying)
                {
                    m_nTimeRemaining = BATTLE_DELAY;
                }
                else
                {
                    m_nTimeRemaining = m_MusicDelay > 1 ? m_MusicDelay : 1;
                }
            }
            else
            {
                m_nTimeRemaining = 10;
            }
            ResetLastUpdate();
        }
    }

#ifdef _XBOX
    if (!m_bSoundEnabled &&
        !m_pAmbientSource->IsPlaying() &&
        m_bSoundPlaying &&
        !m_bAmbientFallback)
#else
    if (!m_bSoundEnabled &&
        !m_pAmbientSource->IsPlaying() &&
        g_pExoSound->GetSoundMode() != CExoSound::CEXOSOUND_MODE_PAUSE_ALL &&
        g_pExoSound->GetSoundMode() !=
            CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC &&
        m_bSoundPlaying &&
        !m_bAmbientFallback &&
        !g_pExoSound->GetLostFocusPaused())
#endif
    {
        PlayAmbientSound(TRUE);
    }
}
// PC 0x006E7160 GOG 0x006E6E20 Xbox 0x000B5F60
int CSWCAmbientSound::GetTimeDiff()
{
    CClientExoApp* pClientExoApp;
    unsigned long nCurrentDay;
    unsigned long nCurrentTime;
    unsigned long nDifferenceDay;
    unsigned long nDifferenceTime;

    pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetPauseTimer()->GetWorldTime(&nCurrentDay, &nCurrentTime);
    pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetPauseTimer()->SubtractWorldTimes(
        nCurrentDay, nCurrentTime, m_nLastUpdateLow, m_nLastUpdateHigh,
        &nDifferenceDay, &nDifferenceTime);
    return nDifferenceTime;
}
// PC 0x006E71D0 GOG 0x006E6E90 Xbox 0x000B5FD0
void CSWCAmbientSound::PlayTruncated(BOOL bPlay, CSWCAmbientSoundPriority nPriority)
{
    switch (nPriority)
    {
    case AMBIENT_SOUND_PRIORITY_AMBIENT:
        m_bSoundPlaying = bPlay;
        break;
    case AMBIENT_SOUND_PRIORITY_BATTLE:
        m_bBattlePlaying = bPlay;
        break;
    case AMBIENT_SOUND_PRIORITY_MUSIC:
        m_bMusicPlaying = bPlay;
        break;
    }

    m_nTimeRemaining = 10;
    if (m_pMusicSource->IsPlaying())
    {
        if (nPriority > m_nMusicPlayingType)
        {
            if (bPlay)
            {
                m_pMusicSource->FadeAndStop(TRUNCATED_FADE_DURATION);
            }
        }
        else if (nPriority == m_nMusicPlayingType && !bPlay)
        {
            m_pMusicSource->FadeAndStop(TRUNCATED_FADE_DURATION);
            if (nPriority == AMBIENT_SOUND_PRIORITY_BATTLE)
            {
                PlayStinger(&m_BattleMusic);
            }
        }
    }
    else if (bPlay)
    {
        if (m_bBattlePlaying)
        {
            if (!m_pMusicSource->Play(m_BattleMusic.m_sSound, RESTYPE_BMU, FALSE, TRUE, FALSE))
            {
                m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
            }
            m_nMusicPlayingType = MUSIC_PLAYING_BATTLE;
        }
        else if (m_bSoundPlaying)
        {
            if (m_bDaytime)
            {
                if (!m_pMusicSource->Play(m_AmbientDay.m_sSound, RESTYPE_WAV, FALSE, TRUE, FALSE))
                {
                    m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
                }
                m_nMusicPlayingType = MUSIC_PLAYING_AMBIENT;
            }
            else
            {
                if (!m_pMusicSource->Play(m_AmbientNight.m_sSound, RESTYPE_WAV, FALSE, TRUE, FALSE))
                {
                    m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
                }
                m_nMusicPlayingType = MUSIC_PLAYING_AMBIENT;
            }
        }
        else if (m_bMusicPlaying)
        {
            if (m_bDaytime)
            {
                if (!m_pMusicSource->Play(m_MusicDay.m_sSound, RESTYPE_BMU, FALSE, TRUE, FALSE))
                {
                    m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
                }
                m_nMusicPlayingType = MUSIC_PLAYING_MUSIC;
            }
            else
            {
                if (!m_pMusicSource->Play(m_MusicNight.m_sSound, RESTYPE_BMU, FALSE, TRUE, FALSE))
                {
                    m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
                }
                m_nMusicPlayingType = MUSIC_PLAYING_MUSIC;
            }
        }
        else
        {
            m_nTimeRemaining = STREAM_DOESNT_EXIST_DELAY;
            m_nMusicPlayingType = MUSIC_PLAYING_NONE;
        }
    }
}
// PC 0x006E73E0 GOG 0x006E70A0 Xbox 0x000B61E0
CSWCAmbientSound::CSWCAmbientSound(CSWCArea* pArea)
{
    m_nTimeRemaining = 0;
    m_MusicDelay = 30000;
    m_pMusicSource = new CExoStreamingSoundSource(TRUE);
    m_pAmbientSource = new CExoStreamingSoundSource(TRUE);
    m_pMusicSource->SetLooping(FALSE);
    m_pAmbientSource->SetLooping(TRUE);
    m_pAmbientSource->SetPriorityGroup(SOUND_PRIORITY_GROUP_AMBIENT);
    m_bStarted = TRUE;
    m_bAmbientEnabled = TRUE;
    m_bSoundsStarted = FALSE;
    m_pArea = pArea;
    m_bDaytime = TRUE;
    m_bSoundEnabled = FALSE;
    m_nMusicPlayingType = MUSIC_PLAYING_NONE;
    m_pStingerSource = NULL;
    m_bAmbientFallback = FALSE;
    m_bBattlePlaying = FALSE;
}
// PC 0x006E7570 GOG 0x006E7230 Xbox 0x000B6390
CSWCAmbientSound::~CSWCAmbientSound()
{
    if (m_pMusicSource != NULL)
    {
        delete m_pMusicSource;
        m_pMusicSource = NULL;
    }
    if (m_pAmbientSource != NULL)
    {
        delete m_pAmbientSource;
        m_pAmbientSource = NULL;
    }
}
// PC 0x006E7650 GOG 0x006E7310 Xbox 0x000B64A0
void CSWCAmbientSound::StopSounds(BOOL bMusicOnly)
{
    PlayMusic(FALSE);
    m_bBattlePlaying = FALSE;
    m_nTimeRemaining = 0;
    if (bMusicOnly)
    {
        m_pAmbientSource->Stop();
        m_bSoundPlaying = FALSE;
        m_bAmbientFallback = FALSE;
    }
    else
    {
        PlayAmbientSound(FALSE);
    }
}

// Dead code: not in the PC executable
void CSWCAmbientSound::StopAllMusic()
{
    PlayMusic(FALSE);
    m_bBattlePlaying = FALSE;
    m_nTimeRemaining = 0;
}

#if defined(_XBOX) && defined(_DEBUG)

#include "aurconsole.h"
#include "nwcarea.h"
char* SetMusicVolume(char* szArgs)
{
    if (g_pAppManager->GetClientExoApp() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule()->GetArea() != NULL)
    {
        CSWCAmbientSound* pAmbientSound =
            g_pAppManager->GetClientExoApp()->GetModule()->GetArea()->GetAmbientSound();
        if (pAmbientSound != NULL)
        {
            int nVolume = atoi(szArgs);
            if (nVolume >= 0 && nVolume <= CExoSound::CMAX_VOLUME)
            {
                pAmbientSound->SetMusicVolume((unsigned char)nVolume);
                return "Success";
            }
        }
    }
    return "Failed";
}
ConsoleFunc ConFSetMusicVolume("SetMusicVolume", SetMusicVolume);
#endif
