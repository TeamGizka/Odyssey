#include "exobase.h"
#include "resgff.h"
#include "nwsforcedaction.h"
#include "gameobjectarray.h"
// PC 0x005034D0  Xbox 0x00227730
CSWSForcedAction::CSWSForcedAction()
{
    m_nActionId = 0;
    m_nGroupId = 0;
    m_oidTargetArea = OBJECT_INVALID;
    m_oidTargetObject = OBJECT_INVALID;
}
// PC 0x004015A0
CSWSForcedAction::~CSWSForcedAction()
{
}
// PC 0x005034F0  Xbox 0x00227760
BOOL CSWSForcedAction::SaveForcedAction(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldDWORD(pStruct, m_nActionId, "ActionId");
    pRes->WriteFieldWORD(pStruct, m_nGroupId, "GroupId");
    pRes->WriteFieldDWORD(pStruct, m_oidTargetArea, "Target_Area");
    pRes->WriteFieldDWORD(pStruct, m_oidTargetObject, "Target_Object");
    pRes->WriteFieldFLOAT(pStruct, m_vTargetLocation.m_fX, "Target_LocX");
    pRes->WriteFieldFLOAT(pStruct, m_vTargetLocation.m_fY, "Target_LocY");
    pRes->WriteFieldFLOAT(pStruct, m_vTargetLocation.m_fZ, "Target_LocZ");
    return TRUE;
}
// Dead code: not in the PC executable
BOOL CSWSForcedAction::LoadForcedAction(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    m_nActionId = pRes->ReadFieldDWORD(pStruct, "ActionId", bSuccess);
    m_nGroupId = pRes->ReadFieldWORD(pStruct, "GroupId", bSuccess);
    m_oidTargetArea = pRes->ReadFieldDWORD(pStruct, "Target_Area", bSuccess);
    m_oidTargetObject = pRes->ReadFieldDWORD(pStruct, "Target_Object", bSuccess);
    m_vTargetLocation.m_fX = pRes->ReadFieldFLOAT(pStruct, "Target_LocX", bSuccess);
    m_vTargetLocation.m_fY = pRes->ReadFieldFLOAT(pStruct, "Target_LocY", bSuccess);
    m_vTargetLocation.m_fZ = pRes->ReadFieldFLOAT(pStruct, "Target_LocZ", bSuccess);
    return TRUE;
}
