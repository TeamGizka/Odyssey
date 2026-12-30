#ifndef _CMOVESTORAGE_H_
#define _CMOVESTORAGE_H_

// The previous move of a move that starts a chain
#define MOVE_ANY                        200

///////////////////////////////////////////////////////////////////////////////
//  CMoveStorage
//
//  One move of a style (48 bytes): the move array image row.
///////////////////////////////////////////////////////////////////////////////

class CMoveStorage
{
public:
    CMoveStorage();
    int CalculateDescCombo();
    void SetNameStrRef(int nValue) { m_nNameStrRef = nValue; }
    void SetDescStrRef(int nValue) { m_nDescStrRef = nValue; }
    void SetPreviousMove(int nValue) { m_nPreviousMove = nValue; }
    void SetPrereqChoices(unsigned long nValue) { m_nPrereqChoices = nValue; }
    void SetInput(int nValue) { m_nInput = nValue; }
    void SetAnimation(int nValue) { m_nAnimation = nValue; }
    void SetHealthCost(int nValue) { m_nHealthCost = nValue; }
    void SetChiCost(int nValue) { m_nChiCost = nValue; }
    void SetFocusCost(int nValue) { m_nFocusCost = nValue; }
    void SetDrunkCost(int nValue) { m_nDrunkCost = nValue; }
    void SetBackupMove(int nValue) { m_nBackupMove = nValue; }
    void SetChiQuantaCost(int nValue) { m_nChiQuantaCost = nValue; }
    int m_nNameStrRef;                      // +0
    int m_nDescStrRef;                      // +4
    int GetAnimation() { return m_nAnimation; }
    int GetPreviousMove() { return m_nPreviousMove < 0 ? MOVE_ANY : m_nPreviousMove; }
    int m_nPreviousMove;                    // +8, -1 when it starts a chain
    unsigned long m_nPrereqChoices;              // +12, the learned-move bit it needs
    int m_nInput;                           // +16, the button combination (0x100, 0x101...)
    int m_nAnimation;                       // +20
    int m_nHealthCost;                      // +24
    int m_nChiCost;                         // +28
    int m_nFocusCost;                       // +32
    int m_nDrunkCost;                       // +36
    int m_nBackupMove;                      // +40
    int m_nChiQuantaCost;                     // +44
};

#endif
