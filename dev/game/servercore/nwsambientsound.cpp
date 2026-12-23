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
CSWSAmbientSound::CSWSAmbientSound(OBJECT_ID oidArea)
{
    m_oidArea = oidArea;
}
// PC 0x005C95F0  Xbox 0x00247E90
BOOL CSWSAmbientSound::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;

    m_nMusicDelay =
        pRes->ReadFieldINT(pStruct, "MusicDelay", bSuccess, m_nMusicDelay);
    m_nMusicDayTrack =
        pRes->ReadFieldINT(pStruct, "MusicDay", bSuccess, m_nMusicDayTrack);
    m_nMusicNightTrack =
        pRes->ReadFieldINT(pStruct, "MusicNight", bSuccess, m_nMusicNightTrack);
    m_nBattleTrack = pRes->ReadFieldINT(pStruct, "MusicBattle", bSuccess,
                                        m_nBattleTrack);
    m_nSoundDayTrack = pRes->ReadFieldINT(pStruct, "AmbientSndDay", bSuccess,
                                          m_nSoundDayTrack);
    m_nSoundNightTrack = pRes->ReadFieldINT(pStruct, "AmbientSndNight",
                                            bSuccess, m_nSoundNightTrack);
    m_nDayVolume = pRes->ReadFieldINT(pStruct, "AmbientSndDayVol",
                                      bSuccess, m_nDayVolume);
    m_nNightVolume = pRes->ReadFieldINT(pStruct, "AmbientSndNitVol",
                                        bSuccess, m_nNightVolume);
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
BOOL CSWSAmbientSound::Save(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldINT(pStruct, m_nMusicDelay, "MusicDelay");
    pRes->WriteFieldINT(pStruct, m_nMusicDayTrack, "MusicDay");
    pRes->WriteFieldINT(pStruct, m_nMusicNightTrack, "MusicNight");
    pRes->WriteFieldINT(pStruct, m_nBattleTrack, "MusicBattle");
    pRes->WriteFieldINT(pStruct, m_nSoundDayTrack, "AmbientSndDay");
    pRes->WriteFieldINT(pStruct, m_nSoundNightTrack, "AmbientSndNight");
    pRes->WriteFieldINT(pStruct, m_nDayVolume, "AmbientSndDayVol");
    return pRes->WriteFieldINT(pStruct, m_nNightVolume,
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
    pMessage->WriteINT(m_nBattleTrack, 32);
    pMessage->WriteINT(m_nSoundDayTrack, 32);
    pMessage->WriteINT(m_nSoundNightTrack, 32);
    pMessage->WriteBYTE(m_nDayVolume, 8);
    pMessage->WriteBYTE(m_nNightVolume, 8);
}
// PC 0x005C9820  Xbox 0x002480C0
int CSWSAmbientSound::GetPlayersInArea(CExoArrayList<unsigned long>* pPlayerList)
{
    CExoLinkedListNode* pNode;
    CSWSPlayer* pPlayer;

    pPlayerList->SetSize(0);
    CExoLinkedList < CSWSClient >* pPlayers = g_pAppManager->m_pServerExoApp->GetPlayerList();
    if (pPlayers != NULL)
    {
        pNode = pPlayers->GetHeadPos();
        while (pNode != NULL)
        {
            pPlayer = (CSWSPlayer*)pPlayers->GetAtPos(pNode);
            if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
            {
                CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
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
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;

    m_bMusicPlaying = bPlay;
    int nPlayerCount = GetPlayersInArea(&lstPlayers);
    for (int i = 0; i < nPlayerCount; i++)
    {
        pMessage->SendServerToPlayerAmbientMusicPlay(
            lstPlayers[i], bPlay);
    }
}
// PC 0x005C99A0  Xbox 0x00248240
void CSWSAmbientSound::SetMusicDelay(int nDelay)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_nMusicDelay != nDelay)
    {
        m_nMusicDelay = nDelay;
        int nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (int i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientMusicSetDelay(
                lstPlayers[i], nDelay);
        }
    }
}
// PC 0x005C9A40  Xbox 0x002482E0
void CSWSAmbientSound::SetMusicDayTrack(int nTrack)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    m_nMusicDayTrack = nTrack;
    int nPlayerCount = GetPlayersInArea(&lstPlayers);
    for (int i = 0; i < nPlayerCount; i++)
    {
        pMessage->SendServerToPlayerAmbientMusicChangeTrack(
            lstPlayers[i], TRUE, nTrack);
    }
}
// PC 0x005C9AE0  Xbox 0x00248380
void CSWSAmbientSound::SetMusicNightTrack(int nTrack)
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_nMusicNightTrack != nTrack)
    {
        m_nMusicNightTrack = nTrack;
        int nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (int i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientMusicChangeTrack(
                lstPlayers[i], FALSE, nTrack);
        }
    }
}
// PC 0x005C9B90  Xbox 0x00248430
void CSWSAmbientSound::PlayBattleMusic(BOOL bPlay)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_bBattlePlaying != bPlay)
    {
        m_bBattlePlaying = bPlay;
        int nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (int i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientBattleMusicPlay(
                lstPlayers[i], bPlay);
        }
    }
}
// PC 0x005C9C30  Xbox 0x002484D0
void CSWSAmbientSound::SetBattleMusicTrack(int nTrack)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_nBattleTrack != nTrack)
    {
        m_nBattleTrack = nTrack;
        int nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (int i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientBattleMusicChange(
                lstPlayers[i], nTrack);
        }
    }
}
// PC 0x005C9CD0  Xbox 0x00248570
void CSWSAmbientSound::PlayAmbientSound(BOOL bPlay)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    m_bSoundPlaying = bPlay;
    int nPlayerCount = GetPlayersInArea(&lstPlayers);
    for (int i = 0; i < nPlayerCount; i++)
    {
        pMessage->SendServerToPlayerAmbientSoundLoopPlay(lstPlayers[i],
                                                         bPlay);
    }
}
// PC 0x005C9D70  Xbox 0x00248610
void CSWSAmbientSound::SetAmbientDayTrack(int nTrack)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_nSoundDayTrack != nTrack)
    {
        m_nSoundDayTrack = nTrack;
        int nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (int i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientSoundLoopChange(
                lstPlayers[i], TRUE, nTrack);
        }
    }
}
// PC 0x005C9E20  Xbox 0x002486C0
void CSWSAmbientSound::SetAmbientNightTrack(int nTrack)
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (m_nSoundNightTrack != nTrack)
    {
        m_nSoundNightTrack = nTrack;
        int nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (int i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientSoundLoopChange(
                lstPlayers[i], FALSE, nTrack);
        }
    }
}
// PC 0x005C9ED0  Xbox 0x00248770
void CSWSAmbientSound::SetAmbientDayVolume(int nVolume)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (nVolume >= 0 && nVolume <= 100 && m_nDayVolume != nVolume)
    {
        m_nDayVolume = nVolume;
        int nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (int i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientSoundVolumeChange(
                lstPlayers[i], TRUE, nVolume);
        }
    }
}
// PC 0x005C9F80  Xbox 0x00248820
void CSWSAmbientSound::SetAmbientNightVolume(int nVolume)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoArrayList<unsigned long> lstPlayers;
    if (nVolume >= 0 && nVolume <= 100 && m_nNightVolume != nVolume)
    {
        m_nNightVolume = nVolume;
        int nPlayerCount = GetPlayersInArea(&lstPlayers);
        for (int i = 0; i < nPlayerCount; i++)
        {
            pMessage->SendServerToPlayerAmbientSoundVolumeChange(
                lstPlayers[i], FALSE, nVolume);
        }
    }
}
