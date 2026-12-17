#ifndef _HEXGRIDPARSER_H_
#define _HEXGRIDPARSER_H_

class CGrid;
class CGridPatch;

///////////////////////////////////////////////////////////////////////////////
//  CHexGridParser
//
//  Reads the hex grid of an area (HEX): its path costs and its state patches.
///////////////////////////////////////////////////////////////////////////////

class CHexGridParser
{
public:
    static int GetHexGridCosts(const char* pStart, const char* pEnd, unsigned char* pCosts, int nCells);
    static int LoadStatePatch(const char* pStart, const char* pEnd, int& nPatch, CGridPatch* pPatch);
    static int GetHexGridPatches(const char* pStart, const char* pEnd);
    static int LoadHexGrid(CGrid* pGrid, const char* pStart, const char* pEnd);
};

#endif
