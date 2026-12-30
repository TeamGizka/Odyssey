#ifndef _CSTYLESTORAGE_H_
#define _CSTYLESTORAGE_H_

#include "exobase.h"
#include "cmovestorage.h"

class CStyleAnimStorage;

//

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

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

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

    BOOL LoadMoveArrayImage(unsigned char* pImage);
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

BOOL GetStyleStorageFileName(int nStyle, CExoString& sFileName);
char* DumpStyleArrayImages(char* sArguments);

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
