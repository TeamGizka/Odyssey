#include "exobase.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "clientexoapp.h"
#include "partytables.h"
#include "nwmessage.h"
#include "nwsobject.h"
#include "nwscreaturestats.h"
#include "nwsplayer.h"
#include "nwclass.h"
#include "exoresman.h"
#include "clientoptions.h"
#include "nwcarea.h"
#include "nwcmodule.h"
#include "aurcamera.h"
#include "aurbehavior.h"
#include "aurconsole.h"
#include "guiingame.h"

#include <stdio.h>
#include <string.h>

float g_fFPS = 1.0f;
BOOL g_bDontClearChatPrompt = FALSE;
BOOL g_bEnableMovieNotification = FALSE;
BOOL g_bEnableLiveContentIgnore = FALSE;

BOOL g_bProcessModuleMemUsage = FALSE;
char* g_szProcessModuleMemName = NULL;
// PC 0x00656580 GOG 0x00656430
BOOL GetCheatsTurnedOn()
{
#if defined(_XBOX) && !defined(_DEBUG)
    return FALSE;
#endif
    int nCheats = 0;
    CExoIni cIni;
    CExoString sValue;

    if (g_pAppManager->m_pServerExoApp == NULL)
    {
        return FALSE;
    }

    BOOL bRead;
    {
        CExoString sKey("EnableCheats");
        CExoString sSection("Game Options");
        CExoString sFile(".\\swkotor2.ini");

        bRead = cIni.ReadIniEntry(sValue, sFile, sSection, sKey);
    }
    if (bRead)
    {
        nCheats = sValue.AsINT();
        if (nCheats != 0)
        {
#ifndef _XBOX
            g_pAppManager->m_pServerExoApp->GetPartyTable()->m_bCheatUsed = TRUE;
#endif
        }
    }
    return nCheats == 1;
}
// PC 0x006566F0 GOG 0x006565A0 Xbox 0x001A2B40
void heal()
{
    if (GetCheatsTurnedOn())
    {
        g_pAppManager->m_pClientExoApp->GetSWCMessage()
            ->SendPlayerToServerCheat_Resurrect();
    }
}
// PC 0x00656710 GOG 0x006565C0
void CheatSetSkill(int nSkill, char* szValue)
{
    int nValue = 0;

    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nValue);
        if (g_pAppManager->m_pServerExoApp->GetPartyTable() != NULL)
        {
            if (nValue < 0)
            {
                nValue = 0;
            }
            else if (nValue > 99)
            {
                nValue = 99;
            }
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId());
            if (pCreature != NULL)
            {
                pCreature->m_pStats->SetSkillRank(nSkill, nValue);
            }
        }
    }
}
// PC 0x006567A0 GOG 0x00656650 Xbox 0x001A2B40
void setcomputeruse(char* szValue)
{
    CheatSetSkill(0, szValue);
}
// PC 0x006567B0 GOG 0x00656660 Xbox 0x001A2B40
void setdemolitions(char* szValue)
{
    CheatSetSkill(1, szValue);
}
// PC 0x006567C0 GOG 0x00656670 Xbox 0x001A2B40
void setstealth(char* szValue)
{
    CheatSetSkill(2, szValue);
}
// PC 0x006567D0 GOG 0x00656680 Xbox 0x001A2B40
void setawareness(char* szValue)
{
    CheatSetSkill(3, szValue);
}
// PC 0x006567E0 GOG 0x00656690 Xbox 0x001A2B40
void setpersuade(char* szValue)
{
    CheatSetSkill(4, szValue);
}
// PC 0x006567F0 GOG 0x006566A0 Xbox 0x001A2B40
void setrepair(char* szValue)
{
    CheatSetSkill(5, szValue);
}
// PC 0x00656800 GOG 0x006566B0 Xbox 0x001A2B40
void setsecurity(char* szValue)
{
    CheatSetSkill(6, szValue);
}
// PC 0x00656810 GOG 0x006566C0 Xbox 0x001A2B40
void settreatinjury(char* szValue)
{
    CheatSetSkill(7, szValue);
}
// PC 0x00656820 GOG 0x006566D0
void CheatSetAbility(int nAbility, char* szValue)
{
    int nValue = 0;

    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nValue);
        if (g_pAppManager->m_pServerExoApp->GetPartyTable() != NULL)
        {
            if (nValue < 0)
            {
                nValue = 0;
            }
            else if (nValue > 99)
            {
                nValue = 99;
            }
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId());
            if (pCreature != NULL)
            {
                CSWSCreatureStats* pStats = pCreature->m_pStats;
                if (pStats != NULL)
                {
                    switch (nAbility)
                    {
                    case 0:
                        pStats->SetSTRBase(nValue);
                        break;
                    case 1:
                        pStats->SetDEXBase(nValue);
                        break;
                    case 2:
                        pStats->SetCONBase(nValue);
                        break;
                    case 3:
                        pStats->SetINTBase(nValue);
                        break;
                    case 4:
                        pStats->SetWISBase(nValue);
                        break;
                    case 5:
                        pStats->SetCHABase(nValue);
                        break;
                    }
                }
            }
        }
    }
}
// PC 0x00656920 GOG 0x006567D0 Xbox 0x001A2B40
void setstrength(char* szValue)
{
    CheatSetAbility(0, szValue);
}
// PC 0x00656930 GOG 0x006567E0 Xbox 0x001A2B40
void setdexterity(char* szValue)
{
    int nValue = 0;

    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nValue);
        if (g_pAppManager->m_pServerExoApp->GetPartyTable() != NULL)
        {
            if (nValue < 0)
            {
                nValue = 0;
            }
            else if (nValue > 99)
            {
                nValue = 99;
            }
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId());
            if (pCreature != NULL)
            {
                CSWSCreatureStats* pStats = pCreature->m_pStats;
                if (pStats != NULL)
                {
                    pStats->SetDEXBase(nValue);
                }
            }
        }
    }
}
// PC 0x006569C0 GOG 0x00656870 Xbox 0x001A2B40
void setconstitution(char* szValue)
{
    int nValue = 0;

    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nValue);
        if (g_pAppManager->m_pServerExoApp->GetPartyTable() != NULL)
        {
            if (nValue < 0)
            {
                nValue = 0;
            }
            else if (nValue > 99)
            {
                nValue = 99;
            }
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId());
            if (pCreature != NULL)
            {
                CSWSCreatureStats* pStats = pCreature->m_pStats;
                if (pStats != NULL)
                {
                    pStats->SetCONBase(nValue);
                }
            }
        }
    }
}
// PC 0x00656A60 GOG 0x00656910 Xbox 0x001A2B40
void setintelligence(char* szValue)
{
    int nValue = 0;

    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nValue);
        if (g_pAppManager->m_pServerExoApp->GetPartyTable() != NULL)
        {
            if (nValue < 0)
            {
                nValue = 0;
            }
            else if (nValue > 99)
            {
                nValue = 99;
            }
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId());
            if (pCreature != NULL)
            {
                CSWSCreatureStats* pStats = pCreature->m_pStats;
                if (pStats != NULL)
                {
                    pStats->SetINTBase(nValue);
                }
            }
        }
    }
}
// PC 0x00656AF0 GOG 0x006569A0 Xbox 0x001A2B40
void setwisdom(char* szValue)
{
    int nValue = 0;

    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nValue);
        if (g_pAppManager->m_pServerExoApp->GetPartyTable() != NULL)
        {
            if (nValue < 0)
            {
                nValue = 0;
            }
            else if (nValue > 99)
            {
                nValue = 99;
            }
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId());
            if (pCreature != NULL)
            {
                CSWSCreatureStats* pStats = pCreature->m_pStats;
                if (pStats != NULL)
                {
                    pStats->SetWISBase(nValue);
                }
            }
        }
    }
}
// PC 0x00656B80 GOG 0x00656A30 Xbox 0x001A2B40
void setcharisma(char* szValue)
{
    int nValue = 0;

    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nValue);
        if (g_pAppManager->m_pServerExoApp->GetPartyTable() != NULL)
        {
            if (nValue < 0)
            {
                nValue = 0;
            }
            else if (nValue > 99)
            {
                nValue = 99;
            }
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId());
            if (pCreature != NULL)
            {
                CSWSCreatureStats* pStats = pCreature->m_pStats;
                if (pStats != NULL)
                {
                    pStats->SetCHABase(nValue);
                }
            }
        }
    }
}
// PC 0x00656C10 GOG 0x00656AC0 Xbox 0x001A2B40
void addexp(char* szValue)
{
    int nExperience = 0;

    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nExperience);
        if (nExperience > 0)
        {
            CSWPartyTable* pPartyTable =
                g_pAppManager->m_pServerExoApp->GetPartyTable();
            if (pPartyTable != NULL)
            {
                pPartyTable->DistributeExperience(nExperience, TRUE);
            }
        }
    }
}
// PC 0x00656C70 GOG 0x00656B20 Xbox 0x001A2B40
void turbo()
{
    if (GetCheatsTurnedOn())
    {
        int nFlags =
            g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nCheatFlags;

        g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nCheatFlags =
            nFlags == 0;
    }
}
// PC 0x00656CB0 GOG 0x00656B60 Xbox 0x001A2B40
void invulnerability()
{
    if (GetCheatsTurnedOn())
    {
        g_pAppManager->m_pClientExoApp->GetSWCMessage()
            ->SendPlayerToServerCheat_Invulnerability();
    }
}
// PC 0x00656CD0 GOG 0x00656B80 Xbox 0x001A2B40
void restartminigame()
{
    if (GetCheatsTurnedOn())
    {
        if (g_pAppManager->m_pClientExoApp->GetModule()->m_pArea->m_pMiniGame !=
            NULL)
        {
            g_pAppManager->m_pClientExoApp->GetModule()
                ->m_pArea->RestartMiniGame();
        }
    }
}
// PC 0x00656D10 GOG 0x00656BC0 Xbox 0x001A2B40
void bright()
{
    if (GetCheatsTurnedOn())
    {
        if (g_pAppManager != NULL)
        {
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
            if (pClient != NULL)
            {
                CSWCModule* pModule = pClient->GetModule();
                if (pModule != NULL)
                {
                    CSWCArea* pArea = pModule->m_pArea;
                    if (pArea != NULL)
                    {
                        pArea->ForceBrightSunAndMoon();
                    }
                }
            }
        }
    }
}
// PC 0x00656D50 GOG 0x00656C00 Xbox 0x001A2B40
void addlightside(int nAmount)
{
    if (GetCheatsTurnedOn())
    {
        if (g_pAppManager->m_pServerExoApp->GetPartyTable() != NULL)
        {
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId());
            if (pCreature != NULL)
            {
                short nShift = max(-100, min(100, nAmount));
                pCreature->m_pStats->ModifyAlignment(nShift, FALSE);
            }
        }
    }
}
// PC 0x00656DC0 GOG 0x00656C70 Xbox 0x001A2B40
void adddarkside(int nAmount)
{
    if (GetCheatsTurnedOn())
    {
        if (g_pAppManager->m_pServerExoApp->GetPartyTable() != NULL)
        {
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId());
            if (pCreature != NULL)
            {
                short nShift = min(100, max(-100, -nAmount));
                pCreature->m_pStats->ModifyAlignment(nShift, FALSE);
            }
        }
    }
}
// PC 0x00656E40 GOG 0x00656CF0 Xbox 0x001A2B40
void revealmap()
{
    if (GetCheatsTurnedOn())
    {
        g_bShowFogOfWar = g_bShowFogOfWar == FALSE;
    }
}
// PC 0x00656E60 GOG 0x00656D10 Xbox 0x00036CC0
void givecredits(char* szValue)
{
    int nCredits = 0;

    sscanf(szValue, "%d", &nCredits);
    if (GetCheatsTurnedOn())
    {
        if (nCredits > 0)
        {
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId());
            if (pCreature != NULL)
            {
                int nGold = nCredits;
                if (nCredits <= 99)
                {
                    nGold = 99;
                }
                pCreature->SetGold(nGold + pCreature->GetGold());
            }
        }
    }
}
// PC 0x00656EE0 GOG 0x00656D90 Xbox 0x00036CE0
void giveitem(char* szValue)
{
    if (GetCheatsTurnedOn())
    {
        char szResRef[256];
        char* pszSpace = strchr(szValue, ' ');

        if (pszSpace != NULL)
        {
            *pszSpace = 0;
            strcpy(szResRef, szValue);
        }
        else
        {
            strcpy(szResRef, szValue);
        }
        CResRef cResRef(szResRef);
        CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;

        pClient->CreatureAcquireItem(pClient->GetPlayerCreatureId(), cResRef);
    }
}
// PC 0x00656F60 GOG 0x00656E10 Xbox 0x001A2B40
void givemed(char* szValue)
{
    int nCount = 0;

#if !defined(_XBOX) || defined(_DEBUG)
    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nCount);
        if (nCount == 0 || nCount > 99)
        {
            nCount = 99;
        }
        for (int i = 0; i < nCount; i++)
        {
            CResRef cResRef("g_i_medeqpmnt02");
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;

            pClient->CreatureAcquireItem(pClient->GetPlayerCreatureId(),
                                         cResRef);
        }
    }
#endif
}
// PC 0x00656FF0 GOG 0x00656EA0 Xbox 0x001A2B40
void giverepair(char* szValue)
{
    int nCount = 0;

#if !defined(_XBOX) || defined(_DEBUG)
    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nCount);
        if (nCount == 0 || nCount > 99)
        {
            nCount = 99;
        }
        for (int i = 0; i < nCount; i++)
        {
            CResRef cResRef("g_i_drdrepeqp002");
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;

            pClient->CreatureAcquireItem(pClient->GetPlayerCreatureId(),
                                         cResRef);
        }
    }
#endif
}
// PC 0x00657080 GOG 0x00656F30 Xbox 0x001A2B40
void givecomspikes(char* szValue)
{
    int nCount = 0;

#if !defined(_XBOX) || defined(_DEBUG)
    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nCount);
        if (nCount == 0 || nCount > 99)
        {
            nCount = 99;
        }
        for (int i = 0; i < nCount; i++)
        {
            CResRef cResRef("g_i_progspike01");
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;

            pClient->CreatureAcquireItem(pClient->GetPlayerCreatureId(),
                                         cResRef);
        }
    }
#endif
}
// PC 0x00657110 GOG 0x00656FC0 Xbox 0x001A2B40
void givesecspikes(char* szValue)
{
    int nCount = 0;

#if !defined(_XBOX) || defined(_DEBUG)
    if (GetCheatsTurnedOn())
    {
        sscanf(szValue, "%d", &nCount);
        if (nCount == 0 || nCount > 99)
        {
            nCount = 99;
        }
        for (int i = 0; i < nCount; i++)
        {
            CResRef cResRef("g_i_secspike01");
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;

            pClient->CreatureAcquireItem(pClient->GetPlayerCreatureId(),
                                         cResRef);
        }
    }
#endif
}
// PC 0x006571A0 GOG 0x00657050 Xbox 0x001A2B40
void givesitharmour()
{
#if !defined(_XBOX) || defined(_DEBUG)
    if (GetCheatsTurnedOn())
    {
        CResRef cResRef("ptar_sitharmor");
        CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;

        pClient->CreatureAcquireItem(pClient->GetPlayerCreatureId(), cResRef);
    }
#endif
}
// PC 0x006571E0 GOG 0x00657090 Xbox 0x00036CE0
void warp(char* szValue)
{
    if (GetCheatsTurnedOn())
    {
        char szModule[256];
        char* pszSpace = strchr(szValue, ' ');

        if (pszSpace != NULL)
        {
            *pszSpace = 0;
            strcpy(szModule, szValue);
        }
        else
        {
            strcpy(szModule, szValue);
        }
        {
            CExoString sModule(szModule);
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;

            pServer->SetMoveToModuleString(sModule);
        }
        g_pAppManager->m_pServerExoApp->SetMoveToModulePending(TRUE);
    }
}
// PC 0x006572B0 GOG 0x00657160 Xbox 0x001A2B40
void infiniteuses()
{
    if (GetCheatsTurnedOn())
    {
        int nFlags =
            g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nDebugFlags;

        g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nDebugFlags =
            nFlags == 0;
    }
}
// PC 0x006572F0 GOG 0x006571A0 Xbox 0x001A2B40
void whereami()
{
    if (GetCheatsTurnedOn())
    {
        CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
        CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
            pServer->GetPlayerCreatureId());
        if (pCreature != NULL)
        {
            CExoString sMessage;
            if (g_pAppManager->m_pClientExoApp->GetModule() != NULL)
            {
                CSWCModule* pModule = g_pAppManager->m_pClientExoApp->GetModule();
                sMessage.Format("Module: %s",
                    pModule->m_sModuleName.CStr());
                AurPostString(sMessage.CStr(), 3, 3, 10.0f);
            }
            const Vector& vPosition = pCreature->m_vPosition;
            sMessage.Format("Position: (%3.2f, %3.2f, %3.2f)",
                (vPosition.m_fX), (vPosition.m_fY), (vPosition.m_fZ));
            AurPostString(sMessage.CStr(), 3, 4, 10.0f);
        }
    }
}
// PC 0x00657420 GOG 0x006572D0 Xbox 0x001A2B40
void addlevel()
{
    if (GetCheatsTurnedOn())
    {
        BOOL bJedi = FALSE;
        CSWSPlayer* pPlayer =
            g_pAppManager->m_pServerExoApp->GetClientObjectByPlayerId(0, 1);
        if (pPlayer != NULL)
        {
            OBJECT_ID oidCreature = pPlayer->m_oidPCObject;
            CSWSCreature* pCreature =
                g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                    oidCreature);
            if (pCreature != NULL)
            {
                for (int i = 0; i < pCreature->m_pStats->m_nNumMultiClasses; i++)
                {
                    if (CSWClass::IsJedi(int(pCreature->m_pStats->GetClass(i))))
                    {
                        bJedi = TRUE;
                    }
                }
                if (bJedi || pCreature->m_pStats->GetLevel() != 15)
                {
                    if (pCreature->m_pStats->GetLevel() != 20)
                    {
                        CSWSCreatureStats* pStats = pCreature->m_pStats;
                        CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;

                        pServer->GetPartyTable()->DistributeExperience(
                            pStats->GetExpNeededForLevelUp(), TRUE);
                    }
                }
            }
        }
    }
}

void dancedancemalak()  // PC 0x00657510 GOG 0x006573C0 Xbox 0x001A2B40
{
#ifndef _XBOX
    if (GetCheatsTurnedOn())
    {
        g_pAppManager->m_pClientExoApp->GetInGameGui()->m_bDanceDanceMalak = TRUE;
    }
#endif
}
// PC 0x00657540 GOG 0x006573F0 Xbox 0x00036D00
BOOL lockcamera(char* szValue)
{
    static BOOL bLockcamera = TRUE;
    CSWCModule* pModule = g_pAppManager->m_pClientExoApp->GetModule();

    if (pModule != NULL)
    {
        if (pModule->m_pModuleCamera != NULL)
        {
            CAurBehavior* pBehavior = pModule->m_pModuleCamera->GetBehavior(-1);
            if (pBehavior != NULL)
            {
                CAurBehaviorCameraFollow* pFollow =
                    pBehavior->AsBehaviorCameraFollow();
                if (pFollow != NULL && szValue != NULL)
                {
                    switch (*szValue)
                    {
                    case '0':
                        bLockcamera = FALSE;
                        pFollow->m_fClampDistance = 0.0f;
                        pFollow->m_fClampPitch = 0.0f;
                        break;
                    case '1':
                        bLockcamera = TRUE;
                        pFollow->m_fClampDistance = 1.0f;
                        pFollow->m_fClampPitch = 1.0f;
                        break;
                    }
                }
            }
        }
    }
    return bLockcamera;
}

#ifdef _XBOX
BOOL g_bMovieNotification;
#endif

#if defined(_XBOX) && defined(_DEBUG)

BOOL g_bLiveContentIgnore;

void ToggleMovieNotification()
{
    g_bMovieNotification = !g_bMovieNotification;
}

void ToggleLiveContentIgnore()
{
    g_bLiveContentIgnore = !g_bLiveContentIgnore;
}
#endif

#ifndef _XBOX
// Dead code: not in the PC executable
void ToggleMovieNotification()
{
    g_bEnableMovieNotification = !g_bEnableMovieNotification;
}

// Dead code: not in the PC executable
void ToggleLiveContentIgnore()
{
    g_bEnableLiveContentIgnore = !g_bEnableLiveContentIgnore;
}
#endif

ConsoleFunc ConFheal("heal", heal);
ConsoleFunc ConFsetcomputeruse("setcomputeruse", setcomputeruse);
ConsoleFunc ConFsetdemolitions("setdemolitions", setdemolitions);
ConsoleFunc ConFsetstealth("setstealth", setstealth);
ConsoleFunc ConFsetawareness("setawareness", setawareness);
ConsoleFunc ConFsetpersuade("setpersuade", setpersuade);
ConsoleFunc ConFsetrepair("setrepair", setrepair);
ConsoleFunc ConFsetsecurity("setsecurity", setsecurity);
ConsoleFunc ConFsettreatinjury("settreatinjury", settreatinjury);
ConsoleFunc ConFsetstrength("setstrength", setstrength);
ConsoleFunc ConFsetdexterity("setdexterity", setdexterity);
ConsoleFunc ConFsetconstitution("setconstitution", setconstitution);
ConsoleFunc ConFsetintelligence("setintelligence", setintelligence);
ConsoleFunc ConFsetwisdom("setwisdom", setwisdom);
ConsoleFunc ConFsetcharisma("setcharisma", setcharisma);
ConsoleFunc ConFaddexp("addexp", addexp);
ConsoleFunc ConFturbo("turbo", turbo);
ConsoleFunc ConFinvulnerability("invulnerability", invulnerability);
ConsoleFunc ConFrestartminigame("restartminigame", restartminigame);
ConsoleFunc ConFbright("bright", bright);
ConsoleFunc ConFaddlightside("addlightside", addlightside);
ConsoleFunc ConFadddarkside("adddarkside", adddarkside);
ConsoleFunc ConFrevealmap("revealmap", revealmap);
ConsoleFunc ConFgivecredits("givecredits", givecredits);
ConsoleFunc ConFgiveitem("giveitem", giveitem);
ConsoleFunc ConFgivemed("givemed", givemed);
ConsoleFunc ConFgiverepair("giverepair", giverepair);
ConsoleFunc ConFgivecomspikes("givecomspikes", givecomspikes);
ConsoleFunc ConFgivesecspikes("givesecspikes", givesecspikes);
ConsoleFunc ConFgivesitharmour("givesitharmour", givesitharmour);
ConsoleFunc ConFwarp("warp", warp);
ConsoleFunc ConFinfiniteuses("infiniteuses", infiniteuses);
ConsoleFunc ConFwhereami("whereami", whereami);
ConsoleFunc ConFaddlevel("addlevel", addlevel);
ConsoleFunc ConFdancedancemalak("dancedancemalak", dancedancemalak);
#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFToggleMovieNotification("ToggleMovieNotification", ToggleMovieNotification);
ConsoleFunc ConFToggleLiveContentIgnore("ToggleLiveContentIgnore", ToggleLiveContentIgnore);
#endif

#if !defined(_XBOX) || defined(_DEBUG)

#include "worldtimer.h"
#include "exoinput.h"
#include "twodimarray.h"

extern BOOL g_bEnableScreenCapture;
#endif

#if defined(_XBOX) && defined(_DEBUG)

char* fps(char* szArgs)
{
    static float fWindow = 2.0f;
    static char szFPS[64];
    static float fLastLow;
    static float fAverageFrameTime;
    static float fFrames;
    static float fTotalFrameTime;
    static float fLow;

    g_fFPS = 1000000.0f / (int)g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetSnapshotTimeDifference();
    float fFrameTime = 1.0f / g_fFPS;
    fWindow += fFrameTime;
    if (fWindow > 2.0f)
    {
        fWindow -= 2.0f;
        fAverageFrameTime = fTotalFrameTime / fFrames;
        fLastLow = fLow;
        fLow = g_fFPS;
        fTotalFrameTime = 0.0f;
        fFrames = 0.0f;
    }
    if (fWindow < -2.0f)
    {
        fWindow = -2.0f;
    }
    if (g_fFPS <= fLow)
    {
        fLow = g_fFPS;
    }
    fTotalFrameTime += fFrameTime;
    fFrames += 1.0f;
    sprintf(szFPS, "%04.1f (%04.1f) [%04.1f] %01.5f", g_fFPS, fLastLow > fLow ? fLow : fLastLow,
            1.0f / fAverageFrameTime, fFrameTime);
    return szFPS;
}

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* MacroRecord(char* szArgs)
{
    if (*szArgs == 0)
    {
        szArgs = "inputmacro.default";
    }
    if (!g_pAppManager->GetClientExoApp()->GetCaptureEvents())
    {
        g_pAppManager->GetClientExoApp()->SetCaptureEvents(szArgs);
        return "Macro is recording...";
    }
    g_pAppManager->GetClientExoApp()->SetCaptureEvents("");
    return "Finished Macro recording";
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* MacroStop(char* szArgs)
{
    g_pAppManager->GetClientExoApp()->SetCaptureEvents("");
    return "Finished Macro recording";
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* MacroPlay(char* szArgs)
{
    if (g_pAppManager->GetClientExoApp()->GetCaptureEvents())
    {
        return "Ignoring that one...";
    }
    g_pAppManager->GetClientExoApp()->SetCaptureEventPlayBack(*szArgs ? szArgs : "inputmacro.default");
    g_pAppManager->GetClientExoApp()->SetCaptureEventPlayBackRate(5);
    g_bEnableScreenCapture = FALSE;
    return "Playing Macro...";
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
int keyboardmode(char* szArgs)
{
    if (szArgs != NULL)
    {
        switch (*szArgs)
        {
        case '0':
            g_pExoInput->KeyboardModeOff();
            break;
        case '1':
            g_pExoInput->KeyboardModeOn();
            break;
        }
    }
    return g_pExoInput->GetKeyboardMode() != FALSE;
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* PlayMovie(char* szArgs)
{
    if (*szArgs == 0)
    {
        return "usage: PlayMovie sMovieName";
    }
    g_pExoInput->ClearEvents();
    g_pAppManager->GetClientExoApp()->ResetDriveAcceleration();
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL);
    int nResult;
    g_pAppManager->GetClientExoApp()->PlayMovie(szArgs, nResult, FALSE, FALSE);
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
    return "Playing movie...";
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* Binarize2DA(char* szArgs)
{
    static char szResult[256];
    CExoStringList* pList;
    char szFile[256];

    if (szArgs != NULL && *szArgs != 0)
    {
        CExoString* pName = new CExoString(szArgs);
        pList = new CExoStringList;
        pList->Add(pName);
    }
    else
    {
        pList = g_pExoResMan->GetResOfType(RESTYPE_2DA, 0);
    }

    int nBinarized = 0;
    int nSkipped = 0;
    for (int i = 0; i < pList->GetCount(); i++)
    {
        C2DA c2DA((*pList)[i]->CStr(), 0);
        if (c2DA.Load2DArray())
        {
            if (c2DA.m_bPacked)
            {
                nSkipped++;
            }
            else
            {
                sprintf(szFile, "logs\\%s.2da", (*pList)[i]->CStr());
                if (c2DA.SaveBinary2da(szFile))
                {
                    nBinarized++;
                }
            }
        }
    }

    int nFailed = pList->GetCount() - nSkipped - nBinarized;
    if (nFailed == 0)
    {
        sprintf(szResult, "Binarized %d files to logs\\; %d skipped", nBinarized, nSkipped);
    }
    else
    {
        sprintf(szResult, "**** %d files failed!  Binarized %d files to logs\\; %d skipped", nFailed,
                nBinarized, nSkipped);
    }
    if (pList != NULL)
    {
        delete pList;
    }
    return szResult;
}
#endif

#if defined(_XBOX) && defined(_DEBUG)

ConsoleFunc ConFfps("fps", fps);
ConsoleFunc ConFMacroRecord("MacroRecord", MacroRecord);
ConsoleFunc ConFMacroStop("MacroStop", MacroStop);
ConsoleFunc ConFMacroPlay("MacroPlay", MacroPlay);
ConsoleFunc ConFlockcamera("lockcamera", lockcamera);
ConsoleFunc ConFkeyboardmode("keyboardmode", keyboardmode);
ConsoleFunc ConFPlayMovie("PlayMovie", PlayMovie);
ConsoleFunc ConFAurSnapshot("AurSnapshot", AurSnapshot);
ConsoleFunc ConFBinarize2DA("Binarize2DA", Binarize2DA);
#endif
