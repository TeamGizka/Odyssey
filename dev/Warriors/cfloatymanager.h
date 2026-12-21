#ifndef _CFLOATYMANAGER_H_
#define _CFLOATYMANAGER_H_

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"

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
    void UseFanX(int bFan);

    int m_nType;                            // +0, the kind of element (1 text, 2 image, 3 progress bar)
    float m_fDuration;                      // +4
    float m_fScale;                         // +8, the start height
    float m_fHeight;                        // +12, the end height
    float m_fFanX;                          // +16
    int m_nReserved20;                      // +20, not named yet
    CGameObject* m_pObject;                 // +24
    int m_nID;                              // +28
    CExoString m_sHook;                     // +32, "camerahook"
    unsigned int m_nElement;                // +44, the managed element's ID

    static int m_eFanX;
};

class CFloatyText : public CFloatyConfigBase
{
public:
    CFloatyText();

    void SetText(unsigned int nStrRef);
    void SetImage(CExoString sImage)
    {
        m_sImage = sImage;
    }

    CExoString m_sText;                     // +48
    CExoString m_sImage;                    // +60
    int m_nReserved72;                      // +72, not named yet
    Vector m_vColor;                        // +76
};

class CFloatyStorage;
class CFloatyStorageElement;

#define FLOATY_FIRST_AVAILABLE_ID   7

#define FLOATY_FEEDBACK_NONE        0
#define FLOATY_FEEDBACK_PARTY       2
#define FLOATY_FEEDBACK_COMBAT_AREA 3

class CFloatyManager
{
public:
    CFloatyManager() {}
    virtual ~CFloatyManager() {}

    CFloatyText CreateFloatyText(CGameObject* pObject, int nType, const CExoString& sText);
    unsigned int CreateFloatyTextManaged(CGameObject* pObject, int nType, const CExoString& sText);
    unsigned int CreateFloatyTextManaged(CGameObject* pObject, int nType, int nStrRef);
    void KillElementManaged(unsigned int nElement, CObjectId oidObject);
    CFloatyStorageElement* GetElementManaged(unsigned int nElement, CObjectId oidObject);
    void CreateFloatyTextFireAndForget(CGameObject* pObject, int nType, const CExoString& sText);
    void CreateFloatyTextFireAndForget(CGameObject* pObject, int nType, int nStrRef);
    BOOL ResolveFloatyDisplayed(const CObjectId& oidSource, const CObjectId& oidTarget);
    void Update();
    void ShowAllElements(int bShow, int nReason);
    void AddElementFireAndForget(CFloatyConfigBase& cConfig);
    unsigned int AddElementManaged(CFloatyConfigBase& cConfig);
    void PurgeAllMemory(bool bFinal);

    static CFloatyStorage* m_Managed;
    static CFloatyStorage* m_FireAndForget;
    static int m_cHideAllElementsReasons;
    static unsigned int m_nNextAvailableID;
};

#endif
