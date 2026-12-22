#include <string.h>
#include "nwcanimbasehead.h"
#include "aurmodel.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "nwcitem.h"

static const unsigned char ANIM_MODEL_HEAD = 254;

#define NWCANIMBASEHEAD_DEBUG 0

// PC 0x0069BB80  Xbox 0x000C7770
CSWCAnimBaseHead::CSWCAnimBaseHead()
{
    m_pHeadModel = NULL;
    m_nAnimationType = ANIMATION_TYPE_HEAD;
    m_resHeadTexture = "";
    m_bTextureReplaced = FALSE;
    m_nHeadPaletteCount = 0;
    m_nPartStart = 0;
    memset(m_anHeadPalette, 0, sizeof(m_anHeadPalette));
    m_cEnvMap = "";
    m_nEnvMapType = 0;
    m_nHeadItem = OBJECT_INVALID;
    if (NWCANIMBASEHEAD_DEBUG)
    {
        EXOLOG("CSWCAnimBaseHead::CSWCAnimBaseHead() model %p\n", GetModel(0));
    }
}
// PC 0x0069B030  Xbox 0x000C6BC0
CSWCAnimBaseHead::~CSWCAnimBaseHead()
{
    UnloadModel();
}
// PC 0x0069B060  Xbox 0x000C6BF0
CAurObject* CSWCAnimBaseHead::GetModel(unsigned char nModel)
{
    switch (nModel)
    {
    case MODEL_SLOT_HEAD:
        return m_pHeadModel;
    case MODEL_SLOT_MAIN:
        return CSWCAnimBaseTW::GetModel(CSWCObject::MODEL_SLOT_DEFAULT);
    }
    return NULL;
}
// PC 0x0069B0A0  Xbox 0x000C6C30
BOOL CSWCAnimBaseHead::LoadModel(const CResRef& cModel, unsigned char nModel)
{
    char szModel[20];

    switch (nModel)
    {
    case MODEL_SLOT_MAIN:
        if (CSWCAnimBaseTW::LoadModel(cModel, MODEL_SLOT_MAIN) == 0)
        {
            return FALSE;
        }
        if (m_pHeadModel != NULL)
        {
            m_pHeadModel->AttachToObject(m_pModel, "HEADHOOK", Gob::ATTACH_NORMAL);
        }
        return TRUE;
    case MODEL_WINGS:
    case MODEL_TAIL:
        return CSWCAnimBaseTW::LoadModel(cModel, nModel) != 0;
    case ANIM_MODEL_HEAD:
        cModel.CopyToString(szModel);
        m_pHeadModel = NewCAurObject(szModel, "head", 0, 0);
        if (m_pHeadModel == NULL)
        {
            return FALSE;
        }
        m_resHeadTexture = cModel;
        m_bTextureReplaced = FALSE;
        m_pHeadModel->AttachToObject(m_pModel, "HEADHOOK", Gob::ATTACH_NORMAL);
        return TRUE;
    }
    return FALSE;
}
// PC 0x0069B1C0  Xbox 0x000C6D80
BOOL CSWCAnimBaseHead::ReplaceTexture(const CResRef& cOld, const CResRef& cNew,
                                      BOOL bSave)
{
    char sOld[20];
    char sNew[20];

    cOld.CopyToString(sOld);
    cNew.CopyToString(sNew);
    strlwr(sNew);
    strlwr(sOld);
    if (m_pHeadModel != NULL)
    {
        m_pHeadModel->ReplaceTexture(sOld, sNew);
    }
    if (bSave != FALSE)
    {
        m_resHeadTexture = cNew;
        m_bTextureReplaced = FALSE;
    }
    return CSWCAnimBaseTW::ReplaceTexture(cOld, cNew, bSave);
}
// PC 0x0069B250  Xbox 0x000C6E30
BOOL CSWCAnimBaseHead::ReplaceTexture(unsigned char nModel, const CResRef& cOld,
                                      const CResRef& cNew, BOOL bSave)
{
    char sNew[20];
    char sOld[20];

    if (nModel == MODEL_SLOT_HEAD)
    {
        if (m_pHeadModel == NULL)
        {
            return FALSE;
        }
        cOld.CopyToString(sOld);
        cNew.CopyToString(sNew);
        strlwr(sOld);
        strlwr(sNew);
        m_pHeadModel->ReplaceTexture(sOld, sNew);
        if (bSave != FALSE)
        {
            m_resHeadTexture = cNew;
            m_bTextureReplaced = FALSE;
        }
        return TRUE;
    }
    return CSWCAnimBaseTW::ReplaceTexture(nModel, cOld, cNew, bSave);
}
// PC 0x0069B310  Xbox 0x000C6F10
BOOL CSWCAnimBaseHead::ReplaceTexture(unsigned char nModel, const CResRef& cOld,
                                      const CResRef& cNew, unsigned long nCount,
                                      unsigned short* pParts, BOOL bSave,
                                      unsigned long nStart)
{
    char sNew[20];
    char sOld[20];

    if (nModel == 254)
    {
        if (m_pHeadModel == NULL)
        {
            return FALSE;
        }
        cOld.CopyToString(sOld);
        cNew.CopyToString(sNew);
        strlwr(sOld);
        strlwr(sNew);
        m_pHeadModel->ReplaceTexture(sOld, sNew, nCount, pParts, nStart);
        if (bSave != FALSE)
        {
            m_resHeadTexture = cNew;
            m_bTextureReplaced = TRUE;
            m_nHeadPaletteCount = (unsigned char)nCount;
            m_nPartStart = (unsigned char)nStart;
            memcpy(m_anHeadPalette, &pParts[nStart], nCount * 2);
        }
        return TRUE;
    }
    return CSWCAnimBaseTW::ReplaceTexture(nModel, cOld, cNew, nCount, pParts,
                                          bSave, nStart);
}
// PC 0x0069B410  Xbox 0x000C7040
BOOL CSWCAnimBaseHead::ReplaceTexture(const CResRef& cOld, const CResRef& cNew,
                                      unsigned long nCount,
                                      unsigned short* pParts, BOOL bSave,
                                      unsigned long nStart)
{
    char sNew[20];
    char sOld[20];

    cOld.CopyToString(sOld);
    cNew.CopyToString(sNew);
    strlwr(sOld);
    strlwr(sNew);
    if (m_pHeadModel == NULL)
    {
        m_pHeadModel->ReplaceTexture(sOld, sNew, nCount, pParts, nStart);
    }
    if (bSave != FALSE)
    {
        m_resHeadTexture = cNew;
        m_bTextureReplaced = TRUE;
        m_nHeadPaletteCount = (unsigned char)nCount;
        m_nPartStart = (unsigned char)nStart;
        memcpy(m_anHeadPalette, &pParts[nStart], nCount * 2);
    }
    return CSWCAnimBaseTW::ReplaceTexture(cOld, cNew, nCount, pParts, bSave,
                                          nStart);
}
// PC 0x0069B4F0  Xbox 0x000C7130
BOOL CSWCAnimBaseHead::RestoreTexture()
{
    if (m_pHeadModel != NULL)
    {
        if (m_bTextureReplaced != FALSE)
        {
            CResRef sTexture("");
            ReplaceTexture(ANIM_MODEL_HEAD, sTexture, m_resHeadTexture,
                           m_nHeadPaletteCount, m_anHeadPalette, 0, m_nPartStart);
        }
        else
        {
            m_pHeadModel->RestoreTexture();
        }
    }
    return CSWCAnimBaseTW::RestoreTexture();
}
// PC 0x0069B570  Xbox 0x000C71C0
BOOL CSWCAnimBaseHead::RestoreTexture(unsigned char nModel)
{
    if (nModel == ANIM_MODEL_HEAD)
    {
        if (m_pHeadModel != NULL)
        {
            if (m_bTextureReplaced != FALSE)
            {
                CResRef sTexture("");
                ReplaceTexture(ANIM_MODEL_HEAD, sTexture, m_resHeadTexture,
                               m_nHeadPaletteCount, m_anHeadPalette, 0, m_nPartStart);
                return TRUE;
            }
            m_pHeadModel->RestoreTexture();
            return TRUE;
        }
        return FALSE;
    }
    return CSWCAnimBaseTW::RestoreTexture(nModel);
}
// PC 0x0069B610  Xbox 0x000C7260
void CSWCAnimBaseHead::UnloadModel()
{
    if (m_pHeadModel != NULL)
    {
        m_pHeadModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
        delete m_pHeadModel;
        m_pHeadModel = NULL;
    }
    CSWCAnimBaseTW::UnloadModel();
}
// PC 0x0069B650  Xbox 0x000C72A0
void CSWCAnimBaseHead::UnloadModel(unsigned char nModel)
{
    if (m_pHeadModel != NULL && nModel == ANIM_MODEL_HEAD)
    {
        m_pHeadModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
        delete m_pHeadModel;
        m_pHeadModel = NULL;
    }
    else
    {
        CSWCAnimBaseTW::UnloadModel(nModel);
    }
}
// PC 0x0069B6A0  Xbox 0x000C72F0
BOOL CSWCAnimBaseHead::SetEnvMap(int nType, int nFlags, const CResRef& cEnvMap)
{
    char sEnvMap[20];
    if (m_pHeadModel == NULL)
    {
        return FALSE;
    }
    if (nType != 0)
    {
        cEnvMap.CopyToString(sEnvMap);
        m_pHeadModel->SetEnvironmentMap(sEnvMap);
    }
    else
    {
        m_pHeadModel->SetEnvironmentMap("");
    }
    if (nFlags != 0)
    {
        m_cEnvMap = cEnvMap;
        m_nEnvMapType = nType;
    }
    return CSWCAnimBaseTW::SetEnvMap(nType, nFlags, cEnvMap);
}
// PC 0x0069B720  Xbox 0x000C7390
BOOL CSWCAnimBaseHead::SetEnvMap(unsigned char nModel, int nType, int nFlags,
                                 const CResRef& cEnvMap)
{
    char sEnvMap[20];
    if (nModel == MODEL_SLOT_HEAD)
    {
        if (m_pHeadModel == NULL)
        {
            return FALSE;
        }
        if (nType != 0)
        {
            cEnvMap.CopyToString(sEnvMap);
            m_pHeadModel->SetEnvironmentMap(sEnvMap);
        }
        else
        {
            m_pHeadModel->SetEnvironmentMap("");
        }
        if (nFlags != 0)
        {
            m_cEnvMap = cEnvMap;
            m_nEnvMapType = nType;
        }
        return TRUE;
    }
    return CSWCAnimBaseTW::SetEnvMap(nModel, nType, nFlags, cEnvMap);
}
// PC 0x0069B7C0  Xbox 0x000C7450
BOOL CSWCAnimBaseHead::RestoreEnvMap()
{
    if (m_pHeadModel == NULL)
    {
        return FALSE;
    }
    if (m_nEnvMapType != 0)
    {
        char sEnvMap[20];
        m_cEnvMap.CopyToString(sEnvMap);
        m_pHeadModel->SetEnvironmentMap(sEnvMap);
    }
    else
    {
        m_pHeadModel->SetEnvironmentMap("");
    }
    return CSWCAnimBaseTW::RestoreEnvMap();
}
// PC 0x0069B810  Xbox 0x000C74C0
void CSWCAnimBaseHead::TurnOnShadows()
{
    if (m_pHeadModel != NULL)
    {
        m_pHeadModel->TurnOnShadows();
    }
    CSWCAnimBase::TurnOnShadows();
}
// PC 0x0069B840  Xbox 0x000C74F0
void CSWCAnimBaseHead::TurnOffShadows()
{
    if (m_pHeadModel != NULL)
    {
        m_pHeadModel->TurnOffShadows();
    }
    CSWCAnimBase::TurnOffShadows();
}
// PC 0x0069B870  Xbox 0x000C7520
int CSWCAnimBaseHead::EnableBumpedOutShell(const CResRef& cTexture,
                                           float fHeight)
{
    char sTexture[20];

    if (m_pHeadModel == NULL)
    {
        return 0;
    }
    cTexture.CopyToString(sTexture);
    strlwr(sTexture);
    m_pHeadModel->EnableRenderBumpedOut(sTexture, fHeight);
    return CSWCAnimBase::EnableBumpedOutShell(cTexture, fHeight);
}
// PC 0x0069B8E0  Xbox 0x000C75A0
int CSWCAnimBaseHead::DisableBumpedOutShell()
{
    if (m_pHeadModel == NULL)
    {
        return 0;
    }
    m_pHeadModel->DisableRenderBumpedOut();
    return CSWCAnimBase::DisableBumpedOutShell();
}
// PC 0x0069B910  Xbox 0x000C75D0
int CSWCAnimBaseHead::SetMotionBlur(BOOL bBlur)
{
    if (m_pHeadModel == NULL)
    {
        return 0;
    }
    m_pHeadModel->SetMotionBlurred(bBlur != FALSE);
    return CSWCAnimBase::SetMotionBlur(bBlur);
}
// PC 0x0069B950  Xbox 0x000C7860
void CSWCAnimBaseHead::EnableDistortion()
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCItem* pItem = pApp->GetItemByGameObjectID(m_nHeadItem);
    if (m_pHeadModel != NULL)
    {
        m_pHeadModel->EnableDistortion();
    }
    if (pItem != NULL)
    {
        CSWCObject* pObject = pItem;
        if (pObject->GetModel(255, 1) != NULL)
        {
            pObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1)->EnableDistortion();
        }
    }
    CSWCAnimBase::EnableDistortion();
}
// PC 0x0069B9C0  Xbox 0x000C78E0
void CSWCAnimBaseHead::DisableDistortion()
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCItem* pItem = pApp->GetItemByGameObjectID(m_nHeadItem);
    if (m_pHeadModel != NULL)
    {
        m_pHeadModel->DisableDistortion();
    }
    if (pItem != NULL)
    {
        CSWCObject* pObject = pItem;
        if (pObject->GetModel(255, 1) != NULL)
        {
            pObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1)->DisableDistortion();
        }
    }
    CSWCAnimBase::DisableDistortion();
}
