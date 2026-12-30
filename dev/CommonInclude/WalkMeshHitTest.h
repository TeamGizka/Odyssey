#ifndef _WALKMESHHITTEST_H_
#define _WALKMESHHITTEST_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  The materials a walk test is made against
///////////////////////////////////////////////////////////////////////////////

enum
{
    WALKMESH_CHECK_WALKABLE = 0,
    WALKMESH_CHECK_NOT_WALKABLE = 1,
    WALKMESH_CHECK_LINE_OF_SIGHT = 2,
    WALKMESH_CHECK_DRIVABLE = 3,
    WALKMESH_CHECK_NOT_DRIVABLE = 4,
    WALKMESH_CHECK_ALL = 5,
    WALKMESH_CHECK_NONE = 6,
    WALKMESH_CHECK_NOT_LINE_OF_SIGHT = 7
};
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
// PC 0x0040EDA0
inline int GetOppositeWalkMeshCheck(int nCheckType)
{
    switch (nCheckType)
    {
        case WALKMESH_CHECK_WALKABLE:
            return WALKMESH_CHECK_NOT_WALKABLE;
        case WALKMESH_CHECK_NOT_WALKABLE:
            return WALKMESH_CHECK_WALKABLE;
        case WALKMESH_CHECK_LINE_OF_SIGHT:
            return WALKMESH_CHECK_NOT_LINE_OF_SIGHT;
        case WALKMESH_CHECK_DRIVABLE:
            return WALKMESH_CHECK_NOT_DRIVABLE;
        case WALKMESH_CHECK_NOT_DRIVABLE:
            return WALKMESH_CHECK_DRIVABLE;
        case WALKMESH_CHECK_ALL:
            return WALKMESH_CHECK_NONE;
        case WALKMESH_CHECK_NONE:
            return WALKMESH_CHECK_ALL;
        default:
            EXOASSERTMSG(FALSE, "bad walkmesh material mask");
            return WALKMESH_CHECK_WALKABLE;
    }
}

// The lowest root of a quadratic equation between zero and the largest root
BOOL GetLowestRoot(float fA, float fB, float fC, float fMaxRoot, float* pfRoot);

#endif
