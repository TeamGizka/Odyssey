///////////////////////////////////////////////////////////////////////////////
//  canimbasedoor.cpp
//
//  The animated model of a door.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "canimbasedoor.h"

// The animations of a door
#define ANIMATION_DOOR_OPENING1         300
#define ANIMATION_DOOR_OPENING2         301
#define ANIMATION_DOOR_CLOSING1         302
#define ANIMATION_DOOR_CLOSING2         303
#define ANIMATION_DOOR_OPENED1          305
#define ANIMATION_DOOR_OPENED2          306
#define ANIMATION_DOOR_CLOSED           307

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

BOOL CAnimBaseDoor::LoadModel(CResRef cResRef, unsigned char nType)
{
    char szModel[20];

    if (nType != ANIMBASE_MODEL_BODY)
    {
        return FALSE;
    }
    cResRef.CopyToString(szModel);
    m_pModel = (Gob*)NewCAurObject(szModel, "door", NULL, NULL, NULL);
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    m_cResRef = cResRef;
    return TRUE;
}

char* CAnimBaseDoor::GetAnimationName(unsigned short nAnimation)
{
    switch (nAnimation)
    {
    case ANIMATION_DOOR_OPENING1:
        return "opening1";
    case ANIMATION_DOOR_OPENING2:
        return "opening2";
    case ANIMATION_DOOR_CLOSING1:
        return "closing1";
    case ANIMATION_DOOR_CLOSING2:
        return "closing2";
    case ANIMATION_DOOR_OPENED1:
        return "opened1";
    case ANIMATION_DOOR_OPENED2:
        return "opened2";
    case ANIMATION_DOOR_CLOSED:
        return "closed";
    default:
        return "pause";
    }
}
