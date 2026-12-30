///////////////////////////////////////////////////////////////////////////////
//  cfloatystorageelement.cpp
//  The floating elements of one object.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cfloatystorageelement.h"
#include "cfloatyobjects.h"
#include "cappbase.h"
#include "worldtimer.h"

// PC 0x0051B090
void CFloatyStorageElement::PerformUpdate(CFloatyObject* pObject)
{
    if (pObject != NULL)
    {
        unsigned __int64 nTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime();
        pObject->Update(nTime);
    }
}

// PC 0x0051B0C0
void CFloatyStorageElement::PerformVisible(CFloatyObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->SetVisible(TRUE);
    }
}

// PC 0x0051B0D0
void CFloatyStorageElement::PerformInvisible(CFloatyObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->SetVisible(FALSE);
    }
}

// PC 0x0051B0E0
CFloatyStorageElement::~CFloatyStorageElement()
{
    int nCount = m_lObjects.num;
    for (int nObject = 0; nObject < nCount; nObject++)
    {
        delete m_lObjects[nObject];
        m_lObjects[nObject] = NULL;
    }
}

// PC 0x0051B540
void CFloatyStorageElement::Add(CObjectId oidObject, CFloatyObject* pObject)
{
    m_oidObject = oidObject;
    m_lObjects.Add(pObject);
}

// PC 0x0051B1B0
BOOL CFloatyStorageElement::Remove(unsigned long nID)
{
    BOOL bRemoved = FALSE;
    int nCount = m_lObjects.num;
    for (int nObject = 0; nObject < nCount; nObject++)
    {
        if (m_lObjects[nObject]->m_nID == nID)
        {
            delete m_lObjects[nObject];
            m_lObjects.DelIndex(nObject);
            bRemoved = TRUE;
            break;
        }
    }
    return bRemoved;
}

// PC 0x0051B260
void CFloatyStorageElement::CycleFunction(void (*pfnFunction)(CFloatyObject*))
{
    int nCount = m_lObjects.num;
    for (int nObject = 0; nObject < nCount; nObject++)
    {
        pfnFunction(m_lObjects[nObject]);
    }
}

// PC 0x0051B560
void CFloatyStorageElement::Update()
{
    CycleFunction(PerformUpdate);
    CleanseList();
    if (m_lObjects.num > 1)
    {
        PreventOverlaps();
    }
}

// PC 0x0051B2B0
void CFloatyStorageElement::SetVisible(BOOL bVisible)
{
    if (bVisible)
    {
        CycleFunction(PerformVisible);
    }
    else
    {
        CycleFunction(PerformInvisible);
    }
}

// PC 0x0051B2D0
void CFloatyStorageElement::CleanseList()
{
    for (int nObject = 0; nObject < m_lObjects.num; nObject++)
    {
        if (!m_lObjects[nObject]->IsAlive())
        {
            delete m_lObjects[nObject];
            m_lObjects.DelIndex(nObject--);
        }
    }
}

// PC 0x0051B360
void CFloatyStorageElement::PreventOverlaps()
{
    CGuiExtent cOther;
    int nCount = m_lObjects.num;

    if (nCount > 1 && m_bPreventOverlaps)
    {
        for (int nObject = 0; nObject < nCount; nObject++)
        {
            if (m_lObjects[nObject]->IsAlive())
            {
                CGuiExtent cExtent = m_lObjects[nObject]->GetExtent();
                for (int nNext = nObject + 1; nNext < nCount; nNext++)
                {
                    cOther = m_lObjects[nNext]->GetExtent();
                    if (cExtent.m_nTop >= cOther.m_nTop && cExtent.m_nTop < cOther.m_nTop + cOther.m_nHeight)
                    {
                        cOther.m_nTop = cExtent.m_nTop - cOther.m_nHeight - 1;
                        m_lObjects[nNext]->SetExtent(cOther);
                    }
                }
            }
        }
    }
}

// PC 0x0051B4E0
BOOL CFloatyStorageElement::CheckForDuplicateID(int nID)
{
    BOOL bDuplicate = FALSE;
    int nCount = m_lObjects.num;
    for (int nObject = 0; nObject < nCount; nObject++)
    {
        if (m_lObjects[nObject]->m_nID == nID)
        {
            bDuplicate = TRUE;
        }
    }
    return bDuplicate;
}
