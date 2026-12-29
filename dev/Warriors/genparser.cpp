///////////////////////////////////////////////////////////////////////////////
//  genparser.cpp
//
//  Reads the lines and words of a text resource held in memory.
///////////////////////////////////////////////////////////////////////////////

#include "genparser.h"
#include <stdlib.h>

// PC 0x00474D90
char* CGenParser::GetLine(const char* pStart, const char* pEnd, int& nLength)
{
    int nCount = 0;
    char* pLine = (char*)pStart;
    if (pLine >= pEnd)
    {
        return NULL;
    }
    while (*pLine == '\t' || *pLine == ' ' || *pLine == '\n' || *pLine == '\r' || *pLine == '\0')
    {
        pLine++;
        if (pLine >= pEnd)
        {
            return NULL;
        }
    }
    if (pLine >= pEnd)
    {
        return NULL;
    }
    char* pChar = pLine;
    do
    {
        if (*pChar == '\r' || *pChar == '\n' || *pChar == '\0')
        {
            break;
        }
        pChar++;
        nCount++;
    } while (pChar < pEnd);
    if (&pLine[nCount] < pEnd)
    {
        pLine[nCount] = '\0';
    }
    nLength = nCount;
    return pLine;
}

float CGenParser::ReadFloat(const char* pStart, const char* pEnd, int& nLength)
{
    nLength = 0;
    if (pStart < pEnd)
    {
        while (pStart + nLength < pEnd)
        {
            char c = pStart[nLength];
            if (c == '\t' || c == ' ' || c == '\n' || c == '\r' || c == '\0')
            {
                break;
            }
            nLength++;
        }
    }
    if (pStart + nLength < pEnd)
    {
        return (float)atof(pStart);
    }
    return -1.0f;
}

// PC 0x00474E00
unsigned char CGenParser::ReadByte(const char* pStart, const char* pEnd, int& nLength)
{
    nLength = 0;
    if (pStart < pEnd)
    {
        while (pStart + nLength < pEnd)
        {
            char c = pStart[nLength];
            if (c == '\t' || c == ' ' || c == '\n' || c == '\r' || c == '\0')
            {
                break;
            }
            nLength++;
        }
    }
    if (pStart + nLength < pEnd)
    {
        return (unsigned char)atoi(pStart);
    }
    return 0xFF;
}
