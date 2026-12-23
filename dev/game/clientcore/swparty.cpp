#include "swparty.h"

#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "guiingame.h"
#include "nwccreature.h"
#include "serverexoapp.h"
#include "partytables.h"
#include "nwsobject.h"
#include "nwsarea.h"
#include "nwscreaturestats.h"
#include "nwmessage.h"
#include "nwclass.h"
#include "twodimarrays.h"
#include "pathfindinfo.h"
#include "nwscript.h"
#include <math.h>
#include "nwsplayer.h"
#include "swguimaininterfacepc2.h"

int BBB = 0;

int FollowMode = -1;
BOOL g_bEnablePartySmoothing = TRUE;
// PC 0x004015A0  Xbox 0x0006C380
CSWParty::~CSWParty()
{
}
// PC 0x006345E0  Xbox 0x0006C3B0
void CSWPartyMemberData::SetCombatMessage(unsigned long nMessage)
{
    m_nCombatMessage = nMessage;
    if (m_oidCreature ==
        g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetCombatMessage(
            m_nCombatMessage);
    }
}
// PC 0x00634620  Xbox 0x0006C3F0
BOOL CSWParty::IsPartyMember(OBJECT_ID oidCreature)
{
    int nIndex;

    for (nIndex = 0; nIndex < m_nCharacters; nIndex++)
    {
        if (m_aPartyMemberData[nIndex].m_oidCreature == oidCreature)
        {
            return TRUE;
        }
    }

    return FALSE;
}
// PC 0x00634650  Xbox 0x0006C420
CSWCCreature* CSWParty::RemoveCharacter(int nIndex)
{
    if (g_pAppManager == NULL)
    {
        return NULL;
    }

    OBJECT_ID oidCreature = m_aPartyMemberData[nIndex].m_oidCreature;
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
        oidCreature);

    for (int nMember = nIndex; nMember < MAX_MEMBERS - 1; nMember++)
    {
        m_aPartyMemberData[nMember].m_oidCreature =
            m_aPartyMemberData[nMember + 1].m_oidCreature;
    }

    m_aPartyMemberData[MAX_MEMBERS - 1].m_oidCreature = OBJECT_INVALID;
    m_nCharacters--;
    return pCreature;
}
// PC 0x006346C0  Xbox 0x0006C490
CSWCCreature* CSWParty::GetCharacter(int nIndex)
{
    OBJECT_ID oidCreature;
    CClientExoApp* pClientExoApp;

    if (nIndex >= 0 && nIndex < m_nCharacters)
    {
        oidCreature = m_aPartyMemberData[nIndex].m_oidCreature;
        pClientExoApp = g_pAppManager->GetClientExoApp();

        return pClientExoApp->GetCreatureByGameObjectID(oidCreature);
    }

    return NULL;
}
// PC 0x006346F0  Xbox 0x0006C4C0
void CSWParty::InvertFormation()
{
    Vector vOffset;

    vOffset = m_aPartyMemberData[1].m_vFormationOffset;
    vOffset.m_fX = -vOffset.m_fX;
    m_aPartyMemberData[1].m_vFormationOffset = vOffset;
    vOffset = m_aPartyMemberData[2].m_vFormationOffset;
    vOffset.m_fX = -vOffset.m_fX;
    m_aPartyMemberData[2].m_vFormationOffset = vOffset;
    m_bFormationInverted = !m_bFormationInverted;
}

// Dead code: not in the PC executable
BOOL CSWParty::IsEnabled()
{
    return m_bEnabled;
}

// Dead code: not in the PC executable
void CSWParty::DefineFormation(int nFormation, const Vector& vFirst, const Vector& vSecond)
{
    m_aLeftFormation[-nFormation - 1][0] = vFirst;
    m_aLeftFormation[-nFormation - 1][1] = vSecond;
}

// Dead code: not in the PC executable
int CSWParty::GetFormation()
{
    return m_nFormation;
}
// PC 0x00634760  Xbox 0x0006C540
void CSWParty::SetFormation(int nFormation)
{
    BOOL bChanged = FALSE;

    if (nFormation == m_nFormation || nFormation >= 3)
    {
        return;
    }

    if (nFormation >= 0)
    {
        m_aPartyMemberData[1].m_vFormationOffset = m_aRightFormation[nFormation][0];
        m_aPartyMemberData[2].m_vFormationOffset = m_aRightFormation[nFormation][1];
        m_fFormationAngle = m_fFormationRange[nFormation];
        bChanged = TRUE;
    }
    else if (nFormation == FORMATION_NEXT)
    {
        nFormation = m_nFormation + 1;
        if (nFormation >= 3)
        {
            nFormation = -3;
        }
        while (nFormation < 0 && !m_bLeftFormationAvailable[-nFormation - 1])
        {
            nFormation++;
        }
        SetFormation(nFormation);
    }
    else if (nFormation >= -3 && m_bLeftFormationAvailable[-nFormation - 1])
    {
        m_aPartyMemberData[1].m_vFormationOffset = m_aLeftFormation[-nFormation - 1][0];
        m_aPartyMemberData[2].m_vFormationOffset = m_aLeftFormation[-nFormation - 1][1];
        m_fFormationAngle = m_fFormationRange[-nFormation - 1];
        bChanged = TRUE;
    }

    if (bChanged)
    {
        m_nFormation = nFormation;
        if (m_bFormationInverted)
        {
            Vector vOffset = m_aPartyMemberData[1].m_vFormationOffset;
            m_aPartyMemberData[1].m_vFormationOffset = m_aPartyMemberData[2].m_vFormationOffset;
            m_aPartyMemberData[2].m_vFormationOffset = vOffset;
        }
    }
}
// PC 0x006348C0  Xbox 0x0006C6A0
Vector CSWParty::GetWorldFormationPosition(const Vector& vPosition,
                                          const Vector& vFacing, int nMember)
{
    Vector vWorldPosition;

    if (nMember == 0)
    {
        vWorldPosition = vPosition;
    }
    else if (nMember > 0 && nMember < 3)
    {
        Quaternion qRotation = RotationArc(Vector(0.0f, 1.0f, 0.0f), vFacing);
        vWorldPosition = vPosition +
            qRotation * m_aPartyMemberData[nMember].m_vFormationOffset;
    }

    return vWorldPosition;
}
// PC 0x006349C0  Xbox 0x0006C7B0
int CSWParty::GetIndex(OBJECT_ID oidCreature)
{
    int nIndex;

    if (oidCreature != OBJECT_INVALID)
    {
        for (nIndex = 0; nIndex < m_nCharacters; nIndex++)
        {
            if (m_aPartyMemberData[nIndex].m_oidCreature == oidCreature)
            {
                return nIndex;
            }
        }
    }

    return -1;
}
// PC 0x006349F0  Xbox 0x0006C7E0
int CSWParty::RemoveCharacter(OBJECT_ID oidCreature)
{
    int nIndex;

    nIndex = GetIndex(oidCreature);
    if (nIndex != -1 && RemoveCharacter(nIndex))
    {
        return 1;
    }

    return 0;
}
// PC 0x00634A40  Xbox 0x0006C830
void CSWParty::ClearParty()
{
    CSWPartyMemberData* pPartyMember;
    int nIndex;

    for (nIndex = 0; nIndex < m_nCharacters; nIndex++)
    {
        m_aPartyMemberData[nIndex].m_oidCreature = OBJECT_INVALID;
    }

    m_nCharacters = 0;
}
// PC 0x00634A70  Xbox 0x0006C860
float CSWParty::GetFollowRange()
{
    float fRange;
    int nFollowState;

    fRange = 5.0f;
    nFollowState = g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nFollowState;
    if (FollowMode != -1)
    {
        nFollowState = FollowMode;
    }

    switch (nFollowState)
    {
        case 0:
        {
            CExoString sColumn("PrimaryRange");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pRanges);
            C2DA* pRanges = p2DArrays->m_pRanges;
            pRanges->GetFLOATEntry(14, sColumn, &fRange);
            break;
        }

        case 1:
        {
            CExoString sColumn("PrimaryRange");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pRanges);
            C2DA* pRanges = p2DArrays->m_pRanges;
            pRanges->GetFLOATEntry(15, sColumn, &fRange);
            break;
        }
    }

    return fRange;
}

// Dead code: not in the PC executable
float CSWParty::GetEscapeRange()
{
    float fRange;
    CExoString sColumn("PrimaryRange");
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(p2DArrays->m_pRanges);
    C2DA* pRanges = p2DArrays->m_pRanges;
    pRanges->GetFLOATEntry(16, sColumn, &fRange);
    return fRange;
}
// PC 0x00634B60  Xbox 0x0006C970
int CSWPartyFollowDataArray::Reset(const Vector& vPosition, float fFacing)
{
    int nIndex;

    for (nIndex = 0; nIndex < 100; nIndex++)
    {
        m_aPathData[nIndex].Reset(vPosition, fFacing);
    }

    m_nPathDataCount = 0;
    m_nCurrentPathData = 0;
    return 0;
}
// PC 0x00634CC0  Xbox 0x0006CAD0
CSWPartyFollowData* CSWPartyFollowDataArray::GetPathData(int nIndex)
{
    if (nIndex < 0 || nIndex >= 100)
    {
        CExoString sError;
        sError.Format("PathFollowData requesting bad data position %d", nIndex);
    EXOXBOXASSERT(nIndex >= 0 && nIndex < 100);
    }

    return &m_aPathData[nIndex];
}
// PC 0x00634D40  Xbox 0x0006CB60
int CSWPartyFollowDataArray::FindClosestPartyMemeber_Current()
{
    int nFirstPathIndex = -1;
    int nSecondPathIndex = -1;
    int nCurrentPathIndex;

    if (m_pParty->m_aPartyMemberData[1].m_oidCreature != OBJECT_INVALID)
    {
        nFirstPathIndex = m_pParty->m_aPartyMemberData[1].m_nFollowPathIndex;
    }

    if (m_pParty->m_aPartyMemberData[2].m_oidCreature != OBJECT_INVALID)
    {
        nSecondPathIndex = m_pParty->m_aPartyMemberData[2].m_nFollowPathIndex;
    }

    nCurrentPathIndex = m_nCurrentPathData;
    if (nCurrentPathIndex > nFirstPathIndex && nFirstPathIndex != -1)
    {
        nFirstPathIndex += 100;
    }

    if (nCurrentPathIndex > nSecondPathIndex && nSecondPathIndex != -1)
    {
        nSecondPathIndex += 100;
    }

    return (nFirstPathIndex <= nSecondPathIndex) + 1;
}
// PC 0x00634DA0  Xbox 0x0006CBC0
int CSWPartyFollowDataArray::FindFurthestPartyMemeber_Current()
{
    int nFirstPathIndex = -1;
    int nSecondPathIndex = -1;
    int nCurrentPathIndex;

    if (m_pParty->m_aPartyMemberData[1].m_oidCreature != OBJECT_INVALID)
    {
        nFirstPathIndex = m_pParty->m_aPartyMemberData[1].m_nFollowPathIndex;
    }

    if (m_pParty->m_aPartyMemberData[2].m_oidCreature != OBJECT_INVALID)
    {
        nSecondPathIndex = m_pParty->m_aPartyMemberData[2].m_nFollowPathIndex;
    }

    nCurrentPathIndex = m_nCurrentPathData;
    if (nCurrentPathIndex > nFirstPathIndex && nFirstPathIndex != -1)
    {
        nFirstPathIndex += 100;
    }

    if (nCurrentPathIndex > nSecondPathIndex && nSecondPathIndex != -1)
    {
        nSecondPathIndex += 100;
    }

    return (nFirstPathIndex >= nSecondPathIndex) + 1;
}
// PC 0x00634E00  Xbox 0x0006CC20
float CSWPartyFollowDataArray::PointOnLineDistanceFromLeader(int nMember,
                                                             BOOL bSquared)
{
    CSWCCreature* pLeader = m_pParty->GetCharacter(0);
    Vector vDelta;
#ifdef _XBOX
    vDelta = m_pParty->GetMemberData(nMember)->m_vFollowPosition -
                    pLeader->m_vPosition;
#else
    vDelta = m_pParty->m_aPartyMemberData[nMember].m_vFollowPosition -
                    pLeader->m_vPosition;
#endif
    float fDistanceSquared = vDelta.m_fZ * vDelta.m_fZ + vDelta.m_fX * vDelta.m_fX +
                             vDelta.m_fY * vDelta.m_fY;

    if (bSquared)
    {
        return fDistanceSquared;
    }

    return (float)sqrt(fDistanceSquared);
}
// PC 0x00634E80  Xbox 0x0006CCD0
float CSWPartyFollowDataArray::AdvancePointOnPath(float fDistance, int nPathIndex,
                                                const Vector& vStart, int nStartIndex,
                                                const Vector& vEnd, int nEndIndex,
                                                Vector& vPosition, int& nPositionIndex)
{

    float fDistanceLeft = fDistance;
    int nCurrentIndex = nStartIndex;
    Vector vCurrent = vStart;
    BOOL bReachedEnd = FALSE;
    vPosition = vStart;
    while (fDistanceLeft > 0.0f && !bReachedEnd)
    {
        Vector vDelta = GetPathData(nCurrentIndex)->m_vPosition - vCurrent;
        float fSegmentLength = magnitude(vDelta);
        vDelta = normalize(vDelta);
        float fStep = fSegmentLength < fDistanceLeft ? fSegmentLength : fDistanceLeft;
        vPosition += fStep * vDelta;

        Vector vEndDelta = vEnd - vStart;
        if (vEndDelta * vEndDelta <= fDistance * fDistance)
        {
            vPosition = vEnd;
            nPositionIndex = nEndIndex;
            magnitude(vEnd - vStart);
            nCurrentIndex = nEndIndex;
            break;
        }

        if (fDistanceLeft >= fSegmentLength)
        {
            vCurrent = GetPathData(nCurrentIndex)->m_vPosition;
            nCurrentIndex++;
            if (nCurrentIndex >= 100)
            {
                nCurrentIndex = 0;
            }
            if (nCurrentIndex == m_nCurrentPathData - 1)
            {
                bReachedEnd = TRUE;
            }
            if (nCurrentIndex == 99 && m_nCurrentPathData == 0)
            {
                bReachedEnd = TRUE;
            }
        }
        fDistanceLeft -= fStep;
    }
    nPositionIndex = nCurrentIndex;
    return fDistanceLeft;
}

// Dead code: not in the PC executable
BOOL CSWParty::IsPartyMemberAware()
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    for (int i = 0; i < MAX_MEMBERS; i++)
    {
        CSWSCreature* pMember = pServerExoApp->GetCreatureByGameObjectID(
            pServerExoApp->ClientToServerObjectId(m_aPartyMemberData[i].m_oidCreature));
        if (pMember != NULL && pMember->GetActivity(CSWSCreature::ACTIVITY_DETECT))
        {
            return TRUE;
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWParty::IsPartyMemberStealthed()
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    for (int i = 0; i < MAX_MEMBERS; i++)
    {
        CSWSCreature* pMember = pServerExoApp->GetCreatureByGameObjectID(
            pServerExoApp->ClientToServerObjectId(m_aPartyMemberData[i].m_oidCreature));
        if (pMember != NULL && pMember->GetActivity(CSWSCreature::ACTIVITY_STEALTH))
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00635480  Xbox 0x0006D3D0
void CSWParty::SetLeader(int nIndex)
{
    OBJECT_ID oidOldLeader = m_aPartyMemberData[0].m_oidCreature;
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    OBJECT_ID oidLeader = OBJECT_INVALID;
    float fLeaderPrimaryRange;
    float fLeaderSecondaryRange;
    float fMemberPrimaryRange;
    float fMemberSecondaryRange;

    if (m_nCharacters <= 1 || nIndex == 0)
    {
        return;
    }

    if (nIndex == LEADER_NEXT)
    {
        oidLeader = m_aPartyMemberData[1].m_oidCreature;
    }
    else if (nIndex == LEADER_PLAYER)
    {
        for (int nMember = 0; nMember < MAX_MEMBERS; nMember++)
        {
            OBJECT_ID oidMember = m_aPartyMemberData[nMember].m_oidCreature;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pServer->ClientToServerObjectId(oidMember));
            if (pCreature != NULL && pCreature->GetStats()->m_bIsPC)
            {
                oidLeader = m_aPartyMemberData[nMember].m_oidCreature;
                break;
            }
        }
    }
    else
    {
        if (nIndex <= 0 || nIndex >= m_nCharacters)
        {
            return;
        }
        oidLeader = m_aPartyMemberData[nIndex].m_oidCreature;
    }

    if (oidLeader == OBJECT_INVALID)
    {
        return;
    }

    OBJECT_ID oidCreature = OBJECT_INVALID;
    if (GetCharacter(0) != NULL && GetCharacter(0)->GetServerCreature() != NULL)
    {
        oidCreature = GetCharacter(0)->GetServerCreature()->m_oidAttackTarget;
    }
    m_aPartyMemberData[0].m_oidCombatTarget = oidCreature;
    g_pAppManager->GetClientExoApp()->SetLastTarget(oidCreature, FALSE);

    while ((oidCreature = m_aPartyMemberData[0].m_oidCreature) != oidLeader)
    {
        OBJECT_ID oidFirst = m_aPartyMemberData[0].m_oidCreature;
        OBJECT_ID oidFirstTarget = m_aPartyMemberData[0].m_oidCombatTarget;
        int nMember;
        for (nMember = 0; nMember < MAX_MEMBERS - 1; nMember++)
        {
            OBJECT_ID oidNext = m_aPartyMemberData[nMember + 1].m_oidCreature;
            m_aPartyMemberData[nMember].m_oidCreature = oidNext;
            m_aPartyMemberData[nMember].m_oidCombatTarget =
                m_aPartyMemberData[nMember + 1].m_oidCombatTarget;
            if (oidNext == OBJECT_INVALID)
            {
                break;
            }
        }
        m_aPartyMemberData[nMember].m_oidCreature = oidFirst;
        m_aPartyMemberData[nMember].m_oidCombatTarget = oidFirstTarget;
    }

    CSWCCreature* pLeader = pClient->GetCreatureByGameObjectID(oidLeader);
    if (pLeader != NULL)
    {
        pClient->UpdateRoom(pLeader->m_vPosition);
    }

    if (m_bEnabled)
    {
        {
            CExoString sColumn("PrimaryRange");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pRanges);
            C2DA* pRanges = p2DArrays->m_pRanges;
            pRanges->GetFLOATEntry(CSWRules::RANGE_PARTY_LEADER, sColumn, &fLeaderPrimaryRange);
        }
        {
            CExoString sColumn("SecondaryRange");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pRanges);
            C2DA* pRanges = p2DArrays->m_pRanges;
            pRanges->GetFLOATEntry(CSWRules::RANGE_PARTY_LEADER, sColumn, &fLeaderSecondaryRange);
        }
        {
            CExoString sColumn("PrimaryRange");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pRanges);
            C2DA* pRanges = p2DArrays->m_pRanges;
            pRanges->GetFLOATEntry(CSWRules::RANGE_PARTY_MEMBER, sColumn, &fMemberPrimaryRange);
        }
        {
            CExoString sColumn("SecondaryRange");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pRanges);
            C2DA* pRanges = p2DArrays->m_pRanges;
            pRanges->GetFLOATEntry(CSWRules::RANGE_PARTY_MEMBER, sColumn, &fMemberSecondaryRange);
        }

        CSWSPlayer* pPlayer = (CSWSPlayer*)pServer->GetPlayerList()->GetHead();
        OBJECT_ID oidFirstCreature = m_aPartyMemberData[0].m_oidCreature;
        CSWSCreature* pServerLeader = pServer->GetCreatureByGameObjectID(
            pServer->ClientToServerObjectId(oidFirstCreature));
        pServer->GetPartyTable()->SetLeader(pServer->ClientToServerObjectId(oidLeader));
        pPlayer->SetGameObject(pServerLeader);
        pServerLeader->m_fPrimaryRange = fLeaderPrimaryRange;
        pServerLeader->m_fSecondaryRange = fLeaderSecondaryRange;

        CSWCCreature* pOldLeader =
            g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidOldLeader);
        if (pOldLeader != NULL && oidOldLeader != oidLeader)
        {
            CSWSCreature* pServerOldLeader = pOldLeader->GetServerCreature();
            if (pServerOldLeader != NULL)
            {
                CExoArrayList<CSWVisibilityNode*>* pVisibility =
                    &pServerLeader->m_lstVisibilityList;
                CExoArrayList<CSWVisibilityNode*>* pOldVisibility =
                    &pServerOldLeader->m_lstVisibilityList;
                if (pVisibility->num > 0)
                {
                    for (int nNode = pVisibility->num - 1; nNode >= 0; nNode--)
                    {
                        CSWVisibilityNode* pNode = pVisibility->element[nNode];
                        pVisibility->DelIndex(nNode);
                        if (pNode != NULL)
                        {
                            delete pNode;
                        }
                    }
                }
                pServerLeader->SetVisibilityList(pOldVisibility);
                pServerOldLeader->m_fPrimaryRange = fMemberPrimaryRange;
                pServerOldLeader->m_fSecondaryRange = fMemberSecondaryRange;
                pServerOldLeader->SetVisibilityList(NULL);
                pServerOldLeader->UpdateVisibleList(0);
            }
        }

        if (oidOldLeader != m_aPartyMemberData[0].m_oidCreature)
        {
            CExoString sScript("k_hen_leadchng");
            OBJECT_ID oidClientObject = m_aPartyMemberData[0].m_oidCreature;
            OBJECT_ID oidScriptObject = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(
                oidClientObject);
            g_pVirtualMachine->RunScript(&sScript, oidScriptObject,
                                         oidScriptObject != OBJECT_INVALID);
            m_aPartyMemberData[0].m_bWaitingForLeader = TRUE;
            m_aPartyMemberData[1].m_bWaitingForLeader = TRUE;
            m_aPartyMemberData[2].m_bWaitingForLeader = TRUE;
        }

        OBJECT_ID oidCombatTarget = m_aPartyMemberData[0].m_oidCombatTarget;
        g_pAppManager->GetClientExoApp()->SetLastTarget(oidCombatTarget, FALSE);
        if (pLeader != NULL)
        {
            g_pAppManager->GetClientExoApp()->SetCombatMode(pLeader->m_bCombatMode);
            if (pLeader->m_bCombatMode)
            {
                unsigned long nCombatMessage = m_aPartyMemberData[0].m_nCombatMessage;
                if (nCombatMessage != CSWGuiMainInterface::STRREF_COMBAT_MODE_ENGAGED)
                {
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->SetCombatMessage(
                        nCombatMessage);
                }
            }
        }
    }
}
// PC 0x006359C0  Xbox 0x0006D890
void CSWParty::RecaulateFollowPoint()
{
    Vector vPosition;
    int nPositionIndex;

    if (m_cFollowPaths.GetPointBackFromStart(
            GetFollowRange() - m_fFormationAngle, vPosition, nPositionIndex, 1))
    {
        m_aPartyMemberData[1].m_vFormationPosition = vPosition;
        m_aPartyMemberData[1].m_nFormationPathIndex = nPositionIndex;
    }

    if (m_cFollowPaths.GetPointBackFromStart(
            GetFollowRange() + m_fFormationAngle, vPosition, nPositionIndex, 2))
    {
        m_aPartyMemberData[2].m_vFormationPosition = vPosition;
        m_aPartyMemberData[2].m_nFormationPathIndex = nPositionIndex;
    }
}
// PC 0x006350F0  Xbox 0x0006CF90
BOOL CSWPartyFollowDataArray::GetPointBackFromStart(float fDistance,
                                                 Vector& vPosition,
                                                 int& nPositionIndex,
                                                 int nMember)
{

    int nPathIndex = m_nCurrentPathData - 1;
    if (nPathIndex < 0)
    {
        nPathIndex += 100;
    }

    if (m_nPathDataCount < 3)
    {
        nPositionIndex = 0;
        vPosition = Vector(0.0f, 0.0f, 0.0f);
        return FALSE;
    }

    Vector vCurrent = GetPathData(nPathIndex)->m_vPosition;
    int nPointsLeft = m_nPathDataCount;
    int nFollowPathIndex = -1;
    if (nMember != 0)
    {
        EXOXBOXASSERT(nMember >= 0 && nMember < 3);
        nFollowPathIndex = m_pParty->m_aPartyMemberData[nMember].m_nFollowPathIndex;
        EXOXBOXASSERT(nMember >= 0 && nMember < 3);
    }

    float fDistanceLeft = fDistance;
    nPositionIndex = nPathIndex;
    while (nPointsLeft >= 0 && fDistanceLeft > 0.0f)
    {
        if (nMember != 0 && nPathIndex == nFollowPathIndex)
        {
            nPositionIndex = nPathIndex;
            vPosition = vCurrent;
            return TRUE;
        }

        nPositionIndex = nPathIndex;
        nPathIndex--;
        if (nPathIndex < 0)
        {
            nPathIndex += 100;
        }
        nPointsLeft--;

        Vector vDelta = GetPathData(nPathIndex)->m_vPosition - vCurrent;
        float fLengthSquared = vDelta * vDelta;
        if (!(fLengthSquared >= fDistanceLeft * fDistanceLeft))
        {
            fDistanceLeft -= (float)sqrt(fLengthSquared);
            vCurrent = GetPathData(nPathIndex)->m_vPosition;
        }
        else
        {
            vPosition = vCurrent + fDistanceLeft * normalize(vDelta);
            return TRUE;
        }
    }

    if (nPointsLeft >= 0)
    {
        return TRUE;
    }

    vPosition = Vector(0.0f, 0.0f, 0.0f);
    return FALSE;
}
// PC 0x00635350  Xbox 0x0006D280
BOOL CSWParty::IsPartyTogether()
{
    CSWSCreature* pLeader;
    CSWSCreature* pMember;
    int nIndex;

    pLeader = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
        g_pAppManager->m_pServerExoApp->ClientToServerObjectId(
            g_pAppManager->m_pClientExoApp->GetPlayerCreatureId()));
    if (pLeader == NULL)
    {
        return FALSE;
    }

    pLeader->GetArea();
    Vector vLeaderPosition = pLeader->m_vPosition;

    nIndex = 0;
    if (m_nCharacters > 0)
    {
        CSWPartyMemberData* pMemberData = m_aPartyMemberData;
        for (; nIndex < m_nCharacters; nIndex++, pMemberData++)
        {
            EXOXBOXASSERT(nIndex >= 0 && nIndex < 3);
            pMember = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                g_pAppManager->m_pServerExoApp->ClientToServerObjectId(
                    pMemberData->m_oidCreature));
            if (pMember == NULL)
            {
                continue;
            }

            Vector vMemberPosition = pMember->m_vPosition;
            Vector vDelta = vLeaderPosition - vMemberPosition;
            if (vDelta * vDelta > SWPARTY_TOGETHER_DISTANCE_SQUARED)
            {
                return FALSE;
            }
        }
    }

    return TRUE;
}
// PC 0x00635460  Xbox 0x0006D3B0
CSWCCreature* CSWParty::GetPlayerCharacter()
{
    return GetCharacter(0);
}
// PC 0x00635A90  Xbox 0x0006D950
CSWPartyFollowDataArray::CSWPartyFollowDataArray()
{
    Vector vPosition;

    Reset(vPosition, 0.0f);
}

// Dead code: not in the PC executable
void CSWPartyFollowDataArray::SetPathData(int nIndex, const Vector& vPosition, float fFacing)
{
    m_aPathData[nIndex].m_vPosition = vPosition;
    m_aPathData[nIndex].m_fFacing = fFacing;
}
// PC 0x00635AF0  Xbox 0x0006D9C0
void CSWPartyFollowDataArray::SmoothFollowPath()
{
    static int OFF = 0;

    Vector aSmoothPath[201];
    int nEndIndex = m_nCurrentPathData - 1;
    if (nEndIndex < 0)
    {
        nEndIndex += 100;
    }

    OBJECT_ID oidLeader = m_pParty->m_aPartyMemberData[0].m_oidCreature;
    OBJECT_ID oidServerLeader =
        g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidLeader);
    CSWSCreature* pLeader =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidServerLeader);
    if (pLeader == NULL)
    {
        return;
    }

#ifdef _XBOX
    int nClosestMember = FindClosestPartyMemeber_Current();
    CSWParty* pXboxParty = m_pParty;
    EXOXBOXASSERT(nClosestMember >= 0 && nClosestMember < 3);
    int nStartIndex = pXboxParty->m_aPartyMemberData[nClosestMember].m_nFollowPathIndex;
#else
    int nStartIndex =
        m_pParty->m_aPartyMemberData[FindClosestPartyMemeber_Current()].m_nFollowPathIndex;
#endif
    if (nStartIndex >= 100 || nStartIndex < 0)
    {
        nStartIndex = 0;
    }

    aSmoothPath[0] = GetPathData(nStartIndex)->m_vPosition;
    int nCount = 1;
    int nIndex = nStartIndex + 1;
    if (nIndex >= 100)
    {
        nIndex = 0;
    }

    CResRef cAreaResRef;
    int nLastIndex = nIndex;
    int nLineResult = 1;

    while (nLineResult != 0 && nIndex != nEndIndex && nEndIndex != nStartIndex &&
           nCount < 200)
    {
        CWalkHitInfo cWalkHitInfo;
        Vector vDelta = aSmoothPath[nCount - 1] - GetPathData(nIndex)->m_vPosition;
        if (vDelta * (aSmoothPath[nCount - 1] - GetPathData(nIndex)->m_vPosition) > 0.00001)
        {
            CPathfindInformation* pPathfind = pLeader->GetPathfindInformation();
            float fDistance = pPathfind->m_fPersonalSpace;
            float fWidth = pPathfind->m_fHeight;
            CSWPartyFollowData* pPathPoint = GetPathData(nIndex);
            nLineResult = g_pAppManager->GetServerExoApp()->TestDirectLine(
                oidLeader, cAreaResRef, aSmoothPath[nCount - 1],
                pPathPoint->m_vPosition, fDistance, fWidth, 1, &cWalkHitInfo);
        }
        else
        {
            nLineResult = CSWSArea::DIRECT_LINE_CLEAR;
        }

        OBJECT_ID oidBlocker =
            g_pAppManager->GetClientExoApp()->ServerToClientObjectId(cWalkHitInfo.m_oidBlocker);
        if (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE)
        {
            if (m_pParty->IsPartyMember(oidBlocker))
            {
                nLineResult = CSWSArea::DIRECT_LINE_CLEAR;
            }
        }

        if (nLineResult == CSWSArea::DIRECT_LINE_CLEAR)
        {
            nLastIndex = nIndex;
            if (++nIndex >= 100)
            {
                nIndex = 0;
            }
            continue;
        }
        else if (equal(aSmoothPath[nCount - 1], GetPathData(nLastIndex)->m_vPosition))
        {
            aSmoothPath[nCount] = GetPathData(nIndex)->m_vPosition;
            nCount++;
            if (++nIndex >= 100)
            {
                nIndex = 0;
            }
        }
        else
        {
            aSmoothPath[nCount] = GetPathData(nLastIndex)->m_vPosition;
            nCount++;
        }

        if (nCount >= 200)
        {
            break;
        }
    }

    if (nCount < 200)
    {
        CPathfindInformation* pPathfind = pLeader->GetPathfindInformation();
        float fDistance = pPathfind->m_fPersonalSpace;
        float fWidth = pPathfind->m_fHeight;
        CSWPartyFollowData* pPathPoint = GetPathData(nIndex);
        if (g_pAppManager->GetServerExoApp()->TestDirectLine(
                oidLeader, cAreaResRef, aSmoothPath[nCount - 1],
                pPathPoint->m_vPosition, fDistance, fWidth, 1, NULL) ==
            CSWSArea::DIRECT_LINE_CLEAR)
        {
            aSmoothPath[nCount] = GetPathData(nIndex)->m_vPosition;
        }
        else
        {
            aSmoothPath[nCount] = GetPathData(nLastIndex)->m_vPosition;
            nCount++;
            aSmoothPath[nCount] = GetPathData(nIndex)->m_vPosition;
        }
        nCount++;
    }

    int nPoint = 0;
    Vector vLast = GetPathData(nStartIndex)->m_vPosition;
    m_nCurrentPathData = nStartIndex;
    while (nPoint < nCount)
    {
        Vector vDelta = aSmoothPath[nPoint] - vLast;
        Vector vNew;
        if (vDelta * vDelta > 1.0f)
        {
            Vector vDirection = normalize(vDelta);
            vNew = vDirection * 1.0f + vLast;
        }
        else
        {
            vNew = aSmoothPath[nPoint];
            nPoint++;
        }

        m_aPathData[m_nCurrentPathData].m_vPosition = vNew;
        m_aPathData[m_nCurrentPathData].m_fFacing = vDelta.IsZero() ?
            m_aPathData[m_nCurrentPathData].m_fFacing : Yaw(normalize(vNew - vLast));
        m_nCurrentPathData = (m_nCurrentPathData >= 99) ? 0 : ++m_nCurrentPathData;
        vLast = vNew;
    }

    OFF += 6;
    if (OFF > 40)
    {
        OFF = 0;
    }

    m_pParty->RecaulateFollowPoint();
}

// Dead code: not in the PC executable
int CSWPartyFollowDataArray::FindClosestPartyMemeber_Target()
{
    int nFirstPathIndex = -1;
    int nSecondPathIndex = -1;
    int nCurrentPathIndex;

    if (m_pParty->m_aPartyMemberData[1].m_oidCreature != OBJECT_INVALID)
    {
        nFirstPathIndex = m_pParty->m_aPartyMemberData[1].m_nFormationPathIndex;
    }

    if (m_pParty->m_aPartyMemberData[2].m_oidCreature != OBJECT_INVALID)
    {
        nSecondPathIndex = m_pParty->m_aPartyMemberData[2].m_nFormationPathIndex;
    }

    nCurrentPathIndex = m_nCurrentPathData;
    if (nCurrentPathIndex > nFirstPathIndex && nFirstPathIndex != -1)
    {
        nFirstPathIndex += 100;
    }

    if (nCurrentPathIndex > nSecondPathIndex && nSecondPathIndex != -1)
    {
        nSecondPathIndex += 100;
    }

    return (nFirstPathIndex <= nSecondPathIndex) + 1;
}

// Dead code: not in the PC executable
int CSWPartyFollowDataArray::FindFurthestPartyMemeber_Target()
{
    int nFirstPathIndex = -1;
    int nSecondPathIndex = -1;
    int nCurrentPathIndex;

    if (m_pParty->m_aPartyMemberData[1].m_oidCreature != OBJECT_INVALID)
    {
        nFirstPathIndex = m_pParty->m_aPartyMemberData[1].m_nFormationPathIndex;
    }

    if (m_pParty->m_aPartyMemberData[2].m_oidCreature != OBJECT_INVALID)
    {
        nSecondPathIndex = m_pParty->m_aPartyMemberData[2].m_nFormationPathIndex;
    }

    nCurrentPathIndex = m_nCurrentPathData;
    if (nCurrentPathIndex > nFirstPathIndex && nFirstPathIndex != -1)
    {
        nFirstPathIndex += 100;
    }

    if (nCurrentPathIndex > nSecondPathIndex && nSecondPathIndex != -1)
    {
        nSecondPathIndex += 100;
    }

    return (nFirstPathIndex >= nSecondPathIndex) + 1;
}
// PC 0x00636170  Xbox 0x0006E0A0
CSWParty::CSWParty()
{
    m_fFormationRange[0] = 1.5f;
    m_fFormationRange[1] = 1.5f;
    m_fFormationRange[2] = 1.5f;
    m_aRightFormation[0][0] = Vector(1.5f, -0.7f, 0.0f);
    m_aRightFormation[0][1] = Vector(-1.5f, 0.8f, 0.0f);
    m_aRightFormation[1][0] = Vector(0.0f, 0.0f, 0.0f);
    m_aRightFormation[1][1] = Vector(0.0f, 0.0f, 0.0f);
    m_aRightFormation[2][0] = Vector(-2.0f, 1.5f, 0.0f);
    m_aRightFormation[2][1] = Vector(2.0f, 4.5f, 0.0f);
    m_bFormationInverted = 0;
    m_nFormation = FORMATION_NEXT;
    SetFormation(0);
    m_fFormationAngle = 1.0f;
    m_bLeftFormationAvailable[0] = 0;
    m_bLeftFormationAvailable[1] = 0;
    m_bLeftFormationAvailable[2] = 0;
    for (int nMember = 0; nMember < 3; nMember++)
    {
        m_aPartyMemberData[nMember].m_oidCreature = OBJECT_INVALID;
    }
    m_vPartyPosition = Vector(0.0f, 0.0f, 0.0f);
    m_vLastLeaderPosition = Vector(0.0f, 0.0f, 0.0f);
    m_nCharacters = 0;
    m_nPartyState = 0;
    m_bPartyChanged = FALSE;
    m_nPartyFlags = 0;
    m_fRetreatTimer = 0.0f;
    m_aPartyMemberData[0].m_fFollowDistance = 0.0f;
    m_aPartyMemberData[1].m_fFollowDistance = 1.5f;
    m_bEnabled = TRUE;
    m_fUpdateInterval = 0.5f;
    m_cFollowPaths.m_pParty = this;
    m_aPartyMemberData[2].m_fFollowDistance = 3.0f;
}
// PC 0x006364C0  Xbox 0x0006E580
int CSWParty::AddCharacter(OBJECT_ID oidCreature)
{
    int nAddedIndex = -1;
    if (oidCreature == OBJECT_INVALID)
    {
        return -1;
    }

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CSWSCreature* pCreature = pServer != NULL ?
        pServer->GetCreatureByGameObjectID(pServer->ClientToServerObjectId(oidCreature)) : NULL;
    if (pCreature == NULL)
    {
        return -1;
    }

    for (int nMember = 0; nMember < MAX_MEMBERS; nMember++)
    {
        if (m_aPartyMemberData[nMember].m_oidCreature == oidCreature)
        {
            return nMember;
        }
        if (m_aPartyMemberData[nMember].m_oidCreature == OBJECT_INVALID)
        {
            m_aPartyMemberData[nMember].m_oidCreature = oidCreature;
            m_aPartyMemberData[nMember].m_nCharacterIndex =
                CSWPartyMemberData::FOLLOW_UNINITIALIZED;
            if (nMember == 0)
            {
                float fPrimaryRange;
                float fSecondaryRange;
                {
                    CExoString sColumn("PrimaryRange");
                    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                    EXOXBOXASSERT(p2DArrays->m_pRanges);
                    C2DA* pRanges = p2DArrays->m_pRanges;
                    pRanges->GetFLOATEntry(CSWRules::RANGE_PARTY_LEADER, sColumn, &fPrimaryRange);
                }
                {
                    CExoString sColumn("SecondaryRange");
                    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                    EXOXBOXASSERT(p2DArrays->m_pRanges);
                    C2DA* pRanges = p2DArrays->m_pRanges;
                    pRanges->GetFLOATEntry(CSWRules::RANGE_PARTY_LEADER, sColumn, &fSecondaryRange);
                }
                pClient->GetSWCMessage()->SendPlayerToServerGuiInventory_Status(1);
                pClient->GetSWCMessage()->SendPlayerToServerJournalMessage_QuestScreenOpen();
                pCreature->m_fPrimaryRange = fPrimaryRange;
                pCreature->m_fSecondaryRange = fSecondaryRange;
            }
            else
            {
                float fPrimaryRange;
                float fSecondaryRange;
                {
                    CExoString sColumn("PrimaryRange");
                    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                    EXOXBOXASSERT(p2DArrays->m_pRanges);
                    C2DA* pRanges = p2DArrays->m_pRanges;
                    pRanges->GetFLOATEntry(CSWRules::RANGE_PARTY_MEMBER, sColumn, &fPrimaryRange);
                }
                {
                    CExoString sColumn("SecondaryRange");
                    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                    EXOXBOXASSERT(p2DArrays->m_pRanges);
                    C2DA* pRanges = p2DArrays->m_pRanges;
                    pRanges->GetFLOATEntry(CSWRules::RANGE_PARTY_MEMBER, sColumn, &fSecondaryRange);
                }
                pCreature->m_fPrimaryRange = fPrimaryRange;
                pCreature->m_fSecondaryRange = fSecondaryRange;
                pCreature->AddAction(CSWSObject::ACTION_FOLLOW_LEADER,
                    CSWSObject::ACTION_GROUP_NEW,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL);
            }
            m_nCharacters++;
            nAddedIndex = nMember;
            break;
        }
    }

    if (oidCreature == pClient->GetPlayerCreatureId())
    {
        pServer->GetPartyTable()->TransferInventory(pCreature);
    }
    if (pClient->GetAreaNotReadyToDisplay())
    {
        if (pServer->GetPartyTable()->GetIsLeader(
                pServer->ClientToServerObjectId(oidCreature)))
        {
            pClient->SetFutureLeader(oidCreature);
        }
        else
        {
            OBJECT_ID oidFirstCreature = m_aPartyMemberData[0].m_oidCreature;
            if (!pServer->GetPartyTable()->GetIsLeader(
                    pServer->ClientToServerObjectId(oidFirstCreature)) &&
                pCreature->GetStats()->m_bIsPC)
            {
                SetLeader(nAddedIndex);
            }
        }
    }
    else
    {
        if (pServer->GetPartyTable()->GetIsLeader(
                pServer->ClientToServerObjectId(oidCreature)))
        {
            SetLeader(nAddedIndex);
        }
        else
        {
            OBJECT_ID oidFirstCreature = m_aPartyMemberData[0].m_oidCreature;
            if (!pServer->GetPartyTable()->GetIsLeader(
                    pServer->ClientToServerObjectId(oidFirstCreature)) &&
                pCreature->GetStats()->m_bIsPC)
            {
                SetLeader(nAddedIndex);
            }
        }
    }
    m_bPartyChanged = TRUE;
    return nAddedIndex;
}
// PC 0x00636840  Xbox 0x0006E970
BOOL CSWParty::TestAndResetPath()
{
    int nPathIndex = m_cFollowPaths.m_nCurrentPathData - 1;
    if (nPathIndex < 0)
    {
        nPathIndex += 100;
    }

    float fFacing = m_cFollowPaths.GetPathData(nPathIndex)->m_fFacing;
    Vector vForward(0.0f, 1.0f, 0.0f);
    Vector vPathFacing = Quaternion(Vector(0.0f, 0.0f, 1.0f),
                                    DegToRad(fFacing)) * vForward;
#ifdef _XBOX
    int nClosestMember = m_cFollowPaths.FindClosestPartyMemeber_Current();
    EXOXBOXASSERT(nClosestMember >= 0 && nClosestMember < 3);
    Vector vMemberFacing = m_aPartyMemberData[nClosestMember].m_vFacing;
#else
    Vector vMemberFacing = m_aPartyMemberData[
        m_cFollowPaths.FindClosestPartyMemeber_Current()].m_vFacing;
#endif

    if (vPathFacing * vMemberFacing < 0.0f)
    {
        RecaulateFollowPoint();
        for (int nMember = 1; nMember <= 2; nMember++)
        {
#ifdef _XBOX
            if (GetCharacter(nMember) != NULL)
            {
                if (GetMemberData(nMember)->m_nCharacterIndex != CSWPartyMemberData::FOLLOW_UNINITIALIZED &&
                    GetMemberData(nMember)->m_nCharacterIndex != CSWPartyMemberData::FOLLOW_FIND_PATH &&
                    GetMemberData(nMember)->m_nCharacterIndex != CSWPartyMemberData::FOLLOW_WAITING_FOR_PATH &&
                    GetMemberData(nMember)->m_nCharacterIndex != CSWPartyMemberData::FOLLOW_OFFSET_WAIT_DEST &&
                    GetMemberData(nMember)->m_nCharacterIndex != CSWPartyMemberData::FOLLOW_PATH_WAIT_DEST)
                {
                    int nFormationPathIndex = GetMemberData(nMember)->m_nFormationPathIndex;
                    GetMemberData(nMember)->m_nFollowPathIndex = nFormationPathIndex;
                    GetMemberData(nMember)->m_vFollowPosition = GetMemberData(nMember)->m_vFormationPosition;
                    GetMemberData(nMember)->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_OFFSET;
                }
            }
#else
            if (GetCharacter(nMember) != NULL)
            {
                CSWPartyMemberData* pMember = &m_aPartyMemberData[nMember];
                if (pMember->m_nCharacterIndex != CSWPartyMemberData::FOLLOW_UNINITIALIZED &&
                    pMember->m_nCharacterIndex != CSWPartyMemberData::FOLLOW_FIND_PATH &&
                    pMember->m_nCharacterIndex != CSWPartyMemberData::FOLLOW_WAITING_FOR_PATH &&
                    pMember->m_nCharacterIndex != CSWPartyMemberData::FOLLOW_OFFSET_WAIT_DEST &&
                    pMember->m_nCharacterIndex != CSWPartyMemberData::FOLLOW_PATH_WAIT_DEST)
                {
                    pMember->m_nFollowPathIndex = pMember->m_nFormationPathIndex;
                    pMember->m_vFollowPosition = pMember->m_vFormationPosition;
                    pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_OFFSET;
                }
            }
#endif
        }
        InvertFormation();
        return TRUE;
    }
    return FALSE;
}
// PC 0x006369D0  Xbox 0x0006EBB0
void CSWParty::FollowStateChanged()
{
    int nIndex;

    RecaulateFollowPoint();
    for (nIndex = 0; nIndex < 3; nIndex++)
    {
        EXOXBOXASSERT(nIndex >= 0 && nIndex < 3);
        switch (m_aPartyMemberData[nIndex].m_nCharacterIndex)
        {
            case 1:
                EXOXBOXASSERT(nIndex >= 0 && nIndex < 3);
                m_aPartyMemberData[nIndex].m_nCharacterIndex = 6;
                break;

            case 2:
                EXOXBOXASSERT(nIndex >= 0 && nIndex < 3);
                m_aPartyMemberData[nIndex].m_nCharacterIndex = 9;
                break;

            case 3:
                EXOXBOXASSERT(nIndex >= 0 && nIndex < 3);
                m_aPartyMemberData[nIndex].m_nCharacterIndex = 7;
                break;

            case 4:
                EXOXBOXASSERT(nIndex >= 0 && nIndex < 3);
                m_aPartyMemberData[nIndex].m_nCharacterIndex = 8;
                break;
        }
    }
}
// PC 0x00636A30  Xbox 0x0006EC60
void CSWPartyFollowDataArray::ProcessPoint(const Vector& vPosition, float fFacing,
                                           float fTime)
{

    int nLastIndex = m_nCurrentPathData - 1;
    if (nLastIndex < 0)
    {
        nLastIndex += 100;
    }

    static Vector m_vLastGoodProcessedPoint(0.0f, 0.0f, 0.0f);
    static float m_fLastGoodProcessedBearing;

    Vector vDelta = vPosition - GetPathData(nLastIndex)->m_vPosition;
    float fDistanceSquared = vDelta * vDelta;

    OBJECT_ID oidLeader = m_pParty->m_aPartyMemberData[0].m_oidCreature;
    OBJECT_ID oidServerLeader =
        g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidLeader);
    CSWSCreature* pLeader =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidServerLeader);
    CResRef cAreaResRef;

    if (m_nPathDataCount == 0)
    {
        m_vLastGoodProcessedPoint = vPosition;
    }

    if (pLeader == NULL)
    {
        return;
    }

    CWalkHitInfo cWalkHitInfo;
    int nLineResult;
    {
        CPathfindInformation* pPathfind = pLeader->GetPathfindInformation();
        float fDistance = pPathfind->m_fPersonalSpace;
        float fWidth = pPathfind->m_fHeight;
        CSWPartyFollowData* pLastPoint = GetPathData(nLastIndex);
        nLineResult = g_pAppManager->GetServerExoApp()->TestDirectLine(
            oidLeader, cAreaResRef, pLastPoint->m_vPosition, vPosition,
            fDistance, fWidth, 1, &cWalkHitInfo);
    }

    if (nLineResult == CSWSArea::DIRECT_LINE_CLEAR ||
        (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE &&
         cWalkHitInfo.m_oidBlocker != OBJECT_INVALID &&
         m_pParty->IsPartyMember(cWalkHitInfo.m_oidBlocker)))
    {
        m_vLastGoodProcessedPoint = vPosition;
        m_fLastGoodProcessedBearing = fFacing;
    }
    else
    {
        m_aPathData[m_nCurrentPathData].m_vPosition = m_vLastGoodProcessedPoint;
        m_nCurrentPathData = (m_nCurrentPathData >= 99) ? 0 : ++m_nCurrentPathData;
        m_vLastGoodProcessedPoint = vPosition;
        m_fLastGoodProcessedBearing = fFacing;
    }

    if (fDistanceSquared >= 0.25 || nLineResult != CSWSArea::DIRECT_LINE_CLEAR)
    {
        m_aPathData[m_nCurrentPathData].m_vPosition = vPosition;
        m_aPathData[m_nCurrentPathData].m_fFacing = fFacing;
        m_nCurrentPathData = (m_nCurrentPathData >= 99) ? 0 : ++m_nCurrentPathData;
        if (m_nPathDataCount < 100)
        {
            m_nPathDataCount++;
        }

        if (m_nPathDataCount >= 3)
        {
            int nIndex = m_nCurrentPathData - 1;
            if (nIndex < 0)
            {
                nIndex += 100;
            }
            float fCurrentFacing = m_aPathData[nIndex].m_fFacing;
            nIndex--;
            if (nIndex < 0)
            {
                nIndex += 100;
            }
            CSWPartyFollowData* pPreviousPoint = &m_aPathData[nIndex];
            float fPreviousFacing = pPreviousPoint->m_fFacing;
            Vector vPreviousPosition = pPreviousPoint->m_vPosition;

            for (int nMember = 1; nMember < 3; nMember++)
            {
                CSWParty* pParty = m_pParty;
                EXOXBOXASSERT(nMember >= 0 && nMember < 3);
                Vector vOffset = pParty->m_aPartyMemberData[nMember].m_vFormationOffset;
                Vector vPreviousOffset =
                    Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fPreviousFacing)) * vOffset;
                Vector vCurrentOffset =
                    Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fCurrentFacing)) * vOffset;
                Vector vMemberPosition = vPreviousPosition + vCurrentOffset;
                if (nMember == 1)
                {
                    pPreviousPoint->m_vFirstMemberPosition = vMemberPosition;
                }
                else
                {
                    pPreviousPoint->m_vSecondMemberPosition = vMemberPosition;
                }
            }

            if (g_bEnablePartySmoothing && m_pParty->m_nCharacters > 1)
            {
                if (PointOnLineDistanceFromLeader(FindFurthestPartyMemeber_Current(), TRUE) >= 49.0f ||
                    (m_pParty->m_nCharacters == 2 &&
                     m_pParty->m_aPartyMemberData[1].m_fSpeed >= 100.0f) ||
                    (m_pParty->m_nCharacters == 3 &&
                     m_pParty->m_aPartyMemberData[1].m_fSpeed >= 100.0f &&
                     m_pParty->m_aPartyMemberData[2].m_fSpeed >= 100.0f))
                {
                    SmoothFollowPath();
                }
            }

            OBJECT_ID oidMember = m_pParty->m_aPartyMemberData[1].m_oidCreature;
            if (oidMember != OBJECT_INVALID)
            {
                OBJECT_ID oidServerMember =
                    g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidMember);
                CSWSCreature* pMember =
                    g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidServerMember);
                if (pMember != NULL && !pMember->HasAction(CSWSObject::ACTION_FOLLOW_LEADER))
                {
                    CSWPartyMemberData* pMemberData = &m_pParty->m_aPartyMemberData[1];
                    pMemberData->m_nFollowPathIndex = pMemberData->m_nFormationPathIndex;
                    pMemberData->m_vFollowPosition = pMemberData->m_vFormationPosition;
                }
            }

            oidMember = m_pParty->m_aPartyMemberData[2].m_oidCreature;
            if (oidMember != OBJECT_INVALID)
            {
                OBJECT_ID oidServerMember =
                    g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidMember);
                CSWSCreature* pMember =
                    g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidServerMember);
                if (pMember != NULL && !pMember->HasAction(CSWSObject::ACTION_FOLLOW_LEADER))
                {
                    CSWPartyMemberData* pMemberData = &m_pParty->m_aPartyMemberData[2];
                    pMemberData->m_nFollowPathIndex = pMemberData->m_nFormationPathIndex;
                    pMemberData->m_vFollowPosition = pMemberData->m_vFormationPosition;
                }
            }
        }
    }
}
// PC 0x00637050  Xbox 0x0006F2B0
void CSWParty::Update(float fTime)
{
    Vector vLeaderFollowPosition = m_vLeaderFollowPosition;
    CSWCCreature* pLeader = GetCharacter(0);
    if (pLeader != NULL)
    {
        Quaternion qLeaderFacing(zaxis,
                                 Yaw(pLeader->m_vOrientation) * DEG_TO_RAD);
        Vector vDelta = m_vLastLeaderPosition - pLeader->m_vPosition;
        float fMovedSquared = vDelta * vDelta;
        Vector vFollowPosition = pLeader->m_vPosition -
            pLeader->m_vOrientation * (m_fFormationAngle * 0.5f);
        vDelta = m_vLeaderFollowPosition - vFollowPosition;
        if (vDelta * vDelta >= 100.0f)
        {
            m_vLeaderFollowPosition = vFollowPosition;
            vLeaderFollowPosition = vFollowPosition;
            m_qLeaderFacing = qLeaderFacing;
        }
        if (fMovedSquared >= 1.0f)
        {
            Vector vDirection = vFollowPosition - vLeaderFollowPosition;
            m_vLastLeaderPosition = pLeader->m_vPosition;
            m_vLastLeaderPosition = pLeader->m_vPosition;
            float fMoved = (float)sqrt(fMovedSquared);
            m_vLeaderFollowPosition = normalize(vDirection) * fMoved +
                                      vLeaderFollowPosition;
            m_qLeaderFacing = qLeaderFacing;
        }
    }

    int nFurthest = m_cFollowPaths.FindFurthestPartyMemeber_Current();
    if (GetCharacter(nFurthest) != NULL &&
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState == 0 &&
        m_cFollowPaths.PointOnLineDistanceFromLeader(nFurthest, TRUE) >= 49.0f &&
        !TestAndResetPath())
    {
        RecaulateFollowPoint();
    }

    m_fRetreatTimer += fTime;
    CExoString sRetreatScript("k_hen_retreat");
    float fPrimaryRange;
    {
        CExoString sColumn("PrimaryRange");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(p2DArrays->m_pRanges);
        C2DA* pRanges = p2DArrays->m_pRanges;
        pRanges->GetFLOATEntry(CTwoDimArrays::RANGES_PARTY_RETREAT_ROW,
                              sColumn, &fPrimaryRange);
    }
    fPrimaryRange *= fPrimaryRange;
    float fSecondaryRange;
    {
        CExoString sColumn("SecondaryRange");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(p2DArrays->m_pRanges);
        C2DA* pRanges = p2DArrays->m_pRanges;
        pRanges->GetFLOATEntry(CTwoDimArrays::RANGES_PARTY_RETREAT_ROW,
                              sColumn, &fSecondaryRange);
    }

    BOOL bRetreat = FALSE;
    for (int nMember = 1; nMember < m_nCharacters; nMember++)
    {
        OBJECT_ID oidClientCreature = m_aPartyMemberData[nMember].m_oidCreature;
        OBJECT_ID oidCreature =
            g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidClientCreature);
        CSWSCreature* pCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreature);
        if (pCreature == NULL || pCreature->m_pFollowInfo == NULL)
        {
            continue;
        }

        BOOL bInSafetyRange = pCreature->m_pFollowInfo->m_bInSafetyRange;
        CSWCCreature* pMember = GetCharacter(nMember);
        Vector vSeparation = pLeader->m_vPosition - pMember->m_vPosition;
        float fDistanceSquared = vSeparation * vSeparation;
        if (m_fRetreatTimer >= fSecondaryRange && fDistanceSquared >= fPrimaryRange)
        {
            bRetreat = TRUE;
            g_pVirtualMachine->RunScript(&sRetreatScript, oidCreature,
                                         oidCreature != OBJECT_INVALID);
        }

        BOOL bInRange = fDistanceSquared <= 25.0;
        if (!bInRange && bInSafetyRange)
        {
            CExoString sScript("k_hen_exit5m");
            g_pVirtualMachine->RunScript(&sScript, oidCreature,
                                         oidCreature != OBJECT_INVALID);
            CSWSCreaturePartyFollowInfo* pFollowInfo = pCreature->m_pFollowInfo;
            pFollowInfo->m_bInSafetyRange = FALSE;
        }
        else if (bInRange && !bInSafetyRange)
        {
            CExoString sScript("k_hen_enter5m");
            g_pVirtualMachine->RunScript(&sScript, oidCreature,
                                         oidCreature != OBJECT_INVALID);
            CSWSCreaturePartyFollowInfo* pFollowInfo = pCreature->m_pFollowInfo;
            pFollowInfo->m_bInSafetyRange = TRUE;
        }
    }

    if (bRetreat)
    {
        m_fRetreatTimer = 0.0f;
    }
}
// PC 0x00637630  Xbox 0x0006F920
void CSWParty::Reset(const Vector& vPosition, float fFacing, BOOL bFlag)
{
    m_cFollowPaths.Reset(vPosition, fFacing);
    if (bFlag)
    {
        Quaternion qFacing(zaxis, fFacing * DEG_TO_RAD);
        Vector vOffset(0.0f, 1.0f, 0.0f);
        vOffset = -(qFacing * vOffset);
        vOffset *= 1.5f;

        Vector vSafePosition(0.0f, 0.0f, 0.0f);
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        OBJECT_ID oidCreature = m_aPartyMemberData[0].m_oidCreature;
        CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(
            pServerExoApp->ClientToServerObjectId(oidCreature));
        if (pCreature != NULL)
        {
            CPathfindInformation* pPathfind = pCreature->GetPathfindInformation();
            OBJECT_ID oidArea = pCreature->m_oidArea;
            if (pServerExoApp->GetAreaByGameObjectID(oidArea)
                    ->ComputeSafeLocation(vOffset + vPosition, 2.0f,
                                          pPathfind, TRUE,
                                          &vSafePosition))
            {
                m_aPartyMemberData[1].m_vFormationPosition = vSafePosition;
                m_aPartyMemberData[1].m_nFormationPathIndex = 0;
                m_cFollowPaths.ProcessPoint(vSafePosition, fFacing, 0.5f);
            }

            vOffset += vOffset;
            pPathfind = pCreature->GetPathfindInformation();
            oidArea = pCreature->m_oidArea;
            if (pServerExoApp->GetAreaByGameObjectID(oidArea)
                    ->ComputeSafeLocation(vOffset + vPosition, 2.0f,
                                          pPathfind, TRUE,
                                          &vSafePosition))
            {
                m_aPartyMemberData[2].m_vFormationPosition = vSafePosition;
                m_aPartyMemberData[2].m_nFormationPathIndex = 0;
                m_cFollowPaths.ProcessPoint(vSafePosition, fFacing, 0.5f);
            }

        }
        m_cFollowPaths.ProcessPoint(vPosition, fFacing, 0.5f);
    }
}
// PC 0x00637890  Xbox 0x0006FBB0
void CSWParty::ResetAllFollowData(const Vector& vPosition, float fFacing, BOOL bFlag)
{
    Reset(vPosition, fFacing, bFlag);
    ResetFollowData(0, vPosition);
    ResetFollowData(1, vPosition);
    ResetFollowData(2, vPosition);

    for (int nCreature = 0; nCreature < MAX_MEMBERS; nCreature++)
    {
        EXOXBOXASSERT(nCreature >= 0 && nCreature < 3);
        OBJECT_ID oidCreature = m_aPartyMemberData[nCreature].m_oidCreature;
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(
            pServerExoApp->ClientToServerObjectId(oidCreature));
        if (pCreature != NULL)
        {
            pCreature->GetPathfindInformation()->m_bIgnoreCreatures = FALSE;
            pCreature->GetPathfindInformation()->m_oidIgnoreCreature = OBJECT_INVALID;
            if (!g_pAppManager->GetServerExoApp()->TestSafeLocation(
                    pCreature->GetId(), pCreature->m_vPosition))
            {
                Vector vSafePosition(0.0f, 0.0f, 0.0f);
                g_pAppManager->GetServerExoApp()->ComputeSafeLocation(
                    pCreature->m_vPosition, 5.0f, pCreature->GetId(), TRUE,
                    &vSafePosition);
                pCreature->SetPosition(vSafePosition, TRUE, TRUE, FALSE);
            }
        }
    }
}
