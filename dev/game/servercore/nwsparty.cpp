#include "exobase.h"
#include "math.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "serverexoappinternal.h"
#include "factionmanager.h"
#include "nwsobject.h"
#include "nwsarea.h"
#include "nwmessage.h"
#include "nwsplayer.h"
#include "swguiabilitieschargen.h"
#include "nwsparty.h"
// PC 0x00601E60 GOG 0x00601E40 Xbox 0x00263A40
unsigned long CSWSFaction::GetMemberList(OBJECT_ID** ppMembers)
{
    *ppMembers = m_lstMembers.element;
    return m_lstMembers.num;
}
// PC 0x00601E70 GOG 0x00601E50 Xbox 0x00263A50
BOOL CSWSFaction::InviteMember(OBJECT_ID oidCreature,
                               OBJECT_ID oidInvitedBy)
{
    g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CSWSCreature* pCreature =
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetInvitedToParty(TRUE);
        pCreature->m_oidInvitedBy = oidInvitedBy;
    }
    CSWSCreature* pInviter =
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(oidInvitedBy);
    if (pInviter != NULL)
    {
        pInviter->AddToInvitationsOffered(oidCreature);
        return TRUE;
    }
    return FALSE;
}
// PC 0x00601EE0 GOG 0x00601EC0 Xbox 0x00263AC0
BOOL CSWSFaction::GetCreatureInParty(OBJECT_ID oidCreature)
{
    OBJECT_ID* pElement = m_lstMembers.element;
    int nNumMembers = m_lstMembers.num;
    int i;
    for (i = 0; i < nNumMembers; i++)
    {
        if (pElement[i] == oidCreature)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00601F10 GOG 0x00601EF0
void CSWSFaction::Initialise()
{
    {
        CExoString sName("");

        m_sName = sName;
    }
    m_nLastFactionMember = 0;
    m_bGlobal = TRUE;
}
// PC 0x00601F80 GOG 0x00601F60 Xbox 0x00263AF0
CSWSFaction::~CSWSFaction()
{
}
// PC 0x00601FE0 GOG 0x00601FC0 Xbox 0x00263B10
void CSWSFaction::SendChatMessage(OBJECT_ID nVolume,
                                  const CExoString& sMessage)
{
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pExoApp->GetSWSMessage();
    int i;

    for (i = 0; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        CSWSPlayer* pPlayer =
            pExoApp->GetClientObjectByObjectId(m_lstMembers[i]);
        if (pPlayer != NULL)
        {
            pMessage->SendServerToPlayerChat_Party(pPlayer->m_nPlayerId,
                                                    nVolume, sMessage);
        }
    }
}
// PC 0x00602040 GOG 0x00602020 Xbox 0x00263B70
int CSWSFaction::SendFactionUpdateList()
{
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pExoApp->GetSWSMessage();
    int nResult = m_lstMembers.num;
    for (int i = 0; i < nResult; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        CSWSPlayer* pPlayer =
            pExoApp->GetClientObjectByObjectId(m_lstMembers[i]);
        if (pPlayer != NULL)
        {
            pMessage->SendServerToPlayerParty_List(
                pPlayer->m_nPlayerId, m_lstMembers.num, m_lstMembers.element, MESSAGE_PARTY_LIST,
                m_lstMembers[i]);
        }
        nResult = m_lstMembers.num;
    }
    return nResult;
}
// PC 0x006020A0 GOG 0x00602080 Xbox 0x00263BD0
void CSWSFaction::SendFactionUpdateAdd(OBJECT_ID oidCreature)
{
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pExoApp->GetSWSMessage();
    int i;

    for (i = 0; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        CSWSPlayer* pPlayer =
            pExoApp->GetClientObjectByObjectId(m_lstMembers[i]);
        if (pPlayer != NULL)
        {
            pMessage->SendServerToPlayerParty_List(
                pPlayer->m_nPlayerId, 1, &oidCreature, MESSAGE_PARTY_LIST_ADD,
                m_lstMembers[i]);
        }
    }
}
// PC 0x00602100 GOG 0x006020E0 Xbox 0x00263C30
void CSWSFaction::SendFactionUpdateRemove(OBJECT_ID oidCreature)
{
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pExoApp->GetSWSMessage();
    int i;

    for (i = 0; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        CSWSPlayer* pPlayer =
            pExoApp->GetClientObjectByObjectId(m_lstMembers[i]);
        if (pPlayer != NULL)
        {
            pMessage->SendServerToPlayerParty_List(
                pPlayer->m_nPlayerId, 1, &oidCreature, MESSAGE_PARTY_LIST_REMOVE, OBJECT_INVALID);
        }
    }
}
// PC 0x00602160 GOG 0x00602140 Xbox 0x00263C90
OBJECT_ID CSWSFaction::GetWeakestMember(OBJECT_ID oidSource,
                                        BOOL bMustBeVisible)
{
    int i;
    unsigned char nLevel;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    int nLowestLevel = 999;
    OBJECT_ID oidWeakest = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            nLevel = pCreature->m_pStats->GetLevel(FALSE);
            if (nLevel < nLowestLevel)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    OBJECT_ID oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, FALSE,
                            FALSE) == TRUE)
                    {
                        nLowestLevel = nLevel;
                        oidWeakest = m_lstMembers[i];
                    }
                }
                else
                {
                    nLowestLevel = nLevel;
                    oidWeakest = m_lstMembers[i];
                }
            }
        }
    }
    return oidWeakest;
}
// PC 0x006022A0 GOG 0x00602280 Xbox 0x00263DD0
OBJECT_ID CSWSFaction::GetStrongestMember(OBJECT_ID oidSource,
                                          BOOL bMustBeVisible)
{
    int i;
    unsigned char nLevel;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    int nHighestLevel = 0;
    OBJECT_ID oidStrongest = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            nLevel = pCreature->m_pStats->GetLevel(FALSE);
            if (nLevel > nHighestLevel)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    OBJECT_ID oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, FALSE,
                            FALSE) == TRUE)
                    {
                        nHighestLevel = nLevel;
                        oidStrongest = m_lstMembers[i];
                    }
                }
                else
                {
                    nHighestLevel = nLevel;
                    oidStrongest = m_lstMembers[i];
                }
            }
        }
    }
    return oidStrongest;
}
// PC 0x006023E0 GOG 0x006023C0 Xbox 0x00263F10
OBJECT_ID CSWSFaction::GetMostDamagedMember(OBJECT_ID oidSource,
                                                 BOOL bMustBeVisible)
{
    int i;
    int nDamage;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    int nMostDamage = -1;
    OBJECT_ID oidMostDamaged = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL && !pCreature->GetDead() &&
            !pCreature->GetDeadTemp())
        {
            nDamage = pCreature->GetMaxHitPoints(TRUE);
            nDamage -= pCreature->GetCurrentHitPoints(FALSE);
            if (nDamage > nMostDamage)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    OBJECT_ID oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, FALSE,
                            FALSE) == TRUE)
                    {
                        oidMostDamaged = m_lstMembers[i];
                        nMostDamage = nDamage;
                    }
                }
                else
                {
                    oidMostDamaged = m_lstMembers[i];
                    nMostDamage = nDamage;
                }
            }
        }
    }
    return oidMostDamaged;
}
// PC 0x00602570 GOG 0x00602550 Xbox 0x002640A0
OBJECT_ID CSWSFaction::GetLeastDamagedMember(OBJECT_ID oidSource,
                                             BOOL bMustBeVisible)
{
    int i;
    int nDamage;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    int nLeastDamage = 999;
    OBJECT_ID oidLeastDamaged = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (!pCreature->GetDead() && !pCreature->GetDeadTemp())
        {
            nDamage = pCreature->GetMaxHitPoints(TRUE);
            nDamage -= pCreature->GetCurrentHitPoints(FALSE);
            if (nDamage < nLeastDamage)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    OBJECT_ID oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, FALSE,
                            FALSE) == TRUE)
                    {
                        oidLeastDamaged = m_lstMembers[i];
                        nLeastDamage = nDamage;
                    }
                }
                else
                {
                    oidLeastDamaged = m_lstMembers[i];
                    nLeastDamage = nDamage;
                }
            }
        }
    }
    return oidLeastDamaged;
}
// PC 0x006026F0 GOG 0x006026D0 Xbox 0x00264220
int CSWSFaction::GetGold()
{
    for (int i = 0; i < m_lstMembers.num; i++)
    {
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            m_lstMembers[i]);
    }
    return 0;
}
// PC 0x00602730 GOG 0x00602710 Xbox 0x00264260
int CSWSFaction::GetAverageReputation(OBJECT_ID oidCreature)
{
    int nTotalReputation = 0;
    CSWSObject* pCreature;
    int i;
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;

    pCreature = (CSWSObject*)pExoApp->GetCreatureByGameObjectID(oidCreature);

    if (pCreature != NULL)
    {
        for (i = 0; i < m_lstMembers.num; i++)
        {
            nTotalReputation +=
                pCreature->GetReputation(m_lstMembers[i], FALSE);
        }
    }
    EXOXBOXASSERT(m_lstMembers.num > 0);
    nTotalReputation /= m_lstMembers.num;
    if (nTotalReputation < 0)
    {
        return 0;
    }
    if (nTotalReputation > 100)
    {
        return 100;
    }
    return nTotalReputation;
}
// PC 0x006027A0 GOG 0x00602780 Xbox 0x002642E0
int CSWSFaction::GetAverageGoodEvilAlignment()
{
    int nTotalAlignment = 0;
    int i;
    for (i = 0; i < m_lstMembers.num; i++)
    {
        CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
        CSWSCreature* pCreature =
            pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            nTotalAlignment += pCreature->m_pStats->GetSimpleAlignmentGoodEvil();
        }
    }
    if (m_lstMembers.num > 0)
    {
        if (m_lstMembers.num == 1)
        {
            return nTotalAlignment;
        }
        float fAverageAlignment = nTotalAlignment / m_lstMembers.num;
        if (fAverageAlignment == 2.5f)
        {
            return CSWSCreatureStats::ALIGNMENT_NEUTRAL;
        }
        if (fabs(fAverageAlignment - CSWSCreatureStats::ALIGNMENT_GOOD) <
            fabs(fAverageAlignment - CSWSCreatureStats::ALIGNMENT_EVIL))
        {
            return CSWSCreatureStats::ALIGNMENT_GOOD;
        }
        return CSWSCreatureStats::ALIGNMENT_EVIL;
    }
    return CSWSCreatureStats::ALIGNMENT_NEUTRAL;
}
// PC 0x00602860 GOG 0x00602840 Xbox 0x002643A0
int CSWSFaction::GetAverageLevel()
{
    int nTotalLevel = 0;
    int i;
    for (i = 0; i < m_lstMembers.num; i++)
    {
        CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
        CSWSCreature* pCreature =
            pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            nTotalLevel += pStats->GetLevel(FALSE);
        }
    }
    if (m_lstMembers.num > 0)
    {
        return nTotalLevel / m_lstMembers.num;
    }
    return 0;
}
// PC 0x006028C0 GOG 0x006028A0 Xbox 0x00264400
int CSWSFaction::GetAverageXP()
{
    int nTotalXP = 0;
    int i;
    for (i = 0; i < m_lstMembers.num; i++)
    {
        CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
        CSWSCreature* pCreature =
            pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            nTotalXP += pCreature->m_pStats->m_nExperience;
        }
    }
    if (m_lstMembers.num > 0)
    {
        return nTotalXP / m_lstMembers.num;
    }
    return 0;
}
// PC 0x00602910 GOG 0x006028F0 Xbox 0x00264450
int CSWSFaction::GetMostFrequentClass()
{
    int i;
    int j;
    int k;
    int m;
    int nBestClass;
    int nBestCount;
    int nCount;
    int nClass;
    CSWSCreature* pCreature;
    CSWSCreature* pOther;
    CServerExoApp* pExoApp;

    nBestClass = 0;
    nBestCount = 0;
    nCount = 0;
    for (i = 0; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            for (j = 0; j < pCreature->m_pStats->m_nNumMultiClasses; j++)
            {
                nClass = (unsigned char)pCreature->m_pStats->GetClass(j);
                for (k = 0; k < m_lstMembers.num; k++)
                {
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pOther = pExoApp->GetCreatureByGameObjectID(
                        m_lstMembers[k]);
                    if (pOther != NULL)
                    {
                        for (m = 0; m < pOther->m_pStats->m_nNumMultiClasses; m++)
                        {
                            if ((unsigned char)pOther->m_pStats->GetClass(m) ==
                                nClass)
                            {
                                nCount++;
                            }
                        }
                    }
                }
                if (nCount > nBestCount)
                {
                    nBestCount = nCount;
                    nBestClass = nClass;
                }
            }
        }
    }
    return nBestClass;
}
// PC 0x00602A60 GOG 0x00602A40 Xbox 0x002645B0
OBJECT_ID CSWSFaction::GetWorstAC(OBJECT_ID oidSource,
                                  BOOL bMustBeVisible)
{
    int i;
    short nAC;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    short nWorstAC = 999;
    OBJECT_ID oidWeakest = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            nAC = pStats->GetArmorClassVersus(NULL, FALSE);
            if (nAC < nWorstAC)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    OBJECT_ID oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, FALSE,
                            FALSE) == TRUE)
                    {
                        nWorstAC = nAC;
                        oidWeakest = m_lstMembers[i];
                    }
                }
                else
                {
                    nWorstAC = nAC;
                    oidWeakest = m_lstMembers[i];
                }
            }
        }
    }
    return oidWeakest;
}
// PC 0x00602BA0 GOG 0x00602B80 Xbox 0x002646F0
OBJECT_ID CSWSFaction::GetBestAC(OBJECT_ID oidSource,
                                 BOOL bMustBeVisible)
{
    int i;
    short nAC;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    short nBestAC = 0;
    OBJECT_ID oidBest = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            nAC = pStats->GetArmorClassVersus(NULL, FALSE);
            if (nAC > nBestAC)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    OBJECT_ID oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, FALSE,
                            FALSE) == TRUE)
                    {
                        nBestAC = nAC;
                        oidBest = m_lstMembers[i];
                    }
                }
                else
                {
                    nBestAC = nAC;
                    oidBest = m_lstMembers[i];
                }
            }
        }
    }
    return oidBest;
}
// PC 0x00602E70 GOG 0x00602E50 Xbox 0x002649C0
CSWSFaction::CSWSFaction(OBJECT_ID oidCreature)
{
    CSWSCreature* pCreature =
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    EXOXBOXASSERT(pCreature);
    if (pCreature->GetFaction() != NULL)
    {
        pCreature->GetFaction()->RemoveMember(oidCreature);
    }
    if (m_lstMembers.num == m_lstMembers.array_size)
    {
        m_lstMembers.Allocate(
            m_lstMembers.array_size != 0 ? 2 * m_lstMembers.array_size : 16);
    }
    m_lstMembers.element[m_lstMembers.num++] = oidCreature;
    CFactionManager* pFactionManager = GetFactionManager();
    if (pFactionManager != NULL)
    {
        CExoArrayList<CSWSFaction*>* pFactions =
            pFactionManager->m_pFactionList;
        if (pFactions->num == pFactions->array_size)
        {
            pFactions->Allocate(pFactions->array_size != 0
                                    ? 2 * pFactions->array_size
                                    : 16);
        }
        pFactions->element[pFactions->num++] = this;
        m_nFactionId = pFactionManager->m_pFactionList->num - 1;
        pCreature->SetFactionId(m_nFactionId);
    }
    Initialise();
}
// PC 0x00602F80 GOG 0x00602F60 Xbox 0x00264AD0
CSWSFaction::CSWSFaction()
{
    CFactionManager* pFactionManager = GetFactionManager();
    if (pFactionManager != NULL)
    {
        CExoArrayList<CSWSFaction*>* pFactions =
            pFactionManager->m_pFactionList;
        if (pFactions->num == pFactions->array_size)
        {
            pFactions->Allocate(pFactions->array_size != 0
                                    ? 2 * pFactions->array_size
                                    : 16);
        }
        pFactions->element[pFactions->num++] = this;
        m_nFactionId = pFactionManager->m_pFactionList->num - 1;
        if (m_nFactionId > 0)
        {
            pFactionManager->m_nNPCFactionCount++;
        }
    }
    Initialise();
}

// Dead code: not in the PC executable
CFactionManager* CSWSFaction::GetFactionManager()
{
    CServerExoAppInternal* pServerMode =
        g_pAppManager->m_pServerExoApp->m_pcExoAppInternal;
    if (pServerMode != NULL)
    {
        return pServerMode->m_pFactionManager;
    }
    return NULL;
}
// PC 0x00603040 GOG 0x00603020 Xbox 0x00264B80
void CSWSFaction::RemoveMember(OBJECT_ID oidCreature)
{
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSCreature* pCreature = pExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature == NULL)
    {
        return;
    }
    if (!m_lstMembers.Contains(oidCreature))
    {
        return;
    }
    m_lstMembers.Remove(oidCreature);
    int nAreaWaitState = pCreature->m_nAreaWaitState;
    if (nAreaWaitState == 1)
    {
        CSWSFaction* pFaction = new CSWSFaction(oidCreature);
        pFaction->SendFactionUpdateList();
    }
    if (m_lstMembers.num == 0)
    {
        CFactionManager* pFactionManager = GetFactionManager();
        if (pFactionManager != NULL)
        {
            int nFactionIndex = m_nFactionId;
            if (!pFactionManager->GetIsNPCFaction(nFactionIndex) &&
                pCreature->m_pStats->m_bIsPC == TRUE)
            {
                pFactionManager->DeleteFaction(m_nFactionId);
            }
        }
    }
    else
    {
        SendFactionUpdateRemove(oidCreature);
    }
}
// PC 0x00603150 GOG 0x00603130 Xbox 0x00264C50
BOOL CSWSFaction::TransferLeadership(OBJECT_ID oidCreature,
                                     OBJECT_ID oidLeader)
{
    if (GetLeader() == oidLeader)
    {
        m_lstMembers.Remove(oidCreature);
        m_lstMembers.Insert(oidCreature, 0);
        return TRUE;
    }
    return FALSE;
}
// PC 0x00602CE0 GOG 0x00602CC0 Xbox 0x00264830
OBJECT_ID CSWSFaction::GetLeader()
{
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    int i;
    OBJECT_ID oidLeader = OBJECT_INVALID;
    CFactionManager* pFactionManager = GetFactionManager();
    if (pFactionManager != NULL)
    {
        int nFactionIndex = m_nFactionId;
        if (pFactionManager->GetIsNPCFaction(nFactionIndex))
        {
            float fBestChallengeRating = 0.0f;
            for (i = 0; i < m_lstMembers.num; i++)
            {
                pExoApp = g_pAppManager->m_pServerExoApp;
                pCreature = pExoApp->GetCreatureByGameObjectID(
                    m_lstMembers[i]);
                if (pCreature != NULL &&
                    pCreature->m_pStats->m_fChallengeRating >
                        fBestChallengeRating)
                {
                    fBestChallengeRating =
                        pCreature->m_pStats->m_fChallengeRating;
                    oidLeader = m_lstMembers[i];
                }
            }
        }
        else
        {
            for (i = 0; i < m_lstMembers.num; i++)
            {
                pExoApp = g_pAppManager->m_pServerExoApp;
                pCreature = pExoApp->GetCreatureByGameObjectID(
                    m_lstMembers[i]);
                if (pCreature != NULL && pCreature->m_nAreaWaitState != 0)
                {
                    return pCreature->m_nId;
                }
            }
        }
    }
    return oidLeader;
}
// PC 0x00602DB0 GOG 0x00602D90 Xbox 0x00264900
BOOL CSWSFaction::GetSingletonParty()
{
    int i;
    int nCount;
    CSWSCreature* pCreature;
    CServerExoApp* pExoApp;

    i = 0;
    nCount = 0;
    for (; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL && pCreature->m_nAreaWaitState != 0)
        {
            nCount++;
        }
        if (nCount > 1)
        {
            return FALSE;
        }
    }
    return TRUE;
}
#ifndef _XBOX
OBJECT_ID CSWSFaction::GetFactionMember(int nMember, BOOL nFaction)  // PC 0x00602E00 GOG 0x00602DE0
{
    int i;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;

    if (m_lstMembers.num < 1 || nMember >= m_lstMembers.num)
    {
        return OBJECT_INVALID;
    }
    for (i = nMember; i < m_lstMembers.num; i++)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL && pCreature->m_pStats->m_bIsPC == nFaction)
        {
            m_nLastFactionMember = i + 1;
            return m_lstMembers[i];
        }
    }
    return OBJECT_INVALID;
}
#endif
void CSWSFaction::AddMember(OBJECT_ID oidCreature, BOOL bSilent)  // PC 0x00603190 GOG 0x00603170 Xbox 0x00264C90
{
    CSWSCreature* pCreature;
    CSWSFaction* pOldFaction;
    CSWSMessage* pMessage;
    CSWSPlayer* pPlayer;
    CServerExoApp* pExoApp;
    OBJECT_ID* pElement;
    int nNumMembers;
    int i;

    pExoApp = g_pAppManager->m_pServerExoApp;
    pCreature = pExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pOldFaction = pCreature->GetFaction();
        nNumMembers = m_lstMembers.num;
        pElement = m_lstMembers.element;
        for (i = 0; i < nNumMembers; i++)
        {
            if (pElement[i] == oidCreature)
            {
                return;
            }
        }
        if (pOldFaction != NULL)
        {
            pOldFaction->RemoveMember(oidCreature);
        }
        if (!bSilent)
        {
            SendFactionUpdateAdd(oidCreature);
        }
        m_lstMembers.AddUnique(oidCreature);
        pCreature->SetFactionId(m_nFactionId);
        pExoApp = g_pAppManager->m_pServerExoApp;
        pMessage = pExoApp->GetSWSMessage();
        pExoApp = g_pAppManager->m_pServerExoApp;
        pPlayer = pExoApp->GetClientObjectByObjectId(oidCreature);
        if (pPlayer != NULL)
        {
            pMessage->SendServerToPlayerParty_List(
                pPlayer->m_nPlayerId, m_lstMembers.num, m_lstMembers.element, MESSAGE_PARTY_LIST,
                oidCreature);
        }
    }
}

// Dead code: not in the PC executable
void CSWSFaction::AttemptJoin(OBJECT_ID oidCreature)
{
    if (GetIsInvited(oidCreature))
    {
        AddMember(oidCreature, FALSE);
    }
}

// Dead code: not in the PC executable
BOOL CSWSFaction::GetIsInvited(OBJECT_ID oidCreature)
{
    CSWSCreature* pLeader =
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(GetLeader());
    if (pLeader != NULL)
    {
        return pLeader->GetIsInInvitationsOffered(oidCreature);
    }
    return FALSE;
}
// PC 0x00603240 GOG 0x00603220 Xbox 0x00264D40
BOOL CSWSFaction::AttemptRemove(OBJECT_ID oidCreature,
                                OBJECT_ID oidLeader)
{
    if (m_lstMembers.num <= 1 ||
        (oidCreature != oidLeader && GetLeader() != oidLeader))
    {
        return FALSE;
    }
    RemoveMember(oidCreature);
    return TRUE;
}

#ifdef _XBOX

OBJECT_ID CSWSFaction::GetFactionMember(int nMember, BOOL nFaction)  // Xbox 0x00264950
{
    int i;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;

    if (m_lstMembers.num >= 1 && nMember < m_lstMembers.num)
    {
        for (i = nMember; i < m_lstMembers.num; i++)
        {
            pExoApp = g_pAppManager->m_pServerExoApp;
            pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
            if (pCreature != NULL && pCreature->m_pStats->m_bIsPC == nFaction)
            {
                m_nLastFactionMember = i + 1;
                return m_lstMembers[i];
            }
        }
    }
    return OBJECT_INVALID;
}
#endif
