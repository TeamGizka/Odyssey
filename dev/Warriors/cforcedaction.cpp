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
    unsigned long nActionId = m_nActionId;
    if (nActionId)
    {
        pRes->WriteFieldDWORD(pStruct, nActionId, "ActionId");
    }
    unsigned short nGroupId = m_nGroupId;
    if (nGroupId)
    {
        pRes->WriteFieldWORD(pStruct, nGroupId, "GroupId");
    }
    unsigned long oidTargetArea = m_oidTargetArea;
    if (oidTargetArea)
    {
        pRes->WriteFieldDWORD(pStruct, oidTargetArea, "Target_Area");
    }
    unsigned long oidTargetObject = m_oidTargetObject;
    if (oidTargetObject)
    {
        pRes->WriteFieldDWORD(pStruct, oidTargetObject, "Target_Object");
    }
    float fX = m_vTargetLocation.m_fX;
    if (fX)
    {
        pRes->WriteFieldFLOAT(pStruct, fX, "Target_LocX");
    }
    float fY = m_vTargetLocation.m_fY;
    if (fY)
    {
        pRes->WriteFieldFLOAT(pStruct, fY, "Target_LocY");
    }
    float fZ = m_vTargetLocation.m_fZ;
    if (fZ)
    {
        pRes->WriteFieldFLOAT(pStruct, fZ, "Target_LocZ");
    }
    return TRUE;
}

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
