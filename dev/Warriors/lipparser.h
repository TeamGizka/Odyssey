#ifndef _LIPPARSER_H_
#define _LIPPARSER_H_

#include "genparser.h"

///////////////////////////////////////////////////////////////////////////////
//  CLipParser
//
//  Reads the lip movements that go with a voice line, as text or packed
//  (24 bytes).
///////////////////////////////////////////////////////////////////////////////

#define LIP_NUM_VISEMES         15
#define LIP_NUM_TOP_WEIGHTS     3
#define LIP_FRAME_BYTES         9
#define LIP_FRAME_FLOATS        7

class CLipParser : public CGenParser
{
public:
    BOOL LoadBinaryLipFile(char* pData);
    BOOL LoadRawLipFile(char* pStart, char* pEnd);
    char* GetLine(const char* pStart, const char* pEnd, int& nLength);
    void GetTopWeights(float* pfWeights, unsigned char* pnTop);

    float m_fLength;                        // +0
    int m_nReserved4;                       // +4, not named yet
    int m_nStartFrame;                      // +8
    int m_nEndFrame;                        // +12
    unsigned char* m_pVisemes;              // +16, LIP_FRAME_BYTES each frame
    float* m_pHeadMoves;                    // +20, LIP_FRAME_FLOATS each frame
};

#endif
