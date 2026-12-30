#include "carea.h"
#include "IAreaLayout.h"
#include "ccreature.h"
#include "cclientexoapp.h"
#include "gameobjectarray.h"
#include "ceffect.h"
#include "cvisualeffectsmanager.h"
#include "../Shared/Messages/MessageHandler.h"

// PC 0x0067A270
void KDCreatureTree::LinkNodes(KDCreatureNode** a_apNodes, unsigned int a_nCount, int a_bByX)
{
    unsigned int i = 0;
    unsigned int nLast = a_nCount - 1;
    if (!a_bByX)
    {
        for (; i < nLast; ++i)
        {
            a_apNodes[i]->m_pNextByY = a_apNodes[i + 1];
        }
    }
    else
    {
        for (; i < nLast; ++i)
        {
            a_apNodes[i]->m_pNextByX = a_apNodes[i + 1];
        }
    }
}

// PC 0x0067A2D0
void KDCreatureBranch::GetSplit(int& a_nAxis, float& a_fSplit) const
{
    a_nAxis = m_nAxis;
    a_fSplit = m_fSplit;
}

// PC 0x0067A350
KDCreatureEntry KDCreatureNode::GetEntry() const
{
    return m_Entry;
}

// PC 0x0067A370
bool CCArea::HandleMessage(const OnMinimapScaleChangedMessage& a_Message)
{
    m_fMinimapScale = a_Message.m_fScale;
    return true;
}

// PC 0x0067A4C0
CResARE::CResARE(const CResRef& cResRef)
    : CResGFF(RESTYPE_ARE, L"ARE ", cResRef)
{
    strncpy(m_szFileType, "ARE ", 4);
}

// PC 0x0067A570
Messages::MessageType* OnMinimapScaleChangedMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x0067A5A0
void OnMinimapScaleChangedMessage::RegisterType() const
{
    GetStaticType();
}

// PC 0x0067A5E0
Messages::MessageType* CCArea::GetStaticType()
{
    static Messages::MessageType s_Type(SmartData::SmartObject::GetStaticType());
    return &s_Type;
}

// PC 0x0067AB40
int CCArea::ApplyVisualEffect(CGameEffect* pEffect)
{
    VisualEffectParameters Parameters;
    int nTarget;
    GetVisualEffectParameters(pEffect, Parameters, nTarget);
    int nEffectId = pEffect->m_nVisualEffectId;
    return HandleNewVisualEffect(&Parameters, nEffectId, nTarget, &pEffect->GetVector(0), &pEffect->GetVector(1));
}

// PC 0x0067AE60
void CCArea::DestroyAreaObject(unsigned int nId)
{
    CCObject* pObject = g_pAppManager->GetObjectById(nId);
    if (pObject != 0)
    {
        delete pObject;
    }
}

// PC 0x0067AE90
CCObject* CCArea::GetAreaObject(unsigned int nId)
{
    CGameObject* pGameObject;
    g_pAppManager->m_pObjectArray->GetGameObject(nId, &pGameObject);
    if (pGameObject != 0)
    {
        return pGameObject->AsObject();
    }
    return 0;
}

// PC 0x0067AED0
void CCArea::GetDebugString(ECBase::ECString& sDebug)
{
    CGameObject::GetDebugString(sDebug);
    sDebug = sDebug + L" ResRef:" + ECBase::ECString(GetResRef().GetResRefStr());
}

// PC 0x0067B3A0
CCRoom* CCArea::GetRoomAt(const Math::Vector3f& vPosition)
{
    IAreaLayout* pLayout = m_pAreaLayout;
    if (pLayout != 0)
    {
        return pLayout->GetRoomAtPosition(m_pAreaLighting, vPosition);
    }
    return 0;
}

// PC 0x0067B3D0
int CCArea::GetRoomIdAt(const Math::Vector3f& vPosition)
{
    CCRoom* pRoom = GetRoomAt(vPosition);
    if (pRoom != 0)
    {
        return pRoom->m_nRoomId;
    }
    return -1;
}

// PC 0x0067B3F0
CCRoom* CCArea::GetRoom(int a_nIndex)
{
    IAreaLayout* pLayout = m_pAreaLayout;
    if (a_nIndex >= 0 && pLayout != 0 && a_nIndex < pLayout->GetRoomCount())
    {
        return pLayout->GetRoom(a_nIndex);
    }
    return 0;
}

// PC 0x0067B430
CCRoom* CCArea::GetRoomWithID(int a_nRoomId)
{
    IAreaLayout* pLayout = m_pAreaLayout;
    if (pLayout != 0)
    {
        if (pLayout->GetCurrentRoom() != 0 && pLayout->GetCurrentRoom()->m_nRoomId == a_nRoomId)
        {
            return pLayout->GetCurrentRoom();
        }
        for (int i = 0; i < pLayout->GetRoomCount(); ++i)
        {
            CCRoom* pRoom = pLayout->GetRoom(i);
            if (pRoom != 0 && pRoom->m_nRoomId == a_nRoomId)
            {
                return pRoom;
            }
        }
    }
    return 0;
}

// PC 0x0067B4B0
int CCArea::GetRoomCount()
{
    IAreaLayout* pLayout = m_pAreaLayout;
    if (pLayout != 0)
    {
        return pLayout->GetRoomCount();
    }
    return 0;
}

// PC 0x0067B4D0
bool CCArea::IsChunked() const
{
    if (m_pAreaLayout != NULL)
    {
        return m_pAreaLayout->m_nLayoutType == AREA_LAYOUT_CHUNKED ? true : false;
    }
    return false;
}

// PC 0x0067B4F0
void CCArea::RemoveCreature(IKDNode* a_pNode, CCCreature* a_pCreature)
{
    IKDNode* pNode = a_pNode;
    while (pNode->IsBranch())
    {
        KDCreatureBranch* pBranch = (KDCreatureBranch*)pNode;
        int nAxis;
        float fSplit;
        pBranch->GetSplit(nAxis, fSplit);
        if (fSplit < (nAxis == 0 ? a_pCreature->m_vPosition.x : a_pCreature->m_vPosition.y))
        {
            pNode = pBranch->m_pRight;
        }
        else
        {
            pNode = pBranch->m_pLeft;
        }
    }
    KDCreatureNode* pLeaf = (KDCreatureNode*)pNode;
    if (pLeaf->GetEntry().m_pCreature == a_pCreature)
    {
        pLeaf->m_Entry.m_pCreature = 0;
    }
}

// PC 0x0067B580
void KDCreatureTree::PartitionList(KDCreatureList& a_List, int a_bByY, float a_fSplit, unsigned int a_nMaxLow, KDCreatureList& a_Low, KDCreatureList& a_High)
{
    a_High.m_pTail = 0;
    a_High.m_pHead = 0;
    a_Low.m_pTail = 0;
    a_Low.m_pHead = 0;
    a_High.m_nCount = 0;
    a_Low.m_nCount = 0;
    KDCreatureNode* pNode = a_List.m_pHead;
    if (a_bByY)
    {
        for (; pNode != 0; pNode = pNode->m_pNextByX)
        {
            if (a_Low.m_nCount >= a_nMaxLow)
            {
                break;
            }
            if (pNode->m_Entry.m_pCreature->m_vPosition.y > a_fSplit)
            {
                if (a_High.m_pHead != 0)
                {
                    a_High.m_pTail->m_pNextByX = pNode;
                }
                else
                {
                    a_High.m_pHead = pNode;
                }
                ++a_High.m_nCount;
                a_High.m_pTail = pNode;
            }
            else
            {
                if (a_Low.m_pHead != 0)
                {
                    a_Low.m_pTail->m_pNextByX = pNode;
                }
                else
                {
                    a_Low.m_pHead = pNode;
                }
                ++a_Low.m_nCount;
                a_Low.m_pTail = pNode;
            }
        }
        if (a_Low.m_nCount + a_High.m_nCount < a_List.m_nCount && pNode != 0)
        {
            if (a_High.m_pHead != 0)
            {
                a_High.m_pTail->m_pNextByX = pNode;
            }
            else
            {
                a_High.m_pHead = pNode;
            }
            a_High.m_pTail = a_List.m_pTail;
            a_High.m_nCount = a_List.m_nCount - a_Low.m_nCount;
        }
        a_Low.m_pTail->m_pNextByX = 0;
        a_High.m_pTail->m_pNextByX = 0;
    }
    else
    {
        for (; pNode != 0; pNode = pNode->m_pNextByY)
        {
            if (a_Low.m_nCount >= a_nMaxLow)
            {
                break;
            }
            if (pNode->m_Entry.m_pCreature->m_vPosition.x > a_fSplit)
            {
                if (a_High.m_pHead != 0)
                {
                    a_High.m_pTail->m_pNextByY = pNode;
                }
                else
                {
                    a_High.m_pHead = pNode;
                }
                ++a_High.m_nCount;
                a_High.m_pTail = pNode;
            }
            else
            {
                if (a_Low.m_pHead != 0)
                {
                    a_Low.m_pTail->m_pNextByY = pNode;
                }
                else
                {
                    a_Low.m_pHead = pNode;
                }
                ++a_Low.m_nCount;
                a_Low.m_pTail = pNode;
            }
        }
        if (a_Low.m_nCount + a_High.m_nCount < a_List.m_nCount && pNode != 0)
        {
            if (a_High.m_pHead != 0)
            {
                a_High.m_pTail->m_pNextByY = pNode;
            }
            else
            {
                a_High.m_pHead = pNode;
            }
            a_High.m_pTail = a_List.m_pTail;
            a_High.m_nCount = a_List.m_nCount - a_Low.m_nCount;
        }
        a_Low.m_pTail->m_pNextByY = 0;
        a_High.m_pTail->m_pNextByY = 0;
    }
}

// PC 0x0067B6F0
void KDCreatureTree::SplitList(KDCreatureList& a_List, int a_bByY, KDCreatureList& a_Low, KDCreatureList& a_High)
{
    a_High.m_nCount = 0;
    a_Low.m_nCount = 0;
    if (a_List.m_nCount > 1)
    {
        KDCreatureNode* pHead = a_List.m_pHead;
        KDCreatureNode* pTail = a_List.m_pTail;
        CCCreature* pLast = pTail->m_Entry.m_pCreature;
        KDCreatureNode* pNode;
        if (a_bByY)
        {
            float fMiddle = (pLast->m_vPosition.y - pHead->m_Entry.m_pCreature->m_vPosition.y) * 0.5f + pHead->m_Entry.m_pCreature->m_vPosition.y;
            a_Low.m_pTail = pHead;
            a_Low.m_pHead = pHead;
            a_High.m_pTail = pTail;
            a_High.m_pHead = pTail;
            a_High.m_nCount = 1;
            a_Low.m_nCount = 1;
            for (pNode = pHead->m_pNextByY; pNode != 0; pNode = pNode->m_pNextByY)
            {
                if (pNode->m_Entry.m_pCreature->m_vPosition.y >= fMiddle)
                {
                    break;
                }
                ++a_Low.m_nCount;
                a_Low.m_pTail = pNode;
            }
            a_High.m_pHead = pNode;
            a_High.m_nCount = a_List.m_nCount - a_Low.m_nCount;
            a_Low.m_pTail->m_pNextByY = 0;
        }
        else
        {
            float fMiddle = (pLast->m_vPosition.x - a_List.m_pHead->m_Entry.m_pCreature->m_vPosition.x) * 0.5f + a_List.m_pHead->m_Entry.m_pCreature->m_vPosition.x;
            a_Low.m_pTail = pHead;
            a_Low.m_pHead = pHead;
            a_High.m_pTail = pTail;
            a_High.m_pHead = pTail;
            a_High.m_nCount = 1;
            a_Low.m_nCount = 1;
            for (pNode = pHead->m_pNextByX; pNode != 0; pNode = pNode->m_pNextByX)
            {
                if (pNode->m_Entry.m_pCreature->m_vPosition.x >= fMiddle)
                {
                    break;
                }
                ++a_Low.m_nCount;
                a_Low.m_pTail = pNode;
            }
            a_High.m_pHead = pNode;
            a_High.m_nCount = a_List.m_nCount - a_Low.m_nCount;
            a_Low.m_pTail->m_pNextByX = 0;
        }
    }
}

// PC 0x0067B810
KDCreatureNode::KDCreatureNode()
{
    m_Entry.m_nFlags = 0;
    m_Entry.m_pCreature = 0;
    m_pNextByX = 0;
    m_pNextByY = 0;
}

// PC 0x0067B860
bool CCArea::IsCurrentAreaRoomBased()
{
    CCArea* pArea = g_pAppManager->GetCurrentArea();
    if (pArea != 0)
    {
        IAreaLayout* pLayout = pArea->m_pAreaLayout;
        if (pLayout != 0)
        {
            return pLayout->m_nLayoutType == AREA_LAYOUT_ROOMS;
        }
    }
    return false;
}

// PC 0x0067B920
Messages::Message* OnMinimapScaleChangedMessage::Clone() const
{
    return new OnMinimapScaleChangedMessage(*this);
}

// PC 0x0067B990
const ECBase::ECString& OnMinimapScaleChangedMessage::GetName() const
{
    static ECBase::ECString s_sName(L"OnMinimapScaleChangedMessage");
    return s_sName;
}


// PC 0x0067BFB0
void CCArea::RunEventScript(CScriptEvent* pEvent, ECBase::ECString* psScript)
{
    CScriptEvent* pPrevious = m_pCurrentEvent;
    m_pCurrentEvent = pEvent;
    g_pVirtualMachine->RunScript(psScript, m_idSelf.GetValue(), TRUE, pEvent->m_nEventType);
    CScriptEvent::OnEventProcessed(pEvent);
    delete pEvent;
    m_pCurrentEvent = pPrevious;
}

// PC 0x0067C070
int CCArea::HandleNewVisualEffect(void* pVisualEffect, int nEffectId, int nTarget, const Math::Vector3f* pSource, const Math::Vector3f* pTarget)
{
    if (g_pAppManager->GetModule() == 0)
    {
        return -1;
    }
    ((CCEffectVisual*)pVisualEffect)->m_nOwner = m_idSelf.GetValue();
    return CCVisualEffectsManager::GetInstance()->HandleNewVFX(pVisualEffect, nEffectId, nTarget, pSource, pTarget, 0);
}

// PC 0x0067C0D0
void CCArea::ApplyObjectAppearances()
{
    for (unsigned int i = 0; i < m_aGameObjects.GetSize(); ++i)
    {
        g_pAppManager->GetObjectById(m_aGameObjects[i])->ApplyAppearance();
    }
}

// PC 0x0067CBA0
void CCArea::DestroyOwnedObjects()
{
    while (m_aOwnedObjects.GetSize() != 0)
    {
        DestroyAreaObject(m_aOwnedObjects[0]);
    }
}

// PC 0x0067CC00
int CCArea::GetFirstObjectInArea(unsigned int& nId)
{
    m_nPosGameObjects = 0;
    if (m_aGameObjects.GetSize() == 0)
    {
        return 0;
    }
    nId = m_aGameObjects[0];
    return 1;
}

// PC 0x0067CC80
int CCArea::GetNextObjectInArea(unsigned int& nId)
{
    m_nPosGameObjects++;
    if (m_nPosGameObjects < (int)m_aGameObjects.GetSize())
    {
        nId = m_aGameObjects[m_nPosGameObjects];
        return 1;
    }
    return 0;
}

// PC 0x0067CD00
int CCArea::GetFirstObjectIndiceByX(int* pnIndex, float fX)
{
    int nLast = m_aGameObjects.GetSize() - 1;
    int nHigh = nLast;
    int nLow = 0;
    while (1)
    {
        if (nLow >= nHigh)
        {
            if (nLow != nLast)
            {
                break;
            }
        }
        int nMid = (nLow + nHigh) >> 1;
        CCObject* pObject = GetAreaObject(m_aGameObjects[nMid]);
        if (pObject == 0)
        {
            return 0;
        }
        if (pObject->m_vPosition.x >= fX)
        {
            if (nMid == nHigh)
            {
                *pnIndex = nMid;
                return 1;
            }
            nHigh = nMid;
        }
        else
        {
            nLow = nMid + 1;
        }
    }
    if (nLow == nHigh)
    {
        *pnIndex = nLow;
        return 1;
    }
    return 0;
}

// PC 0x0067D0F0
void CCArea::RemoveCreatureFromTree(CCCreature* a_pCreature)
{
    if (m_pCreatureTree != 0)
    {
        RemoveCreature(m_pCreatureTree, a_pCreature);
    }
}

// PC 0x0067D6D0
void CCArea::RunScript(CScriptEvent* pEvent)
{
    RunEventScript(pEvent, &m_sScript);
}

// PC 0x0067E3B0
KDCreatureBranch::KDCreatureBranch()
    : m_pLeft(0)
    , m_pRight(0)
    , m_fSplit(0.0f)
    , m_nAxis(0)
{
    m_aMax[0] = 0;
    m_aMax[1] = 0;
    m_aMax[2] = 0;
    m_aMax[3] = 0;
    m_aMin[0] = 0;
    m_aMin[1] = 0;
    m_aMin[2] = 0;
    m_aMin[3] = 0;
}

// PC 0x0067F660
int CCArea::UpdatePositionInObjectsArray(CGameObject* pObject)
{
    int nIndex = m_aGameObjects.Find(pObject->GetId());
    int nObjects = m_aGameObjects.GetSize();
    if (nIndex >= 0 && nIndex < nObjects)
    {
        CCObject* pAreaObject = pObject->AsObject();
        float fX = pObject->AsObject()->m_vPosition.x;
        CCObject* pNeighbour;
        if (nIndex + 1 != nObjects &&
            ((pNeighbour = GetAreaObject(m_aGameObjects[nIndex + 1])) == 0 || !(pNeighbour->m_vPosition.x >= fX)))
        {
            while (nIndex + 1 != nObjects &&
                   (pNeighbour = GetAreaObject(m_aGameObjects[nIndex + 1])) != 0 &&
                   pNeighbour->m_vPosition.x < fX)
            {
                unsigned int nSwap = m_aGameObjects[nIndex + 1];
                m_aGameObjects[nIndex + 1] = m_aGameObjects[nIndex];
                m_aGameObjects[nIndex] = nSwap;
                nIndex++;
            }
        }
        else if (nIndex != 0 &&
                 ((pNeighbour = GetAreaObject(m_aGameObjects[nIndex - 1])) == 0 || !(pNeighbour->m_vPosition.x <= fX)))
        {
            while (nIndex != 0 &&
                   (pNeighbour = GetAreaObject(m_aGameObjects[nIndex - 1])) != 0 &&
                   pNeighbour->m_vPosition.x > fX)
            {
                unsigned int nSwap = m_aGameObjects[nIndex - 1];
                m_aGameObjects[nIndex - 1] = m_aGameObjects[nIndex];
                m_aGameObjects[nIndex] = nSwap;
                nIndex--;
            }
        }
    }
    return 1;
}

// PC 0x0067F9E0
void CCArea::RegisterMessageHandlers()
{
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCArea, OnMinimapScaleChangedMessage, &CCArea::HandleMessage>();
}

// PC 0x0067FB20
void CCArea::DeleteAreaObject(unsigned int nId)
{
    CGameObject* pObject = g_pAppManager->GetGameObjectById(nId);
    if (pObject != 0)
    {
        delete pObject;
    }
    if (m_aAreaObjects.Contains(nId))
    {
        m_aAreaObjects.Remove(nId);
    }
}

// PC 0x0067FB70
void CCArea::RemoveOwnedObject(unsigned int nId)
{
    m_aOwnedObjects.Remove(nId);
}

// PC 0x0067FB90
void CCArea::DeleteAreaObjects()
{
    while (m_aAreaObjects.GetSize() != 0)
    {
        DeleteAreaObject(m_aAreaObjects[0]);
    }
}

// PC 0x0067FBF0
void CCArea::RemoveAreaObject(unsigned int nId)
{
    m_aAreaObjects.Remove(nId);
}

// PC 0x0067FC10
void CCArea::RemoveObjectFromArea(unsigned int nId)
{
    if (m_aGameObjects.Contains(nId))
    {
        m_aGameObjects.Remove(nId);
    }
    if (m_aAreaObjects.Contains(nId))
    {
        RemoveAreaObject(nId);
    }
    if (m_aOwnedObjects.Contains(nId))
    {
        RemoveOwnedObject(nId);
    }
}

// PC 0x006823F0
void CCArea::AddOwnedObject(unsigned int nId)
{
    if (m_aOwnedObjects.Find(nId) == -1)
    {
        m_aOwnedObjects.Add(nId);
    }
}

// PC 0x00682420
void CCArea::AddAreaObject(unsigned int nId)
{
    if (m_aAreaObjects.Find(nId) == -1)
    {
        m_aAreaObjects.Add(nId);
    }
}

// PC 0x00682450
void CCArea::AddObjectToArea(unsigned int nId)
{
    CCObject* pObject = GetAreaObject(nId);
    if (pObject != 0)
    {
        switch (pObject->m_nObjectType)
        {
        case C_OBJECT_TYPE_CREATURE:
        case C_OBJECT_TYPE_ITEM:
        case C_OBJECT_TYPE_PROJECTILE:
            AddAreaObject(nId);
            break;
        case C_OBJECT_TYPE_STORE:
        case C_OBJECT_TYPE_TRIGGER:
        case C_OBJECT_TYPE_PLACEABLE:
        case C_OBJECT_TYPE_AREA_OF_EFFECT:
        case C_OBJECT_TYPE_WAYPOINT:
        case C_OBJECT_TYPE_SOUND:
            AddOwnedObject(nId);
            break;
        default:
            break;
        }
        float fX = pObject->m_vPosition.x;
        int nIndex;
        if (GetFirstObjectIndiceByX(&nIndex, fX))
        {
            m_aGameObjects.InsertAt(nId, nIndex);
        }
        else
        {
            m_aGameObjects.Add(nId);
        }
    }
}

// PC 0x006863C0
CCArea::TeamMap* CCArea::GetTeams(int nObjectType)
{
    TeamMap* pTeams = m_Teams[nObjectType];
    if (pTeams == NULL)
    {
        pTeams = new TeamMap();
        m_Teams.Add(nObjectType, pTeams);
    }
    return pTeams;
}

// PC 0x00687980
void CCArea::AddObject(CCObject* pObject, int nTeamId)
{
    if (nTeamId != -1)
    {
        TeamMap* pTeams = GetTeams(pObject->m_nObjectType);
        ECBase::ECDynArray<unsigned int>* pTeam = (*pTeams)[nTeamId];
        if (pTeam == NULL)
        {
            pTeam = new ECBase::ECDynArray<unsigned int>(0);
            pTeams->Add(nTeamId, pTeam);
        }
        pTeam->Add(pObject->m_idSelf.GetValue());
    }
}

// PC 0x00687A50
void CCArea::RemoveObject(CCObject* pObject, int nTeamId)
{
    if (nTeamId != -1)
    {
        TeamMap* pTeams = GetTeams(pObject->m_nObjectType);
        ECBase::ECDynArray<unsigned int>* pTeam = (*pTeams)[nTeamId];
        if (pTeam != NULL)
        {
            pTeam->Remove(pObject->m_idSelf.GetValue());
            if (pTeam->IsEmpty())
            {
                pTeams->Delete(nTeamId);
            }
        }
    }
}
