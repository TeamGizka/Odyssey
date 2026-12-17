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
    INPUT_TYPE_MINIGAME = 3,            // inferred: the minigame holds the input
    INPUT_TYPE_TRANSITION = 6           // inferred: the camera transitions hold the input
};

class CInputTypeManager
{
public:
    CInputTypeManager(eInputType nInputType);
    ~CInputTypeManager();

    void SetInputClass();

    int m_nID;
};

#endif
