///////////////////////////////////////////////////////////////////////////////
//  cmovedata.cpp
//
//  One step of an object for the movement system.
///////////////////////////////////////////////////////////////////////////////

#include "cmovedata.h"

// PC 0x0045BDC0
BOOL CMoveData::ClearData()
{
    m_bValid = FALSE;
    m_pArea = NULL;
    m_oidSelf = CObjectId::INVALID_OID;
    m_vPosition = Vector(0.0f, 0.0f, 0.0f);
    m_vVelocity = Vector(0.0f, 0.0f, 0.0f);
    m_vDesiredPosition = Vector(0.0f, 0.0f, 0.0f);
    m_vOrientation = Vector(0.0f, 0.0f, 0.0f);
    m_vDesiredOrientation = Vector(0.0f, 0.0f, 0.0f);
    m_nMoveFlags = 0;
    m_bUseRungeKutta = FALSE;
    m_nCombatState = 0;
    m_fTime = 0.0f;
    m_fAcceleration = 0.0f;
    m_fSpinRate = 0.0f;
    m_fPersonalSpace = 0.0f;
    m_fHeight = 0.0f;
    m_fMaxVelocity = 0.0f;
    m_nBlockingMaterialMask = 1;
    m_nNonBlockingMaterialMask = 0;
    m_pPathInfo = NULL;
    m_bTestTriggers = FALSE;
    return FALSE;
}

// PC 0x0045BE90
CMoveData::CMoveData(CArea* pArea)
{
    ClearData();
    m_pArea = pArea;
}
