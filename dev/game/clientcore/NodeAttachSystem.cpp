#include "ccreature.h"
#include "cclientexoapp.h"
#include "m2da.h"
#include "rules.h"

static float s_fAttachScaling = 1.0f;

// PC 0x007C1550
NodeAttachSystem::NodeAttachSystem(CCCreature* a_pBaseCreature)
    : m_oidAttachTo(INVALID_OBJECT_ID)
    , m_oidAttachedCreature(INVALID_OBJECT_ID)
    , m_pBaseCreature(a_pBaseCreature)
    , m_pAttachInfo(NULL)
{
}

// PC 0x007C1570
NodeAttachSystem::AttachInfo* NodeAttachSystem::GetAttachInfo()
{
    if (m_pAttachInfo == NULL)
    {
        m_pAttachInfo = new AttachInfo();
    }
    return m_pAttachInfo;
}

// PC 0x007C15C0
void NodeAttachSystem::SetAttachScaling(float a_fScaling)
{
    AttachInfo* pAttachInfo = GetAttachInfo();
    float fDifference = s_fAttachScaling - 1.0;
    if (fabs(fDifference) < VECTOR_EPSILON)
    {
        pAttachInfo->m_fAttachScaling = a_fScaling;
    }
    else
    {
        pAttachInfo->m_fAttachScaling = s_fAttachScaling;
    }
}

// PC 0x007C1600
void NodeAttachSystem::UpdateAttachScaling(int a_n2DA, int a_nRowId, unsigned int a_oidAttachTo)
{
    CCCreature* pAttachTo = g_pAppManager->GetCreatureById(a_oidAttachTo);
    if (pAttachTo != NULL)
    {
        CAppearance* pAppearance = pAttachTo->m_pAppearance;
        C2DASource* p2DA = g_pRules->m_p2DArrays->Get2DA(a_n2DA);
        if (p2DA != NULL && pAppearance != NULL && pAppearance->m_nAppearanceType == APR_TYPE_DWARF)
        {
            float fDwarfOffset = 1.0f;
            if (p2DA->GetFloat(a_nRowId, TWODA_COLUMN_DWARF_OFFSET, fDwarfOffset) && fDwarfOffset > VECTOR_EPSILON)
            {
                SetAttachScaling(fDwarfOffset);
            }
        }
    }
}

// PC 0x007C1690
void NodeAttachSystem::SetAttachSpeed(float a_fSpeed)
{
    if (fabs(a_fSpeed) > VECTOR_EPSILON)
    {
        AttachInfo* pAttachInfo = GetAttachInfo();
        if (pAttachInfo->m_pAttachedTo != NULL && pAttachInfo->m_pAttachNode != NULL && pAttachInfo->m_pRootNode != NULL)
        {
            if (a_fSpeed > NODE_ATTACH_INSTANT_SPEED)
            {
                pAttachInfo->m_bInstantAttach = true;
            }
            else if (a_fSpeed < 0.0f)
            {
                pAttachInfo->m_bInstantAttach = false;
                CCCreature* pBaseCreature = m_pBaseCreature;
                pBaseCreature->GetAnimBase()->m_MotionController.ResetPosition(pBaseCreature->m_vPosition, pBaseCreature->m_vOrientation);
            }
            pAttachInfo->m_fAttachSpeed = a_fSpeed;
        }
        else
        {
            pAttachInfo->m_fAttachSpeed = 0.0f;
        }
    }
    else if (m_pAttachInfo != NULL && fabs(m_pAttachInfo->m_fAttachSpeed) > 0.0f)
    {
        if (m_pAttachInfo->m_pAttachedTo != NULL)
        {
            m_pAttachInfo->m_pAttachedTo->m_NodeAttachSystem.m_oidAttachedCreature = INVALID_OBJECT_ID;
            m_pAttachInfo->m_pAttachedTo = NULL;
        }
        m_pAttachInfo->m_pAttachNode = NULL;
        m_pAttachInfo->m_pRootNode = NULL;
        m_pAttachInfo->m_bInstantAttach = false;
        m_pAttachInfo->m_fAttachSpeed = 0.0f;
        m_pBaseCreature->GetAnimBase()->ClearMotionTargets();
    }
}

// PC 0x007C1A30
void NodeAttachSystem::Detach()
{
    if (m_pAttachInfo != NULL && m_pAttachInfo->m_fAttachSpeed > VECTOR_EPSILON)
    {
        SetAttachSpeed(NODE_ATTACH_DETACH_SPEED);
    }
}

// PC 0x007C1A60
void NodeAttachSystem::RefreshAttachNodes()
{
    if (m_oidAttachedCreature != INVALID_OBJECT_ID)
    {
        CCCreature* pAttachedCreature = g_pAppManager->GetCreatureById(m_oidAttachedCreature);
        if (pAttachedCreature != NULL)
        {
            AttachInfo* pAttachInfo = pAttachedCreature->m_NodeAttachSystem.m_pAttachInfo;
            if (pAttachInfo != NULL && pAttachInfo->m_pAttachedTo == m_pBaseCreature)
            {
                pAttachedCreature->m_NodeAttachSystem.FindAttachNodes();
            }
        }
    }
    FindAttachNodes();
}

// PC 0x007C1AA0
BOOL NodeAttachSystem::IsDetached()
{
    bool bDetached = true;
    if (m_pAttachInfo != NULL)
    {
        bDetached = m_pAttachInfo->m_fAttachSpeed <= VECTOR_EPSILON;
    }
    bool bAttachedCreatureDetached = true;
    CCCreature* pAttachedCreature = g_pAppManager->GetCreatureById(m_oidAttachedCreature);
    if (pAttachedCreature != NULL)
    {
        AttachInfo* pAttachInfo = pAttachedCreature->m_NodeAttachSystem.m_pAttachInfo;
        if (pAttachInfo != NULL && pAttachInfo->m_pAttachedTo == m_pBaseCreature)
        {
            bAttachedCreatureDetached = pAttachInfo->m_fAttachSpeed <= VECTOR_EPSILON;
        }
    }
    return bDetached && bAttachedCreatureDetached;
}

// PC 0x007C1B20
void NodeAttachSystem::AttachToTarget(bool a_bUseNodeRotation)
{
    AttachInfo* pAttachInfo = GetAttachInfo();
    CCCreature* pAttachTo = g_pAppManager->GetCreatureById(m_oidAttachTo);
    pAttachInfo->m_pAttachedTo = pAttachTo;
    pAttachInfo->m_pAttachNode = NULL;
    pAttachInfo->m_bInstantAttach = false;
    if (pAttachTo != NULL)
    {
        pAttachInfo->m_bUseNodeRotation = a_bUseNodeRotation;
        pAttachTo->m_NodeAttachSystem.m_oidAttachedCreature = m_pBaseCreature->GetId();
        FindAttachNodes();
    }
}

// PC 0x007C1EA0
void NodeAttachSystem::DetachAttachedCreature()
{
    if (m_oidAttachedCreature != INVALID_OBJECT_ID)
    {
        CCCreature* pAttachedCreature = g_pAppManager->GetCreatureById(m_oidAttachedCreature);
        if (pAttachedCreature != NULL)
        {
            AttachInfo* pAttachInfo = pAttachedCreature->m_NodeAttachSystem.m_pAttachInfo;
            if (pAttachInfo != NULL && pAttachInfo->m_pAttachedTo == m_pBaseCreature)
            {
                pAttachedCreature->m_NodeAttachSystem.SetAttachSpeed(0.0f);
            }
        }
    }
}

// PC 0x007C1EE0
NodeAttachSystem::~NodeAttachSystem()
{
    DetachAttachedCreature();
    if (m_pAttachInfo != NULL)
    {
        delete m_pAttachInfo;
        m_pAttachInfo = NULL;
    }
}
