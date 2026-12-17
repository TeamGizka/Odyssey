#ifndef _CFLOATYSTORAGEELEMENT_H_
#define _CFLOATYSTORAGEELEMENT_H_

#include "exobase.h"
#include "cobjectid.h"
#include "cguidrawable.h"

class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CFloatyObject
//
//  One floating element over an object: a text or a progress bar (40 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFloatyObject
{
public:
    CFloatyObject(CGameObject* pObject)
        : m_nID(0), m_nEndTime(0xFFFFFFFFFFFFFFFF), m_pObject(pObject)
    {
    }
    virtual ~CFloatyObject()
    {
    }
    virtual BOOL IsAlive()
    {
        return m_nEndTime != 0;
    }
    virtual void Update(unsigned __int64 nTime)
    {
    }
    virtual void SetVisible(int bVisible)
    {
    }
    virtual CGuiExtent& GetExtent() = 0;
    virtual void SetExtent(CGuiExtent& cExtent) = 0;

    unsigned int m_nID;                     // +8
    int m_nReserved12;                      // +12, not named yet
    unsigned __int64 m_nEndTime;            // +16
    CExoString m_sText;                     // +24
    int m_nReserved32;                      // +32, not named yet
    CGameObject* m_pObject;                 // +36
};

///////////////////////////////////////////////////////////////////////////////
//  CFloatyStorageElement
//
//  The floating elements of one object (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFloatyStorageElement
{
public:
    virtual ~CFloatyStorageElement();

    static void PerformUpdate(CFloatyObject* pObject);
    static void PerformVisible(CFloatyObject* pObject);
    static void PerformInvisible(CFloatyObject* pObject);

    int Remove(unsigned int nID);
    void CycleFunction(void (*pfnFunction)(CFloatyObject*));
    void SetVisible(int bVisible);
    void CleanseList();
    void PreventOverlaps();
    BOOL CheckForDuplicateID(int nID);
    void Add(CObjectId oidObject, CFloatyObject* pObject);
    void Update();

    CObjectId m_oidObject;                  // +4
    int m_bPreventOverlaps;                 // +8
    CExoArrayList<CFloatyObject*> m_lObjects; // +12
};

#endif
