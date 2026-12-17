#ifndef _CFLOATYMANAGER_H_
#define _CFLOATYMANAGER_H_

#include "exobase.h"

class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CFloatyManager
//
//  The floating texts over objects: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

#define FLOATY_TYPE_STATUS      18
#define FLOATY_TYPE_ACQUIRE     3
#define FLOATY_TYPE_CHI         14
#define FLOATY_TYPE_FOCUS       15

#define TLK_STRREF_JOURNAL_UPDATED  251

class CFloatyConfigBase
{
public:
    int m_nType;                            // +0, the kind of element (1, 2 labels, 3 progress bar)
    float m_fDuration;                      // +4
    float m_fScale;                         // +8
    float m_fHeight;                        // +12
    int m_nReserved16;                      // +16, not named yet
    int m_nReserved20;                      // +20, not named yet
    CGameObject* m_pObject;                 // +24
    int m_nID;                              // +28
};

class CFloatyText : public CFloatyConfigBase
{
public:
    CFloatyText();

    void SetText(unsigned int nStrRef);

    CExoString m_sFont;                     // +32
    int m_nReserved44;                      // +44, not named yet
    CExoString m_sText;                     // +48
    CExoString m_sSound;                    // +60
    int m_nReserved72;                      // +72, not named yet
    float m_fRed;                           // +76
    float m_fGreen;                         // +80
    float m_fBlue;                          // +84
};

class CFloatyManager
{
public:
    CFloatyManager() {}
    virtual ~CFloatyManager() {}

    void CreateFloatyText(CGameObject* pObject, int nType, const CExoString& sText);
    void CreateFloatyTextManaged(CGameObject* pObject, int nType, const CExoString& sText);
    unsigned int CreateFloatyTextManaged(CGameObject* pObject, int nType, int nStrRef);
    void KillElementManaged(unsigned int nElement, CObjectId oidObject);
    void CreateFloatyTextFireAndForget(CGameObject* pObject, int nType, const CExoString& sText);
    void CreateFloatyTextFireAndForget(CGameObject* pObject, int nType, unsigned long nStrRef);
    BOOL ResolveFloatyDisplayed(const CObjectId& oidSource, const CObjectId& oidTarget);
    void AddElementFireAndForget(CFloatyConfigBase& cConfig);
    void ShowAllElements(int bShow, int nReason);
};

#endif
