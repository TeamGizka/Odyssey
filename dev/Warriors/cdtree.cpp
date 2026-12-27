///////////////////////////////////////////////////////////////////////////////
//  cdtree.cpp
//
//  The collision parts of a model and the attacks between two of them.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <string.h>
#include "cdtree.h"
#include "canimbase.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/partcollision.h"

// The upper bits of an attack mask name the trees held by this one, two each
#define CDTREE_CHILD_MASK       0xF0000000
#define CDTREE_CHILD_SHIFT      30
#define CDTREE_CHILD_BITS       2
#define CDTREE_ALL_PARTS        0xFFFFFFFF
#define CDTREE_NAME_LENGTH      64

// PC 0x004540B0
CCdTree::CCdTree()
{
    m_ppParts = NULL;
    m_ppNames = NULL;
    m_nParts = 0;
    m_pnWeaponReferences = NULL;
    m_pWeaponModels = NULL;
    m_pWeaponTrees = NULL;
    m_bOwnPart = false;
}

// PC 0x00453C60
CCdTree::~CCdTree()
{
    FreeWeapons();
    if (m_ppNames == NULL)
    {
        if (m_ppParts && m_ppParts[0] && m_bOwnPart)
            delete m_ppParts[0];
        delete[] m_ppParts;
        m_ppParts = NULL;
        m_nParts = 0;
    }
}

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
//
//
//
//
// PC 0x004540E0
int CCdTree::Build(CAnimBase* pAnimBase)
{
    BOOL bSuccess = TRUE;
    Gob* pModel = pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
    if (pModel)
    {
        for (int i = 0; i < m_nParts; i++)
        {
            m_ppParts[i] = FindCollider(pModel, m_ppNames[i]);
            if (m_ppParts[i] == NULL)
            {
                m_nParts = 0;
                bSuccess = FALSE;
                break;
            }
        }
    }
    else
    {
        EXOWARNING(FALSE, "CCdTree::Build(): pAnimBase->GetModel(CANIMBASE_CREATURE_BODY) == NULL");
        bSuccess = FALSE;
    }
    return bSuccess;
}

//
//
//
//
//
//
//
//
// PC 0x00453B50
int CCdTree::BuildUnknown(PartCollision* pPart)
{
    BOOL bSuccess;
    if (pPart)
    {
        m_ppParts = new PartCollision*[1];
        if (m_ppParts)
        {
            m_nParts = 1;
            m_ppParts[0] = pPart;
            bSuccess = TRUE;
        }
        else
        {
            EXOWARNING(FALSE, "CCdTree::BuildUnknown(): m_Parts == NULL");
            bSuccess = FALSE;
        }
    }
    else
    {
        bSuccess = FALSE;
    }
    m_ppNames = NULL;
    return bSuccess;
}

// PC 0x00453C30
int CCdTree::CompPartCollision(const void* pFirst, const void* pSecond)
{
    PartCollision* pPart1 = *(PartCollision**)pFirst;
    PartCollision* pPart2 = *(PartCollision**)pSecond;
    char* szName1 = pPart1->Name();
    char* szName2 = pPart2->Name();
    return strncmp(szName1, szName2, CDTREE_NAME_LENGTH);
}

//
//
//
//
// PC 0x00453D00
int CCdTree::BuildUnknown(Gob* pModel, BOOL bSort)
{
    BOOL bFound = TRUE;
    BOOL bSuccess;
    if (pModel && pModel->m_lstCollisions.GetSize() > 0)
    {
        m_ppParts = new PartCollision*[pModel->m_lstCollisions.GetSize()];
        if (m_ppParts)
        {
            m_nParts = pModel->m_lstCollisions.GetSize();
            for (int i = 0; i < m_nParts && bFound; i++)
            {
                m_ppParts[i] = pModel->m_lstCollisions.m_pList[i];
                bFound = m_ppParts[i] != NULL;
            }
            if (bFound)
            {
                bSuccess = TRUE;
                if (bSort)
                    qsort(m_ppParts, m_nParts, sizeof(PartCollision*), CompPartCollision);
            }
            else
            {
                delete[] m_ppParts;
                m_ppParts = NULL;
                m_nParts = 0;
                bSuccess = FALSE;
            }
        }
        else
        {
            EXOWARNING(FALSE, "CCdTree::BuildUnknown(): m_Parts == NULL");
            bSuccess = FALSE;
        }
    }
    else
    {
        bSuccess = FALSE;
    }
    m_ppNames = NULL;
    return bSuccess;
}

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
// PC 0x00453E00
int CCdTree::BuildUnknown(CAnimBase* pAnimBase, BOOL bSort)
{
    Gob* pModel = pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
    if (pModel)
        return BuildUnknown(pModel, bSort);
    EXOWARNING(FALSE, "CCdTree::BuildUnknown(): model == NULL");
    return FALSE;
}

// PC 0x00453AD0
void CCdTree::FreeWeapons()
{
    if (m_pnWeaponReferences)
    {
        --*m_pnWeaponReferences;
        if (*m_pnWeaponReferences == 0)
        {
            delete[] m_pWeaponModels;
            delete[] m_pWeaponTrees;
            delete m_pnWeaponReferences;
        }
        m_pnWeaponReferences = NULL;
        m_pWeaponModels = NULL;
        m_pWeaponTrees = NULL;
    }
}

// PC 0x00453E50
int CCdTree::Attack(CCdTree& cOther, unsigned int nParts, float fRange)
{
    int nHits = 0;
    if (nParts & CDTREE_CHILD_MASK)
    {
        for (int i = 0; i < m_lTrees.num; i++)
        {
            int nShift = CDTREE_CHILD_SHIFT - i * CDTREE_CHILD_BITS;
            unsigned int nChildParts = (nParts & (3 << nShift)) >> nShift;
            nHits |= m_lTrees[i]->Attack(cOther, nChildParts, fRange);
        }
        nParts ^= CDTREE_CHILD_MASK;
    }
    if (nHits == 0)
    {
        for (int nPart = 0; nParts && nPart < m_nParts; nPart++, nParts >>= 1)
        {
            if (nParts & 1)
            {
                PartCollision* pPart = m_ppParts[nPart];
                pPart->AddState(PartCollision::COLLISION_STATE_CHARACTER);
                float fRadius = pPart->GetRadius() + fRange;
                for (int j = 0; j < cOther.GetParts(); j++)
                {
                    PartCollision* pOther = cOther.m_ppParts[j];
                    if (pOther && pPart->Intersect(pOther, fRadius, pOther->GetRadius()))
                    {
                        pOther->AddState(PartCollision::COLLISION_STATE_CLOTH);
                        nHits |= 1 << j;
                    }
                }
            }
        }
    }
    return nHits;
}

// PC 0x00453FA0
int CCdTree::AttackViciously(CCdTree& cOther, float fRange)
{
    unsigned int nParts = CDTREE_ALL_PARTS >> (32 - m_nParts);
    return Attack(cOther, nParts, fRange);
}

// PC 0x00453BB0
int CCdTree::AttackSphereViciously(Vector& vCenter, float fRadius)
{
    unsigned int nParts = CDTREE_ALL_PARTS >> (32 - m_nParts);
    int nHits = 0;
    for (int i = 0; nParts && i < m_nParts; i++, nParts >>= 1)
    {
        if (nParts & 1)
        {
            m_ppParts[i]->SetState(PartCollision::COLLISION_STATE_CHARACTER);
            if (m_ppParts[i]->CollideSphere(vCenter, fRadius))
                nHits |= 1 << i;
        }
    }
    return nHits;
}

// PC 0x00453FD0
void CCdTree::SetIdle()
{
    int i;
    for (i = 0; i < m_nParts; i++)
        m_ppParts[i]->SetState(PartCollision::COLLISION_STATE_NONE);
    for (i = 0; i < m_lTrees.num; i++)
        m_lTrees[i]->SetIdle();
}

// PC 0x00454040
PartCollision* CCdTree::FindCollider(Gob* pModel, char* szName)
{
    PartCollision* pCollider = NULL;
    bool bFound = false;
    int i = 0;
    int nLength = strlen(szName);
    for (; !bFound && i < pModel->m_lstCollisions.GetSize(); i++)
    {
        if (strncmp(pModel->m_lstCollisions.m_pList[i]->Name(), szName, nLength) == 0)
        {
            pCollider = pModel->m_lstCollisions.m_pList[i];
            bFound = true;
        }
    }
    return pCollider;
}
