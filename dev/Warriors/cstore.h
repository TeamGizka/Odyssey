#ifndef _CSTORE_H_
#define _CSTORE_H_

#include "exobase.h"
#include "cgameobject.h"
#include "cgameobject_positional.h"
#include "cgameobject_inventory.h"
#include "cresstore.h"

//

// The template scripts of a store (nwscript SCRIPT_*).
#ifndef SCRIPT_ONCLICK
#define SCRIPT_ONCLICK                  7
#endif
#ifndef SCRIPT_ONOPEN
#define SCRIPT_ONOPEN                   9
#endif
#ifndef SCRIPT_ONCLOSE
#define SCRIPT_ONCLOSE                  10
#endif

///////////////////////////////////////////////////////////////////////////////
//  CPriceOverride
//
//  A price the scripts set for one item of a store.
///////////////////////////////////////////////////////////////////////////////

class CPriceOverride
{
public:
    unsigned short m_nItemId;               // +0
    int m_nCost;                            // +4
};

///////////////////////////////////////////////////////////////////////////////
//  CStore
//
//  A merchant's store (156 bytes).
///////////////////////////////////////////////////////////////////////////////

class CStore : public CGameObject
{
public:
    CStore();
    virtual ~CStore();

    virtual CStore* AsCStore() { return this; }
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual CGameObject_Positional* GetCGameObject_Positional() { return &m_cPositional; }
    virtual CGameObject_Inventory* GetCGameObject_Inventory() { return &m_cInventory; }
    virtual void CreateStaticCResObject();
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay);
    virtual CResRef* GetScript(int nScript);

    void OpenStore();
    void CloseStore();
    int GetBuyCost(int nIndex, int* pnCost);
    int GetSellCost(int nIndex, int* pnCost);
    void CopyStore(CStore* pStore);
    STRREF GetItemStrRef(int);
    void GetLabelCountCostString(int, CExoString*);
    void SetItemBuyCost(int, int);
    void SetItemSellCost(int, int);

    float GetMarkUp() { return m_fMarkUp; }
    float GetMarkDown() { return m_fMarkDown; }
    CExoArrayList<CPriceOverride> GetBuyPriceOverrides() { return m_lBuyPriceOverrides; }
    CExoArrayList<CPriceOverride> GetSellPriceOverrides() { return m_lSellPriceOverrides; }

    CExoArrayList<CPriceOverride> m_lBuyPriceOverrides;     // +64
    CExoArrayList<CPriceOverride> m_lSellPriceOverrides;    // +76
    float m_fMarkUp;                        // +88
    float m_fMarkDown;                      // +92
    CGameObject_Positional m_cPositional;   // +96
    CGameObject_Inventory m_cInventory;     // +136
};
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
inline CResRef* CStore::GetScript(int nScript)
{
    EXOASSERTMSG(m_pStaticCResObject, "CStore::GetScript() Static CResObject NULL");
    return ((CResStore*)m_pStaticCResObject)->m_aScripts.m_apScripts[nScript];
}

#endif
