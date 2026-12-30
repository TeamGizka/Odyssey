//
//
//
//
//

#include "exobase.h"
#include "resgff.h"
#include "../Math3D/math3d.h"
#include "scriptclasses.h"

// PC 0x004784C0
CScriptLocation::CScriptLocation()
{
    m_oidArea = -1;
}

CScriptLocation::~CScriptLocation()
{
}

// PC 0x004784E0
void CScriptLocation::CopyScriptLocation(CScriptLocation* pLocation)
{
    if (pLocation != NULL)
    {
        m_oidArea = pLocation->m_oidArea;
        m_vOrientation = pLocation->m_vOrientation;
        m_vPosition = pLocation->m_vPosition;
    }
}

// PC 0x00478520
BOOL CScriptLocation::LoadLocation(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    Vector vOrientation;
    Vector vPosition;

    m_oidArea = pRes->ReadFieldDWORD(pStruct, "Area", bSuccess);
    vOrientation.x = pRes->ReadFieldFLOAT(pStruct, "OrientationX", bSuccess);
    vOrientation.y = pRes->ReadFieldFLOAT(pStruct, "OrientationY", bSuccess);
    vOrientation.z = pRes->ReadFieldFLOAT(pStruct, "OrientationZ", bSuccess);
    m_vOrientation = vOrientation;
    vPosition.x = pRes->ReadFieldFLOAT(pStruct, "PositionX", bSuccess);
    vPosition.y = pRes->ReadFieldFLOAT(pStruct, "PositionY", bSuccess);
    vPosition.z = pRes->ReadFieldFLOAT(pStruct, "PositionZ", bSuccess);
    m_vPosition = vPosition;
    return TRUE;
}

// PC 0x00478610
BOOL CScriptLocation::SaveLocation(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldDWORD(pStruct, m_oidArea, "Area", 0);
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.x, "OrientationX", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.y, "OrientationY", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.z, "OrientationZ", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.x, "PositionX", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.y, "PositionY", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.z, "PositionZ", 0.0f);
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
