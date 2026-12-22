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
// PC 0x005BE780  Xbox 0x00227800
unsigned long CSWSFaction::GetMemberList(unsigned long** ppMembers)
{
    *ppMembers = m_lstMembers.element;
    return m_lstMembers.num;
}
// PC 0x005BE790  Xbox 0x00227810
BOOL CSWSFaction::InviteMember(unsigned long oidCreature,
                               unsigned long oidInvitedBy)
{
    g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CSWSCreature* pCreature =
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetInvitedToParty(1);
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
// PC 0x005BE800  Xbox 0x00227880
BOOL CSWSFaction::GetCreatureInParty(unsigned long oidCreature)
{
    unsigned long* pElement = m_lstMembers.element;
    int nNumMembers = m_lstMembers.num;
    int i;
    for (i = 0; i < nNumMembers; ++i)
    {
        if (pElement[i] == oidCreature)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x005BE830  Xbox 0x002278B0
void CSWSFaction::Initialise()
{
    {
        CExoString sName("");

        m_sName = sName;
    }
    m_nLastFactionMember = 0;
    m_bGlobal = TRUE;
}
// PC 0x005BE8A0  Xbox 0x00227920
CSWSFaction::~CSWSFaction()
{
}
// PC 0x005BE900  Xbox 0x00227980
void CSWSFaction::SendChatMessage(unsigned long nVolume,
                                  const CExoString& sMessage)
{
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pExoApp->GetSWSMessage();
    int i;

    for (i = 0; i < m_lstMembers.num; ++i)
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
// PC 0x005BE960  Xbox 0x002279E0
int CSWSFaction::SendFactionUpdateList()
{
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pExoApp->GetSWSMessage();
    int nResult = m_lstMembers.num;
    for (int i = 0; i < nResult; ++i)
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
// PC 0x005BE9C0  Xbox 0x00227A40
void CSWSFaction::SendFactionUpdateAdd(unsigned long oidCreature)
{
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pExoApp->GetSWSMessage();
    int i;

    for (i = 0; i < m_lstMembers.num; ++i)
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
// PC 0x005BEA20  Xbox 0x00227AA0
void CSWSFaction::SendFactionUpdateRemove(unsigned long oidCreature)
{
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSMessage* pMessage = pExoApp->GetSWSMessage();
    int i;

    for (i = 0; i < m_lstMembers.num; ++i)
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
// PC 0x005BEA80  Xbox 0x00227B00
unsigned long CSWSFaction::GetWeakestMember(unsigned long oidSource,
                                            BOOL bMustBeVisible)
{
    int i;
    unsigned char nLevel;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    int nLowestLevel = 999;
    unsigned long oidWeakest = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; ++i)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            nLevel = pCreature->m_pStats->GetLevel(0);
            if (nLevel < nLowestLevel)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    unsigned long oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, 0,
                            0) == 1)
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
// PC 0x005BEBC0  Xbox 0x00227C40
unsigned long CSWSFaction::GetStrongestMember(unsigned long oidSource,
                                              BOOL bMustBeVisible)
{
    int i;
    unsigned char nLevel;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    int nHighestLevel = 0;
    unsigned long oidStrongest = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; ++i)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            nLevel = pCreature->m_pStats->GetLevel(0);
            if (nLevel > nHighestLevel)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    unsigned long oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, 0,
                            0) == 1)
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
// PC 0x005BED00  Xbox 0x00227D80
unsigned long CSWSFaction::GetMostDamagedMember(unsigned long oidSource,
                                                 BOOL bMustBeVisible)
{
    int i;
    int nDamage;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    int nMostDamage = -1;
    unsigned long oidMostDamaged = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; ++i)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL && !pCreature->GetDead() &&
            !pCreature->GetDeadTemp())
        {
            nDamage = pCreature->GetMaxHitPoints(1);
            nDamage -= pCreature->GetCurrentHitPoints(0);
            if (nDamage > nMostDamage)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    unsigned long oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, 0,
                            0) == 1)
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
// PC 0x005BEE70  Xbox 0x00227EF0
unsigned long CSWSFaction::GetLeastDamagedMember(unsigned long oidSource,
                                                 BOOL bMustBeVisible)
{
    int i;
    int nDamage;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    int nLeastDamage = 999;
    unsigned long oidLeastDamaged = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; ++i)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (!pCreature->GetDead() && !pCreature->GetDeadTemp())
        {
            nDamage = pCreature->GetMaxHitPoints(1);
            nDamage -= pCreature->GetCurrentHitPoints(0);
            if (nDamage < nLeastDamage)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    unsigned long oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, 0,
                            0) == 1)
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
// PC 0x005BEFE0  Xbox 0x00228050
int CSWSFaction::GetGold()
{
    for (int i = 0; i < m_lstMembers.num; ++i)
    {
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            m_lstMembers[i]);
    }
    return 0;
}
// PC 0x005BF020  Xbox 0x00228090
int CSWSFaction::GetAverageReputation(unsigned long oidCreature)
{
    int nTotalReputation = 0;
    CSWSObject* pCreature;
    int i;
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;

    pCreature = (CSWSObject*)pExoApp->GetCreatureByGameObjectID(oidCreature);

    if (pCreature != NULL)
    {
        for (i = 0; i < m_lstMembers.num; ++i)
        {
            nTotalReputation +=
                pCreature->GetReputation(m_lstMembers[i], 0);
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
// PC 0x005BF090  Xbox 0x00228110
int CSWSFaction::GetAverageGoodEvilAlignment()
{
    int nTotalAlignment = 0;
    int i;
    for (i = 0; i < m_lstMembers.num; ++i)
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
// PC 0x005BF140  Xbox 0x002281C0
int CSWSFaction::GetAverageLevel()
{
    int nTotalLevel = 0;
    int i;
    for (i = 0; i < m_lstMembers.num; ++i)
    {
        CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
        CSWSCreature* pCreature =
            pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            nTotalLevel += pStats->GetLevel(0);
        }
    }
    if (m_lstMembers.num > 0)
    {
        return nTotalLevel / m_lstMembers.num;
    }
    return 0;
}
// PC 0x005BF1A0  Xbox 0x00228220
int CSWSFaction::GetAverageXP()
{
    int nTotalXP = 0;
    int i;
    for (i = 0; i < m_lstMembers.num; ++i)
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
// PC 0x005BF1F0  Xbox 0x00228270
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
    CSWSCreatureStats* pStats;
    CSWSCreatureStats* pOtherStats;
    CServerExoApp* pExoApp;

    i = 0;
    nBestClass = 0;
    nBestCount = 0;
    nCount = 0;
    for (i = 0; i < m_lstMembers.num; ++i)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            pStats = pCreature->m_pStats;
            for (j = 0; j < pStats->m_nNumMultiClasses; ++j)
            {
                nClass = (unsigned char)pStats->GetClass(j);
                for (k = 0; k < m_lstMembers.num; ++k)
                {
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pOther = pExoApp->GetCreatureByGameObjectID(
                        m_lstMembers[k]);
                    if (pOther != NULL)
                    {
                        pOtherStats = pOther->m_pStats;
                        for (m = 0; m < pOtherStats->m_nNumMultiClasses; ++m)
                        {
                            if ((unsigned char)pOtherStats->GetClass(m) ==
                                nClass)
                            {
                                ++nCount;
                            }
                            pOtherStats = pOther->m_pStats;
                        }
                    }
                }
                if (nCount > nBestCount)
                {
                    nBestCount = nCount;
                    nBestClass = nClass;
                }
                pStats = pCreature->m_pStats;
            }
        }
    }
    return nBestClass;
}
// PC 0x005BF340  Xbox 0x002283C0
unsigned long CSWSFaction::GetWorstAC(unsigned long oidSource,
                                      BOOL bMustBeVisible)
{
    int i;
    short nAC;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    short nWorstAC = 999;
    unsigned long oidWeakest = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; ++i)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            nAC = pStats->GetArmorClassVersus(NULL, 0);
            if (nAC < nWorstAC)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    unsigned long oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, 0,
                            0) == 1)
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
// PC 0x005BF480  Xbox 0x00228500
unsigned long CSWSFaction::GetBestAC(unsigned long oidSource,
                                     BOOL bMustBeVisible)
{
    int i;
    short nAC;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pSource;
    short nBestAC = 0;
    unsigned long oidBest = OBJECT_INVALID;

    for (i = 0; i < m_lstMembers.num; ++i)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL)
        {
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            nAC = pStats->GetArmorClassVersus(NULL, 0);
            if (nAC > nBestAC)
            {
                if (oidSource != OBJECT_INVALID && bMustBeVisible)
                {
                    Vector vHit(0.0f, 0.0f, 0.0f);
                    unsigned long oidHit;
                    pExoApp = g_pAppManager->m_pServerExoApp;
                    pSource = pExoApp->GetCreatureByGameObjectID(oidSource);
                    if (pSource != NULL && pCreature->GetArea() != NULL &&
                        pCreature->GetArea()->ClearLineOfSight(
                            pCreature->m_vPosition, pSource->m_vPosition,
                            &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, 0,
                            0) == 1)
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
// PC 0x005BF750  Xbox 0x002287D0
CSWSFaction::CSWSFaction(unsigned long oidCreature)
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
// PC 0x005BF860  Xbox 0x002288E0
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
            ++pFactionManager->m_nNPCFactionCount;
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
// PC 0x005BF920  Xbox 0x002289A0
void CSWSFaction::RemoveMember(unsigned long oidCreature)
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
                pCreature->m_pStats->m_bIsPC == 1)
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
// PC 0x005BFA30  Xbox 0x00228AC0
BOOL CSWSFaction::TransferLeadership(unsigned long oidCreature,
                                     unsigned long oidLeader)
{
    if (GetLeader() == oidLeader)
    {
        m_lstMembers.Remove(oidCreature);
        m_lstMembers.Insert(oidCreature, 0);
        return TRUE;
    }
    return FALSE;
}
// PC 0x005BF5C0  Xbox 0x00228640
unsigned long CSWSFaction::GetLeader()
{
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;
    int i;
    unsigned long oidLeader = OBJECT_INVALID;
    CFactionManager* pFactionManager = GetFactionManager();
    if (pFactionManager != NULL)
    {
        int nFactionIndex = m_nFactionId;
        if (pFactionManager->GetIsNPCFaction(nFactionIndex))
        {
            float fBestChallengeRating = 0.0f;
            for (i = 0; i < m_lstMembers.num; ++i)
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
            for (i = 0; i < m_lstMembers.num; ++i)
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
// PC 0x005BF690  Xbox 0x00228710
BOOL CSWSFaction::GetSingletonParty()
{
    int i;
    int nCount;
    CSWSCreature* pCreature;
    CServerExoApp* pExoApp;

    i = 0;
    nCount = 0;
    for (; i < m_lstMembers.num; ++i)
    {
        pExoApp = g_pAppManager->m_pServerExoApp;
        pCreature = pExoApp->GetCreatureByGameObjectID(m_lstMembers[i]);
        if (pCreature != NULL && pCreature->m_nAreaWaitState != 0)
        {
            ++nCount;
        }
        if (nCount > 1)
        {
            return FALSE;
        }
    }
    return TRUE;
}
#ifndef _XBOX
unsigned long CSWSFaction::GetFactionMember(int nMember, int nFaction)  // PC 0x005BF6E0  Xbox 0x00228760
{
    int i;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;

    if (m_lstMembers.num < 1 || nMember >= m_lstMembers.num)
    {
        return OBJECT_INVALID;
    }
    for (i = nMember; i < m_lstMembers.num; ++i)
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
void CSWSFaction::AddMember(unsigned long oidCreature, BOOL bSilent)  // PC 0x005BFA70  Xbox 0x00228B00
{
    CSWSCreature* pCreature;
    CSWSFaction* pOldFaction;
    CSWSMessage* pMessage;
    CSWSPlayer* pPlayer;
    CServerExoApp* pExoApp;
    unsigned long* pElement;
    int nNumMembers;
    int i;

    pExoApp = g_pAppManager->m_pServerExoApp;
    pCreature = pExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pOldFaction = pCreature->GetFaction();
        nNumMembers = m_lstMembers.num;
        pElement = m_lstMembers.element;
        for (i = 0; i < nNumMembers; ++i)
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
        if (bSilent == FALSE)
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
void CSWSFaction::AttemptJoin(unsigned long oidCreature)
{
    if (GetIsInvited(oidCreature))
    {
        AddMember(oidCreature, 0);
    }
}
// Dead code: not in the PC executable
BOOL CSWSFaction::GetIsInvited(unsigned long oidCreature)
{
    CSWSCreature* pLeader =
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(GetLeader());
    if (pLeader != NULL)
    {
        return pLeader->GetIsInInvitationsOffered(oidCreature);
    }
    return FALSE;
}
// PC 0x005BFB20  Xbox 0x00228BB0
BOOL CSWSFaction::AttemptRemove(unsigned long oidCreature,
                                unsigned long oidLeader)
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
// PC 0x005BF6E0  Xbox 0x00228760
unsigned long CSWSFaction::GetFactionMember(int nMember, int nFaction)
{
    int i;
    CServerExoApp* pExoApp;
    CSWSCreature* pCreature;

    if (m_lstMembers.num >= 1 && nMember < m_lstMembers.num)
    {
        for (i = nMember; i < m_lstMembers.num; ++i)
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
