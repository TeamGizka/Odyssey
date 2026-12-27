#ifndef _CINPUTTYPEMANAGER_H_
#define _CINPUTTYPEMANAGER_H_

///////////////////////////////////////////////////////////////////////////////
//  cinputtypemanager.h
//
//  Who takes the input: each manager pushes its input type while it lives.
//  The declaration the interface needs.
///////////////////////////////////////////////////////////////////////////////

enum eInputType
{
    INPUT_TYPE_GUI = 0,
    INPUT_TYPE_GAME = 1,
    INPUT_TYPE_MINIGAME = 3,            // inferred: the minigame holds the input
    INPUT_TYPE_RESERVED4 = 4,           // not named yet
    INPUT_TYPE_RESERVED5 = 5,           // not named yet
    INPUT_TYPE_TRANSITION = 6           // inferred: the camera transitions hold the input
};

// What CAppBase::SetInputClass takes.
enum eInputClass
{
    INPUT_CLASS_GAME = 0,
    INPUT_CLASS_GUI = 1,
    INPUT_CLASS_MINIGAME = 2,
    INPUT_CLASS_RESERVED3 = 3,          // not named yet
    INPUT_CLASS_TRANSITION = 4,
    INPUT_CLASS_NONE = 5,
    INPUT_CLASS_RESERVED6 = 6           // not named yet
};

struct CInputData
{
    eInputType m_nInputType;            // +0
    int m_nID;                          // +4
};

class CInputTypeManager
{
public:
    CInputTypeManager(eInputType nInputType);
    ~CInputTypeManager();

    void SetInputClass();
    void FinalClean();

    int m_nID;

    static int m_nNextID;
    static CExoArrayList<CInputData> m_DataArray;
};

#endif
