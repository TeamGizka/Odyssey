#ifndef _HEXGRIDPARSER_H_
#define _HEXGRIDPARSER_H_

#include "exobase.h"
#include "genparser.h"

class CGrid;
class CGridPatch;

///////////////////////////////////////////////////////////////////////////////
//  CHexGridParser
//
//  Reads the hex grid of an area (HEX): its path costs and its state patches.
///////////////////////////////////////////////////////////////////////////////

class CHexGridParser : public CGenParser
{
public:
    const char* GetHexGridCosts(const char* pStart, const char* pEnd, unsigned char* pStarts, int nCells);
    const char* LoadStatePatch(const char* pStart, const char* pEnd, int& nLength, CGridPatch* pPatch);
    BOOL GetHexGridPatches(const char* pStart, const char* pEnd);
    BOOL LoadHexGrid(CGrid* pGrid, const char* pStart, const char* pEnd);
};

#endif
