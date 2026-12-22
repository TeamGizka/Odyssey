#include "nwcanimbase.h"
#include "math3d.h"

static inline void TraceProjectileOrientation();
static inline void TraceProjectileAnimation();
#define NWCANIMBASEPROJECTILE_TRACE() TraceProjectileOrientation()
// PC 0x006EA6A0  Xbox 0x001244A0
BOOL CSWCAnimBaseProjectile::SetOrientation(const Vector& vFacing)
{
    NWCANIMBASEPROJECTILE_TRACE();
    if (m_pModel == 0)
    {
        return FALSE;
    }
    if (vFacing.m_fX * vFacing.m_fX + vFacing.m_fY * vFacing.m_fY +
            vFacing.m_fZ * vFacing.m_fZ <=
        0.00001f)
    {
        return FALSE;
    }

    Vector vNormalized = normalize(vFacing);
    m_pModel->SetOrientation(
        YawPitchRoll(Yaw(vNormalized), Pitch(vNormalized), 0.0f));
    return TRUE;
}
// PC 0x006EA470  Xbox 0x00124250
CSWCAnimBaseProjectile::CSWCAnimBaseProjectile()
{
    m_nAnimationType = 7;
}
// PC 0x006EA490  Xbox 0x00124270
CSWCAnimBaseProjectile::~CSWCAnimBaseProjectile()
{
    UnloadModel();
}
// PC 0x006EA4E0  Xbox 0x001242C0
BOOL CSWCAnimBaseProjectile::LoadModel(const CResRef& sResRef,
                                       unsigned char nType)
{
    char sModel[20];

    sResRef.CopyToString(sModel);
    m_pModel = static_cast<Gob*>(NewCAurObject(sModel, "projectile", 0, 0));
    if (m_pModel == 0)
    {
        return FALSE;
    }

    m_resLoadedModel = sResRef;
    m_bPaletteReplaced = FALSE;
    return TRUE;
}
// PC 0x006EA550  Xbox 0x00124340
BOOL CSWCAnimBaseProjectile::SetAnimation(unsigned short nAnimation,
                                          float fSpeed, int nFlags, float fBlend)
{
    if (fSpeed == 0.0f)
    {
        fSpeed = 1.0f;
    }

    switch (nAnimation)
    {
    case 0:
        m_pModel->PlayAnimation("default", fSpeed, nFlags, fBlend);
        return TRUE;
    case 1:
        m_pModel->PlayAnimation("travel01", fSpeed, nFlags, fBlend);
        return TRUE;
    case 2:
        m_pModel->PlayAnimation("impact01", fSpeed, nFlags | 1, fBlend);
        return TRUE;
    case 3:
        m_pModel->PlayAnimation("throwout", fSpeed, nFlags, fBlend);
        return TRUE;
    case 4:
        m_pModel->PlayAnimation("throwback", fSpeed, nFlags, fBlend);
        return TRUE;
    default:
        m_pModel->PlayAnimation("", 1.0f, 0, fBlend);
        return TRUE;
    }
}

static inline void TraceProjectileOrientation()
{
    TraceProjectileAnimation();
}

static inline void TraceProjectileAnimation()
{
}
