///////////////////////////////////////////////////////////////////////////////
//  hexgridparser.cpp
//  Reads the hex grid of an area (HEX): the path cost of every cell, then
//  for each placeable the cost patches of its states.
///////////////////////////////////////////////////////////////////////////////

#include "hexgridparser.h"
#include "genparser.h"
#include "pathfind.h"
#include "artplaceable.h"
#include "cobjectstorage.h"
#include "cappbase.h"
#include "ccampaign.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// What GetHexGridCosts returns when the costs end the buffer
#define HEXGRID_END_OF_BUFFER       ((const char*)-1)

static BOOL IsHexGridSpace(char c)
{
    return c == '\t' || c == ' ' || c == '\n' || c == '\r' || c == '\0';
}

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
// PC 0x00475350
BOOL CHexGridParser::LoadHexGrid(CGrid* pGrid, const char* pStart, const char* pEnd)
{
    if (pStart != NULL)
    {
        int nLength;
        const char* pLine = GetLine(pStart, pEnd, nLength);
        if (pLine && strncmp(pLine, "HEXGRID v1.0", 12) == 0)
        {
            pLine = GetLine(pLine + nLength, pEnd, nLength);
            if (pLine && strncmp(pLine, "EdgeLength", 10) == 0)
            {
                float fEdgeLength;
                sscanf(pLine + 10, "%f", &fEdgeLength);
                pLine = GetLine(pLine + nLength, pEnd, nLength);
                if (pLine && strncmp(pLine, "StartPos", 8) == 0)
                {
                    float fStartX;
                    float fStartY;
                    sscanf(pLine + 8, "%f %f", &fStartX, &fStartY);
                    pLine = GetLine(pLine + nLength, pEnd, nLength);
                    if (pLine && strncmp(pLine, "GridWidth", 9) == 0)
                    {
                        int nWidth = atoi(pLine + 9);
                        pLine = GetLine(pLine + nLength, pEnd, nLength);
                        if (pLine && strncmp(pLine, "GridHeight", 10) == 0)
                        {
                            int nHeight = atoi(pLine + 10);
                            pLine = GetLine(pLine + nLength, pEnd, nLength);
                            if (pLine && strncmp(pLine, "Costs", 5) == 0)
                            {
                                unsigned char* pCosts = (unsigned char*)pLine;
                                pLine = GetHexGridCosts(pLine + 5, pEnd, pCosts, nWidth * nHeight);
                                if (pLine == NULL || pGrid->Init(nHeight, nWidth, fEdgeLength, fStartX, fStartY, pCosts) != TRUE)
                                {
                                    return FALSE;
                                }
                                if (pLine != HEXGRID_END_OF_BUFFER)
                                {
                                    return GetHexGridPatches(pLine, pEnd);
                                }
                                return TRUE;
                            }
                            else
                            {
                                EXOASSERTMSG(FALSE, "CHexGridParser::LoadHexGrid(): HEX parser did not find expected tag \"Costs\".");
                            }
                        }
//
//
//
                        else
                        {
                            EXOASSERTMSG(FALSE, "CHexGridParser::LoadHexGrid(): HEX parser did not find expected tag \"GridHeight\".");
                        }
                    }
//
//
//
                    else
                    {
                        EXOASSERTMSG(FALSE, "CHexGridParser::LoadHexGrid(): HEX parser did not find expected tag \"GridWidth\".");
                    }
                }
//
//
//
                else
                {
                    EXOASSERTMSG(FALSE, "CHexGridParser::LoadHexGrid(): HEX parser did not find expected tag \"StartPos\".");
                }
            }
//
//
//
            else
            {
                EXOASSERTMSG(FALSE, "CHexGridParser::LoadHexGrid(): HEX parser did not find expected tag \"EdgeLength\".");
            }
        }
//
//
//
        else
        {
            EXOASSERTMSG(FALSE, "CHexGridParser::LoadHexGrid(): The HEX version does not match the expected one or this is not a HEX file.");
        }
    }
    return FALSE;
}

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
// PC 0x00474E60
const char* CHexGridParser::GetHexGridCosts(const char* pStart, const char* pEnd, unsigned char* pStarts, int nCells)
{
    while ((pStart < pEnd && *pStart == '\t') || *pStart == ' ' || *pStart == '\n' || *pStart == '\r' || *pStart == '\0')
    {
        pStart++;
    }
    if (pStart < pEnd)
    {
        int nCell = 0;
        int nLength = 0;
        while (nCell < nCells)
        {
            if (pStart >= pEnd)
            {
                break;
            }
            if (pStarts)
            {
                pStarts[nCell] = ReadByte(pStart, pEnd, nLength);
            }
            else
            {
                ReadByte(pStart, pEnd, nLength);
            }
            nCell++;
            pStart += nLength;
            while ((pStart < pEnd && *pStart == '\t') || *pStart == ' ' || *pStart == '\n' || *pStart == '\r' || *pStart == '\0')
            {
                pStart++;
            }
        }
        if (nCell == nCells)
        {
            if (pStart >= pEnd)
            {
                return HEXGRID_END_OF_BUFFER;
            }
        }
        else
        {
            pStart = NULL;
            EXOWARNING(FALSE, "CHexGridParser::GetHexGridCosts(): Buffer underrun.");
        }
    }
    else
    {
        pStart = NULL;
        EXOWARNING(FALSE, "CHexGridParser::GetHexGridCosts(): Buffer underrun.");
    }
    return pStart;
}

// PC 0x004751B0
BOOL CHexGridParser::GetHexGridPatches(const char* pStart, const char* pEnd)
{
    BOOL bSuccess = TRUE;
    int nLength;
    const char* pLine = GetLine(pStart, pEnd, nLength);
    while (pLine && pLine != HEXGRID_END_OF_BUFFER && bSuccess)
    {
        unsigned long nUniqueId;
        CArtPlaceable* pPlaceable;
        if (sscanf(pLine, "%u", &nUniqueId) == 1)
        {
            pPlaceable = g_pAppBase->GetCampaign()->GetPlaceableByUniqueId(nUniqueId);
        }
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
        else
        {
            EXOWARNING(FALSE, "CHexGridParser::GetHexGridPatches(): Could not find placeable by the given unique id");
            pPlaceable = NULL;
        }

        pLine = GetLine(pLine + nLength, pEnd, nLength);
        if (pLine && strncmp(pLine, "StateCount", 10) == 0)
        {
            int nStates = atoi(pLine + 10);
            BOOL bPatches = pPlaceable ? pPlaceable->AllocPatches(nStates) : FALSE;
            int nState = 0;
            do
            {
                if (nState >= nStates)
                {
                    break;
                }
                CGridPatch* pPatch = (pPlaceable && bPatches) ? pPlaceable->GetPatch(nState) : NULL;
                pLine = LoadStatePatch(pLine + nLength, pEnd, nLength, pPatch);
                nState++;
                if (nState < nStates)
                {
                    nLength = 0;
                }
            } while (pLine != NULL);
            pLine = GetLine(pLine, pEnd, nLength);
            bSuccess = TRUE;
        }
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
        else
        {
            EXOWARNING(FALSE, "CHexGridParser::GetHexGridPatches(): HEX parser did not find expected tag \"StateCount\".");
            bSuccess = FALSE;
        }
    }
    return bSuccess;
}

// PC 0x00474F70
const char* CHexGridParser::LoadStatePatch(const char* pStart, const char* pEnd, int& nLength, CGridPatch* pPatch)
{
    const char* pLine = GetLine(pStart, pEnd, nLength);
    if (pLine && strncmp(pLine, "State", 5) == 0)
    {
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        if (pLine && strncmp(pLine, "GridWidth", 9) == 0)
        {
            int nWidth = atoi(pLine + 9);
            pLine = GetLine(pLine + nLength, pEnd, nLength);
            if (pLine && strncmp(pLine, "GridHeight", 10) == 0)
            {
                int nHeight = atoi(pLine + 10);
                pLine = GetLine(pLine + nLength, pEnd, nLength);
                if (pLine && strncmp(pLine, "StartCell", 9) == 0)
                {
                    int nStartCell = atoi(pLine + 9);
                    pLine = GetLine(pLine + nLength, pEnd, nLength);
                    if (pLine && strncmp(pLine, "Costs", 5) == 0)
                    {
                        if (nWidth * nHeight > 0)
                        {
                            unsigned char* pCosts;
                            if (pPatch)
                            {
                                if (!pPatch->Init(nWidth * nHeight, nWidth, nStartCell))
                                {
                                    return NULL;
                                }
                                pCosts = pPatch->m_pCosts;
                            }
                            else
                            {
                                pCosts = NULL;
                            }
                            return GetHexGridCosts(pLine + nLength, pEnd, pCosts, nWidth * nHeight);
                        }
                        return GetLine(pLine + nLength, pEnd, nLength);
                    }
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
                    else
                    {
                        EXOWARNING(FALSE, "CHexGridParser::LoadStatePatch(): HEX parser did not find expected tag \"Costs\".");
                        return NULL;
                    }
                }
//
                else
                {
                    EXOWARNING(FALSE, "CHexGridParser::LoadStatePatch(): HEX parser did not find expected tag \"StartCell\".");
                }
            }
//
//
            else
            {
                EXOWARNING(FALSE, "CHexGridParser::LoadStatePatch(): HEX parser did not find expected tag \"GridHeight\".");
                return NULL;
            }
        }
//
        else
        {
            EXOWARNING(FALSE, "CHexGridParser::LoadStatePatch(): HEX parser did not find expected tag \"GridWidth\".");
            return NULL;
        }
    }
//
    else
    {
        EXOWARNING(FALSE, "CHexGridParser::LoadStatePatch(): HEX parser did not find expected tag \"State\".");
    }
    return NULL;
}
