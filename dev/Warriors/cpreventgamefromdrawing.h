#ifndef _CPREVENTGAMEFROMDRAWING_H_
#define _CPREVENTGAMEFROMDRAWING_H_

///////////////////////////////////////////////////////////////////////////////
//  CPreventGameFromDrawing
//
//  Held by a panel that stops the game being drawn behind it; the count says
//  whether any panel does.
///////////////////////////////////////////////////////////////////////////////
class CPreventGameFromDrawing
{
public:
    CPreventGameFromDrawing()
    {
        ++m_nReferences;
    }
    virtual ~CPreventGameFromDrawing()
    {
        --m_nReferences;
    }

    static int m_nReferences;
};

#endif
