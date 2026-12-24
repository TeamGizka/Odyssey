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
    virtual void SetVisible(BOOL bVisible)
    {
    }
    CExoString GetHook()
    {
        return m_sHook;
    }
    CGameObject* GetGameObject()
    {
        return m_pObject;
    }
    unsigned __int64 GetEndTime()
    {
        return m_nEndTime;
    }
    void SetHook(CExoString sHook)
    {
        m_sHook = sHook;
    }
    virtual CGuiExtent& GetExtent() = 0;
    virtual void SetExtent(CGuiExtent& cExtent) = 0;

    unsigned int m_nID;                     // +8
    unsigned __int64 m_nEndTime;            // +16
    CExoString m_sHook;                     // +24, the part of the model it hangs on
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
    CFloatyStorageElement()
    {
        m_oidObject = CObjectId::INVALID_OID;
        m_bPreventOverlaps = TRUE;
    }
    virtual ~CFloatyStorageElement();

    static void PerformUpdate(CFloatyObject* pObject);
    static void PerformVisible(CFloatyObject* pObject);
    static void PerformInvisible(CFloatyObject* pObject);

    int Remove(unsigned int nID);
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
