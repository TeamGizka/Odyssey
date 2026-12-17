#ifndef _RESWOK_H_
#define _RESWOK_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"

///////////////////////////////////////////////////////////////////////////////
//  _CWalkMeshHeader
//
//  The header of a binary walk mesh (WOK) resource.
///////////////////////////////////////////////////////////////////////////////

class _CWalkMeshHeader
{
public:
    char m_sVersion[8];                     // +0
    int m_nType;                            // +8
    Vector m_avRelativeUsePoints[2];        // +12
    Vector m_avAbsoluteUsePoints[2];        // +36
    Vector m_vPosition;                     // +60
    int m_nVertexCount;                     // +72
    int m_nVertexOffset;                    // +76
    int m_nFaceCount;                       // +80
    int m_nFaceOffset;                      // +84
    int m_nMaterialOffset;                  // +88
};

///////////////////////////////////////////////////////////////////////////////
//  CResWOK
//
//  A walk mesh resource.
///////////////////////////////////////////////////////////////////////////////

class CResWOK : public CRes
{
public:
    CResWOK();
    virtual ~CResWOK();

    virtual int OnResourceFreed();
    virtual int OnResourceServiced();

    unsigned char* GetWOKDataPtr() { return m_pWOKData; }
    unsigned long GetWOKSize() { return m_nWOKSize; }
    Vector GetRelativeUsePoint(int nIndex)
    {
        return m_pWOKHeader ? m_pWOKHeader->m_avRelativeUsePoints[nIndex]
                            : Vector(0.0f, 0.0f, 0.0f);
    }
    Vector GetPosition()
    {
        return m_pWOKHeader ? m_pWOKHeader->m_vPosition
                            : Vector(0.0f, 0.0f, 0.0f);
    }

    int m_bServiced;                        // +40
    unsigned long m_nWOKSize;               // +44
    unsigned char* m_pWOKData;              // +48
    _CWalkMeshHeader* m_pWOKHeader;         // +52
};

#endif
