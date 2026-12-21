///////////////////////////////////////////////////////////////////////////////
//  cfloatystorage.cpp
//  The floating elements of all objects.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cfloatystorage.h"
#include "cfloatystorageelement.h"
#include "cfloatymanager.h"
#include "cfloatylabel.h"
#include "cfloatyprogressbar.h"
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
        if (oidObject == CObjectId::INVALID_OID || m_lElements[nElement]->m_oidObject == oidObject)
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
        if (oidObject == CObjectId::INVALID_OID || m_lElements[nElement]->m_oidObject == oidObject)
        {
            return m_lElements[nElement];
        }
    }
    return NULL;
}

// PC 0x0051AD70
BOOL CFloatyStorage::IsDuplicate(CFloatyConfigBase& cConfig)
{
    BOOL bDuplicate = FALSE;
    CObjectId oidObject = cConfig.m_pObject->m_oidSelf;
    int nCount = m_lElements.num;
    for (int nElement = 0; nElement < nCount; nElement++)
    {
        if (m_lElements[nElement]->m_oidObject == oidObject)
        {
            unsigned int nID = cConfig.m_nID;
            bDuplicate = m_lElements[nElement]->CheckForDuplicateID(nID);
            break;
        }
    }
    return bDuplicate;
}

// PC 0x0051AE50
void CFloatyStorage::Add(CFloatyConfigBase& cConfig, unsigned int nID)
{
    if (IsDuplicate(cConfig))
    {
        return;
    }

    CFloatyObject* pObject;
    switch (cConfig.m_nType)
    {
        case FLOATY_CONFIG_TEXT:
            pObject = new CFloatyLabel((CFloatyText&)cConfig);
            break;
        case FLOATY_CONFIG_IMAGE:
            pObject = new CFloatyLabel((CFloatyImage&)cConfig);
            break;
        case FLOATY_CONFIG_PROGRESSBAR:
            pObject = new CFloatyProgressBarObject((CFloatyProgressBar&)cConfig);
            break;
        default:
            return;
    }
    if (pObject)
    {
        pObject->SetVisible(m_bVisible);
        pObject->m_nID = nID;

        CObjectId oidObject = cConfig.m_pObject->m_oidSelf;
        BOOL bAdded = FALSE;
        int nCount = m_lElements.num;
        for (int nElement = 0; nElement < nCount; nElement++)
        {
            if (m_lElements[nElement]->m_oidObject == oidObject)
            {
                m_lElements[nElement]->Add(oidObject, pObject);
                bAdded = TRUE;
            }
        }
        if (!bAdded)
        {
            CFloatyStorageElement* pElement = new CFloatyStorageElement;
            pElement->Add(cConfig.m_pObject->m_oidSelf, pObject);
            m_lElements.Add(pElement);
        }
    }
}
