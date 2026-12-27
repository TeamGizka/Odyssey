#ifndef _ARTPLACEABLEMESHPARSER_H_
#define _ARTPLACEABLEMESHPARSER_H_

#include "exobase.h"
#include "genparser.h"

class CArtPlaceableMesh;

///////////////////////////////////////////////////////////////////////////////
//  CArtPlaceableMeshParser
//
//  Reads the text of a PWK: the walk mesh and walk-to points of each state.
///////////////////////////////////////////////////////////////////////////////

class CArtPlaceableMeshParser : public CGenParser
{
public:
    int LoadMeshText(CArtPlaceableMesh* pMesh, unsigned char* pData, unsigned long nDataSize);
    BOOL LoadStates(const char* pStart, const char* pEnd);
    const char* LoadWalkToPoints(const char* pLine, const char* pEnd, int& nLength, int nState);

    CArtPlaceableMesh* m_pMesh;             // +0
};

#endif
