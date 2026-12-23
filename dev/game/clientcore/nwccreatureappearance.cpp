#include "nwccreatureappearance.h"
#include "exobase.h"
#include "twodimarray.h"
#include "nwclass.h"
#include "twodimarrays.h"
#include "nwccreature.h"
#include "nwcanimbase.h"
#include "auremitter.h"
#include "appmanager.h"
#include "gameobjectarray.h"
#include "clientexoapp.h"
#include "nwcitem.h"
#include "nwcanimbase.h"
#include "nwitem.h"
#include "nwsobject.h"
#include "swmain.h"
#include <string.h>
#include <stdio.h>
#include "nwrules.h"
// PC 0x00696430  Xbox 0x000C1C20
CSWCCreatureAppearance::CSWCCreatureAppearance(CSWCCreature* pCreature)
{
    m_oidHeadItem = CGameObjectArray::INVALIDOBJID;
    memset(m_anArmorModelPart, 0, sizeof(m_anArmorModelPart));
    m_nBodyVariation = 0;
    m_nTextureVar = 1;
    m_nAppearance = -1;
    m_nGender = -1;
    m_nHeadVariation = -1;
    m_nHead = -1;
    m_bUseBodyVariation = FALSE;
    m_nColorSkin = 0;
    m_nColorHair = 0;
    m_nColorTattoo1 = 0;
    m_nColorTattoo2 = 0;
    m_nTail = 0;
    m_nWing = 0;
    m_fPersonalSpace = 0.6f;
    m_fDefaultHeight = 0.5f;
    m_bUseBackupHead = FALSE;
    m_nHeadOverride = -1;
    m_nAlignment = 50;
    m_pCreature = pCreature;
    m_bHeadDirty = FALSE;
    m_bTailDirty = FALSE;
    m_bWingDirty = FALSE;
    m_bBodyDirty = FALSE;
    m_bAlignmentDirty = FALSE;
    m_bTextureDirty = FALSE;
    m_bForceAnimate = FALSE;
    m_bGroundTilt = FALSE;
}
// PC 0x004015A0
CSWCCreatureAppearance::~CSWCCreatureAppearance()
{
}
// PC 0x006054E0
int CSWCCreatureAppearance::RequestTailAppearance(CCAppearanceInfo* pAppearance)
{
    return 1;
}
// PC 0x006054E0
int CSWCCreatureAppearance::RequestWingAppearance(CCAppearanceInfo* pAppearance)
{
    return 1;
}
// PC 0x006964C0  Xbox 0x000C1CB0
BOOL CSWCCreatureAppearance::CreateHead(unsigned char nType, CCAppearanceInfo* pAppearance)
{
    CResRef cHeadModel;
    CResRef cHeadTexture;
    CResRef cEnvMap;
    CExoString sHEAD;
    CExoString sTexture;
    CExoString sEntry;
    BOOL bEnvMap;
    char sHeadNumber[4];

    if (pAppearance->m_nHead == 0 &&
        pAppearance->m_oidHeadItem == CGameObjectArray::INVALIDOBJID)
    {
        m_pCreature->UnloadMonkVisuals();
        m_pCreature->UnloadModel(CSWCAnimBase::MODEL_SLOT_HEAD);
        m_pCreature->UpdateMonkVisuals();
        m_oidHeadItem = pAppearance->m_oidHeadItem;
        m_nHead = pAppearance->m_nHead;
        return TRUE;
    }

    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetCExoStringEntry(
            pAppearance->m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_ENVMAP,
            &sEntry);
    }
    if (sEntry.GetLength() > 0)
    {
        cEnvMap = sEntry;
        bEnvMap = TRUE;
    }
    else
    {
        bEnvMap = FALSE;
    }

    if (nType == CSWCAnimBase::ANIMATION_TYPE_BTYPE)
    {
        int nHead;
        if (pAppearance->m_nHeadOverride != CCAppearanceInfo::HEAD_OVERRIDE_DEFAULT)
        {
            nHead = pAppearance->m_nHeadOverride;
            m_bHeadDirty = TRUE;
        }
        else if (pAppearance->m_bUseBackupHead)
        {
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
            pAppearance2DA->GetINTEntry(
                pAppearance->m_nAppearance,
                CTwoDimArrays::COL2DA_APPEARANCETABLE_BACKUPHEAD,
                &nHead);
        }
        else
        {
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
            pAppearance2DA->GetINTEntry(
                pAppearance->m_nAppearance,
                CTwoDimArrays::COL2DA_APPEARANCETABLE_NORMALHEAD,
                &nHead);
        }
        {
            CExoString sColumn("HEAD");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pHeads2DA = p2DArrays->m_pHeads;
            pHeads2DA->GetCExoStringEntry(nHead, sColumn, &sHEAD);
        }
        if (sHEAD.IsEmpty())
        {
            return FALSE;
        }
        cHeadModel = sHEAD;
        cHeadTexture = sHEAD;
    }
    else
    {
        sHEAD = "P";
        {
            int nGender = pAppearance->m_nGender == CCAppearanceInfo::GENDER_FEMALE;
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pGender2DA = p2DArrays->m_pGender;
            pGender2DA->GetCExoStringEntry(
                nGender, CTwoDimArrays::COL2DA_GENDER_GENDER, &sEntry);
        }
        sHEAD = sHEAD + sEntry;
        {
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
            pAppearance2DA->GetCExoStringEntry(
                pAppearance->m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_RACE, &sEntry);
        }
        sHEAD = sHEAD + sEntry;
        sTexture = sHEAD;
        sHEAD = sHEAD + CExoString(pAppearance->m_nHeadVariation);
        sHEAD = sHEAD + "_HEAD";
        sTexture = sTexture + "0_HEAD";
        sprintf(sHeadNumber, "%03u", pAppearance->m_nHead);
        sHEAD = sHEAD + sHeadNumber;
        sTexture = sTexture + sHeadNumber;
        cHeadModel = sHEAD;
        cHeadTexture = sTexture;
    }

    if (!m_bHeadDirty && m_nAppearance == pAppearance->m_nAppearance &&
        m_nGender == pAppearance->m_nGender && m_nHead == pAppearance->m_nHead &&
        m_oidHeadItem == pAppearance->m_oidHeadItem &&
        m_nHeadOverride == pAppearance->m_nHeadOverride &&
        m_bUseBackupHead == pAppearance->m_bUseBackupHead)
    {
        if (bEnvMap)
        {
            m_pCreature->SetEnvMap(CSWCAnimBase::MODEL_SLOT_HEAD, 1, TRUE, cEnvMap);
        }
        else
        {
            m_pCreature->SetEnvMap(CSWCAnimBase::MODEL_SLOT_HEAD, 0, TRUE, "DEFAULT");
        }
        return TRUE;
    }

    m_pCreature->UnloadMonkVisuals();
    m_pCreature->UnloadModel(CSWCAnimBase::MODEL_SLOT_HEAD);
    m_pCreature->UpdateMonkVisuals();
    m_nHead = pAppearance->m_nHead;
    m_nHeadOverride = pAppearance->m_nHeadOverride;
    m_bUseBackupHead = pAppearance->m_bUseBackupHead;
    if (!m_pCreature->LoadModel(cHeadModel, CSWCAnimBase::MODEL_SLOT_HEAD, nType))
    {
        return FALSE;
    }

    if (nType == CSWCAnimBase::ANIMATION_TYPE_HEAD ||
        nType == CSWCAnimBase::ANIMATION_TYPE_BTYPE)
    {
        if (m_bHeadDirty || m_oidHeadItem != pAppearance->m_oidHeadItem)
        {
            CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
            CSWCItem* pItem = pClientExoApp->GetItemByGameObjectID(m_oidHeadItem);
            if (pItem)
            {
                CAurObject* pItemModel = pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
                if (pItemModel)
                {
                    pItemModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
                    pItemModel->SetObjectScale(1.0f, 1);
                    pItemModel->SetCanDownSample(1);
                }
                if (pItem->m_pArea)
                {
                    pItem->AttachToScene(NULL);
                }
            }
            if (pAppearance->m_oidHeadItem != CGameObjectArray::INVALIDOBJID)
            {
                pClientExoApp = g_pAppManager->GetClientExoApp();
                pItem = pClientExoApp->GetItemByGameObjectID(pAppearance->m_oidHeadItem);
                if (!pItem)
                {
                    return FALSE;
                }
                CAurObject* pHeadModel = m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE);
                CAurObject* pItemModel = pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
                if (pItemModel)
                {
                    pItemModel->AttachToObject(pHeadModel, "GoggleHook", Gob::ATTACH_NORMAL);
                    pItemModel->PlayAnimation("default", 1.0f, 0, 0.0f);
                }
            }
        }
        m_pCreature->GetAnimationBase()->SetHeadItem(pAppearance->m_oidHeadItem);
    }
    m_oidHeadItem = pAppearance->m_oidHeadItem;
    if (g_pAppManager->GetClientExoApp()->GetPlayerCreature() == m_pCreature)
    {
        m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE)->SetCanDownSample(0);
    }
    if (bEnvMap)
    {
        m_pCreature->SetEnvMap(CSWCAnimBase::MODEL_SLOT_HEAD, 1, TRUE, cEnvMap);
    }
    else
    {
        m_pCreature->SetEnvMap(CSWCAnimBase::MODEL_SLOT_HEAD, 0, TRUE, "DEFAULT");
    }
    m_bAlignmentDirty = TRUE;
    m_bHeadDirty = FALSE;
    m_bForceAnimate = g_pAppManager->GetClientExoApp()->GetPausedByCombat();
    return TRUE;
}
// PC 0x00696CA0  Xbox 0x000C2540
char CSWCCreatureAppearance::GetGenderChar()
{
    CExoString sGender;

    {
        CExoString sColumn("GENDER");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pGender = p2DArrays->m_pGender;

        pGender->GetCExoStringEntry(m_nGender, sColumn, &sGender);
    }
    return sGender[0];
}
// PC 0x0063E7F0
int CSWCCreatureAppearance::GetArmourClass()
{
    return 0;
}

// Dead code: not in the PC executable
void CSWCCreatureAppearance::GetPartVariations(unsigned char* pnVariations, unsigned char nPart)
{
}

// Dead code: not in the PC executable
BOOL CSWCCreatureAppearance::HeadExists(CCAppearanceInfo* pAppearance)
{
    CExoString sModel;
    CExoString sValue;
    if (pAppearance->m_nAppearance == 3)
    {
        int nHead;
        if (pAppearance->m_nHeadOverride == HEAD_OVERRIDE_DEFAULT)
        {
            C2DA* pTable = g_pRules->m_p2DArrays->m_pAppearance;
            if (pAppearance->m_bUseBackupHead)
            {
                pTable->GetINTEntry(3, CExoString("BACKUPHEAD"), &nHead);
            }
            else
            {
                pTable->GetINTEntry(3, CExoString("NORMALHEAD"), &nHead);
            }
        }
        else
        {
            nHead = pAppearance->m_nHeadOverride;
            m_bHeadDirty = TRUE;
        }
        g_pRules->m_p2DArrays->m_pHeads->GetCExoStringEntry(nHead, CExoString("HEAD"), &sModel);
        return g_pExoResMan->Exists(CResRef(sModel), RESTYPE_MDL, (unsigned long*)0);
    }
    sModel = "P";
    g_pRules->m_p2DArrays->m_pGender->GetCExoStringEntry(
        pAppearance->m_nGender == CCAppearanceInfo::GENDER_FEMALE, CExoString("GENDER"), &sValue);
    sModel = sModel + sValue;
    g_pRules->m_p2DArrays->m_pAppearance->GetCExoStringEntry(
        pAppearance->m_nAppearance, CExoString("RACE"), &sValue);
    sModel = sModel + sValue + CExoString("0_HEAD");
    char szNumber[6];
    sprintf(szNumber, "%03u", pAppearance->m_nHead);
    sModel = sModel + CExoString(szNumber);
    return g_pExoResMan->Exists(CResRef(sModel), RESTYPE_MDL, (unsigned long*)0);
}

// PC 0x00697A20  Xbox 0x000C3370
BOOL CSWCCreatureAppearance::CreateHeadAppearance(CCAppearanceInfo* pAppearance)
{
    CExoString sModelType;

    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pAppearance2DA = p2DArrays->m_pAppearance;

    pAppearance2DA->GetCExoStringEntry(
        pAppearance->m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_MODELTYPE,
        &sModelType);
    if (GetAnimType(sModelType) != 3)
    {
        m_nHead = pAppearance->m_nHead;
        m_pCreature->UnloadModel(254);
        return TRUE;
    }

    return CreateHead(3, pAppearance);
}
// PC 0x00697B00  Xbox 0x000C3470
BOOL CSWCCreatureAppearance::CreateTailAppearance(CCAppearanceInfo* pAppearance)
{
    CExoString sModelType;

    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pAppearance2DA = p2DArrays->m_pAppearance;

    pAppearance2DA->GetCExoStringEntry(
        pAppearance->m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_MODELTYPE,
        &sModelType);
    GetAnimType(sModelType);
    if (sModelType.Find('T', 0) == -1)
    {
        m_nTail = pAppearance->m_nTail;
        m_pCreature->UnloadModel(253);
    }

    return TRUE;
}
// Dead code: not in the PC executable
BOOL CSWCCreatureAppearance::CreateTail(unsigned char nType, CCAppearanceInfo* pAppearance)
{
    return TRUE;
}
// PC 0x00697BC0  Xbox 0x000C3540
BOOL CSWCCreatureAppearance::CreateWingAppearance(CCAppearanceInfo* pAppearance)
{
    CExoString sModelType;

    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pAppearance2DA = p2DArrays->m_pAppearance;

    pAppearance2DA->GetCExoStringEntry(
        pAppearance->m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_MODELTYPE,
        &sModelType);
    GetAnimType(sModelType);
    if (sModelType.Find('W', 0) == -1)
    {
        m_nWing = pAppearance->m_nWing;
        m_pCreature->UnloadModel(252);
    }

    return TRUE;
}
// Dead code: not in the PC executable
BOOL CSWCCreatureAppearance::CreateWing(unsigned char nType, CCAppearanceInfo* pAppearance)
{
    return TRUE;
}
// PC 0x00697C80  Xbox 0x000C3610
int CSWCCreatureAppearance::RequestBType(CCAppearanceInfo* pAppearance)
{
    CResRef cModel;

    GetBTypeModelAndTextureResRef(pAppearance, &cModel, NULL);

    CResRef cTexture("");

    m_pCreature->RequestModel(cModel, cTexture, 3);
    return 1;
}
// PC 0x00697CE0  Xbox 0x000C3680
BOOL CSWCCreatureAppearance::CreateBTypeBody(unsigned char nType, CCAppearanceInfo* pAppearance)
{

    CResRef cBodyModel;
    CResRef cBodyTexture;
    CResRef cEnvMap;
    CExoString sRace;
    CExoString sENVMAP;
    CExoString sEntry;
    BOOL bEnvMap;

    {
        CExoString sColumn("RACE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetCExoStringEntry(
            pAppearance->m_nAppearance, sColumn, &sRace);
    }
    {
        CExoString sColumn("ENVMAP");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetCExoStringEntry(
            pAppearance->m_nAppearance, sColumn, &sENVMAP);
    }
    if (sENVMAP.GetLength() > 0)
    {
        cEnvMap = sENVMAP;
        bEnvMap = TRUE;
    }
    else
    {
        bEnvMap = FALSE;
    }

    GetBTypeModelAndTextureResRef(pAppearance, &cBodyModel, &cBodyTexture);
    if (m_nAppearance == pAppearance->m_nAppearance &&
        m_bUseBodyVariation == pAppearance->m_bUseBodyVariation &&
        m_nBodyVariation == pAppearance->m_nBodyVariation &&
        m_nTextureVar == pAppearance->m_nTextureVar &&
        m_nGender == pAppearance->m_nGender)
    {
        return TRUE;
    }

    m_nBodyVariation = pAppearance->m_nBodyVariation;
    m_nTextureVar = pAppearance->m_nTextureVar;
    m_nAppearance = pAppearance->m_nAppearance;
    m_bUseBodyVariation = pAppearance->m_bUseBodyVariation;
    m_nGender = pAppearance->m_nGender;

    CAurObject* pHeadModel = m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE);
    if (pHeadModel)
    {
        pHeadModel->SetBehavior(NULL);
    }
    BOOL bQueuedCallback = m_pCreature->ClearQuededAnimationCallback();
    m_pCreature->UnloadModel(CSWCAnimBase::MODEL_SLOT_MAIN);
    if (!m_pCreature->LoadModel(cBodyModel, CSWCAnimBase::MODEL_SLOT_MAIN, nType))
    {
        char sBuffer[128];
        sprintf(sBuffer, "CSWCCreatureAppearance::CreateBTypeBody(): Failed to load model '%s'.",
                cBodyModel.GetResRefStr());
        EXOLOG("%s\n", sBuffer);
        return FALSE;
    }

    CAurObject* pBodyModel = m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
    if (pBodyModel)
    {
        pBodyModel->SetPosition(m_pCreature->m_vPosition);
    }
    if (bQueuedCallback)
    {
        m_pCreature->SetQuededAnimationCallback();
    }
    if (bEnvMap)
    {
        m_pCreature->SetEnvMap(CSWCAnimBase::MODEL_SLOT_MAIN, 1, TRUE, cEnvMap);
    }
    else
    {
        m_pCreature->SetEnvMap(CSWCAnimBase::MODEL_SLOT_MAIN, 0, TRUE, "DEFAULT");
    }
    if (!g_pAppManager->GetServerExoApp() ||
        g_pAppManager->GetClientExoApp()->IsPlayerCreature(m_pCreature))
    {
        m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->SetCanDownSample(0);
    }
    if (cBodyTexture != "")
    {
        m_pCreature->ReplaceTexture(CSWCAnimBase::MODEL_SLOT_MAIN, "", cBodyTexture, TRUE);
    }
    m_nAppearance = pAppearance->m_nAppearance;
    m_bHeadDirty = TRUE;
    m_bTailDirty = TRUE;
    m_bWingDirty = TRUE;
    SwitchWeaponEvent(NULL, "AppearanceForceUpdate", m_pCreature);
    if (pHeadModel)
    {
        CAurObject* pMainModel = m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
        pHeadModel->AttachToObject(pMainModel, "HeadHook", Gob::ATTACH_NORMAL);
    }
    m_bAlignmentDirty = TRUE;
    m_bForceAnimate = g_pAppManager->GetClientExoApp()->GetPausedByCombat();
    return TRUE;
}
// PC 0x00698150  Xbox 0x000C3AE0
void CSWCCreatureAppearance::SetAppearanceAlignment(short nAlignment)
{
    if (!m_bAlignmentDirty && m_nAlignment == nAlignment)
    {
        return;
    }

    m_nAlignment = nAlignment;
    if (m_pCreature == NULL ||
        m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, FALSE) == NULL)
    {
        return;
    }

    CExoString sHeadTexture;
    CExoString sBodyTexture;
    BOOL bHeadTexture = FALSE;
    BOOL bBodyTexture = FALSE;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pAppearance2DA = p2DArrays->m_pAppearance;

    if (pAppearance2DA == NULL)
    {
        return;
    }

    int nHead;

    m_bAlignmentDirty = FALSE;
    if (m_nHeadOverride != 0xFF)
    {
        nHead = m_nHeadOverride;
        m_bHeadDirty = TRUE;
    }
    else if (m_bUseBackupHead)
    {
        pAppearance2DA->GetINTEntry(m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_BACKUPHEAD, &nHead);
    }
    else
    {
        pAppearance2DA->GetINTEntry(m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_NORMALHEAD, &nHead);
    }

    if (nAlignment <= 10)
    {
        CExoString sColumn("HEADTEXVVVE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pHeads = p2DArrays->m_pHeads;

        bHeadTexture = pHeads->GetCExoStringEntry(nHead, sColumn, &sHeadTexture);
    }
    else if (nAlignment <= 20)
    {
        CExoString sColumn("HEADTEXVVE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pHeads = p2DArrays->m_pHeads;

        bHeadTexture = pHeads->GetCExoStringEntry(nHead, sColumn, &sHeadTexture);
    }
    else if (nAlignment <= 30)
    {
        CExoString sColumn("HEADTEXVE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pHeads = p2DArrays->m_pHeads;

        bHeadTexture = pHeads->GetCExoStringEntry(nHead, sColumn, &sHeadTexture);
    }
    else if (nAlignment <= 40)
    {
        CExoString sColumn("HEADTEXE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pHeads = p2DArrays->m_pHeads;

        bHeadTexture = pHeads->GetCExoStringEntry(nHead, sColumn, &sHeadTexture);
    }

    if (!m_bUseBodyVariation && nAlignment <= 30)
    {
        CExoString sColumn("TEXAEVIL");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;

        bBodyTexture = pAppearance2DA->GetCExoStringEntry(m_nAppearance,
                                                          sColumn,
                                                          &sBodyTexture);
    }

    if (bHeadTexture)
    {
        if (g_pExoResMan->Exists(sHeadTexture, RESTYPE_TGA,
                                 (unsigned long*)0) ||
            g_pExoResMan->Exists(sHeadTexture, RESTYPE_TPC,
                                 (unsigned long*)0))
        {
            m_pCreature->ReplaceTexture(CSWCAnimBase::MODEL_SLOT_HEAD, "",
                                        sHeadTexture, TRUE);
        }
    }
    else
    {
        m_pCreature->RestoreTexture(CSWCAnimBase::MODEL_SLOT_HEAD);
    }

    if (bBodyTexture)
    {
        char sBuffer[32];

        sprintf(sBuffer, "%s01", sBodyTexture.CStr());
        sBodyTexture = sBuffer;
        if (g_pExoResMan->Exists(sBodyTexture, RESTYPE_TGA,
                                 (unsigned long*)0) ||
            g_pExoResMan->Exists(sBodyTexture, RESTYPE_TPC,
                                 (unsigned long*)0))
        {
            m_pCreature->ReplaceTexture(CSWCAnimBase::MODEL_SLOT_MAIN, "",
                                        sBodyTexture, TRUE);
        }
    }
    else
    {
        CResRef cTexture;

        GetBTypeModelAndTextureResRef(this, NULL, &cTexture);
        if (cTexture != "")
        {
            m_pCreature->ReplaceTexture(CSWCAnimBase::MODEL_SLOT_MAIN, "",
                                        cTexture, TRUE);
        }

        if (g_pAppManager->GetServerExoApp() == NULL ||
            g_pAppManager->GetClientExoApp()->IsPlayerCreature(m_pCreature))
        {
            m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)
                ->SetCanDownSample(0);
        }
    }
}
// PC 0x00698550  Xbox 0x000C3F10
BOOL CSWCCreatureAppearance::CreateSimple(unsigned char nType,
                                       CCAppearanceInfo* pAppearance)
{
    CResRef cModel;
    CResRef cEnvMap;
    CExoString sRace;
    CExoString sEntry;

    {
        CExoString sColumn("RACE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetCExoStringEntry(pAppearance->m_nAppearance,
                                          sColumn, &sRace);
    }
    {
        CExoString sColumn("ENVMAP");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetCExoStringEntry(pAppearance->m_nAppearance,
                                          sColumn, &sEntry);
    }
    BOOL bEnvMap;
    if (sEntry.GetLength() > 0)
    {
        cEnvMap = sEntry;
        bEnvMap = TRUE;
    }
    else
    {
        bEnvMap = FALSE;
    }
    cModel = sRace;
    if (m_nAppearance == pAppearance->m_nAppearance)
    {
        return TRUE;
    }

    List<CAurObject*> aModels;
    CAurObject* pItem = m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_RIGHT_ITEM, TRUE);
    if (pItem != NULL)
    {
        pItem->AttachToScene(NULL);
        pItem->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
    }
    pItem = m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_LEFT_ITEM, TRUE);
    if (pItem != NULL)
    {
        pItem->AttachToScene(NULL);
        pItem->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
    }
    m_pCreature->UnloadMonkVisuals();
    BOOL bAnimationCallback = m_pCreature->ClearQuededAnimationCallback();
    m_pCreature->UnloadModel(CSWCAnimBase::MODEL_SLOT_MAIN);
    m_pCreature->UpdateMonkVisuals();
    if (!m_pCreature->LoadModel(cModel, CSWCAnimBase::MODEL_SLOT_MAIN, nType))
    {
        return FALSE;
    }
    if (bAnimationCallback)
    {
        m_pCreature->SetQuededAnimationCallback();
    }
    if (bEnvMap)
    {
        m_pCreature->SetEnvMap(CSWCAnimBase::MODEL_SLOT_MAIN, 1, TRUE, cEnvMap);
    }
    else
    {
        m_pCreature->SetEnvMap(CSWCAnimBase::MODEL_SLOT_MAIN, 0, TRUE, "DEFAULT");
    }
    if (g_pAppManager->GetClientExoApp()->GetPlayerCreature() == m_pCreature)
    {
        m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->SetCanDownSample(0);
    }
    CCAppearanceInfo::operator=(*pAppearance);
    m_bHeadDirty = TRUE;
    m_bTailDirty = TRUE;
    m_bWingDirty = TRUE;

    CExoString sModelType;
    {
        CExoString sColumn("MODELTYPE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetCExoStringEntry(pAppearance->m_nAppearance,
                                          sColumn, &sModelType);
    }
    nType = GetAnimType(sModelType);
    if ((nType == CSWCAnimBase::ANIMATION_TYPE_WIELD ||
         nType == CSWCAnimBase::ANIMATION_TYPE_BTYPE) &&
        sModelType.Find('L', 0) == -1)
    {
        if (m_pCreature->GetAnimationBase() != NULL)
        {
            m_pCreature->GetAnimationBase()->SetWieldLimited(FALSE);
        }
        m_pCreature->SetCreatureType(CSWCCreature::CREATURE_TYPE_UNLIMITED_WIELD);
    }
    else
    {
        if (0 != m_pCreature->GetAnimationBase())
        {
            m_pCreature->GetAnimationBase()->SetWieldLimited(TRUE);
        }
        m_pCreature->SetCreatureType(CSWCCreature::CREATURE_TYPE_LIMITED_WIELD);
    }
    if (nType != CSWCAnimBase::ANIMATION_TYPE_BTYPE)
    {
        BOOL bRaceTex;
        {
            CExoString sColumn("RaceTex");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
            bRaceTex = pAppearance2DA->GetCExoStringEntry(
                pAppearance->m_nAppearance, sColumn, &sEntry);
        }
        if (bRaceTex &&
            (g_pExoResMan->Exists(sEntry, RESTYPE_TGA, (unsigned long*)0) ||
             g_pExoResMan->Exists(sEntry, RESTYPE_TPC, (unsigned long*)0)))
        {
            m_pCreature->ReplaceTexture("", sEntry, TRUE);
        }
    }
    m_pCreature->UpdateWeaponClass();
    SwitchWeaponEvent(NULL, "AppearanceForceUpdate", m_pCreature);
    m_bForceAnimate = g_pAppManager->GetClientExoApp()->GetPausedByCombat();
    return TRUE;
}
// PC 0x00696D40  Xbox 0x000C25E0
unsigned char CSWCCreatureAppearance::GetAnimType(const CExoString& sModelType)
{
    int nResult;
    bool bBType;
    bool bSimple;

    nResult = sModelType.Find('S', 0);
    if (nResult != -1)
    {
        return 11;
    }

    {
        bBType = sModelType.Find("B", 0) != -1;

        if (bBType)
        {
            return 3;
        }

        nResult = sModelType.Find('F', 0);
        if (nResult != -1 || (nResult = sModelType.Find('L', 0),
                              bSimple = nResult == -1, nResult = 11, !bSimple))
        {
            return 2;
        }

        return nResult;
    }
}
// PC 0x00696E10  Xbox 0x000C26B0
int CSWCCreatureAppearance::RequestSimple(CCAppearanceInfo* pAppearance)
{
    CExoString sResRef;
    CExoString sModelType;

    {
        CExoString sColumn("RACE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;

        pAppearance2DA->GetCExoStringEntry(pAppearance->m_nAppearance, sColumn,
                                           &sResRef);
    }
    {
        CExoString sColumn("MODELTYPE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;

        pAppearance2DA->GetCExoStringEntry(pAppearance->m_nAppearance, sColumn,
                                           &sModelType);
    }

    unsigned char nAnimType = GetAnimType(sModelType);

#ifdef _XBOX
    m_pCreature->RequestModel(sResRef, "", nAnimType);
#else
    {
        CResRef cTexture("");
        CResRef cModel(sResRef);

        m_pCreature->RequestModel(cModel, cTexture, nAnimType);
    }
#endif
    return 1;
}
// PC 0x00696F60  Xbox 0x000C2800
int CSWCCreatureAppearance::RequestHeadAppearance(CCAppearanceInfo* pAppearance)
{

    CExoString sModel;
    CExoString sTexture;
    CExoString sEntry;

    {
        CExoString sColumn("MODELTYPE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetCExoStringEntry(pAppearance->m_nAppearance, sColumn,
                                           &sEntry);
    }

    if (GetAnimType(sEntry) == CSWCAnimBase::ANIMATION_TYPE_BTYPE)
    {
        if (pAppearance->m_nHead == 0 &&
            pAppearance->m_oidHeadItem == CGameObjectArray::INVALIDOBJID)
        {
            return 1;
        }
        if (pAppearance->m_oidHeadItem == CGameObjectArray::INVALIDOBJID)
        {
            sModel = "P";
            int nGender = pAppearance->m_nGender == CCAppearanceInfo::GENDER_FEMALE;
            {
                CExoString sColumn("GENDER");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pGender2DA = p2DArrays->m_pGender;
                pGender2DA->GetCExoStringEntry(nGender, sColumn, &sEntry);
            }
            sModel = sModel + sEntry;
            {
                CExoString sColumn("RACE");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
                pAppearance2DA->GetCExoStringEntry(pAppearance->m_nAppearance,
                                                   sColumn, &sEntry);
            }
            sModel = sModel + sEntry;
            sTexture = sModel;
            sModel = sModel + CExoString(pAppearance->m_nHeadVariation);
            sModel = sModel + "_HEAD";
            sTexture = sTexture + "0_HEAD";

            char szHead[4];
            sprintf(szHead, "%03u", pAppearance->m_nHead);
            sModel = sModel + szHead;
            sTexture = sTexture + szHead;

            {
                CExoString sColumn("MODELTYPE");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
                pAppearance2DA->GetCExoStringEntry(pAppearance->m_nAppearance,
                                                   sColumn, &sEntry);
            }
            unsigned char nAnimType = GetAnimType(sEntry);
            m_pCreature->RequestModel(sModel, sTexture, nAnimType);
        }
    }
    return 1;
}
// PC 0x006973B0  Xbox 0x000C2C50
float CSWCCreatureAppearance::GetHeight()
{
    Vector vPosition;
    Quaternion qOrientation;
    CAurObject* pModel = m_pCreature->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);

    if (pModel != NULL)
    {
        pModel->GetPartPosition("HEAD_G", &vPosition, &qOrientation);
        if (vPosition.m_fZ == 0.0f)
        {
            return m_fDefaultHeight;
        }

        float fHeight = vPosition.m_fZ - m_pCreature->m_vPosition.m_fZ;
        if (fHeight < 0.0f)
        {
            return m_fDefaultHeight;
        }

        return fHeight;
    }

    return 0.0f;
}
// PC 0x00697460  Xbox 0x000C2D00
CAurObject* CSWCCreatureAppearance::GetCameraFollowPart()
{
    CAurObject* pModel = m_pCreature->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
    Part* pPart = pModel->GetPart("CAMERAHOOK");

    if (pPart != NULL)
    {
        return pPart->GetAurObject();
    }

    return pModel;
}
// PC 0x006974A0  Xbox 0x000C2D40
int CSWCCreatureAppearance::GetFollowingBody()
{
    CAurObject* pModel = m_pCreature->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);

    return pModel->GetPart("CAMERAHOOK") != NULL;
}
// PC 0x006974D0  Xbox 0x000C2D70
float CSWCCreatureAppearance::GetHeadHeightOffset()
{
    CAurObject* pModel = m_pCreature->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);

    if (pModel != NULL)
    {
        if (pModel->GetPart("CAMERAHOOK") != NULL)
        {
            Vector vPosition;
            Quaternion qOrientation;
            pModel->GetPartLocalPosition("CAMERAHOOK", &vPosition, &qOrientation);
            return vPosition.m_fZ;
        }

        return GetHeight();
    }
    return 0.0f;
}
// PC 0x00697580  Xbox 0x000C2E20
float CSWCCreatureAppearance::GetCameraOffset()
{
    float fOffset = 0.0f;
    C2DA* pAppearance = g_pRules->m_p2DArrays->m_pAppearance;

    if (pAppearance->GetFLOATEntry(
            m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_CAMERAHEIGHTOFFSET,
            &fOffset))
    {
        return fOffset;
    }

    return 0.0f;
}
// PC 0x006975D0  Xbox 0x000C2EC0
float CSWCCreatureAppearance::GetRunLooksAwfulRate()
{
    float fRunDist;

    g_pRules->m_p2DArrays->m_pAppearance->GetFLOATEntry(
        m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_RUNDIST, &fRunDist);
    return (fRunDist * 1000.0f) * 0.37f;
}
// PC 0x00697610  Xbox 0x000C2F50
void CSWCCreatureAppearance::GetBTypeModelAndTextureResRef(
    CCAppearanceInfo* pAppearance, CResRef* pModel, CResRef* pTexture)
{
    char sModelColumn[] = "ModelA";
    char sTextureColumn[] = "TEXA";
    int nBodyVariation = max(1, min(10, pAppearance->m_nBodyVariation));
    int nTextureVar = max(1, pAppearance->m_nTextureVar);

    if (pAppearance->m_bUseBodyVariation)
    {
        char cBodyVariation = 'A' + nBodyVariation - 1;
        sModelColumn[5] = cBodyVariation;
        sTextureColumn[3] = cBodyVariation;
    }

    CExoString sEntry;

    if (pModel != NULL)
    {
        bool bMissing;

        {
            CExoString sColumn(sModelColumn);
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pAppearance2DA = p2DArrays->m_pAppearance;

            bMissing = !pAppearance2DA->GetCExoStringEntry(
                pAppearance->m_nAppearance, sColumn, &sEntry);
        }
        if (bMissing)
        {
            sEntry = "";
        }
        *pModel = sEntry;
    }

    if (pTexture != NULL)
    {
        BOOL bFound;
        {
            CExoString sColumn(sTextureColumn);
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
            bFound = pAppearance2DA->GetCExoStringEntry(
                pAppearance->m_nAppearance, sColumn, &sEntry);
        }
        if (bFound)
        {
            CResRef cTexture;
            CExoString sTexture;

            sTexture.Format("%s%02d", sEntry.CStr(), nTextureVar);
            cTexture = sTexture;
            if (!g_pExoResMan->Exists(cTexture, RESTYPE_TGA, (unsigned long*)0) &&
                !g_pExoResMan->Exists(cTexture, RESTYPE_TPC, (unsigned long*)0))
            {
                sTexture.Format("%s%02d", sEntry.CStr(), 1);
                cTexture = sTexture;
            }
            *pTexture = cTexture;
        }
        else
        {
            *pTexture = "";
        }
    }
}
// PC 0x006978A0  Xbox 0x000C31F0
void CSWCCreatureAppearance::ForceAnimate()
{
    if (m_bForceAnimate)
    {
        CAurObject* pModel = m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
        if (pModel != NULL)
        {
            pModel->EnableForceAnimations();
            pModel->AnimateExternal(1.0f);
            pModel->DisableForceAnimations();
        }

        pModel = m_pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE);
        if (pModel != NULL)
        {
            pModel->EnableForceAnimations();
            pModel->AnimateExternal(1.0f);
            pModel->DisableForceAnimations();

            CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
            CSWCItem* pItem = pClientExoApp->GetItemByGameObjectID(m_oidHeadItem);
            if (pItem != NULL)
            {
                pModel = pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
                if (pModel != NULL)
                {
                    pModel->EnableForceAnimations();
                    pModel->AnimateExternal(1.0f);
                    pModel->DisableForceAnimations();
                }
            }
        }

        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCItem* pItem = pClientExoApp->GetItemByGameObjectID(
            m_pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
        if (pItem != NULL)
        {
            pModel = pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
            if (pModel != NULL)
            {
                pModel->EnableForceAnimations();
                pModel->AnimateExternal(1.0f);
                pModel->DisableForceAnimations();
            }
        }

        pClientExoApp = g_pAppManager->GetClientExoApp();
        pItem = pClientExoApp->GetItemByGameObjectID(
            m_pCreature->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
        if (pItem != NULL)
        {
            pModel = pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
            if (pModel != NULL)
            {
                pModel->EnableForceAnimations();
                pModel->AnimateExternal(1.0f);
                pModel->DisableForceAnimations();
            }
        }
    }
}
// PC 0x00698A40  Xbox 0x000C4420
BOOL CSWCCreatureAppearance::RequestBodyAppearance(CCAppearanceInfo* pAppearance)
{
    CExoString sModelType;
    BOOL bResult;

    {
        CExoString sColumn("MODELTYPE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;

        pAppearance2DA->GetCExoStringEntry(pAppearance->m_nAppearance, sColumn,
                                           &sModelType);
    }

    switch (GetAnimType(sModelType))
    {
    case 2:
    case 11:
        bResult = RequestSimple(pAppearance);
        break;
    case 3:
        bResult = RequestBType(pAppearance);
        break;
    default:
        bResult = FALSE;
        break;
    }

    return bResult;
}
// PC 0x00698B10  Xbox 0x000C44F0
BOOL CSWCCreatureAppearance::CreateBodyAppearance(CCAppearanceInfo* pAppearance)
{
    CExoString sModelType;

    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetFLOATEntry(pAppearance->m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_DRIVEACCl, &m_fDriveAcceleration);
    }
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetFLOATEntry(pAppearance->m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_DRIVEMAXSPEED, &m_fDriveMaxSpeed);
    }
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetFLOATEntry(pAppearance->m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_DRIVEANIMWALK, &m_fDriveAnimWalk);
    }
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetFLOATEntry(pAppearance->m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_DRIVEANIMRUN, &m_fDriveAnimRun);
    }

    if (m_fDriveAcceleration == 0.0f)
    {
        m_fDriveAcceleration = 25.0f;
    }
    if (m_fDriveMaxSpeed == 0.0f)
    {
        m_fDriveMaxSpeed = 6.0f;
    }
    if (m_fDriveAnimWalk == 0.0f)
    {
        m_fDriveAnimWalk = 2.0f;
    }
    if (m_fDriveAnimRun == 0.0f)
    {
        m_fDriveAnimRun = 4.0f;
    }

    CSWSCreature* pServerCreature = m_pCreature->GetServerCreature();
    if (pServerCreature != NULL)
    {
        m_fDriveMaxSpeed *= pServerCreature->GetMovementRateFactor();
    }

    float fValue;
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetFLOATEntry(pAppearance->m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_PERSPACE, &fValue);
    }
    m_fPersonalSpace = fValue;
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetCExoStringEntry(pAppearance->m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_MODELTYPE, &sModelType);
    }
    unsigned char nAnimType = GetAnimType(sModelType);
    BOOL bResult;
    switch (nAnimType)
    {
    case CSWCAnimBase::ANIMATION_TYPE_WIELD:
    case CSWCAnimBase::ANIMATION_TYPE_TAIL_WINGS:
        bResult = CreateSimple(nAnimType, pAppearance);
        break;
    case CSWCAnimBase::ANIMATION_TYPE_BTYPE:
        bResult = CreateBTypeBody(nAnimType, pAppearance);
        break;
    default:
        bResult = FALSE;
        break;
    }

    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetFLOATEntry(pAppearance->m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_HEIGHT, &fValue);
    }
    m_fDefaultHeight = fValue;
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        pAppearance2DA->GetINTEntry(pAppearance->m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_GROUNDTILT, &m_bGroundTilt);
    }

    if (bResult)
    {
        if ((nAnimType == CSWCAnimBase::ANIMATION_TYPE_WIELD ||
             nAnimType == CSWCAnimBase::ANIMATION_TYPE_BTYPE) &&
            sModelType.Find("L", 0) == -1)
        {
            if (m_pCreature->GetAnimationBase() != NULL)
            {
                m_pCreature->GetAnimationBase()->SetWieldLimited(FALSE);
            }
            m_pCreature->SetCreatureType(CSWCCreature::CREATURE_TYPE_UNLIMITED_WIELD);
        }
        else
        {
            if (m_pCreature->GetAnimationBase() != NULL)
            {
                m_pCreature->GetAnimationBase()->SetWieldLimited(TRUE);
            }
            m_pCreature->SetCreatureType(CSWCCreature::CREATURE_TYPE_LIMITED_WIELD);
        }
        m_pCreature->UpdateWeaponClass();
    }
    return bResult;
}
