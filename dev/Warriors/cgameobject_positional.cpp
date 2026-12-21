///////////////////////////////////////////////////////////////////////////////
//  cgameobject_positional.cpp
//
//  The position and orientation part of a game object.
///////////////////////////////////////////////////////////////////////////////

#include "cgameobject.h"
#include "resgff.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"

// The height an area gives for a place without ground
#define AREA_NO_HEIGHT      -1000.0f

// PC 0x004E26C0
CGameObject_Positional::CGameObject_Positional()
{
    m_pParent = NULL;
}

// PC 0x004E26F0
BOOL CGameObject_Positional::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cPositional;
    pRes->AddStructToStruct(&cPositional, pStruct, "Positional", 0);
    pRes->WriteFieldVector(&cPositional, m_vPosition, "Position");
    if (!equal(m_vOrientation, Vector(0.0f, 0.0f, 0.0f)))
    {
        pRes->WriteFieldVector(&cPositional, m_vOrientation, "Orientation");
    }
    return TRUE;
}

// PC 0x004E2780
void CGameObject_Positional::SetPosition(const Vector& vPosition)
{
    m_vLastPosition = m_vPosition;
    m_vPosition = vPosition;

    if (m_pParent && m_pParent->GetSoundSource())
    {
        m_pParent->SoundObject_UpdateSoundSourcePosition();
    }
}

//
// PC 0x004E27D0
void CGameObject_Positional::SetPositionWithHeightCheck(const Vector& vPosition, CArea* pArea)
{
    Vector vNewPosition = vPosition;
    if (g_pAppBase->GetCampaign()->GetActiveArea() == pArea)
    {
        if (pArea)
        {
            vNewPosition.m_fZ = pArea->ComputeHeight(vNewPosition, TRUE, FALSE);
        }
        if (vNewPosition.m_fZ == AREA_NO_HEIGHT)
        {
            vNewPosition.m_fZ = m_vPosition.m_fZ;
        }
        SetPosition(vNewPosition);
    }
}
//

// PC 0x004E2860
BOOL CGameObject_Positional::Load(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cPositional;
    if (!pRes->GetStructFromStruct(&cPositional, pStruct, "Positional"))
    {
        return FALSE;
    }

    int bSuccess;
    SetPosition(pRes->ReadFieldVector(&cPositional, "Position", bSuccess, Vector(0.0f, 0.0f, 0.0f)));
    if (!bSuccess)
    {
        return FALSE;
    }
    SetOrientation(pRes->ReadFieldVector(&cPositional, "Orientation", bSuccess, Vector(0.0f, 0.0f, 0.0f)));
    return TRUE;
}
