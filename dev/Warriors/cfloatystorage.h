#ifndef _CFLOATYSTORAGE_H_
#define _CFLOATYSTORAGE_H_

#include "exobase.h"
#include "cobjectid.h"

class CFloatyConfigBase;
class CFloatyStorageElement;

///////////////////////////////////////////////////////////////////////////////
//  CFloatyStorage
//
//  The floating elements of all objects, one storage element per object
//  (20 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFloatyStorage
{
public:
    CFloatyStorage()
    {
        m_bVisible = TRUE;
    }
    virtual ~CFloatyStorage();

    void Update();
    void SetVisible(BOOL bVisible);
    void Remove(unsigned long nID, CObjectId oidObject);
    CFloatyStorageElement* Get(unsigned long nID, CObjectId oidObject);
    BOOL IsDuplicate(CFloatyConfigBase& cConfig);
    void Add(CFloatyConfigBase& cConfig, unsigned long nID);

    CExoArrayList<CFloatyStorageElement*> m_lElements; // +4
    BOOL m_bVisible;                         // +16
};

#endif
