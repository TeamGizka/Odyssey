#include "nwcanimbase.h"
#include "swminigame.h"

#include <string.h>
// PC 0x006F64A0 GOG 0x006F6090 Xbox 0x000C5010
CAurObject* CSWCAnimBaseTW::GetModel(unsigned char nSlot)
{
    switch (nSlot)
    {
    case 252:
        return m_pWings;
    case 253:
        return m_pTail;
    default:
        return CSWCAnimBase::GetModel(nSlot);
    }
}
// PC 0x006F64D0 GOG 0x006F60C0 Xbox 0x000C5040
BOOL CSWCAnimBaseTW::LoadModel(const CResRef& sResRef, unsigned char nType)
{
    char szModel[20];

    switch (nType)
    {
    case MODEL_SLOT_MAIN:
        if (!CSWCAnimBase::LoadModel(sResRef, MODEL_SLOT_MAIN))
        {
            return FALSE;
        }
        if (m_pTail != NULL)
        {
            m_pTail->AttachToObject(m_pModel, "tail", Gob::ATTACH_NORMAL);
        }
        if (m_pWings != NULL)
        {
            m_pWings->AttachToObject(m_pModel, "wings", Gob::ATTACH_NORMAL);
        }
        break;
    case MODEL_TAIL:
        sResRef.CopyToString(szModel);
        m_pTail = NewCAurObject(szModel, "tail", 0, 0);
        if (m_pTail == NULL)
        {
            return FALSE;
        }
        m_sTailTexture = sResRef;
        m_bTailTextureChanged = FALSE;
        m_pTail->AttachToObject(m_pModel, "tail", Gob::ATTACH_NORMAL);
        break;
    case MODEL_WINGS:
        sResRef.CopyToString(szModel);
        m_pWings = NewCAurObject(szModel, "wings", 0, 0);
        if (m_pWings == NULL)
        {
            return FALSE;
        }
        m_sWingsTexture = sResRef;
        m_bWingsTextureChanged = FALSE;
        m_pWings->AttachToObject(m_pModel, "wings", Gob::ATTACH_NORMAL);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}
// PC 0x006F6610 GOG 0x006F6200 Xbox 0x000C51A0
BOOL CSWCAnimBaseTW::ReplaceTexture(const CResRef& sOld, const CResRef& sNew,
                                    BOOL bStore)
{
    char szNew[20];
    char szOld[20];

    if (m_pTail != NULL)
    {
        sOld.CopyToString(szOld);
        sNew.CopyToString(szNew);
        strlwr(szNew);
        strlwr(szOld);
        m_pTail->ReplaceTexture(szOld, szNew);
        if (bStore)
        {
            m_sTailTexture = sNew;
            m_bTailTextureChanged = FALSE;
        }
    }
    if (m_pWings != NULL)
    {
        sOld.CopyToString(szOld);
        sNew.CopyToString(szNew);
        strlwr(szNew);
        strlwr(szOld);
        m_pWings->ReplaceTexture(szOld, szNew);
        if (bStore)
        {
            m_sWingsTexture = sNew;
            m_bWingsTextureChanged = FALSE;
        }
    }
    return CSWCAnimBase::ReplaceTexture(sOld, sNew, bStore);
}
// PC 0x006F6720 GOG 0x006F6310 Xbox 0x000C52C0
BOOL CSWCAnimBaseTW::ReplaceTexture(unsigned char nModel, const CResRef& sOld,
                                    const CResRef& sNew, BOOL bStore)
{
    char szNew[20];
    char szOld[20];

    if (nModel == MODEL_TAIL)
    {
        if (m_pTail == NULL)
        {
            return FALSE;
        }
        sOld.CopyToString(szOld);
        sNew.CopyToString(szNew);
        strlwr(szOld);
        strlwr(szNew);
        m_pTail->ReplaceTexture(szOld, szNew);
        if (!bStore)
        {
            return TRUE;
        }
        m_sTailTexture = sNew;
        m_bTailTextureChanged = FALSE;
        return TRUE;
    }
    if (nModel == MODEL_WINGS)
    {
        if (m_pWings == NULL)
        {
            return FALSE;
        }
        sOld.CopyToString(szOld);
        sNew.CopyToString(szNew);
        strlwr(szOld);
        strlwr(szNew);
        m_pWings->ReplaceTexture(szOld, szNew);
        if (bStore)
        {
            m_sWingsTexture = sNew;
            m_bWingsTextureChanged = FALSE;
        }
        return TRUE;
    }
    return CSWCAnimBase::ReplaceTexture(MODEL_SLOT_MAIN, sOld, sNew, bStore);
}
// PC 0x006F6880 GOG 0x006F6470 Xbox 0x000C5450
BOOL CSWCAnimBaseTW::ReplaceTexture(unsigned char nModel, const CResRef& sOld,
                                    const CResRef& sNew, unsigned long nColor,
                                    unsigned short* pnPalette, BOOL bStore,
                                    unsigned long nPaletteStart)
{
    char szNew[20];
    char szOld[20];

    if (nModel == MODEL_TAIL)
    {
        if (m_pTail == NULL)
        {
            return FALSE;
        }
        sOld.CopyToString(szOld);
        sNew.CopyToString(szNew);
        strlwr(szOld);
        strlwr(szNew);
        m_pTail->ReplaceTexture(szOld, szNew, nColor, pnPalette, nPaletteStart);
        if (bStore)
        {
            m_sTailTexture = sNew;
            m_bTailTextureChanged = TRUE;
            m_nTailPaletteCount = (unsigned char)nColor;
            m_nTailPaletteStart = (unsigned char)nPaletteStart;
            memcpy(m_aTailPalette, &pnPalette[nPaletteStart], 2 * nColor);
        }
        return TRUE;
    }
    if (nModel == MODEL_WINGS)
    {
        if (m_pWings == NULL)
        {
            return FALSE;
        }
        sOld.CopyToString(szOld);
        sNew.CopyToString(szNew);
        strlwr(szOld);
        strlwr(szNew);
        m_pWings->ReplaceTexture(szOld, szNew, nColor, pnPalette,
                                 nPaletteStart);
        if (bStore)
        {
            m_sWingsTexture = sNew;
            m_bWingsTextureChanged = TRUE;
            m_nWingsPaletteCount = (unsigned char)nColor;
            m_nWingsPaletteStart = (unsigned char)nPaletteStart;
            memcpy(m_aWingsPalette, &pnPalette[nPaletteStart], 2 * nColor);
        }
        return TRUE;
    }
    return CSWCAnimBase::ReplaceTexture(MODEL_SLOT_MAIN, sOld, sNew, nColor, pnPalette,
                                        bStore, nPaletteStart);
}
// PC 0x006F6A50 GOG 0x006F6640 Xbox 0x000C5640
BOOL CSWCAnimBaseTW::ReplaceTexture(const CResRef& sOld, const CResRef& sNew,
                                    unsigned long nColor,
                                    unsigned short* pnPalette, BOOL bStore,
                                    unsigned long nPaletteStart)
{
    unsigned short* pnCurrentPalette;
    const CResRef* pCurrentTexture;
    char szNew[20];
    char szOld[20];

    if (m_pTail != NULL)
    {
        sOld.CopyToString(szOld);
        pCurrentTexture = &sNew;
        sNew.CopyToString(szNew);
        strlwr(szOld);
        strlwr(szNew);
        pnCurrentPalette = pnPalette;
        m_pTail->ReplaceTexture(szOld, szNew, nColor, pnPalette, nPaletteStart);
        if (bStore)
        {
            m_sTailTexture = sNew;
            m_bTailTextureChanged = TRUE;
            m_nTailPaletteCount = (unsigned char)nColor;
            m_nTailPaletteStart = (unsigned char)nPaletteStart;
            memcpy(m_aTailPalette, &pnPalette[nPaletteStart], 2 * nColor);
        }
    }
    else
    {
        pnCurrentPalette = pnPalette;
        pCurrentTexture = &sNew;
    }
    if (m_pWings != NULL)
    {
        sOld.CopyToString(szOld);
        pCurrentTexture->CopyToString(szNew);
        strlwr(szOld);
        strlwr(szNew);
        m_pWings->ReplaceTexture(szOld, szNew, nColor, pnPalette,
                                 nPaletteStart);
        if (bStore)
        {
            m_sWingsTexture = *pCurrentTexture;
            m_bWingsTextureChanged = TRUE;
            m_nWingsPaletteCount = (unsigned char)nColor;
            m_nWingsPaletteStart = (unsigned char)nPaletteStart;
            memcpy(m_aWingsPalette, &pnCurrentPalette[nPaletteStart],
                   2 * nColor);
            pnCurrentPalette = pnPalette;
            pCurrentTexture = &sNew;
        }
    }
    return CSWCAnimBase::ReplaceTexture(sOld, *pCurrentTexture, nColor,
                                        pnCurrentPalette, bStore,
                                        nPaletteStart);
}
// PC 0x006F6BF0 GOG 0x006F67E0 Xbox 0x000C57F0
BOOL CSWCAnimBaseTW::RestoreTexture()
{

    if (m_pTail != NULL && m_bTailTextureChanged)
    {
        ReplaceTexture(253, "", m_sTailTexture, m_nTailPaletteCount,
                       m_aTailPalette, FALSE, m_nTailPaletteStart);
    }
    if (m_pWings != NULL && m_bWingsTextureChanged)
    {
        ReplaceTexture(252, "", m_sWingsTexture, m_nWingsPaletteCount,
                       m_aWingsPalette, FALSE, m_nWingsPaletteStart);
    }
    return CSWCAnimBase::RestoreTexture();
}
// PC 0x006F6CB0 GOG 0x006F68A0 Xbox 0x000C58B0
BOOL CSWCAnimBaseTW::RestoreTexture(unsigned char nModel)
{
    CAurObject* pModel;

    if (nModel == MODEL_TAIL)
    {
        pModel = m_pTail;
        if (pModel != NULL)
        {
            if (m_bTailTextureChanged)
            {
                ReplaceTexture(MODEL_TAIL, "", m_sTailTexture, m_nTailPaletteCount,
                               m_aTailPalette, FALSE, m_nTailPaletteStart);
                return TRUE;
            }
            pModel->RestoreTexture();
            return TRUE;
        }
        return FALSE;
    }
    if (nModel == MODEL_WINGS)
    {
        pModel = m_pWings;
        if (pModel != NULL)
        {
            if (m_bWingsTextureChanged)
            {
                ReplaceTexture(MODEL_WINGS, "", m_sWingsTexture, m_nWingsPaletteCount,
                               m_aWingsPalette, FALSE, m_nWingsPaletteStart);
                return TRUE;
            }
            pModel->RestoreTexture();
            return TRUE;
        }
        return FALSE;
    }
    return CSWCAnimBase::RestoreTexture(nModel);
}
// PC 0x006F6DC0 GOG 0x006F69B0 Xbox 0x000C59D0
void CSWCAnimBaseTW::UnloadModel()
{
    if (m_pTail != NULL)
    {
        m_pTail->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
        delete m_pTail;
        m_pTail = NULL;
    }
    if (m_pWings != NULL)
    {
        m_pWings->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
        delete m_pWings;
        m_pWings = NULL;
    }
    CSWCAnimBase::UnloadModel();
}
// PC 0x006F6E30 GOG 0x006F6A20 Xbox 0x000C5A40
void CSWCAnimBaseTW::UnloadModel(unsigned char nModel)
{
    if (nModel == MODEL_TAIL)
    {
        if (m_pTail != NULL)
        {
            m_pTail->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            delete m_pTail;
            m_pTail = NULL;
            return;
        }
    }
    else if (nModel == MODEL_WINGS)
    {
        if (m_pWings != NULL)
        {
            m_pWings->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            delete m_pWings;
            m_pWings = NULL;
            return;
        }
    }
    CSWCAnimBase::UnloadModel(nModel);
}
// PC 0x006F6EC0 GOG 0x006F6AB0 Xbox 0x000C5AD0
BOOL CSWCAnimBaseTW::SetEnvMap(int nType, BOOL bStore, const CResRef& sMap)
{
    char szEnvMap[20];

    if (nType != 0)
    {
        sMap.CopyToString(szEnvMap);
        if (m_pTail != NULL)
        {
            m_pTail->SetEnvironmentMap(szEnvMap);
        }
        if (m_pWings != NULL)
        {
            m_pWings->SetEnvironmentMap(szEnvMap);
        }
    }
    else
    {
        if (m_pTail != NULL)
        {
            m_pTail->SetEnvironmentMap("");
        }
        if (m_pWings != NULL)
        {
            m_pWings->SetEnvironmentMap("");
        }
    }
    if (bStore)
    {
        m_sTailEnvMap = sMap;
        m_bTailEnvMap = nType;
        m_sWingsEnvMap = sMap;
        m_bWingsEnvMap = nType;
    }
    return CSWCAnimBase::SetEnvMap(nType, bStore, sMap);
}
// PC 0x006F6F80 GOG 0x006F6B70 Xbox 0x000C5BA0
BOOL CSWCAnimBaseTW::SetEnvMap(unsigned char nModel, int nType, BOOL bStore,
                               const CResRef& sMap)
{
    char szEnvMap[20];
    CAurObject* pModel;

    if (nModel == MODEL_TAIL)
    {
        pModel = m_pTail;
        if (pModel != NULL)
        {
            if (nType != 0)
            {
                sMap.CopyToString(szEnvMap);
                m_pTail->SetEnvironmentMap(szEnvMap);
            }
            else
            {
                pModel->SetEnvironmentMap("");
            }
            if (bStore)
            {
                m_sTailEnvMap = sMap;
                m_bTailEnvMap = nType;
                return TRUE;
            }
        }
        return TRUE;
    }
    if (nModel == MODEL_WINGS)
    {
        pModel = m_pWings;
        if (pModel != NULL)
        {
            if (nType != 0)
            {
                sMap.CopyToString(szEnvMap);
                m_pWings->SetEnvironmentMap(szEnvMap);
            }
            else
            {
                pModel->SetEnvironmentMap("");
            }
            if (bStore)
            {
                m_sWingsEnvMap = sMap;
                m_bWingsEnvMap = nType;
            }
        }
        return TRUE;
    }
    return CSWCAnimBase::SetEnvMap(nModel, nType, bStore, sMap);
}
// PC 0x006F7090 GOG 0x006F6C80 Xbox 0x000C5CD0
BOOL CSWCAnimBaseTW::RestoreEnvMap()
{
    char szEnvMap[20];

    if (m_pTail != NULL)
    {
        if (m_bTailEnvMap)
        {
            m_sTailEnvMap.CopyToString(szEnvMap);
            m_pTail->SetEnvironmentMap(szEnvMap);
        }
        else
        {
            m_pTail->SetEnvironmentMap("");
        }
    }
    if (m_pWings != NULL)
    {
        if (m_bWingsEnvMap)
        {
            m_sWingsEnvMap.CopyToString(szEnvMap);
            m_pWings->SetEnvironmentMap(szEnvMap);
            return CSWCAnimBase::RestoreEnvMap();
        }
        m_pWings->SetEnvironmentMap("");
    }
    return CSWCAnimBase::RestoreEnvMap();
}
// PC 0x006F7130 GOG 0x006F6D20 Xbox 0x000C5D70
BOOL CSWCAnimBaseTW::SetAnimationInternal(CAurObject* pObject,
                                          unsigned short nAnimation,
                                          float fSpeed, int nFlags, float fBlend)
{
    if (fSpeed == 0.0f)
    {
        fSpeed = 1.0f;
    }
    if (m_pTail != NULL || m_pWings != NULL)
    {
        CExoString sAnimation = GetAnimationName(nAnimation);
        if (m_pTail != NULL)
        {
            if (m_pTail->PlayAnimation(sAnimation.CStr(), fSpeed, nFlags,
                                       fBlend) == 0)
            {
                m_pTail->PlayAnimation("default", fSpeed, nFlags, fBlend);
            }
        }
        if (m_pWings != NULL)
        {
            if (m_pWings->PlayAnimation(sAnimation.CStr(), fSpeed, nFlags,
                                        fBlend) == 0)
            {
                m_pWings->PlayAnimation("default", fSpeed, nFlags, fBlend);
            }
        }
    }
    return CSWCAnimBase::SetAnimationInternal(pObject, nAnimation, fSpeed,
                                              nFlags, fBlend);
}
// PC 0x006F7260 GOG 0x006F6E50 Xbox 0x000C5E80
int CSWCAnimBaseTW::SetAnimationOnSubObjectInternal(CAurObject* pObject,
                                                    unsigned char nModel,
                                                    unsigned short nAnimation,
                                                    float fSpeed, int nFlags,
                                                    float fBlend)
{
    CExoString sAnimation = GetAnimationName(nAnimation);

    if (nModel == MODEL_SLOT_MAIN)
    {
        return CSWCAnimBase::SetAnimationInternal(pObject, nAnimation, fSpeed,
                                                  nFlags, fBlend);
    }
    else if (nModel == MODEL_TAIL)
    {
        if (m_pTail == NULL)
        {
            return 0;
        }
        int nResult = m_pTail->PlayAnimation(sAnimation.CStr(), fSpeed,
                                             nFlags, fBlend);
        if (nResult == 0)
        {
            m_pTail->PlayAnimation("default", fSpeed, nFlags, fBlend);
        }
        return nResult;
    }
    else if (nModel == MODEL_WINGS)
    {
        if (m_pWings != NULL)
        {
            int nResult = m_pWings->PlayAnimation(sAnimation.CStr(), fSpeed,
                                                  nFlags, fBlend);
            if (nResult == 0)
            {
                m_pWings->PlayAnimation("default", fSpeed, nFlags, fBlend);
            }
            return nResult;
        }
    }
    return 0;
}
// PC 0x006F73C0 GOG 0x006F6FB0 Xbox 0x000C5FC0
CSWCAnimBaseTW::CSWCAnimBaseTW()
{
    m_nAnimationType = ANIMATION_TYPE_TAIL_WINGS;
    m_pTail = NULL;
    m_pWings = NULL;
    m_sTailTexture = "";
    m_bTailTextureChanged = FALSE;
    m_nTailPaletteCount = 0;
    m_nTailPaletteStart = 0;
    memset(m_aTailPalette, 0, sizeof(m_aTailPalette));
    m_sWingsTexture = "";
    m_bWingsTextureChanged = FALSE;
    m_nWingsPaletteCount = 0;
    m_nWingsPaletteStart = 0;
    memset(m_aWingsPalette, 0, sizeof(m_aWingsPalette));
    m_sTailEnvMap = "";
    m_bTailEnvMap = FALSE;
    m_sWingsEnvMap = "";
    m_bWingsEnvMap = FALSE;
}
// PC 0x006F7500 GOG 0x006F70F0 Xbox 0x000C60D0
CSWCAnimBaseTW::~CSWCAnimBaseTW()
{
    UnloadModel();
}
