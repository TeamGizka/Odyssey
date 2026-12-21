///////////////////////////////////////////////////////////////////////////////
//  artplaceablemeshparser.cpp
//
//  Reads the walk meshes of the states of a placeable (PWK).
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <string.h>
#include "artplaceablemeshparser.h"
#include "artplaceablemesh.h"

#define PWK_VERSION                 "PWK v1.0"
#define PWK_VERSION_LENGTH          8
#define PWK_STATES                  "States"
#define PWK_STATES_LENGTH           6

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00404500
int CArtPlaceableMeshParser::LoadMeshText(CArtPlaceableMesh* pMesh, unsigned char* pData, unsigned long nDataSize)
{
    int nLength;
    const char* pEnd = (const char*)pData + nDataSize;
    const char* pLine = GetLine((const char*)pData, pEnd, nLength);
    if (pLine == NULL || strncmp(pLine, PWK_VERSION, PWK_VERSION_LENGTH) != 0)
    {
        EXOWARNING(FALSE, "The PWK version does not match the expected one or this is not a PWK file.");
        return FALSE;
    }
    m_pMesh = pMesh;
    pLine = GetLine(pLine + nLength, pEnd, nLength);
    if (pLine && strncmp(pLine, PWK_STATES, PWK_STATES_LENGTH) == 0)
    {
        if (atol(pLine + PWK_STATES_LENGTH) == m_pMesh->m_nMeshes)
            return LoadStates(pLine + nLength, pEnd);
        return FALSE;
    }
    return TRUE;
}
