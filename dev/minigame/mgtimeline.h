#ifndef _MGTIMELINE_H_
#define _MGTIMELINE_H_

#include "../Math3D/math3d.h"

// The places at the edges of the screen and inside it that the time line names
enum CMGPosition
{
    MGPOSITION_NONE = -1,
    MGPOSITION_TOP_LEFT,
    MGPOSITION_TOP_RIGHT,
    MGPOSITION_LEFT_TOP,
    MGPOSITION_LEFT_BOTTOM,
    MGPOSITION_BOTTOM_LEFT,
    MGPOSITION_BOTTOM_RIGHT,
    MGPOSITION_RIGHT_TOP,
    MGPOSITION_RIGHT_BOTTOM,
    MGPOSITION_TOP_CENTER,
    MGPOSITION_RIGHT_CENTER,
    MGPOSITION_LEFT_CENTER,
    MGPOSITION_BOTTOM_CENTER,
    MGPOSITION_INSIDE_CENTER,
    MGPOSITION_INSIDE_TOP_LEFT,
    MGPOSITION_INSIDE_TOP_CENTER,
    MGPOSITION_INSIDE_TOP_RIGHT,
    MGPOSITION_INSIDE_BOTTOM_LEFT,
    MGPOSITION_INSIDE_BOTTOM_CENTER,
    MGPOSITION_INSIDE_BOTTOM_RIGHT,
    MGPOSITION_INSIDE_RIGHT_CENTER,
    MGPOSITION_INSIDE_LEFT_CENTER,
};

#define MG_MAX_TIMELINE_EVENTS          400
#define MG_MAX_TIMELINE_POSITIONS       10

///////////////////////////////////////////////////////////////////////////////
//  CMGTimeLineEvent: one line of the time line resource (100 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGTimeLineEvent
{
public:
    bool m_bDone;                           // +0
    float m_fTime;                          // +4
    int m_nPowerUp;                         // +8
    char m_sType[6];                        // +12
    char m_sName[17];                       // +18
    int m_anPositions[MG_MAX_TIMELINE_POSITIONS];   // +36
    float m_afParameters[6];                // +76
};

///////////////////////////////////////////////////////////////////////////////
//  CMGTimeLine
//
//  What happens in a mission of the mini-game, and when (40012 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGTimeLine
{
public:
    CMGTimeLine();

    void Reset();
    void ReadFromDataBuffer(const char* pData, int nSize);
    void ReadFromResource(char* sResRef);
    int PositionFromString(char* sPosition);
    int PowerUpFromString(char* sPowerUp);
    void Update(float fDeltaTime);
    Vector GenerateTopPosition(float fFraction, float fOffset);
    static Vector GeneratePosition(int nPosition, float fOffset = 0.0f);
    void GoToTime(float);
    void ReadFromFile(char*);
    bool IsDone() { return m_nCurrentEvent >= m_nNumEvents; }

    float m_fTime;                          // +0
    int m_nCurrentEvent;                    // +4
    int m_nNumEvents;                       // +8
    CMGTimeLineEvent m_aEvents[MG_MAX_TIMELINE_EVENTS]; // +12
};

#endif
