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
    unsigned char m_pReserved496[336];      // +496, not named yet
    int m_nDialogShotConstraint;            // +832
};

#endif
