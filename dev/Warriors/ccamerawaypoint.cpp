///////////////////////////////////////////////////////////////////////////////
//  ccamerawaypoint.cpp
//
//  A place in an area a static camera looks from.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "resgff.h"
#include "ccamerawaypoint.h"

#define CAMERAWAYPOINT_DEFAULT_FIELD_OF_VIEW    45.0f

// PC 0x004B5D60
CCameraWaypoint::CCameraWaypoint()
{
    m_fFieldOfView = CAMERAWAYPOINT_DEFAULT_FIELD_OF_VIEW;
    m_fMicDistance = 0.0f;
    SetParents();
}

// PC 0x004FE940
void CCameraWaypoint::Clean()
{
    CGameObject::Clean();
}

// PC 0x004FE950
void CCameraWaypoint::Init()
{
    CGameObject::Init();
}

// PC 0x004B5DE0
BOOL CCameraWaypoint::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;
    if (!CGameObject::Load(pRes, pStruct))
    {
        return FALSE;
    }
    m_fFieldOfView = pRes->ReadFieldFLOAT(pStruct, "FieldOfView", bSuccess, 0.0f);
    m_fMicDistance = pRes->ReadFieldFLOAT(pStruct, "MicDistance", bSuccess, 0.0f);
    return TRUE;
}

// PC 0x004B5E50
BOOL CCameraWaypoint::Save(CResGFF* pRes, CResStruct* pStruct)
{
    if (!CGameObject::Save(pRes, pStruct))
    {
        return FALSE;
    }
    float fFieldOfView = m_fFieldOfView;
    if (fFieldOfView)
    {
        pRes->WriteFieldFLOAT(pStruct, fFieldOfView, "FieldOfView");
    }
    float fMicDistance = m_fMicDistance;
    if (fMicDistance == 0.0f)
    {
        return TRUE;
    }
    return pRes->WriteFieldFLOAT(pStruct, fMicDistance, "MicDistance");
}

void CCameraWaypoint::CreateStaticCResObject()
{
}
