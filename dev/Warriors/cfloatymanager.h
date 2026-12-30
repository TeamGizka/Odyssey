#ifndef _CFLOATYMANAGER_H_
#define _CFLOATYMANAGER_H_

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"
#include "exoresman.h"
#include "cfloatyconfig.h"
#include "cguihidereasons.h"

class CGameObject;

//
//
//
//
//

#define FLOATY_TYPE_STATUS      18
#define FLOATY_TYPE_ACQUIRE     3
#define FLOATY_TYPE_CHI         14
#define FLOATY_TYPE_FOCUS       15

#define TLK_STRREF_JOURNAL_UPDATED  46843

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
    void KillElementManaged(unsigned long nElement, CObjectId oidObject = CObjectId::INVALID_OID);
    CFloatyStorageElement* GetElementManaged(unsigned long nElement, CObjectId oidObject);
    void CreateFloatyTextFireAndForget(CGameObject* pObject, int nType, const CExoString& sText);
    void CreateFloatyTextFireAndForget(CGameObject* pObject, int nType, int nStrRef);
    BOOL ResolveFloatyDisplayed(const CObjectId& oidSource, const CObjectId& oidTarget);
    void Update();
    void ShowAllElements(BOOL bShow, int nReason);
    void AddElementFireAndForget(CFloatyConfigBase& cConfig);
    unsigned int GetNewID(CFloatyConfigBase& cConfig);
    unsigned int AddElementManaged(CFloatyConfigBase& cConfig);
    void PurgeAllMemory(bool bFinal);
    unsigned int AddElementManaged(CGameObject* pObject, CExoString& sText, float fStartHeight, float fEndHeight);
    void CreateFloatyTextFireAndForgetWithDuration(CGameObject* pObject, int nType, int nStrRef, float fDuration);
    BOOL IsDuplicate(CFloatyConfigBase& cConfig);

    static CFloatyStorage* m_Managed;
    static CFloatyStorage* m_FireAndForget;
    static CGuiHideReasons m_cHideAllElementsReasons;
    static unsigned int m_nNextAvailableID;
};

extern int g_nShowFloaties;

#endif
