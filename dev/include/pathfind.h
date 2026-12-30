#ifndef PATHFIND_H
#define PATHFIND_H

#include "../Shared/Math/Vector.h"

class PathRequest
{
public:
    PathRequest();
    ~PathRequest();

    unsigned char  m_aRequestLimits[16];
    Math::Vector3f m_vBlockPosition;
    unsigned char  m_aRequestData[32];
    bool           m_bBlocking;
    float          m_fBlockRadius;
    unsigned char* m_pBlockBits;
    unsigned char  m_nBlockBitsSize;
    unsigned char  m_aBlockFlags[3];
};

class Path
{
public:
    void Clear();
};

#endif
