///////////////////////////////////////////////////////////////////////////////
//  cfloatystorage.cpp
//  The floating elements of all objects.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cfloatystorage.h"
#include "cfloatystorageelement.h"
#include "cfloatymanager.h"
#include "cgameobject.h"

// PC 0x0051AA60
CFloatyStorage::~CFloatyStorage()
{
    int nCount = m_lElements.num;
    for (int nElement = 0; nElement < nCount; nElement++)
    {
        delete m_lElements[nElement];
        m_lElements[nElement] = NULL;
    }
    m_lElements.num = 0;
}

// PC 0x0051AB30
void CFloatyStorage::Update()
{
    int nCount = m_lElements.num;
    for (int nElement = 0; nElement < nCount; nElement++)
    {
        m_lElements[nElement]->Update();
    }
}

// PC 0x0051AB80
void CFloatyStorage::SetVisible(int bVisible)
{
    int nCount = m_lElements.num;
    m_bVisible = bVisible;
    for (int nElement = 0; nElement < nCount; nElement++)
    {
        m_lElements[nElement]->SetVisible(bVisible);
    }
}

// PC 0x0051ABE0
void CFloatyStorage::Remove(unsigned int nID, CObjectId oidObject)
{
    int nCount = m_lElements.num;
    for (int nElement = 0; nElement < nCount; nElement++)
    {
        if (!oidObject.IsValid() || m_lElements[nElement]->m_oidObject == oidObject)
        {
            if (m_lElements[nElement]->Remove(nID))
            {
                if (m_lElements[nElement]->m_lObjects.num == 0)
                {
                    delete m_lElements[nElement];
                    m_lElements.DelIndex(nElement);
                }
                return;
            }
        }
    }
}

// PC 0x0051ACE0
CFloatyStorageElement* CFloatyStorage::Get(unsigned int nID, CObjectId oidObject)
{
    int nCount = m_lElements.num;
    for (int nElement = 0; nElement < nCount; nElement++)
    {
        if (!oidObject.IsValid() || m_lElements[nElement]->m_oidObject == oidObject)
        {
            return m_lElements[nElement];
        }
    }
    return NULL;
}

// PC 0x0051AD70
BOOL CFloatyStorage::IsDuplicate(CFloatyConfigBase& cConfig)
{
    CObjectId oidObject;
    oidObject = cConfig.m_pObject->m_oidSelf;

    int nCount = m_lElements.num;
    for (int nElement = 0; nElement < nCount; nElement++)
    {
        if (m_lElements[nElement]->m_oidObject == oidObject)
        {
            return m_lElements[nElement]->CheckForDuplicateID(cConfig.m_nID);
        }
    }
    return FALSE;
}

// TODO 0x0051AE50 CFloatyStorage::Add (needs the CFloatyLabel and CFloatyProgressBarObject constructors)
