///////////////////////////////////////////////////////////////////////////////
//  cgameobject_positional.cpp
//
//  The position and orientation part of a game object.
///////////////////////////////////////////////////////////////////////////////

#include "cgameobject.h"
#include "resgff.h"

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
// CGameObject_Positional::SetPositionWithHeightCheck (0x004E27D0) is written with the campaign and area classes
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
