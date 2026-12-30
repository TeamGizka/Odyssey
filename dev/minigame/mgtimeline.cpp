#include "mgtimeline.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "exobase.h"
#include "exoresman.h"
#include "exotlktable.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../exosound/exosound.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/cguiareatransition.h"
#include "../Warriors/cguimanager.h"
#include "../Warriors/cguimessagebox.h"
#include "../Warriors/cwartlktable.h"
#include "cminigame.h"
#include "cmgplayership.h"
#include "mgpowerup.h"

#define MG_TIMELINE_LINE_SIZE           256
#define MG_MAX_TIMELINE_TOKENS          30
#define MG_TIMELINE_TOKEN_SIZE          256
#define MG_TIMELINE_WARNING_SIZE        100
#define MG_TIMELINE_PATH_SIZE           350

// The line that ends a mission the player has won
#define TLK_STRREF_MG_SUCCESS           119434

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x006917C0
bool ReadNextTimeLineEntry(int& nPosition, int nSize, const char* pData, char* sLine)
{
    int nLength = 0;
    char cNext;
    while (true)
    {
        cNext = pData[nPosition];
        if (cNext == '\n' || cNext == '\r')
        {
            break;
        }
        sLine[nLength++] = cNext;
        nPosition++;
        if (nPosition >= nSize)
        {
            sLine[nLength] = '\0';
            return false;
        }
    }

    sLine[nLength] = '\0';
    cNext = pData[++nPosition];
    if (cNext == '\r' || cNext == '\n')
    {
        nPosition++;
    }
    return true;
}

// PC 0x00691830
int TokenizeTimeLineEntry(char* sLine, char* sTokens)
{
    int nNumTokens = 0;
    char* sToken = strtok(sLine, " \t");

    while (sToken != NULL)
    {
        if (nNumTokens < MG_MAX_TIMELINE_TOKENS)
        {
            int nToken = nNumTokens++;
            safestrcpy(sTokens + MG_TIMELINE_TOKEN_SIZE * nToken, sToken, MG_TIMELINE_TOKEN_SIZE);
        }
        sToken = strtok(NULL, " \t");
    }

    return nNumTokens;
}

// PC 0x006924A0
CMGTimeLine::CMGTimeLine()
{
    Reset();
}

// PC 0x00691890
void CMGTimeLine::Reset()
{
    m_fTime = 0.0f;
    m_nCurrentEvent = 0;
    m_nNumEvents = 0;

    for (int nEvent = 0; nEvent < MG_MAX_TIMELINE_EVENTS; nEvent++)
    {
        m_aEvents[nEvent].m_bDone = true;
        m_aEvents[nEvent].m_nPowerUp = MGPOWERUP_NONE;
        m_aEvents[nEvent].m_fTime = 0.0f;
        m_aEvents[nEvent].m_afParameters[0] = 0.0f;
        m_aEvents[nEvent].m_afParameters[1] = 0.0f;
        m_aEvents[nEvent].m_afParameters[2] = 0.0f;
        m_aEvents[nEvent].m_afParameters[3] = 0.0f;
        m_aEvents[nEvent].m_afParameters[4] = 0.0f;
        m_aEvents[nEvent].m_afParameters[5] = 0.0f;
        m_aEvents[nEvent].m_sType[0] = '\0';
        m_aEvents[nEvent].m_sName[0] = '\0';

        for (int nPosition = 0; nPosition < MG_MAX_TIMELINE_POSITIONS; nPosition++)
        {
            m_aEvents[nEvent].m_anPositions[nPosition] = MGPOSITION_NONE;
        }
    }
}

// Dead code: not in the PC executable
void CMGTimeLine::ReadFromFile(char* sFileName)
{
    char sPath[MG_TIMELINE_PATH_SIZE];
    safestrcpy(sPath, "D:\\OVERRIDE\\", MG_TIMELINE_PATH_SIZE);
    safestrcat(sPath, sFileName, MG_TIMELINE_PATH_SIZE);
    safestrcat(sPath, ".txt", MG_TIMELINE_PATH_SIZE);

    FILE* pFile = fopen(sPath, "rb");
    if (pFile == NULL)
    {
        EXOWARNING(FALSE, "Error opening timeline from disk");
        return;
    }

    // The size of the file
    if (fseek(pFile, 0, SEEK_END) != 0)
    {
        EXOWARNING(FALSE, "Error opening timeline from disk");
        fclose(pFile);
        return;
    }

    int nSize = ftell(pFile);

    if (fseek(pFile, 0, SEEK_SET) != 0)
    {
        EXOWARNING(FALSE, "Error opening timeline from disk");
        fclose(pFile);
        return;
    }

    char* pData = new char[nSize];

    int nRead = fread(pData, 1, nSize, pFile);
    fclose(pFile);
    if (nRead == nSize)
    {
        ReadFromDataBuffer(pData, nSize);
    }
    else
    {
        EXOWARNING(FALSE, "Error opening timeline from disk");
    }

    delete[] pData;
}

// PC 0x00693590
void CMGTimeLine::ReadFromResource(char* sResRef)
{
    CRes* pRes = new CRes();

    g_pExoResMan->SetResObject(CResRef(sResRef), RESTYPE_TXT, pRes);

    if (pRes->Demand() == NULL)
    {
        EXOWARNING(FALSE, "CMiniGame::ReadTimeLine - Could not find TimeLine file");
        pRes->Release();

        if (!g_pExoResMan->ReleaseResObject(pRes))
        {
            delete pRes;
        }
    }
    else
    {
        const char* pData = (const char*)pRes->GetData();
        int nSize = pRes->GetSize();

        ReadFromDataBuffer(pData, nSize);
        pRes->Release();

        if (!g_pExoResMan->ReleaseResObject(pRes))
        {
            delete pRes;
        }
    }
}

// PC 0x006924B0
void CMGTimeLine::ReadFromDataBuffer(const char* pData, int nSize)
{
    char sLine[MG_TIMELINE_LINE_SIZE];
    char asTokens[MG_MAX_TIMELINE_TOKENS][MG_TIMELINE_TOKEN_SIZE];
    int nPosition = 0;
    int nEvent = 0;
    int nLine = 0;
    bool bEnd;

    do
    {
        bEnd = !ReadNextTimeLineEntry(nPosition, nSize, pData, sLine);
        nLine++;
        int nNumTokens = TokenizeTimeLineEntry(sLine, asTokens[0]);

        if (nEvent >= MG_MAX_TIMELINE_EVENTS)
        {
            EXOWARNING(FALSE, "Too many time line events to fit in event table");
            m_nNumEvents = nEvent;
            return;
        }

        if (sLine[0] != '#' && nNumTokens != 0 && nNumTokens != 1)
        {
            // Every line starts with the time and the type of the event:
            //
            //   <time> sss <value>
            //   <time> sch <value>
            //   <time> sfph <value>
            //   <time> eol
            //   <time> ebm <value>
            //   <time> popup <value> <value> <value> <name>
            //   <time> spu <value> <power up>
            //   <time> se <enemy> <value> ...
            //
            // The enemies take their own parameters:
            //
            //   KAMIKAZE <n> <position> <value> <value> [power up]
            //   WAYPOINT <n> <C or other> <count> <positions> <value> [power up]
            //   TURRET <n> <value> <value> <value> <value>
            //   ENDBOSS <n> <position> <position> <value> [power up]
            //   SPIRITBOSS <n> <position> <position> <value> [power up]
            //   MINE <n> <value> [power up]
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            m_aEvents[nEvent].m_fTime = atof(asTokens[0]);
            safestrcpy(m_aEvents[nEvent].m_sType, asTokens[1], sizeof(m_aEvents[nEvent].m_sType));

            if (_stricmp(m_aEvents[nEvent].m_sType, "sss") == 0)
            {
                m_aEvents[nEvent].m_afParameters[0] = atof(asTokens[2]);
                m_aEvents[nEvent].m_bDone = false;
            }
            else if (_stricmp(m_aEvents[nEvent].m_sType, "sch") == 0)
            {
                m_aEvents[nEvent].m_afParameters[0] = atof(asTokens[2]);
                m_aEvents[nEvent].m_bDone = false;
            }
            else if (_stricmp(m_aEvents[nEvent].m_sType, "sfph") == 0)
            {
                m_aEvents[nEvent].m_afParameters[0] = atof(asTokens[2]);
                m_aEvents[nEvent].m_bDone = false;
            }
            else if (_stricmp(m_aEvents[nEvent].m_sType, "eol") == 0)
            {
                m_aEvents[nEvent].m_bDone = false;
            }
            else if (_stricmp(m_aEvents[nEvent].m_sType, "ebm") == 0)
            {
                m_aEvents[nEvent].m_afParameters[0] = atof(asTokens[2]);
                m_aEvents[nEvent].m_bDone = false;
            }
            else if (_stricmp(m_aEvents[nEvent].m_sType, "popup") == 0)
            {
                m_aEvents[nEvent].m_afParameters[0] = atof(asTokens[2]);
                m_aEvents[nEvent].m_afParameters[1] = atof(asTokens[3]);
                m_aEvents[nEvent].m_afParameters[2] = atof(asTokens[4]);
                safestrcpy(m_aEvents[nEvent].m_sName, asTokens[5], sizeof(m_aEvents[nEvent].m_sName));
                m_aEvents[nEvent].m_bDone = false;
            }
            else if (_stricmp(m_aEvents[nEvent].m_sType, "se") == 0)
            {
                safestrcpy(m_aEvents[nEvent].m_sName, asTokens[2], sizeof(m_aEvents[nEvent].m_sName));
                m_aEvents[nEvent].m_afParameters[0] = atof(asTokens[3]);

                if (_stricmp(m_aEvents[nEvent].m_sName, "KAMIKAZE") == 0)
                {
                    m_aEvents[nEvent].m_afParameters[1] = PositionFromString(asTokens[4]);
                    m_aEvents[nEvent].m_afParameters[2] = atof(asTokens[5]);
                    m_aEvents[nEvent].m_afParameters[3] = atof(asTokens[6]);

                    if (nNumTokens > 7)
                    {
                        m_aEvents[nEvent].m_nPowerUp = PowerUpFromString(asTokens[7]);
                    }
                }
                else if (_stricmp(m_aEvents[nEvent].m_sName, "WAYPOINT") == 0)
                {
                    if (_stricmp(asTokens[4], "C") == 0)
                    {
                        m_aEvents[nEvent].m_afParameters[2] = 0.0f;
                    }
                    else
                    {
                        m_aEvents[nEvent].m_afParameters[2] = 1.0f;
                    }

                    m_aEvents[nEvent].m_afParameters[1] = atof(asTokens[5]);

                    int nWaypoint;

                    for (nWaypoint = 0; nWaypoint < (int)m_aEvents[nEvent].m_afParameters[1]; nWaypoint++)
                    {
                        m_aEvents[nEvent].m_anPositions[nWaypoint] = PositionFromString(asTokens[nWaypoint + 6]);
                    }

                    m_aEvents[nEvent].m_afParameters[5] = atof(asTokens[nWaypoint + 6]);

                    if (nNumTokens > nWaypoint + 7)
                    {
                        m_aEvents[nEvent].m_nPowerUp = PowerUpFromString(asTokens[nWaypoint + 7]);
                    }
                }
                else if (_stricmp(m_aEvents[nEvent].m_sName, "TURRET") == 0)
                {
                    m_aEvents[nEvent].m_afParameters[1] = atof(asTokens[4]);
                    m_aEvents[nEvent].m_afParameters[2] = atof(asTokens[5]);
                    m_aEvents[nEvent].m_afParameters[3] = atof(asTokens[6]);
                    m_aEvents[nEvent].m_afParameters[4] = atof(asTokens[7]);
                }
                else if (_stricmp(m_aEvents[nEvent].m_sName, "ENDBOSS") == 0)
                {
                    m_aEvents[nEvent].m_afParameters[1] = PositionFromString(asTokens[4]);
                    m_aEvents[nEvent].m_afParameters[2] = PositionFromString(asTokens[5]);
                    m_aEvents[nEvent].m_afParameters[3] = atof(asTokens[6]);

                    if (nNumTokens > 7)
                    {
                        m_aEvents[nEvent].m_nPowerUp = PowerUpFromString(asTokens[7]);
                    }
                }
                else if (_stricmp(m_aEvents[nEvent].m_sName, "SPIRITBOSS") == 0)
                {
                    m_aEvents[nEvent].m_afParameters[1] = PositionFromString(asTokens[4]);
                    m_aEvents[nEvent].m_afParameters[2] = PositionFromString(asTokens[5]);
                    m_aEvents[nEvent].m_afParameters[3] = atof(asTokens[6]);

                    if (nNumTokens > 7)
                    {
                        m_aEvents[nEvent].m_nPowerUp = PowerUpFromString(asTokens[7]);
                    }
                }
                else if (_stricmp(m_aEvents[nEvent].m_sName, "MINE") == 0)
                {
                    m_aEvents[nEvent].m_afParameters[1] = atof(asTokens[4]);

                    if (nNumTokens > 5)
                    {
                        m_aEvents[nEvent].m_nPowerUp = PowerUpFromString(asTokens[5]);
                    }
                }

                m_aEvents[nEvent].m_bDone = false;
            }
            else if (_stricmp(m_aEvents[nEvent].m_sType, "spu") == 0)
            {
                m_aEvents[nEvent].m_afParameters[1] = atof(asTokens[2]);
                m_aEvents[nEvent].m_nPowerUp = PowerUpFromString(asTokens[3]);
                m_aEvents[nEvent].m_bDone = false;
            }
            else if (_stricmp(m_aEvents[nEvent].m_sType, "") != 0)
            {
                char sWarning[MG_TIMELINE_WARNING_SIZE];

                sprintf(sWarning, "CMiniGame::ReadTimeLine - Error reading line %d", nLine);
                EXOWARNING(FALSE, sWarning);
                break;
            }

            nEvent++;
        }

        if (bEnd)
        {
            m_nNumEvents = nEvent;
            return;
        }
    } while (!bEnd);

    m_nNumEvents = nEvent;
}

// PC 0x00692AD0
void CMGTimeLine::Update(float fDeltaTime)
{
    m_fTime += fDeltaTime;

    if (m_fTime >= m_aEvents[m_nCurrentEvent].m_fTime && !m_aEvents[m_nCurrentEvent].m_bDone)
    {
        m_aEvents[m_nCurrentEvent].m_bDone = true;

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_sType, "sss") == 0)
        {
            g_pMiniGame->m_fTargetScrollSpeed = m_aEvents[m_nCurrentEvent].m_afParameters[0];
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_sType, "sch") == 0)
        {
            g_pMiniGame->m_fTargetCameraHeight = m_aEvents[m_nCurrentEvent].m_afParameters[0];
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_sType, "sfph") == 0)
        {
            g_pMiniGame->m_fTargetPlaneHeight = m_aEvents[m_nCurrentEvent].m_afParameters[0];
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_sType, "eol") == 0)
        {
            g_pMiniGame->m_bStopping = true;
            g_pMiniGame->SetFreezeDuration(0.0f);
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_sType, "ebm") == 0)
        {
            if (m_aEvents[m_nCurrentEvent].m_afParameters[0] != 0.0f)
            {
                g_pMiniGame->StartCombatMusic();
            }
            else
            {
                g_pMiniGame->EndCombatMusic();
            }
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_sType, "popup") == 0)
        {
            if (_stricmp(m_aEvents[m_nCurrentEvent].m_sName, "NONBLOCKING") == 0)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_TRANSITION, 0);

                CGuiAreaTransition* pPanel = (CGuiAreaTransition*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION);
                CGuiExtent cExtent = pPanel->m_cExtent;
                CExoLocString lsText;

                lsText.m_dwStringRef = (STRREF)m_aEvents[m_nCurrentEvent].m_afParameters[0];
                lsText.m_sString = "";
                pPanel->SetAreaTransitionText(lsText);
                pPanel->SetDeleteTimer(m_aEvents[m_nCurrentEvent].m_afParameters[1]);
                pPanel->SetAlpha(m_aEvents[m_nCurrentEvent].m_afParameters[2]);

                int nBorder = pPanel->m_lblAreaTrans.m_cBorder.GetParams().GetBorderDim() + 5;

                cExtent.m_nHeight = pPanel->m_lblAreaTrans.m_cText.GetIdealHeight(-1) + 2 * nBorder;
                pPanel->SetExtent(cExtent);

                CGuiExtent cTextExtent(nBorder, nBorder, cExtent.m_nWidth - nBorder, cExtent.m_nHeight - nBorder);

                pPanel->m_lblAreaTrans.SetExtent(cTextExtent);

                STR_RES strText;

                g_pAppBase->GetTlkTable()->Fetch((STRREF)m_aEvents[m_nCurrentEvent].m_afParameters[0], strText, 0, FALSE, FALSE);
                g_pMiniGame->PlayVO(CExoString(strText.m_nSound));

                if ((int)m_aEvents[m_nCurrentEvent].m_afParameters[0] == TLK_STRREF_MG_SUCCESS)
                {
                    g_pExoSound->Play2DOneShotCue("mg_success", SOUND_CUE_DEFAULT_FLAGS);
                    g_pMiniGame->m_cObjManager.DamageAll(MG_DESTROY_DAMAGE, true);
                    g_pMiniGame->SetFreezeDuration(0.0f);
                }
            }
            else if (_stricmp(m_aEvents[m_nCurrentEvent].m_sName, "BLOCKING") == 0)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);

                CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);

                pPanel->HideCancelButton(TRUE);
                pPanel->SetAlpha(m_aEvents[m_nCurrentEvent].m_afParameters[2]);
                pPanel->SetTextLabel((STRREF)m_aEvents[m_nCurrentEvent].m_afParameters[0]);
                pPanel->DoAutoPause();

                STR_RES strText;

                g_pAppBase->GetTlkTable()->Fetch((STRREF)m_aEvents[m_nCurrentEvent].m_afParameters[0], strText, 0, FALSE, FALSE);
                g_pMiniGame->PlayVO(CExoString(strText.m_nSound));
            }
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_sType, "se") == 0)
        {
            if (_stricmp(m_aEvents[m_nCurrentEvent].m_sName, "Kamikaze") == 0)
            {
                Vector vPosition = GeneratePosition((int)m_aEvents[m_nCurrentEvent].m_afParameters[1], 0.0f);

                g_pMiniGame->m_cObjManager.AddKamikaze((int)m_aEvents[m_nCurrentEvent].m_afParameters[0], vPosition, m_aEvents[m_nCurrentEvent].m_afParameters[3], m_aEvents[m_nCurrentEvent].m_afParameters[2], 2.0f, 10.0f, m_aEvents[m_nCurrentEvent].m_nPowerUp);
            }
            else if (_stricmp(m_aEvents[m_nCurrentEvent].m_sName, "WayPoint") == 0)
            {
                g_pMiniGame->m_cObjManager.AddWayPointEnemy((int)m_aEvents[m_nCurrentEvent].m_afParameters[0], (int)m_aEvents[m_nCurrentEvent].m_afParameters[1], m_aEvents[m_nCurrentEvent].m_anPositions, (int)m_aEvents[m_nCurrentEvent].m_afParameters[2], m_aEvents[m_nCurrentEvent].m_afParameters[5], 1.0f, m_aEvents[m_nCurrentEvent].m_nPowerUp);
            }
            else if (_stricmp(m_aEvents[m_nCurrentEvent].m_sName, "Turret") == 0)
            {
                Vector vPosition(m_aEvents[m_nCurrentEvent].m_afParameters[1], m_aEvents[m_nCurrentEvent].m_afParameters[2], m_aEvents[m_nCurrentEvent].m_afParameters[3]);

                g_pMiniGame->m_cObjManager.AddTurret((int)m_aEvents[m_nCurrentEvent].m_afParameters[0], vPosition, 1.0f, m_aEvents[m_nCurrentEvent].m_afParameters[4]);
            }
            else if (_stricmp(m_aEvents[m_nCurrentEvent].m_sName, "ENDBOSS") == 0)
            {
                Vector vPosition = GeneratePosition((int)m_aEvents[m_nCurrentEvent].m_afParameters[1], 0.0f);
                Vector vTarget = GeneratePosition((int)m_aEvents[m_nCurrentEvent].m_afParameters[2], 0.0f);

                g_pMiniGame->m_cObjManager.AddEndBoss((int)m_aEvents[m_nCurrentEvent].m_afParameters[0], vPosition, vTarget, m_aEvents[m_nCurrentEvent].m_afParameters[3], m_aEvents[m_nCurrentEvent].m_nPowerUp);
            }
            else if (_stricmp(m_aEvents[m_nCurrentEvent].m_sName, "SPIRITBOSS") == 0)
            {
                Vector vPosition = GeneratePosition((int)m_aEvents[m_nCurrentEvent].m_afParameters[1], 0.0f);
                Vector vTarget = GeneratePosition((int)m_aEvents[m_nCurrentEvent].m_afParameters[2], 0.0f);

                g_pMiniGame->m_cObjManager.AddSpiritBoss((int)m_aEvents[m_nCurrentEvent].m_afParameters[0], vPosition, vTarget, m_aEvents[m_nCurrentEvent].m_afParameters[3], m_aEvents[m_nCurrentEvent].m_nPowerUp);
            }
            else if (_stricmp(m_aEvents[m_nCurrentEvent].m_sName, "MINE") == 0)
            {
                Vector vPosition = GenerateTopPosition(m_aEvents[m_nCurrentEvent].m_afParameters[1], 0.0f);

                g_pMiniGame->m_cObjManager.AddMine((int)m_aEvents[m_nCurrentEvent].m_afParameters[0], vPosition, 0, (CMGElement)1);
            }
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_sType, "spu") == 0)
        {
            Vector vPosition = GenerateTopPosition(m_aEvents[m_nCurrentEvent].m_afParameters[1], 0.0f);
            int nPowerUp = m_aEvents[m_nCurrentEvent].m_nPowerUp;

            CMGObjManager* pObjManager = &g_pMiniGame->m_cObjManager;

            pObjManager->AddPowerUp(CMGPowerUp::GetModelFromType(nPowerUp), vPosition, nPowerUp);
        }

        m_nCurrentEvent++;
    }
}

// PC 0x00691900
int CMGTimeLine::PositionFromString(char* sPosition)
{
    int nPosition = MGPOSITION_NONE;

    if (_stricmp(sPosition, "TL") == 0)
    {
        nPosition = MGPOSITION_TOP_LEFT;
    }
    else if (_stricmp(sPosition, "TR") == 0)
    {
        nPosition = MGPOSITION_TOP_RIGHT;
    }
    else if (_stricmp(sPosition, "RT") == 0)
    {
        nPosition = MGPOSITION_RIGHT_TOP;
    }
    else if (_stricmp(sPosition, "RB") == 0)
    {
        nPosition = MGPOSITION_RIGHT_BOTTOM;
    }
    else if (_stricmp(sPosition, "BR") == 0)
    {
        nPosition = MGPOSITION_BOTTOM_RIGHT;
    }
    else if (_stricmp(sPosition, "BL") == 0)
    {
        nPosition = MGPOSITION_BOTTOM_LEFT;
    }
    else if (_stricmp(sPosition, "LT") == 0)
    {
        nPosition = MGPOSITION_LEFT_TOP;
    }
    else if (_stricmp(sPosition, "LB") == 0)
    {
        nPosition = MGPOSITION_LEFT_BOTTOM;
    }
    else if (_stricmp(sPosition, "TC") == 0)
    {
        nPosition = MGPOSITION_TOP_CENTER;
    }
    else if (_stricmp(sPosition, "BC") == 0)
    {
        nPosition = MGPOSITION_BOTTOM_CENTER;
    }
    else if (_stricmp(sPosition, "LC") == 0)
    {
        nPosition = MGPOSITION_LEFT_CENTER;
    }
    else if (_stricmp(sPosition, "RC") == 0)
    {
        nPosition = MGPOSITION_RIGHT_CENTER;
    }
    else if (_stricmp(sPosition, "IC") == 0)
    {
        nPosition = MGPOSITION_INSIDE_CENTER;
    }
    else if (_stricmp(sPosition, "IRC") == 0)
    {
        nPosition = MGPOSITION_INSIDE_RIGHT_CENTER;
    }
    else if (_stricmp(sPosition, "ILC") == 0)
    {
        nPosition = MGPOSITION_INSIDE_LEFT_CENTER;
    }
    else if (_stricmp(sPosition, "ITL") == 0)
    {
        nPosition = MGPOSITION_INSIDE_TOP_LEFT;
    }
    else if (_stricmp(sPosition, "ITC") == 0)
    {
        nPosition = MGPOSITION_INSIDE_TOP_CENTER;
    }
    else if (_stricmp(sPosition, "ITR") == 0)
    {
        nPosition = MGPOSITION_INSIDE_TOP_RIGHT;
    }
    else if (_stricmp(sPosition, "IBL") == 0)
    {
        nPosition = MGPOSITION_INSIDE_BOTTOM_LEFT;
    }
    else if (_stricmp(sPosition, "IBC") == 0)
    {
        nPosition = MGPOSITION_INSIDE_BOTTOM_CENTER;
    }
    else if (_stricmp(sPosition, "IBR") == 0)
    {
        nPosition = MGPOSITION_INSIDE_BOTTOM_RIGHT;
    }

    return nPosition;
}

// PC 0x00691B80
int CMGTimeLine::PowerUpFromString(char* sPowerUp)
{
    int nPowerUp = MGPOWERUP_NONE;

    if (_stricmp(sPowerUp, "NOPOWERUP") == 0)
    {
        nPowerUp = MGPOWERUP_NONE;
    }
    else if (_stricmp(sPowerUp, "HEALTH") == 0)
    {
        nPowerUp = MGPOWERUP_HEALTH;
    }
    else if (_stricmp(sPowerUp, "WEAPON") == 0)
    {
        nPowerUp = MGPOWERUP_WEAPON;
    }
    else if (_stricmp(sPowerUp, "LIFE") == 0)
    {
        nPowerUp = MGPOWERUP_LIFE;
    }
    else if (_stricmp(sPowerUp, "BOMB") == 0)
    {
        nPowerUp = MGPOWERUP_BOMB;
    }

    return nPowerUp;
}

// PC 0x00691C20
Vector CMGTimeLine::GenerateTopPosition(float fFraction, float fOffset)
{
    Vector vPosition;
    Vector vShip = g_pMiniGame->m_pPlayerShips->GetPosition();

    vPosition.m_fZ = g_pMiniGame->m_fPlaneHeight;

    Plane cLeft = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_LEFT);
    Plane cRight = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_RIGHT);
    Plane cTop = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_TOP);

    vPosition.m_fY = MG_SOLVE_PLANE(vShip.m_fX * cTop.m_vNormal.m_fX, vShip.m_fZ * cTop.m_vNormal.m_fZ, cTop.m_fDistance - fOffset, cTop.m_vNormal.m_fY);

    float fLeft = MG_SOLVE_PLANE(cLeft.m_vNormal.m_fY * vPosition.m_fY, cLeft.m_vNormal.m_fZ * vPosition.m_fZ, cLeft.m_fDistance - fOffset, cLeft.m_vNormal.m_fX);
    float fRight = MG_SOLVE_PLANE(cRight.m_vNormal.m_fY * vPosition.m_fY, cRight.m_vNormal.m_fZ * vPosition.m_fZ, cRight.m_fDistance - fOffset, cRight.m_vNormal.m_fX);

    vPosition.m_fX = ((fRight - fLeft) * fFraction) + fLeft;

    return vPosition;
}

void CMGTimeLine::GoToTime(float fTime)
{
    int nEvent;
    for (nEvent = 0; nEvent < MG_MAX_TIMELINE_EVENTS; nEvent++)
    {
        if (m_aEvents[nEvent].m_bDone && m_aEvents[nEvent].m_sType[0] != '\0')
        {
            m_aEvents[nEvent].m_bDone = false;
        }
    }

    for (nEvent = 0; nEvent < MG_MAX_TIMELINE_EVENTS && m_aEvents[nEvent].m_fTime < fTime && m_aEvents[nEvent].m_sType[0] != '\0'; nEvent++)
    {
        m_aEvents[nEvent].m_bDone = true;
    }
    m_nCurrentEvent = nEvent;
    m_fTime = fTime;

    g_pMiniGame->m_pCamera->SetPosition(g_pMiniGame->m_vCameraStart);
    g_pMiniGame->m_vCameraPosition = g_pMiniGame->m_vCameraStart;

    Vector vCamera = g_pMiniGame->m_pCamera->GetPosition();
    vCamera.m_fY += g_pMiniGame->m_fScrollSpeed * fTime;
    g_pMiniGame->m_pCamera->SetPosition(vCamera);
    g_pMiniGame->m_vCameraPosition = vCamera;

    for (int nPlayer = 0; nPlayer < g_pMiniGame->m_nNumPlayers; nPlayer++)
    {
        Vector vShip = g_pMiniGame->m_pPlayerShips[nPlayer].GetPosition();
        vShip.m_fX = vCamera.m_fX;
        vShip.m_fY = vCamera.m_fY;
        g_pMiniGame->m_pPlayerShips[nPlayer].m_pModel->SetPosition(vShip);
    }
}

//
//
// PC 0x00691D30
Vector CMGTimeLine::GeneratePosition(int nPosition, float fOffset)
{
    Vector vPosition;
    Vector vShip = g_pMiniGame->m_pPlayerShips->GetPosition();

    vPosition.m_fZ = g_pMiniGame->m_fPlaneHeight;

    switch (nPosition)
    {
    case MGPOSITION_TOP_LEFT:
    case MGPOSITION_TOP_RIGHT:
    case MGPOSITION_TOP_CENTER:
    {
        Plane cLeft = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_LEFT);
        Plane cRight = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_RIGHT);
        Plane cTop = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_TOP);

        vPosition.m_fY = MG_SOLVE_PLANE(vShip.m_fX * cTop.m_vNormal.m_fX, vShip.m_fZ * cTop.m_vNormal.m_fZ, cTop.m_fDistance - fOffset, cTop.m_vNormal.m_fY);

        float fLeft = MG_SOLVE_PLANE(cLeft.m_vNormal.m_fY * vPosition.m_fY, cLeft.m_vNormal.m_fZ * vPosition.m_fZ, cLeft.m_fDistance - fOffset, cLeft.m_vNormal.m_fX);
        float fRight = MG_SOLVE_PLANE(cRight.m_vNormal.m_fY * vPosition.m_fY, cRight.m_vNormal.m_fZ * vPosition.m_fZ, cRight.m_fDistance - fOffset, cRight.m_vNormal.m_fX);

        if (nPosition == MGPOSITION_TOP_LEFT)
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.25f) + fLeft;
        }
        else if (nPosition == MGPOSITION_TOP_RIGHT)
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.75f) + fLeft;
        }
        else
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.5f) + fLeft;
        }

        break;
    }
    case MGPOSITION_BOTTOM_LEFT:
    case MGPOSITION_BOTTOM_RIGHT:
    case MGPOSITION_BOTTOM_CENTER:
    {
        Plane cLeft = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_LEFT);
        Plane cRight = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_RIGHT);
        Plane cBottom = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_BOTTOM);

        vPosition.m_fY = MG_SOLVE_PLANE(vShip.m_fX * cBottom.m_vNormal.m_fX, vShip.m_fZ * cBottom.m_vNormal.m_fZ, cBottom.m_fDistance - fOffset, cBottom.m_vNormal.m_fY);

        float fLeft = MG_SOLVE_PLANE(cLeft.m_vNormal.m_fY * vPosition.m_fY, cLeft.m_vNormal.m_fZ * vPosition.m_fZ, cLeft.m_fDistance - fOffset, cLeft.m_vNormal.m_fX);
        float fRight = MG_SOLVE_PLANE(cRight.m_vNormal.m_fY * vPosition.m_fY, cRight.m_vNormal.m_fZ * vPosition.m_fZ, cRight.m_fDistance - fOffset, cRight.m_vNormal.m_fX);

        if (nPosition == MGPOSITION_BOTTOM_LEFT)
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.25f) + fLeft;
        }
        else if (nPosition == MGPOSITION_BOTTOM_RIGHT)
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.75f) + fLeft;
        }
        else
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.5f) + fLeft;
        }

        break;
    }
    case MGPOSITION_LEFT_TOP:
    case MGPOSITION_LEFT_BOTTOM:
    case MGPOSITION_LEFT_CENTER:
    {
        Plane cLeft = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_LEFT);
        Plane cTop = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_TOP);
        Plane cBottom = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_BOTTOM);

        float fTop = MG_SOLVE_PLANE(vShip.m_fX * cTop.m_vNormal.m_fX, vShip.m_fZ * cTop.m_vNormal.m_fZ, cTop.m_fDistance - fOffset, cTop.m_vNormal.m_fY);
        float fBottom = MG_SOLVE_PLANE(vShip.m_fX * cBottom.m_vNormal.m_fX, vShip.m_fZ * cBottom.m_vNormal.m_fZ, cBottom.m_fDistance - fOffset, cBottom.m_vNormal.m_fY);

        if (nPosition == MGPOSITION_LEFT_TOP)
        {
            vPosition.m_fY = ((fTop - fBottom) * 0.75f) + fBottom;
        }
        else if (nPosition == MGPOSITION_LEFT_BOTTOM)
        {
            vPosition.m_fY = ((fTop - fBottom) * 0.25f) + fBottom;
        }
        else
        {
            vPosition.m_fY = ((fTop - fBottom) * 0.5f) + fBottom;
        }

        vPosition.m_fX = MG_SOLVE_PLANE(cLeft.m_vNormal.m_fY * vPosition.m_fY, cLeft.m_vNormal.m_fZ * vPosition.m_fZ, cLeft.m_fDistance - fOffset, cLeft.m_vNormal.m_fX);
        break;
    }
    case MGPOSITION_RIGHT_TOP:
    case MGPOSITION_RIGHT_BOTTOM:
    case MGPOSITION_RIGHT_CENTER:
    {
        Plane cRight = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_RIGHT);
        Plane cTop = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_TOP);
        Plane cBottom = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_BOTTOM);

        float fTop = MG_SOLVE_PLANE(vShip.m_fX * cTop.m_vNormal.m_fX, vShip.m_fZ * cTop.m_vNormal.m_fZ, cTop.m_fDistance - fOffset, cTop.m_vNormal.m_fY);
        float fBottom = MG_SOLVE_PLANE(vShip.m_fX * cBottom.m_vNormal.m_fX, vShip.m_fZ * cBottom.m_vNormal.m_fZ, cBottom.m_fDistance - fOffset, cBottom.m_vNormal.m_fY);

        if (nPosition == MGPOSITION_RIGHT_TOP)
        {
            vPosition.m_fY = ((fTop - fBottom) * 0.75f) + fBottom;
        }
        else if (nPosition == MGPOSITION_RIGHT_BOTTOM)
        {
            vPosition.m_fY = ((fTop - fBottom) * 0.25f) + fBottom;
        }
        else
        {
            vPosition.m_fY = ((fTop - fBottom) * 0.5f) + fBottom;
        }

        vPosition.m_fX = MG_SOLVE_PLANE(cRight.m_vNormal.m_fY * vPosition.m_fY, cRight.m_vNormal.m_fZ * vPosition.m_fZ, cRight.m_fDistance - fOffset, cRight.m_vNormal.m_fX);
        break;
    }
    case MGPOSITION_INSIDE_TOP_LEFT:
    case MGPOSITION_INSIDE_TOP_CENTER:
    case MGPOSITION_INSIDE_TOP_RIGHT:
    {
        Plane cLeft = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_LEFT);
        Plane cRight = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_RIGHT);
        Plane cTop = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_TOP);
        Plane cBottom = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_BOTTOM);

        float fTop = MG_SOLVE_PLANE(vShip.m_fX * cTop.m_vNormal.m_fX, vShip.m_fZ * cTop.m_vNormal.m_fZ, cTop.m_fDistance - fOffset, cTop.m_vNormal.m_fY);
        float fBottom = MG_SOLVE_PLANE(vShip.m_fX * cBottom.m_vNormal.m_fX, vShip.m_fZ * cBottom.m_vNormal.m_fZ, cBottom.m_fDistance - fOffset, cBottom.m_vNormal.m_fY);

        vPosition.m_fY = ((fTop - fBottom) * 0.75f) + fBottom;

        float fLeft = MG_SOLVE_PLANE(cLeft.m_vNormal.m_fY * vPosition.m_fY, cLeft.m_vNormal.m_fZ * vPosition.m_fZ, cLeft.m_fDistance - fOffset, cLeft.m_vNormal.m_fX);
        float fRight = MG_SOLVE_PLANE(cRight.m_vNormal.m_fY * vPosition.m_fY, cRight.m_vNormal.m_fZ * vPosition.m_fZ, cRight.m_fDistance - fOffset, cRight.m_vNormal.m_fX);

        if (nPosition == MGPOSITION_INSIDE_TOP_LEFT)
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.25f) + fLeft;
        }
        else if (nPosition == MGPOSITION_INSIDE_TOP_RIGHT)
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.75f) + fLeft;
        }
        else
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.5f) + fLeft;
        }

        break;
    }
    case MGPOSITION_INSIDE_BOTTOM_LEFT:
    case MGPOSITION_INSIDE_BOTTOM_CENTER:
    case MGPOSITION_INSIDE_BOTTOM_RIGHT:
    {
        Plane cLeft = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_LEFT);
        Plane cRight = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_RIGHT);
        Plane cTop = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_TOP);
        Plane cBottom = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_BOTTOM);

        float fTop = MG_SOLVE_PLANE(vShip.m_fX * cTop.m_vNormal.m_fX, vShip.m_fZ * cTop.m_vNormal.m_fZ, cTop.m_fDistance - fOffset, cTop.m_vNormal.m_fY);
        float fBottom = MG_SOLVE_PLANE(vShip.m_fX * cBottom.m_vNormal.m_fX, vShip.m_fZ * cBottom.m_vNormal.m_fZ, cBottom.m_fDistance - fOffset, cBottom.m_vNormal.m_fY);

        vPosition.m_fY = ((fTop - fBottom) * 0.25f) + fBottom;

        float fLeft = MG_SOLVE_PLANE(cLeft.m_vNormal.m_fY * vPosition.m_fY, cLeft.m_vNormal.m_fZ * vPosition.m_fZ, cLeft.m_fDistance - fOffset, cLeft.m_vNormal.m_fX);
        float fRight = MG_SOLVE_PLANE(cRight.m_vNormal.m_fY * vPosition.m_fY, cRight.m_vNormal.m_fZ * vPosition.m_fZ, cRight.m_fDistance - fOffset, cRight.m_vNormal.m_fX);

        if (nPosition == MGPOSITION_INSIDE_BOTTOM_LEFT)
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.25f) + fLeft;
        }
        else if (nPosition == MGPOSITION_INSIDE_BOTTOM_RIGHT)
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.75f) + fLeft;
        }
        else
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.5f) + fLeft;
        }

        break;
    }
    case MGPOSITION_INSIDE_CENTER:
    case MGPOSITION_INSIDE_RIGHT_CENTER:
    case MGPOSITION_INSIDE_LEFT_CENTER:
    {
        Plane cLeft = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_LEFT);
        Plane cRight = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_RIGHT);
        Plane cTop = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_TOP);
        Plane cBottom = g_pMiniGame->m_pCamera->GetViewVolume(MG_PLANE_BOTTOM);

        float fTop = MG_SOLVE_PLANE(vShip.m_fX * cTop.m_vNormal.m_fX, vShip.m_fZ * cTop.m_vNormal.m_fZ, cTop.m_fDistance - fOffset, cTop.m_vNormal.m_fY);
        float fBottom = MG_SOLVE_PLANE(vShip.m_fX * cBottom.m_vNormal.m_fX, vShip.m_fZ * cBottom.m_vNormal.m_fZ, cBottom.m_fDistance - fOffset, cBottom.m_vNormal.m_fY);

        vPosition.m_fY = ((fTop - fBottom) * 0.5f) + fBottom;

        float fLeft = MG_SOLVE_PLANE(cLeft.m_vNormal.m_fY * vPosition.m_fY, cLeft.m_vNormal.m_fZ * vPosition.m_fZ, cLeft.m_fDistance - fOffset, cLeft.m_vNormal.m_fX);
        float fRight = MG_SOLVE_PLANE(cRight.m_vNormal.m_fY * vPosition.m_fY, cRight.m_vNormal.m_fZ * vPosition.m_fZ, cRight.m_fDistance - fOffset, cRight.m_vNormal.m_fX);

        if (nPosition == MGPOSITION_INSIDE_RIGHT_CENTER)
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.75f) + fLeft;
        }
        else if (nPosition == MGPOSITION_INSIDE_LEFT_CENTER)
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.25f) + fLeft;
        }
        else
        {
            vPosition.m_fX = ((fRight - fLeft) * 0.5f) + fLeft;
        }

        break;
    }
    }

    return vPosition;
}
