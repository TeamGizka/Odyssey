#ifndef _CCAMPAIGN_H_
#define _CCAMPAIGN_H_

#include "exobase.h"
#include "cobjectstorage.h"
#include "cvartable.h"

class CPlayerCreature;
class CArea;

///////////////////////////////////////////////////////////////////////////////
//  CCampaign
//
//  The running campaign: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

class CGameEffect;
class CCreature;

///////////////////////////////////////////////////////////////////////////////
//  CCombatRetryData
//
//  The campaign and area saved in memory before a fight, for a retry.
///////////////////////////////////////////////////////////////////////////////

class CCombatRetryData
{
public:
    ~CCombatRetryData();

    void* m_pCampaignData;                  // +0
    void* m_pAreaData;                      // +4
    int m_nCampaignDataSize;                // +8
    int m_nAreaDataSize;                    // +12
};

class CCampaign : public CObjectStorage
{
public:
    CPlayerCreature* GetPlayerCreature();
    CArea* GetActiveArea();
    unsigned short GetAreaStateByTag(CExoString& sAreaTag);
    CCreature* GetTotalCreature(unsigned long nIndex);
    CGameEffect* Create2DAEffect(int n2DAEffect, int nRowIndex);
    void RunRegisteredScript();
    CScriptVarTable* GetVarTable() { return &m_cVarTable; }

    CScriptVarTable m_cVarTable;            // +268
    unsigned char m_pReserved280[4];        // +280, not named yet
    CObjectId m_oidActiveArea;              // +284
    unsigned char m_pReserved288[80];       // +288, not named yet
    int m_bAutoSavePlotPoint;               // +368
    int m_bAutoSave;                        // +372
    unsigned char m_pReserved376[4];        // +376, not named yet
    CExoLocString m_lsAutoSavePlotPointName;    // +380
    CResRef m_cAutoSaveImage;               // +396
    int m_nReserved416;                     // +416, the chapter (GetChapter/SetChapter)
    unsigned char m_pReserved420[72];       // +420, not named yet
    unsigned long m_nHexGridSize;           // +492
    unsigned char m_pReserved496[292];      // +496, not named yet
    CCombatRetryData* m_pCombatRetryData;   // +788
    unsigned char m_pReserved792[40];       // +792, not named yet
    int m_nDialogShotConstraint;            // +832
    unsigned char m_pReserved836[12];       // +836, not named yet
    int m_bJadeMaster;                      // +848, set by LoadJadeMaster
};

#endif
