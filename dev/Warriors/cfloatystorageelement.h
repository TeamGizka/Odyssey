#ifndef _CFLOATYSTORAGEELEMENT_H_
#define _CFLOATYSTORAGEELEMENT_H_

#include "exobase.h"
#include "cobjectid.h"

class CFloatyObject;

///////////////////////////////////////////////////////////////////////////////
//  CFloatyStorageElement
//
//  The floating elements of one object (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFloatyStorageElement
{
public:
    CFloatyStorageElement()
    {
        m_oidObject = CObjectId::INVALID_OID;
        m_bPreventOverlaps = TRUE;
    }
    virtual ~CFloatyStorageElement();

    static void PerformUpdate(CFloatyObject* pObject);
    static void PerformVisible(CFloatyObject* pObject);
    static void PerformInvisible(CFloatyObject* pObject);

    BOOL Remove(unsigned long nID);
    void CycleFunction(void (*pfnFunction)(CFloatyObject*));
    void SetVisible(BOOL bVisible);
    void CleanseList();
    void PreventOverlaps();
    BOOL CheckForDuplicateID(int nID);
    void Add(CObjectId oidObject, CFloatyObject* pObject);
    void Update();

    CObjectId m_oidObject;                  // +4
    BOOL m_bPreventOverlaps;                 // +8
    CExoArrayList<CFloatyObject*> m_lObjects; // +12
};

#endif
