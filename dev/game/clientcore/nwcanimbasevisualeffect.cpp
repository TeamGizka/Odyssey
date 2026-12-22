#include "nwcanimbase.h"
// PC 0x00756A10 GOG 0x00756820 Xbox 0x00131F40
CSWCAnimBaseVisualEffect::CSWCAnimBaseVisualEffect()
{
    m_nAnimationType = 8;
}
// PC 0x00756A30 GOG 0x00756840 Xbox 0x00131F60
CSWCAnimBaseVisualEffect::~CSWCAnimBaseVisualEffect()
{
    UnloadModel();
}
// PC 0x00756A80 GOG 0x00756890 Xbox 0x00131F80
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
// PC 0x00756AF0 GOG 0x00756900 Xbox 0x00132010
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
// PC 0x00756B90 GOG 0x007569A0 Xbox 0x001320A0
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
