#ifndef _CMOVESTORAGE_H_
#define _CMOVESTORAGE_H_

//
#define MOVE_ANY                        200

//
//
//
//
//

class CMoveStorage
{
public:
    CMoveStorage();
    int CalculateDescCombo();
    void SetNameStrRef(int nNameStrRef) { m_nNameStrRef = nNameStrRef; }
    void SetDescStrRef(int nDescStrRef) { m_nDescStrRef = nDescStrRef; }
    void SetPreviousMove(int nPreviousMove) { m_nPreviousMove = nPreviousMove; }
    void SetPrereqChoices(unsigned long nPrereqChoices) { m_nPrereqChoices = nPrereqChoices; }
    void SetInput(int nInput) { m_nInput = nInput; }
    void SetAnimation(int nAnimation) { m_nAnimation = nAnimation; }
    void SetHealthCost(int nHealthCost) { m_nHealthCost = nHealthCost; }
    void SetChiCost(int nChiCost) { m_nChiCost = nChiCost; }
    void SetFocusCost(int nFocusCost) { m_nFocusCost = nFocusCost; }
    void SetDrunkCost(int nDrunkCost) { m_nDrunkCost = nDrunkCost; }
    void SetBackupMove(int nBackupMove) { m_nBackupMove = nBackupMove; }
    void SetChiQuantaCost(int nChiQuantaCost) { m_nChiQuantaCost = nChiQuantaCost; }
    int m_nNameStrRef;                      // +0
    int m_nDescStrRef;                      // +4
    int GetAnimation() { return m_nAnimation; }
    int GetPreviousMove() { return m_nPreviousMove < 0 ? MOVE_ANY : m_nPreviousMove; }
    int m_nPreviousMove;                    // +8
    unsigned long m_nPrereqChoices;         // +12
    int m_nInput;                           // +16
    int m_nAnimation;                       // +20
    int m_nHealthCost;                      // +24
    int m_nChiCost;                         // +28
    int m_nFocusCost;                       // +32
    int m_nDrunkCost;                       // +36
    int m_nBackupMove;                      // +40
    int m_nChiQuantaCost;                   // +44
};

#endif
