///////////////////////////////////////////////////////////////////////////////
//  cgem.h
//
//  The gems of the amulet.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CGEM_H_
#define _CGEM_H_

#include "exobase.h"
#include "exoresman.h"

class C2DA;
class CPlayerCreature;
class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CGemEffect
//
//  One effect a gem gives its wearer (16 bytes).
///////////////////////////////////////////////////////////////////////////////

class CGemEffect
{
public:
    CGemEffect()
    {
        m_nType = -1;
        m_nValue = 0;
        m_nCurValue = 0;
        m_fDuration = 0.0f;
    }

    CGemEffect& operator=(const CGemEffect& cEffect)
    {
        m_nType = cEffect.m_nType;
        m_nValue = cEffect.m_nValue;
        m_nCurValue = cEffect.m_nCurValue;
        m_fDuration = cEffect.m_fDuration;
        return *this;
    }

    int m_nType;                            // +0
    int m_nValue;                           // +4
    int m_nCurValue;                        // +8
    float m_fDuration;                      // +12
};

///////////////////////////////////////////////////////////////////////////////
//  CGem
///////////////////////////////////////////////////////////////////////////////

class CGem
{
public:
    CGem();
    CGem(int nGemId);
    virtual ~CGem();

    CGem& operator=(CGem& cGem);

    BOOL IsCombatOnly();
    BOOL GetIsPermanent();
    BOOL CheckIsUsed();
    void OnEquip(CPlayerCreature* pPlayer, int nSlot);
    void OnUnequip(CPlayerCreature* pPlayer, int nSlot);

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    void SetModel(CExoString& sModel)
    {
        if (sModel == "")
        {
            m_sModel = "IW_groundpile";
        }
        else
        {
            m_sModel = sModel;
        }
    }

    int m_nItemId;                          // +4
    int m_nGemId;                           // +8
    unsigned long m_nNameStrRef;            // +12
    unsigned long GetNameStrRef() { return m_nNameStrRef; }
    unsigned long m_nDescStrRef;            // +16
    CResRef m_cIcon;                        // +20
    CExoString m_sModel;                    // +36
    int m_nPrice;                           // +48
    int GetPrice() { return m_nPrice; }
    int m_nLevel;                           // +52
    int m_nUpgradeCost;                     // +56
    int m_nUpgrade;                         // +60
    int m_nUniqueSet;                       // +64
    CExoArrayList<CGemEffect> m_EffectList; // +68
    int m_nMinAlignment;                    // +80
    int m_nMaxAlignment;                    // +84
    unsigned long m_nAlignmentStrRef;       // +88
};

///////////////////////////////////////////////////////////////////////////////
//  CGemRepository
//
//  Every gem of the game, read from the gem tables (12 bytes).
///////////////////////////////////////////////////////////////////////////////

class CGemRepository
{
public:
    CGemRepository();
    ~CGemRepository();

    void LoadGem2DA();
    void AddEffect(C2DA* p2DA, int nRow, int nColumn);
    void AddEffect(C2DA* p2DA, int nRow, char* szColumn);
    BOOL GetGemByIndex(int nIndex, CGem* pGem);

    CExoArrayList<CGem> m_lGems;            // +0
};

#endif
