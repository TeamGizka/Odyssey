///////////////////////////////////////////////////////////////////////////////
//  canimvisualeffect.cpp
//
//  The animated model of a visual effect.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "cobjectid.h"
#include "canimvisualeffect.h"

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

// PC 0x005011C0
CAnimBaseVisualEffect::CAnimBaseVisualEffect()
{
    m_nAnimationType = ANIMATION_TYPE_VISUALEFFECT;
}

// PC 0x005011E0
CAnimBaseVisualEffect::~CAnimBaseVisualEffect()
{
    UnloadModel(ANIMBASE_MODEL_BODY);
}

// PC 0x00501240
BOOL CAnimBaseVisualEffect::LoadModel(CResRef cResRef, unsigned char nType)
{
    char szModel[20];

    cResRef.CopyToString(szModel);
    m_pModel = (Gob*)NewCAurObject(szModel, "visualeffect", NULL, NULL, NULL);
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    m_cResRef = cResRef;
    m_pModel->DisableFog();
    return TRUE;
}
