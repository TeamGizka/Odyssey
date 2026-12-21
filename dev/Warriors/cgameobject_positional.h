#ifndef _CGAMEOBJECT_POSITIONAL_H_
#define _CGAMEOBJECT_POSITIONAL_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CGameObject;
class CArea;
class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CGameObject_Positional
//
//  The position and orientation part of a game object.
///////////////////////////////////////////////////////////////////////////////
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

class CGameObject_Positional
{
public:
    CGameObject* m_pParent;
    Vector m_vPosition;
    Vector m_vOrientation;
    Vector m_vLastPosition;

    CGameObject_Positional();

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    void SetPosition(const Vector& vPosition);
    void SetPositionWithHeightCheck(const Vector& vPosition, CArea* pArea);

    const Vector& GetPosition() const
    {
        return m_vPosition;
    }

    const Vector& GetOrientation() const
    {
        return m_vOrientation;
    }

    const Vector& GetLastPosition() const
    {
        return m_vLastPosition;
    }
    // PC 0x00418670
    void SetOrientation(const Vector& vOrient)
    {
        if (!IsNan(vOrient))
        {
            m_vOrientation = vOrient;
        }
        else
        {
            m_vOrientation = yaxis; EXOASSERTMSG(FALSE, "vOrient == Nan passed into CCreature::SetOrientation");
        }
    }
};

#endif
