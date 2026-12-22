#include "nwcanimbase.h"
// PC 0x006E5CE0  Xbox 0x0011E0E0
CSWCAnimBaseVisualEffect::CSWCAnimBaseVisualEffect()
{
    m_nAnimationType = 8;
}
// PC 0x006E5D00  Xbox 0x0011E100
CSWCAnimBaseVisualEffect::~CSWCAnimBaseVisualEffect()
{
    UnloadModel();
}
// PC 0x006E5D50  Xbox 0x0011E150
BOOL CSWCAnimBaseVisualEffect::LoadModel(const CResRef& sResRef,
                                         unsigned char nType)
{
    char szModel[20];

    sResRef.CopyToString(szModel);
    m_pModel = static_cast<Gob*>(NewCAurObject(szModel, "visualeffect", 0, 0));
    if (m_pModel == 0)
    {
        return FALSE;
    }

    m_resLoadedModel = sResRef;
    m_bPaletteReplaced = FALSE;
    m_pModel->DisableFog();
    return TRUE;
}
// PC 0x006E5DC0  Xbox 0x0011E1E0
CExoString CSWCAnimBaseVisualEffect::GetAnimationName(unsigned short nAnimation)
{
    switch (nAnimation)
    {
    case 0:
        return CExoString("default");
    case 1:
        return CExoString("impact");
    case 2:
        return CExoString("duration");
    case 3:
        return CExoString("cessation");
    default:
        return CExoString("");
    }
}
// PC 0x006E5E60  Xbox 0x0011E280
BOOL CSWCAnimBaseVisualEffect::SetAnimationInternal(CAurObject* pObject,
                                                    unsigned short nAnimation,
                                                    float fSpeed, int nFlags,
                                                    float fBlend)
{
    CExoString sAnimation;

    if (pObject == 0)
    {
        return FALSE;
    }

    sAnimation = GetAnimationName(nAnimation);
    if (static_cast<Gob*>(pObject)->PlayAnimation(sAnimation.CStr(), fSpeed,
                                                  nFlags, fBlend) == 0)
    {
        return FALSE;
    }

    return TRUE;
}
