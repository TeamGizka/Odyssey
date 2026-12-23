///////////////////////////////////////////////////////////////////////////////
//  lipparser.cpp
//
//  Reads the lip movements that go with a voice line.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include "exobase.h"
#include "lipparser.h"

// PC 0x00475640
int CLipParser::LoadBinaryLipFile(char* pData)
{
    m_fLength = *(float*)pData;
    pData += sizeof(float);
    m_nReserved4 = *(int*)pData;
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

// PC 0x004756E0
void CLipParser::GetTopWeights(float* pfWeights, unsigned char* pnTop)
{
    float pfSorted[LIP_NUM_VISEMES];
    unsigned char pnOrder[LIP_NUM_VISEMES];

    for (int i = 0; i < LIP_NUM_VISEMES; i++)
    {
        pfSorted[i] = pfWeights[i];
    }
    for (int i = 0; i < LIP_NUM_VISEMES; i++)
    {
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

// PC 0x004758C0
int CLipParser::LoadRawLipFile(char* pStart, char* pEnd)
{
    int nLength = 0;
    int nFrame;
    float pfWeights[LIP_NUM_VISEMES];
    unsigned char pnTop[LIP_NUM_TOP_WEIGHTS];
    float fBlink;
    float fSquint;
    float fBrowLeft;
    float fBrowRight;
    float fEyeX;
    float fEyeY;
    float fHeadX;
    float fHeadY;
    float fHeadZ;
    float fGazeX;
    float fGazeY;

    if (pStart)
    {
        int nFrameRate;
        int nReserved;
        char* pLine = GetLine(pStart, pEnd, nLength);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        sscanf(pLine, "%f", &m_fLength);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        sscanf(pLine, "%d", &nFrameRate);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        sscanf(pLine, "%d", &nReserved);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        sscanf(pLine, "%d %d %d", &m_nReserved4, &m_nStartFrame, &m_nEndFrame);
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
                   &pfWeights[12], &pfWeights[13], &pfWeights[14], &fBlink, &fSquint, &fBrowLeft, &fBrowRight,
                   &fEyeX, &fEyeY, &fHeadX, &fHeadY, &fHeadZ, &fGazeX, &fGazeY);
            GetTopWeights(pfWeights, pnTop);
            for (int j = 0; j < LIP_NUM_TOP_WEIGHTS; j++)
            {
                int nTop = pnTop[j];
                m_pVisemes[nViseme] = (unsigned char)((nTop + 6.0f) * 10.625f);
                m_pVisemes[nViseme + 1] = (unsigned char)(pfWeights[nTop] * 255.0f);
                nViseme += 2;
            }
            m_pVisemes[nViseme++] = (unsigned char)(fBlink * 255.0f);
            m_pVisemes[nViseme++] = (unsigned char)(fSquint * 255.0f);
            m_pVisemes[nViseme++] = (unsigned char)(((fBrowLeft + fBrowRight) * 0.5f) * 255.0f);
            m_pHeadMoves[nHead++] = fHeadX;
            m_pHeadMoves[nHead++] = fEyeX;
            m_pHeadMoves[nHead++] = fEyeY;
            m_pHeadMoves[nHead++] = fHeadY;
            m_pHeadMoves[nHead++] = fGazeX;
            m_pHeadMoves[nHead++] = fHeadZ;
            m_pHeadMoves[nHead++] = fGazeY;
        }
    }
    return TRUE;
}
