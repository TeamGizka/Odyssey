///////////////////////////////////////////////////////////////////////////////
//  lipparser.cpp
//
//  Reads the lip movements that go with a voice line.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include "exobase.h"
#include "lipparser.h"
#include "../Math3D/math3d.h"

// The face and head values that follow the viseme weights on each line of a
// raw lip file.
#define LIP_RAW_BLINK           0
#define LIP_RAW_SQUINT          1
#define LIP_RAW_BROW_LEFT       2
#define LIP_RAW_BROW_RIGHT      3
#define LIP_RAW_EYE_X           4
#define LIP_RAW_EYE_Y           5
#define LIP_RAW_HEAD_X          6
#define LIP_RAW_HEAD_Y          7
#define LIP_RAW_HEAD_Z          8
#define LIP_RAW_GAZE_X          9
#define LIP_RAW_GAZE_Y          10
#define LIP_NUM_RAW_MOVES       11

// PC 0x00475640
BOOL CLipParser::LoadBinaryLipFile(char* pData)
{
    m_fLength = *(float*)pData;
    pData += sizeof(float);
    m_nFrameRate = *(int*)pData;
    pData += sizeof(int);
    m_nStartFrame = *(int*)pData;
    pData += sizeof(int);
    m_nEndFrame = *(int*)pData;
    pData += sizeof(int);
    int nFrames = m_nEndFrame - m_nStartFrame;
    int nVisemeSize = nFrames * LIP_FRAME_BYTES;
    m_pVisemes = new unsigned char[nVisemeSize];
    int nHeadSize = nFrames * LIP_FRAME_FLOATS * sizeof(float);
    m_pHeadMoves = (float*)new char[nHeadSize];
    memcpy(m_pVisemes, pData, nVisemeSize);
    pData += nVisemeSize;
    memcpy(m_pHeadMoves, pData, nHeadSize);
    return TRUE;
}

// PC 0x004758C0
BOOL CLipParser::LoadRawLipFile(char* pStart, char* pEnd)
{
    int nLength = 0;
    int nFrame;
    float pfWeights[LIP_NUM_VISEMES];
    unsigned char pnTop[LIP_NUM_TOP_WEIGHTS];
    float pfMoves[LIP_NUM_RAW_MOVES];

    if (pStart)
    {
        int nNumVisemes;
        int nNumMoves;
        char* pLine = GetLine(pStart, pEnd, nLength);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        sscanf(pLine, "%f", &m_fLength);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        sscanf(pLine, "%d", &nNumVisemes);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        sscanf(pLine, "%d", &nNumMoves);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        sscanf(pLine, "%d %d %d", &m_nFrameRate, &m_nStartFrame, &m_nEndFrame);
        int nFrames = m_nEndFrame - m_nStartFrame;
        m_pVisemes = new unsigned char[nFrames * LIP_FRAME_BYTES];
        m_pHeadMoves = (float*)new char[nFrames * LIP_FRAME_FLOATS * sizeof(float)];
        int nViseme = 0;
        int nHead = 0;
        for (int i = 0; i < nFrames; i++)
        {
            pLine = GetLine(pLine + nLength, pEnd, nLength);
            sscanf(pLine, "%d %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f",
                   &nFrame, &pfWeights[0], &pfWeights[1], &pfWeights[2], &pfWeights[3], &pfWeights[4], &pfWeights[5],
                   &pfWeights[6], &pfWeights[7], &pfWeights[8], &pfWeights[9], &pfWeights[10], &pfWeights[11],
                   &pfWeights[12], &pfWeights[13], &pfWeights[14], &pfMoves[LIP_RAW_BLINK], &pfMoves[LIP_RAW_SQUINT],
                   &pfMoves[LIP_RAW_BROW_LEFT], &pfMoves[LIP_RAW_BROW_RIGHT], &pfMoves[LIP_RAW_EYE_X],
                   &pfMoves[LIP_RAW_EYE_Y], &pfMoves[LIP_RAW_HEAD_X], &pfMoves[LIP_RAW_HEAD_Y],
                   &pfMoves[LIP_RAW_HEAD_Z], &pfMoves[LIP_RAW_GAZE_X], &pfMoves[LIP_RAW_GAZE_Y]);
            GetTopWeights(pfWeights, pnTop);
            for (int j = 0; j < LIP_NUM_TOP_WEIGHTS; j++)
            {
                int nTop = pnTop[j];
                m_pVisemes[nViseme] = (unsigned char)((nTop + 6.0f) * 10.625f);
                m_pVisemes[nViseme + 1] = (unsigned char)(pfWeights[nTop] * 255.0f);
                nViseme += 2;
            }
            m_pVisemes[nViseme++] = (unsigned char)(pfMoves[LIP_RAW_BLINK] * 255.0f);
            m_pVisemes[nViseme++] = (unsigned char)(pfMoves[LIP_RAW_SQUINT] * 255.0f);
            m_pVisemes[nViseme++] = (unsigned char)(((pfMoves[LIP_RAW_BROW_LEFT] + pfMoves[LIP_RAW_BROW_RIGHT]) * 0.5f) * 255.0f);
            m_pHeadMoves[nHead++] = pfMoves[LIP_RAW_HEAD_X];
            m_pHeadMoves[nHead++] = pfMoves[LIP_RAW_EYE_X];
            m_pHeadMoves[nHead++] = pfMoves[LIP_RAW_EYE_Y];
            m_pHeadMoves[nHead++] = pfMoves[LIP_RAW_HEAD_Y];
            m_pHeadMoves[nHead++] = pfMoves[LIP_RAW_GAZE_X];
            m_pHeadMoves[nHead++] = pfMoves[LIP_RAW_HEAD_Z];
            m_pHeadMoves[nHead++] = pfMoves[LIP_RAW_GAZE_Y];
        }
    }
    return TRUE;
}

char* CLipParser::GetLine(const char* pStart, const char* pEnd, int& nLength)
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

// PC 0x004756E0
void CLipParser::GetTopWeights(float* pfWeights, unsigned char* pnTop)
{
    float pfSorted[LIP_NUM_VISEMES];
    unsigned char pnOrder[LIP_NUM_VISEMES];

    for (int i = 0; i < LIP_NUM_VISEMES; i++)
    {
        pfSorted[i] = pfWeights[i];
        pnOrder[i] = i;
    }
    for (int i = LIP_NUM_VISEMES - 1; i >= 0; i--)
    {
        for (int j = 0; j < i; j++)
        {
            if (pfSorted[j] < pfSorted[j + 1])
            {
                float fTemp = pfSorted[j];
                pfSorted[j] = pfSorted[j + 1];
                pfSorted[j + 1] = fTemp;
                unsigned char nTemp = pnOrder[j];
                pnOrder[j] = pnOrder[j + 1];
                pnOrder[j + 1] = nTemp;
            }
        }
    }
    memcpy(pnTop, pnOrder, LIP_NUM_TOP_WEIGHTS);
}
