#include "exobase.h"
#include "resgff.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "nwsarea.h"
#include "nwsplayer.h"
#include "nwmessage.h"
#include "nwsambientsound.h"
#include "nwrules.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "exoresman.h"

const int CSWSAmbientSound::BATTLE_DELAY = 5000;
// PC 0x005C95A0  Xbox 0x00247E40
CSWSAmbientSound::CSWSAmbientSound(unsigned long oidArea)
{
    m_oidArea = oidArea;
}
// PC 0x005C95F0  Xbox 0x00247E90
BOOL CSWSAmbientSound::Load(CResGFF* pRes, CResStruct* pStruct)
{
    int bSuccess;

    m_nMusicDelay =
        pRes->ReadFieldINT(pStruct, "MusicDelay", bSuccess, m_nMusicDelay);
    m_nMusicDayTrack =
        pRes->ReadFieldINT(pStruct, "MusicDay", bSuccess, m_nMusicDayTrack);
    m_nMusicNightTrack =
        pRes->ReadFieldINT(pStruct, "MusicNight", bSuccess, m_nMusicNightTrack);
    m_nBattleMusicTrack = pRes->ReadFieldINT(pStruct, "MusicBattle", bSuccess,
                                             m_nBattleMusicTrack);
    m_nAmbientDayTrack = pRes->ReadFieldINT(pStruct, "AmbientSndDay", bSuccess,
                                            m_nAmbientDayTrack);
    m_nAmbientNightTrack = pRes->ReadFieldINT(pStruct, "AmbientSndNight",
                                              bSuccess, m_nAmbientNightTrack);
    m_nAmbientDayVolume = pRes->ReadFieldINT(pStruct, "AmbientSndDayVol",
                                             bSuccess, m_nAmbientDayVolume);
    m_nAmbientNightVolume = pRes->ReadFieldINT(pStruct, "AmbientSndNitVol",
                                               bSuccess, m_nAmbientNightVolume);
    return bSuccess;
}
// Dead code: not in the PC executable
void CSWSAmbientSound::CacheSound(int nTrack, BOOL bMusic)
{
    CExoString sResource;
    CExoString sFileName;
    C2DA* pTable = bMusic ? g_pRules->m_p2DArrays->m_pAmbientMusic
                          : g_pRules->m_p2DArrays->m_pAmbientSound;

    if (pTable->GetCExoStringEntry(nTrack, CExoString("Resource"), &sResource))
    {
        sFileName.Format("HD0:STREAMMUSIC\\%s", sResource.CStr());
        g_pExoResMan->CacheResource(sFileName, RESTYPE_WAV);
    }
}
// PC 0x005C96E0  Xbox 0x00247F80
int CSWSAmbientSound::Save(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldINT(pStruct, m_nMusicDelay, "MusicDelay");
    pRes->WriteFieldINT(pStruct, m_nMusicDayTrack, "MusicDay");
    pRes->WriteFieldINT(pStruct, m_nMusicNightTrack, "MusicNight");
    pRes->WriteFieldINT(pStruct, m_nBattleMusicTrack, "MusicBattle");
    pRes->WriteFieldINT(pStruct, m_nAmbientDayTrack, "AmbientSndDay");
    pRes->WriteFieldINT(pStruct, m_nAmbientNightTrack, "AmbientSndNight");
    pRes->WriteFieldINT(pStruct, m_nAmbientDayVolume, "AmbientSndDayVol");
    return pRes->WriteFieldINT(pStruct, m_nAmbientNightVolume,
                               "AmbientSndNitVol");
}
// PC 0x005C9780  Xbox 0x00248020
void CSWSAmbientSound::PackIntoMessage(CSWSMessage* pMessage)
{
    pMessage->WriteBOOL(m_bMusicPlaying);
    pMessage->WriteBOOL(m_bBattlePlaying);
    pMessage->WriteBOOL(m_bSoundPlaying);
    pMessage->WriteINT(m_nMusicDelay, 32);
    pMessage->WriteINT(m_nMusicDayTrack, 32);
    pMessage->WriteINT(m_nMusicNightTrack, 32);
    pMessage->WriteINT(m_nBattleMusicTrack, 32);
    pMessage->WriteINT(m_nAmbientDayTrack, 32);
    pMessage->WriteINT(m_nAmbientNightTrack, 32);
    pMessage->WriteBYTE(m_nAmbientDayVolume, 8);
    pMessage->WriteBYTE(m_nAmbientNightVolume, 8);
}
// PC 0x005C9820  Xbox 0x002480C0
int CSWSAmbientSound::GetPlayersInArea(CExoArrayList<unsigned long>* pPlayerList)
{
    CExoLinkedList<CSWSClient>* pPlayers;
    CExoLinkedListNode* pNode;
    CSWSPlayer* pPlayer;
    CSWSCreature* pCreature;

    pPlayerList->SetSize(0);
    pPlayers = g_pAppManager->m_pServerExoApp->GetPlayerList();
    if (pPlayers != NULL)
    {
        pNode = pPlayers->GetHeadPos();
        while (pNode != NULL)
        {
            pPlayer = (CSWSPlayer*)pPlayers->GetAtPos(pNode);
            if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
            {
                pCreature = pPlayer->GetGameObject()->AsSWSCreature();
                if (pCreature != NULL && pCreature->GetArea() != NULL &&
                    pCreature->GetArea()->GetId() == m_oidArea)
                {
                    pPlayerList->Add(pPlayer->m_nPlayerId);
                }
            }
            pPlayers->GetNext(pNode);
        }
    }
    return pPlayerList->num;
}
// PC 0x005C9900  Xbox 0x002481A0
void CSWSAmbientSound::PlayMusic(BOOL bPlay)
{
    int i;
    int nPlayerCount;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;

    m_bMusicPlaying = bPlay;
    nPlayerCount = GetPlayersInArea(&lstPlayers);
    for (i = 0; i < nPlayerCount; i++)
    {
        pMessage->SendServerToPlayerAmbientMusicPlay(
            lstPlayers[i], bPlay);
    }
}
// PC 0x005C99A0  Xbox 0x00248240
void CSWSAmbientSound::SetMusicDelay(int nDelay)
{
    int i;
    int nPlayerCount;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_nMusicDelay != nDelay)
    {
        m_nMusicDelay = nDelay;
        nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientMusicSetDelay(
                lstPlayers[i], nDelay);
        }
    }
}
// PC 0x005C9A40  Xbox 0x002482E0
void CSWSAmbientSound::SetMusicDayTrack(int nTrack)
{
    int i;
    int nPlayerCount;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    m_nMusicDayTrack = nTrack;
    nPlayerCount = GetPlayersInArea(&lstPlayers);
    for (i = 0; i < nPlayerCount; i++)
    {
        pMessage->SendServerToPlayerAmbientMusicChangeTrack(
            lstPlayers[i], 1, nTrack);
    }
}
// PC 0x005C9AE0  Xbox 0x00248380
void CSWSAmbientSound::SetMusicNightTrack(int nTrack)
{
    int i;
    int nPlayerCount;
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_nMusicNightTrack != nTrack)
    {
        m_nMusicNightTrack = nTrack;
        nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientMusicChangeTrack(
                lstPlayers[i], 0, nTrack);
        }
    }
}
// PC 0x005C9B90  Xbox 0x00248430
void CSWSAmbientSound::PlayBattleMusic(BOOL bPlay)
{
    int i;
    int nPlayerCount;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_bBattlePlaying != bPlay)
    {
        m_bBattlePlaying = bPlay;
        nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientBattleMusicPlay(
                lstPlayers[i], bPlay);
        }
    }
}
// PC 0x005C9C30  Xbox 0x002484D0
void CSWSAmbientSound::SetBattleMusicTrack(int nTrack)
{
    int i;
    int nPlayerCount;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_nBattleMusicTrack != nTrack)
    {
        m_nBattleMusicTrack = nTrack;
        nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientBattleMusicChange(
                lstPlayers[i], nTrack);
        }
    }
}
// PC 0x005C9CD0  Xbox 0x00248570
void CSWSAmbientSound::PlayAmbientSound(BOOL bPlay)
{
    int i;
    int nPlayerCount;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    m_bSoundPlaying = bPlay;
    nPlayerCount = GetPlayersInArea(&lstPlayers);
    for (i = 0; i < nPlayerCount; i++)
    {
        pMessage->SendServerToPlayerAmbientSoundLoopPlay(lstPlayers[i],
                                                         bPlay);
    }
}
// PC 0x005C9D70  Xbox 0x00248610
void CSWSAmbientSound::SetAmbientDayTrack(int nTrack)
{
    int i;
    int nPlayerCount;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_nAmbientDayTrack != nTrack)
    {
        m_nAmbientDayTrack = nTrack;
        nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientSoundLoopChange(
                lstPlayers[i], 1, nTrack);
        }
    }
}
// PC 0x005C9E20  Xbox 0x002486C0
void CSWSAmbientSound::SetAmbientNightTrack(int nTrack)
{
    int i;
    int nPlayerCount;
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_nAmbientNightTrack != nTrack)
    {
        m_nAmbientNightTrack = nTrack;
        nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientSoundLoopChange(
                lstPlayers[i], 0, nTrack);
        }
    }
}
// PC 0x005C9ED0  Xbox 0x00248770
void CSWSAmbientSound::SetAmbientDayVolume(int nVolume)
{
    int i;
    int nPlayerCount;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (nVolume >= 0 && nVolume <= 100 && m_nAmbientDayVolume != nVolume)
    {
        m_nAmbientDayVolume = nVolume;
        nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientSoundVolumeChange(
                lstPlayers[i], 1, nVolume);
        }
    }
}
// PC 0x005C9F80  Xbox 0x00248820
void CSWSAmbientSound::SetAmbientNightVolume(int nVolume)
{
    int i;
    int nPlayerCount;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (nVolume >= 0 && nVolume <= 100 && m_nAmbientNightVolume != nVolume)
    {
        m_nAmbientNightVolume = nVolume;
        nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientSoundVolumeChange(
                lstPlayers[i], 0, nVolume);
        }
    }
}
