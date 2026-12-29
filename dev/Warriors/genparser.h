#ifndef _GENPARSER_H_
#define _GENPARSER_H_

///////////////////////////////////////////////////////////////////////////////
//  CGenParser
//
//  Reads the lines and words of a text resource held in memory.
///////////////////////////////////////////////////////////////////////////////

class CGenParser
{
public:
    char* GetLine(const char* pStart, const char* pEnd, int& nLength);
    unsigned char ReadByte(const char* pStart, const char* pEnd, int& nLength);
    float ReadFloat(const char*, const char*, int&);
};

#endif
