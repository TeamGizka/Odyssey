#include "nwcanimbase.h"
#include "swminigame.h"

#include <string.h>
// PC 0x0069BCB0  Xbox 0x000C79C0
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
// PC 0x0069BCE0  Xbox 0x000C79F0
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
// PC 0x0069BE20  Xbox 0x000C7B50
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
// PC 0x0069BF30  Xbox 0x000C7C70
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
// PC 0x0069C090  Xbox 0x000C7E00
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
// PC 0x0069C260  Xbox 0x000C7FF0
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
// PC 0x0069C400  Xbox 0x000C81A0
BOOL CSWCAnimBaseTW::RestoreTexture()
{

    if (m_pTail != NULL && m_bTailTextureChanged)
    {
        CResRef sTexture("");
        ReplaceTexture(253, sTexture, m_sTailTexture, m_nTailPaletteCount,
                       m_aTailPalette, FALSE, m_nTailPaletteStart);
    }
    if (m_pWings != NULL && m_bWingsTextureChanged)
    {
        CResRef sTexture("");
        ReplaceTexture(252, sTexture, m_sWingsTexture, m_nWingsPaletteCount,
                       m_aWingsPalette, FALSE, m_nWingsPaletteStart);
    }
    return CSWCAnimBase::RestoreTexture();
}
// PC 0x0069C4C0  Xbox 0x000C8260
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
                CResRef sTexture("");
                ReplaceTexture(MODEL_TAIL, sTexture, m_sTailTexture, m_nTailPaletteCount,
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
                CResRef sTexture("");
                ReplaceTexture(MODEL_WINGS, sTexture, m_sWingsTexture, m_nWingsPaletteCount,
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
// PC 0x0069C5D0  Xbox 0x000C8380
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
// PC 0x0069C640  Xbox 0x000C83F0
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
// PC 0x0069C6D0  Xbox 0x000C8480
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
// PC 0x0069C790  Xbox 0x000C8550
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
// PC 0x0069C8A0  Xbox 0x000C8680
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
// PC 0x0069C940  Xbox 0x000C8720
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
// PC 0x0069CA70  Xbox 0x000C8860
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
// PC 0x0069CBD0  Xbox 0x000C89E0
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
// PC 0x0069CD10  Xbox 0x000C8B20
CSWCAnimBaseTW::~CSWCAnimBaseTW()
{
    UnloadModel();
}
