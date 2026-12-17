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
    int GetHexGridCosts(const char* pStart, const char* pEnd, unsigned char* pCosts, int nCells);
    int LoadStatePatch(const char* pStart, const char* pEnd, int& nPatch, CGridPatch* pPatch);
    int GetHexGridPatches(const char* pStart, const char* pEnd);
    int LoadHexGrid(CGrid* pGrid, const char* pStart, const char* pEnd);
};

#endif
