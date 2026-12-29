///////////////////////////////////////////////////////////////////////////////
//  scriptclasses.cpp
//
//  The structures the scripts handle through the virtual machine.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "resgff.h"
#include "../Math3D/math3d.h"
#include "cscriptlocation.h"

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
    unsigned long oidArea = m_oidArea;
    if (oidArea)
    {
        pRes->WriteFieldDWORD(pStruct, oidArea, "Area");
    }
    float fOrientationX = m_vOrientation.m_fX;
    if (fOrientationX)
    {
        pRes->WriteFieldFLOAT(pStruct, fOrientationX, "OrientationX");
    }
    float fOrientationY = m_vOrientation.m_fY;
    if (fOrientationY)
    {
        pRes->WriteFieldFLOAT(pStruct, fOrientationY, "OrientationY");
    }
    float fOrientationZ = m_vOrientation.m_fZ;
    if (fOrientationZ)
    {
        pRes->WriteFieldFLOAT(pStruct, fOrientationZ, "OrientationZ");
    }
    float fPositionX = m_vPosition.m_fX;
    if (fPositionX)
    {
        pRes->WriteFieldFLOAT(pStruct, fPositionX, "PositionX");
    }
    float fPositionY = m_vPosition.m_fY;
    if (fPositionY)
    {
        pRes->WriteFieldFLOAT(pStruct, fPositionY, "PositionY");
    }
    float fPositionZ = m_vPosition.m_fZ;
    if (fPositionZ)
    {
        pRes->WriteFieldFLOAT(pStruct, fPositionZ, "PositionZ");
    }
    return TRUE;
}
