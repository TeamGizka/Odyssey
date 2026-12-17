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
    INPUT_TYPE_GUI = 0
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
