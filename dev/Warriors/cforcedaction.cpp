///////////////////////////////////////////////////////////////////////////////
//  cforcedaction.cpp
//
//  An action an area forces on a creature, kept until it can run.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "resgff.h"
#include "cforcedaction.h"

// PC 0x00456BB0
CForcedAction::CForcedAction()
{
    m_nActionId = 0;
    m_nGroupId = 0;
    m_oidTargetArea = -1;
    m_oidTargetObject = -1;
}

// PC 0x00456BD0
BOOL CForcedAction::SaveForcedAction(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldDWORD(pStruct, m_nActionId, "ActionId", 0);
    pRes->WriteFieldWORD(pStruct, m_nGroupId, "GroupId", 0);
    pRes->WriteFieldDWORD(pStruct, m_oidTargetArea, "Target_Area", 0);
    pRes->WriteFieldDWORD(pStruct, m_oidTargetObject, "Target_Object", 0);
    pRes->WriteFieldFLOAT(pStruct, m_vTargetLocation.m_fX, "Target_LocX", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vTargetLocation.m_fY, "Target_LocY", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vTargetLocation.m_fZ, "Target_LocZ", 0.0f);
    return TRUE;
}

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
// PC 0x00456CC0
BOOL CForcedAction::LoadForcedAction(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;

    m_nActionId = pRes->ReadFieldDWORD(pStruct, "ActionId", bSuccess, 0);
    m_nGroupId = pRes->ReadFieldWORD(pStruct, "GroupId", bSuccess, 0);
    m_oidTargetArea = pRes->ReadFieldDWORD(pStruct, "Target_Area", bSuccess, 0);
    m_oidTargetObject = pRes->ReadFieldDWORD(pStruct, "Target_Object", bSuccess, 0);
    m_vTargetLocation.m_fX = pRes->ReadFieldFLOAT(pStruct, "Target_LocX", bSuccess, 0.0f);
    m_vTargetLocation.m_fY = pRes->ReadFieldFLOAT(pStruct, "Target_LocY", bSuccess, 0.0f);
    m_vTargetLocation.m_fZ = pRes->ReadFieldFLOAT(pStruct, "Target_LocZ", bSuccess, 0.0f);
    return TRUE;
}
