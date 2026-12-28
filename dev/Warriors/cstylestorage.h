#ifndef _CSTYLESTORAGE_H_
#define _CSTYLESTORAGE_H_

#include "exobase.h"

class CStyleAnimStorage;

// The previous move of a move that starts a chain
#define MOVE_ANY                        200

///////////////////////////////////////////////////////////////////////////////
//  CSimpleMoveStorage
//
//  A move as the player asks for it (12 bytes): the buttons, the move before
//  it and the charge.
///////////////////////////////////////////////////////////////////////////////

class CSimpleMoveStorage
{
public:
    unsigned int m_nInput;                  // +0
    int m_nPreviousMove;                    // +4
    int m_nCharge;                          // +8
};

///////////////////////////////////////////////////////////////////////////////
//  CMoveStorage
//
//  One move of a style (48 bytes): the move array image row.
///////////////////////////////////////////////////////////////////////////////

class CMoveStorage
{
public:
    CMoveStorage();
    void SetReserved0(int nValue) { m_nReserved0 = nValue; }
    void SetReserved4(int nValue) { m_nReserved4 = nValue; }
    void SetPreviousMove(int nValue) { m_nPreviousMove = nValue; }
    void SetMoveFlag(unsigned long nValue) { m_nMoveFlag = nValue; }
    void SetInput(int nValue) { m_nInput = nValue; }
    void SetAnimation(int nValue) { m_nAnimation = nValue; }
    void SetHealthCost(int nValue) { m_nHealthCost = nValue; }
    void SetChiCost(int nValue) { m_nChiCost = nValue; }
    void SetReserved32(int nValue) { m_nReserved32 = nValue; }
    void SetDrunkCost(int nValue) { m_nDrunkCost = nValue; }
    void SetReserved40(int nValue) { m_nReserved40 = nValue; }
    void SetUnlockLevel(int nValue) { m_nUnlockLevel = nValue; }
    int m_nReserved0;                       // +0, not named yet
    int m_nReserved4;                       // +4, not named yet
    int GetAnimation() { return m_nAnimation; }
    int GetPreviousMove() { return m_nPreviousMove < 0 ? MOVE_ANY : m_nPreviousMove; }
    int m_nPreviousMove;                    // +8, -1 when it starts a chain
    unsigned long m_nMoveFlag;              // +12, the learned-move bit it needs
    int m_nInput;                           // +16, the button combination (0x100, 0x101...)
    int m_nAnimation;                       // +20
    int m_nHealthCost;                      // +24
    int m_nChiCost;                         // +28
    int m_nReserved32;                      // +32, not named yet
    int m_nDrunkCost;                       // +36
    int m_nReserved40;                      // +40, not named yet
    int m_nUnlockLevel;                     // +44
};

///////////////////////////////////////////////////////////////////////////////
//  CStyleStorage
//
//  The moves of one style (32 bytes), loaded from the style's move array
//  image: 48 bytes a move.
///////////////////////////////////////////////////////////////////////////////

class CStyleStorage
{
public:
    CStyleStorage(int nStyle, BOOL bUseDefault, const CExoString& sSoundSet);
    ~CStyleStorage();

    int LoadMoveArrayImage(unsigned char* pImage);
    BOOL GetMoveExists(int nMove);
    BOOL CalculateComboDescriptionWithPrerequisites(int);
    BOOL CalculateExistentComboDescriptionWithPrerequisites(int);
    BOOL DumpMoveArrayImage(const char*);
    CMoveStorage* GetMoveByExistentIndex(int);
    int GetNumExistentMoves();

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
    CStyleAnimStorage* GetAnimStorage() { return m_pAnimStorage; }
    int GetNumMoves() { return m_nNumMoves; }
    // PC 0x00436700
    CMoveStorage* GetMove(int nMove)
    {
        EXOASSERT(nMove >= 0 && nMove < m_nNumMoves);
        return &m_pMoves[nMove];
    }

    CMoveStorage* m_pMoves;           // +0
    int m_nNumMoves;                        // +4
    int m_nStyle;                           // +8
    CStyleAnimStorage* m_pAnimStorage;      // +12
    CExoString m_sSoundSet;                 // +16
    BOOL m_bUseDefault;                      // +28
};

void GetStyleStorageFileName(int nStyle, CExoString& sFileName);
void DumpStyleArrayImages(char* sArguments);

// Columns of a style's move table (*mv.2da)
#define STYLEMOVE_COLUMN_NAME_REF               1
#define STYLEMOVE_COLUMN_DESC_REF               2
#define STYLEMOVE_COLUMN_DESC_COMBO             3
#define STYLEMOVE_COLUMN_PREREQ_CHOICES         4
#define STYLEMOVE_COLUMN_PRE_MOVE               5
#define STYLEMOVE_COLUMN_MOVE                   6
#define STYLEMOVE_COLUMN_ANIM_NUMBER            7
#define STYLEMOVE_COLUMN_HEA_COST               8
#define STYLEMOVE_COLUMN_CHI_COST               9
#define STYLEMOVE_COLUMN_FOC_COST               10
#define STYLEMOVE_COLUMN_DRU_COST               11
#define STYLEMOVE_COLUMN_BACKUP_MOVE            12
#define STYLEMOVE_COLUMN_CHI_QUANTA_COST        13

#endif
