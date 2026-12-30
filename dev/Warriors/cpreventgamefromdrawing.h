#ifndef _CPREVENTGAMEFROMDRAWING_H_
#define _CPREVENTGAMEFROMDRAWING_H_

//
//
//
//
//
//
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
