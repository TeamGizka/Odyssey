///////////////////////////////////////////////////////////////////////////////
//  scriptclasses.cpp
//
//  The structures the scripts handle through the virtual machine.
///////////////////////////////////////////////////////////////////////////////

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

    m_oidArea = pRes->ReadFieldDWORD(pStruct, "Area", bSuccess, 0);
    vOrientation.m_fX = pRes->ReadFieldFLOAT(pStruct, "OrientationX", bSuccess, 0.0f);
    vOrientation.m_fY = pRes->ReadFieldFLOAT(pStruct, "OrientationY", bSuccess, 0.0f);
    vOrientation.m_fZ = pRes->ReadFieldFLOAT(pStruct, "OrientationZ", bSuccess, 0.0f);
    m_vOrientation = vOrientation;
    vPosition.m_fX = pRes->ReadFieldFLOAT(pStruct, "PositionX", bSuccess, 0.0f);
    vPosition.m_fY = pRes->ReadFieldFLOAT(pStruct, "PositionY", bSuccess, 0.0f);
    vPosition.m_fZ = pRes->ReadFieldFLOAT(pStruct, "PositionZ", bSuccess, 0.0f);
    m_vPosition = vPosition;
    return TRUE;
}

// PC 0x00478610
BOOL CScriptLocation::SaveLocation(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldDWORD(pStruct, m_oidArea, "Area", 0);
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fX, "OrientationX", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fY, "OrientationY", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fZ, "OrientationZ", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fX, "PositionX", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fY, "PositionY", 0.0f);
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fZ, "PositionZ", 0.0f);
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
