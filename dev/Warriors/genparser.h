#ifndef _GENPARSER_H_
#define _GENPARSER_H_

//
//
//
//
//

class CGenParser
{
public:
    char* GetLine(const char* pStart, const char* pEnd, int& nLength);
    unsigned char ReadByte(const char* pStart, const char* pEnd, int& nLength);
    float ReadFloat(const char* pStart, const char* pEnd, int& nLength);
};

#endif
