#include "exobase.h"

#include "exoresman.h"
#include "resgff.h"
#include "appmanager.h"
#include "nwsitem.h"
#include "nwsarea.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "nwsplaceable.h"
#include "worldtimer.h"
#include "nwcplaceable.h"
#include "nwsplayer.h"
#include "nwscript.h"
#include "nwrules.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "gameobjectarray.h"
#include "serverexoapp.h"
#include "gameobjectarray.h"
#include "nwitem.h"
#include "clientexoapp.h"
#include "guiingame.h"
#include "nwmessage.h"
#include "serveraimaster.h"
#include "nwsscriptevent.h"
#include "nwsmodule.h"
#include "nwccreature.h"
#include "nwstrigger.h"
#include "nwctrigger.h"
#include "nwspell.h"
#include "nwitem.h"
#include "nwcanimbase.h"
#include "nwscombatround.h"
#include "clientoptions.h"

#define SPELL_PROJECTILE_HOMING 6
#define SPELL_PROJECTILE_PATH 7

#define NWSPLACEABLE_DEBUG 0
#define DATAPAD_READ_BOOLEAN 94

int RenderPlaceableBBox = 0;
// PC 0x0058A400 GOG 0x0058A480 Xbox 0x00223A40
CSWSPlaceable::CSWSPlaceable(OBJECT_ID oidSelf)
    : CSWSObject(CGameObject::OBJECT_TYPE_PLACEABLE, oidSelf, FALSE)
{
    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddObject(this, 0);
    m_bPickable = FALSE;
    m_bOpen = FALSE;
    m_nLastHeartbeatScriptCalendarDay = 0;
    m_nLastHeartbeatScriptTimeOfDay = 0;
    m_oidLastDisarmedBy = OBJECT_INVALID;
    m_oidLastLockedBy = OBJECT_INVALID;
    m_oidLastUnlockedBy = OBJECT_INVALID;
    m_oidLastTriggeredBy = OBJECT_INVALID;
    m_oidLastOpenedBy = OBJECT_INVALID;
    m_oidLastClosedBy = OBJECT_INVALID;
    m_oidLastUsedBy = OBJECT_INVALID;
    m_pcItemRepository = new CItemRepository(m_nId, FALSE);
    m_bTrapFlagged = FALSE;
    m_bTrapDetectable = TRUE;
    m_bTrapDisarmable = TRUE;
    m_bTrapOneShot = TRUE;
#ifdef _XBOX
    m_nOpenLockDC = 0;
    m_nOpenLockDiff = 1;
#else
    m_nOpenLockDiff = 1;
    m_nOpenLockDC = 0;
#endif
    m_nOpenLockDiffMod = 0;
    m_nOwnerDemolitionsSkill = 0;
    m_bUseTweakColor = 0;
    m_nTweakColor = 0;
    m_nTrapType = -1;
    m_bGroundPile = FALSE;
    m_bDieWhenEmpty = FALSE;
    m_nInventoryIndex = 0;
    m_nInventoryContainerIndex = 0;
    m_oidInventoryContainer = CGameObjectArray::INVALIDOBJID;
    m_nStaticBoundingBox = -1;
    m_cTemplateResRef = "";
    m_EffectSpellId = -1;
    m_fBearing = 0.0f;
    m_bLightIsOn = TRUE;
    m_bLightStateChanged = FALSE;
    m_bDynamic = FALSE;
    if (oidSelf == OBJECT_INVALID)
        m_bDynamic = TRUE;
    m_nBodyBag = 0;
    m_n438 = 0;
    m_nComputerUseBonus = 0;
    m_bPreciseUse = FALSE;
    m_bIsBodyBag = FALSE;
    m_bIsBodyBagVisible = TRUE;
    m_oidBodyBagCreature = OBJECT_INVALID;
    m_bIsCorpse = FALSE;
    m_bInventoryOpening = FALSE;
    m_pTrapTrigger = NULL;
}
// PC 0x0058A6B0 GOG 0x0058A730 Xbox 0x00223CB0
BOOL CSWSPlaceable::LoadFromTemplate(const CResRef& cResRef, BOOL bLoadState)
{
    CResStruct stTop;
    CResGFF* pRes = new CResGFF(RESTYPE_UTP, "UTP ", cResRef);

    if (!pRes->m_bLoaded)
    {
        delete pRes;
        CExoString sMessage;
        CExoString sResRef;
        cResRef.CopyToString(sResRef);
        sMessage.Format("Item template %s doesn't exist.\n", sResRef.CStr());
        return FALSE;
    }
    else
    {
        pRes->GetTopLevelStruct(&stTop);
        LoadPlaceable(pRes, &stTop, bLoadState);
        delete pRes;
        return TRUE;
    }
}
// PC 0x0057F480 GOG 0x0057F500 Xbox 0x00224EF0
BOOL CSWSPlaceable::GetDead()
{
    if (m_bPlotObject)
        return FALSE;
    return CSWSObject::GetDead();
}
// PC 0x00587DD0 GOG 0x00587E50 Xbox 0x00221680
CSWSPlaceable::~CSWSPlaceable()
{
    if (m_pcItemRepository != NULL)
    {
        delete m_pcItemRepository;
        m_pcItemRepository = NULL;
    }

    if (GetArea() != NULL)
        RemoveFromArea();

    g_pAppManager->m_pServerExoApp->GetServerAIMaster()->RemoveObject(this);

    CSWSModule* pModule = g_pAppManager->m_pServerExoApp->GetModule();
    if (pModule != NULL)
    {
        OBJECT_ID oidObject = m_nId;
        pModule->RemoveObjectFromLookupTable(m_sTag, oidObject);
    }

    if (m_bIsBodyBag)
    {
        OBJECT_ID oidCreature = g_pAppManager->m_pClientExoApp
            ->ServerToClientObjectId(m_oidBodyBagCreature);
        CSWCCreature* pCreature = g_pAppManager->m_pClientExoApp
            ->GetCreatureByGameObjectID(oidCreature);
        if (pCreature != NULL)
            pCreature->m_oidParentCorpse = OBJECT_INVALID;
    }
}
// PC 0x00587F90 GOG 0x00588010 Xbox 0x002217F0
BOOL CSWSPlaceable::LoadPlaceable(CResGFF* pRes, CResStruct* pStruct, BOOL bLoadState)
{
    CExoString sScript;
    BOOL bSuccess;
    SetTag(pRes->ReadFieldCExoString(pStruct, "Tag", bSuccess, ""));
    m_cTemplateResRef = pRes->ReadFieldCResRef(pStruct, "TemplateResRef", bSuccess, "");
    m_lsLocName = pRes->ReadFieldCExoLocString(pStruct, "LocName", bSuccess, CExoLocString());
    BOOL bAutoRemoveKey = pRes->ReadFieldBYTE(pStruct, "AutoRemoveKey", bSuccess, 0);
    m_bAutoRemoveKey = bAutoRemoveKey;
    m_nFaction = pRes->ReadFieldDWORD(pStruct, "Faction", bSuccess, 0);
    BOOL bInvulnerable = pRes->ReadFieldBYTE(pStruct, "Invulnerable", bSuccess, GetPlotObject());
    if (!bSuccess)
        bInvulnerable = pRes->ReadFieldBYTE(pStruct, "Plot", bSuccess, GetPlotObject());
    m_bNotBlastable = pRes->ReadFieldBYTE(pStruct, "NotBlastable", bSuccess, GetNotBlastable());
    m_bMin1HP = pRes->ReadFieldBYTE(pStruct, "Min1HP", bSuccess, GetMin1HP());
    BOOL bPartyInteract = pRes->ReadFieldBYTE(pStruct, "PartyInteract", bSuccess, 0);
    m_bPartyInteract = bPartyInteract;
    m_nOpenLockDC = pRes->ReadFieldBYTE(pStruct, "OpenLockDC", bSuccess, 0);
    m_nOpenLockDiff = pRes->ReadFieldBYTE(pStruct, "OpenLockDiff", bSuccess, 0);
    m_nOpenLockDiffMod = pRes->ReadFieldCHAR(pStruct, "OpenLockDiffMod", bSuccess, 0);
    m_sKeyName = pRes->ReadFieldCExoString(pStruct, "KeyName", bSuccess, "");
    BOOL bTrapDisarmable = pRes->ReadFieldBYTE(pStruct, "TrapDisarmable", bSuccess, 0);
    m_bTrapDisarmable = bTrapDisarmable;
    BOOL bTrapDetectable = pRes->ReadFieldBYTE(pStruct, "TrapDetectable", bSuccess, 0);
    m_bTrapDetectable = bTrapDetectable;
    m_nDisarmDC = pRes->ReadFieldBYTE(pStruct, "DisarmDC", bSuccess, 0);
    m_nTrapDetectDC = pRes->ReadFieldBYTE(pStruct, "TrapDetectDC", bSuccess, 0);
    m_nOwnerDemolitionsSkill = pRes->ReadFieldINT(pStruct, "OwnerDemolitionsSkill", bSuccess, 0);
    int nTrapFlag = pRes->ReadFieldBYTE(pStruct, "TrapFlag", bSuccess, 0);
    m_nTrapFlag = nTrapFlag;
    BOOL bTrapOneShot = pRes->ReadFieldBYTE(pStruct, "TrapOneShot", bSuccess, 0);
    m_bTrapOneShot = bTrapOneShot;
    m_nTrapType = pRes->ReadFieldBYTE(pStruct, "TrapType", bSuccess, GetTrapType());
    BOOL bUseableValue = pRes->ReadFieldBYTE(pStruct, "Useable", bSuccess, 0);
    m_bUseable = bUseableValue;
    BOOL bStatic = pRes->ReadFieldBYTE(pStruct, "Static", bSuccess, 0);
    if (!bSuccess)
    {
        BOOL bUseable = m_bUseable;
        bStatic = bUseable != TRUE;
    }
    if (m_bDynamic == TRUE)
        bStatic = FALSE;
    m_bStatic = bStatic;
    m_bPlotObject = bStatic == TRUE ? TRUE : bInvulnerable;
    m_nAppearance = pRes->ReadFieldDWORD(pStruct, "Appearance", bSuccess, 0);
    m_bUseTweakColor = pRes->ReadFieldBYTE(pStruct, "UseTweakColor", bSuccess, 0);
    m_nTweakColor = pRes->ReadFieldDWORD(pStruct, "TweakColor", bSuccess, 0);
    int nHitPoints = pRes->ReadFieldSHORT(pStruct, "HP", bSuccess, 0);
    m_nMaxHitPoints = nHitPoints;
    SetCurrentHitPoints(pRes->ReadFieldSHORT(pStruct, "CurrentHP", bSuccess, 0));
    m_nHardness = pRes->ReadFieldBYTE(pStruct, "Hardness", bSuccess, 0);
    m_nFortSave = pRes->ReadFieldBYTE(pStruct, "Fort", bSuccess, 0);
    m_nWillSave = pRes->ReadFieldBYTE(pStruct, "Will", bSuccess, 0);
    m_nReflexSave = pRes->ReadFieldBYTE(pStruct, "Ref", bSuccess, 0);
    BOOL bLockable = pRes->ReadFieldBYTE(pStruct, "Lockable", bSuccess, 0);
    m_bLockable = bLockable;
    SetLocked(pRes->ReadFieldBYTE(pStruct, "Locked", bSuccess, 0));
    BOOL bHasInventory = pRes->ReadFieldBYTE(pStruct, "HasInventory", bSuccess, 0);
    m_bHasInventory = bHasInventory;
    BOOL bKeyRequired = pRes->ReadFieldBYTE(pStruct, "KeyRequired", bSuccess, 0);
    m_bKeyRequired = bKeyRequired;
    m_nCloseLockDC = pRes->ReadFieldBYTE(pStruct, "CloseLockDC", bSuccess, 0);
    unsigned short nPortraitId = pRes->ReadFieldWORD(pStruct, "PortraitId", bSuccess, PORTRAIT_ID_INVALID);
    if (nPortraitId >= PORTRAIT_ID_RESREF_FIRST)
        SetPortrait(pRes->ReadFieldCResRef(pStruct, "Portrait", bSuccess, ""));
    else
        SetPortraitId(nPortraitId);
    m_cConversation = pRes->ReadFieldCResRef(pStruct, "Conversation", bSuccess, "");
    m_nBodyBag = pRes->ReadFieldBYTE(pStruct, "BodyBag", bSuccess, GetBodyBag());
    BOOL bDieWhenEmpty = pRes->ReadFieldBYTE(pStruct, "DieWhenEmpty", bSuccess, 0);
    m_bDieWhenEmpty = bDieWhenEmpty;
    pRes->ReadFieldBYTE(pStruct, "GroundPile", bSuccess, GetGroundPile());
    m_bGroundPile = TRUE;
    SetLightIsOn(pRes->ReadFieldBYTE(pStruct, "LightState", bSuccess, GetLightIsOn()));
    m_lsDescription = pRes->ReadFieldCExoLocString(pStruct, "Description", bSuccess, CExoLocString());
    pRes->ReadFieldCResRef(pStruct, "OnClosed", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONCLOSED] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnDamaged", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONDAMAGED] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnDeath", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONDEATH] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnDisarm", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONDISARM] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnHeartbeat", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONHEARTBEAT] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnInvDisturbed", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONINVDISTURBED] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnLock", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONLOCK] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnMeleeAttacked", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONMELEEATTACKED] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnOpen", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONOPEN] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnSpellCastAt", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONSPELLCASTAT] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnUnlock", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONUNLOCK] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnUsed", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONUSED] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnUserDefined", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONUSERDEFINED] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnDialog", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONDIALOG] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnEndDialogue", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONENDDIALOGUE] = sScript;
    pRes->ReadFieldCResRef(pStruct, "OnTrapTriggered", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONTRAPTRIGGERED] = sScript;
    CExoString* pTrapScript = &m_sScripts[SCRIPT_ONTRAPTRIGGERED];
    if (pTrapScript == NULL || pTrapScript->IsEmpty() || *pTrapScript == "default")
    {
        CExoString sMineScript;
        g_pRules->Get2DArrays()->m_pTraps->GetCExoStringEntry(GetTrapType(), "MineScript", &sMineScript);
        m_sScripts[SCRIPT_ONTRAPTRIGGERED] = sMineScript;
    }
    pRes->ReadFieldCResRef(pStruct, "OnFailToOpen", bSuccess, "").CopyToString(sScript);
    m_sScripts[SCRIPT_ONFAILTOOPEN] = sScript;
    BOOL bIsBodyBag = pRes->ReadFieldBYTE(pStruct, "IsBodyBag", bSuccess, GetIsBodyBag());
    m_bIsBodyBag = bIsBodyBag;
    m_bIsCorpse = pRes->ReadFieldBYTE(pStruct, "IsCorpse", bSuccess, GetIsCorpse());
    {
        unsigned char nDefault = m_nPCLevelAtSpawn;
        m_nPCLevelAtSpawn = pRes->ReadFieldBYTE(pStruct, "PCLevelAtSpawn", bSuccess, nDefault);
    }
    m_bOpen = pRes->ReadFieldBYTE(pStruct, "Open", bSuccess, 0);
    if (m_bOpen)
        SetAnimation(PLACEABLE_ANIMATION_OPEN);
    else
    {
        int nAnimation = pRes->ReadFieldINT(pStruct, "Animation", bSuccess, 0);
        if (bSuccess)
            SetAnimation(nAnimation);
        else
        {
            int nState = pRes->ReadFieldBYTE(pStruct, "AnimationState", bSuccess, 0);
            if (bSuccess)
            {
                switch (nState)
                {
                case ANIMATION_STATE_BASE: nAnimation = PLACEABLE_ANIMATION_BASE; break;
                case ANIMATION_STATE_OPEN: nAnimation = PLACEABLE_ANIMATION_OPEN; break;
                case ANIMATION_STATE_CLOSED: nAnimation = PLACEABLE_ANIMATION_CLOSED; break;
                case ANIMATION_STATE_DESTROYED: nAnimation = PLACEABLE_ANIMATION_DESTROYED; break;
                case ANIMATION_STATE_ACTIVATE: nAnimation = PLACEABLE_ANIMATION_ACTIVATE; break;
                case ANIMATION_STATE_DEACTIVATE: nAnimation = PLACEABLE_ANIMATION_DEACTIVATE; break;
                default: nAnimation = PLACEABLE_ANIMATION_BASE; break;
                }
                SetAnimation(nAnimation);
            }
        }

    }
    CResList lstItems;
    CResStruct itemStruct;
    if (pRes->GetList(&lstItems, pStruct, "ItemList") == TRUE)
    {
        for (unsigned long nItem = 0; nItem < pRes->GetListCount(&lstItems); nItem++)
        {
            CSWSItem* pItem = NULL;
            pRes->GetListElement(&itemStruct, &lstItems, nItem);
            OBJECT_ID oidItem = pRes->ReadFieldDWORD(&itemStruct, "ObjectId", bSuccess, OBJECT_INVALID);
            pItem = new CSWSItem(oidItem);
            if (pItem != NULL)
            {
                if (bLoadState)
                {
                    CResRef cInventoryRes = pRes->ReadFieldCResRef(&itemStruct, "InventoryRes", bSuccess, "");
                    if (!bSuccess || !pItem->LoadFromTemplate(cInventoryRes))
                    {
                        delete pItem;
                        pItem = NULL;
                    }
                }
                else if (!pItem->LoadItem(pRes, &itemStruct))
                {
                    delete pItem;
                    pItem = NULL;
                }
                if (pItem != NULL)
                    AcquireItem(&pItem, OBJECT_INVALID, TRUE);
            }
        }
    }
    g_pAppManager->GetServerExoApp()->GetModule()->AddObjectToLookupTable(m_sTag, GetId());
    PostProcess();
    return TRUE;
}
// PC 0x00588EE0 GOG 0x00588F60 Xbox 0x00222680
BOOL CSWSPlaceable::LoadBodyBag(int nAppearance)
{
    CExoLocString lsName;
    CExoString sScript;
    int nStrRef;
    bool bFailed;
    {
        CExoString sColumn("StrRef");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pPlaceables = p2DArrays->m_pPlaceables;
        bFailed = !pPlaceables->GetINTEntry(nAppearance, sColumn, &nStrRef);
    }
    if (bFailed)
        nStrRef = 0;
    lsName.m_dwStringRef = nStrRef;
    {
        CResRef cEmpty("");
        m_cTemplateResRef = cEmpty;
    }
    SetTag("Body Bag");
    m_lsLocName = lsName;
    m_bAutoRemoveKey = FALSE;
    m_nFaction = 1;
    m_bTrapDisarmable = TRUE;
    m_bTrapDetectable = TRUE;
    m_nDisarmDC = BODY_BAG_DISARM_DC;
    m_nTrapDetectDC = 0;
    m_nTrapFlag = 0;
    m_bTrapOneShot = TRUE;
    m_nTrapType = 0;
    m_bPlotObject = FALSE;
    m_nOpenLockDC = BODY_BAG_OPEN_LOCK_DC;
    m_nOpenLockDiff = 1;
    m_nOpenLockDiffMod = 0;
    {
        CExoString sEmpty("");
        m_sKeyName = sEmpty;
    }
    m_nAppearance = nAppearance;
    m_nMaxHitPoints = BODY_BAG_HIT_POINTS;
    SetCurrentHitPoints(BODY_BAG_HIT_POINTS);
    m_nFortSave = BODY_BAG_FORTITUDE_SAVE;
    m_nWillSave = 0;
    m_nReflexSave = 0;
    m_bLockable = FALSE;
    m_nHardness = nAppearance == BODY_BAG_LOW_HARDNESS_APPEARANCE ? 1 : 5;
    m_bLocked = FALSE;
    m_bUseable = TRUE;
    m_bHasInventory = TRUE;
    m_bKeyRequired = FALSE;
    m_nCloseLockDC = 0;
    SetPortrait("PO_PLC_B04_");
    {
        CResRef cEmpty("");
        m_cConversation = cEmpty;
    }
    lsName.ClearLocString();
    lsName.m_dwStringRef = BODY_BAG_DESCRIPTION_STRREF;
    m_lsDescription = lsName;
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONTRAPTRIGGERED] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONCLOSED] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONDAMAGED] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONDEATH] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONDISARM] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONHEARTBEAT] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONINVDISTURBED] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONLOCK] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONMELEEATTACKED] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONOPEN] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONSPELLCASTAT] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONUNLOCK] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONUSED] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONUSERDEFINED] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONDIALOG] = sEmpty;
    }
    {
        CExoString sEmpty("");
        m_sScripts[SCRIPT_ONENDDIALOGUE] = sEmpty;
    }
    m_bStatic = FALSE;
    SetAnimation(PLACEABLE_ANIMATION_BASE);
    g_pAppManager->GetServerExoApp()->GetModule()->AddObjectToLookupTable(m_sTag, GetId());
    PostProcess();
    return TRUE;
}
// PC 0x00586EA0 GOG 0x00586F20 Xbox 0x002207E0
void CSWSPlaceable::PostProcess()
{
    if (m_nHardness > 0)
    {
        m_bApplyingPostProcessEffects = TRUE;
        CGameEffect* pEffect = new CGameEffect(TRUE);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE_RESISTANCE;
        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                              CGameEffect::DURATION_TYPE_PERMANENT;
        pEffect->SetInteger(0, CSWSEffectListHandler::DAMAGE_FLAG_ALL);
        pEffect->SetInteger(1, m_nHardness);
        pEffect->m_bExposed = FALSE;
        ApplyEffect(pEffect, FALSE, FALSE);
        m_bApplyingPostProcessEffects = FALSE;
    }
}
// PC 0x005894A0 GOG 0x00589520 Xbox 0x00222B80
BOOL CSWSPlaceable::SavePlaceable(CResGFF* pRes, CResStruct* pStruct)
{
    CResList lstItems;
    CResStruct itemStruct;
    pRes->WriteFieldCExoString(pStruct, m_sTag, "Tag");
    pRes->WriteFieldCExoLocString(pStruct, GetFirstName(), "LocName");
    pRes->WriteFieldBYTE(pStruct, m_bAutoRemoveKey, "AutoRemoveKey");
    pRes->WriteFieldDWORD(pStruct, m_nFaction, "Faction");
    pRes->WriteFieldBYTE(pStruct, m_bPlotObject, "Plot");
    pRes->WriteFieldBYTE(pStruct, m_bNotBlastable, "NotBlastable");
    pRes->WriteFieldBYTE(pStruct, m_bMin1HP, "Min1HP");
    pRes->WriteFieldBYTE(pStruct, m_nOpenLockDC, "OpenLockDC");
    pRes->WriteFieldBYTE(pStruct, m_nOpenLockDiff, "OpenLockDiff");
    pRes->WriteFieldCHAR(pStruct, m_nOpenLockDiffMod, "OpenLockDiffMod");
    pRes->WriteFieldCExoString(pStruct, m_sKeyName, "KeyName");
    pRes->WriteFieldBYTE(pStruct, m_bTrapDisarmable, "TrapDisarmable");
    pRes->WriteFieldBYTE(pStruct, m_bTrapDetectable, "TrapDetectable");
    pRes->WriteFieldBYTE(pStruct, GetDisarmDC(), "DisarmDC");
    pRes->WriteFieldBYTE(pStruct, GetDetectDC(), "TrapDetectDC");
    pRes->WriteFieldBYTE(pStruct, m_nTrapFlag, "TrapFlag");
    pRes->WriteFieldBYTE(pStruct, m_bTrapOneShot, "TrapOneShot");
    pRes->WriteFieldBYTE(pStruct, m_nTrapType, "TrapType");
    pRes->WriteFieldINT(pStruct, m_nOwnerDemolitionsSkill, "OwnerDemolitionsSkill");
    pRes->WriteFieldBYTE(pStruct, m_bUseable, "Useable");
    pRes->WriteFieldBYTE(pStruct, m_bStatic, "Static");
    pRes->WriteFieldBYTE(pStruct, m_bGroundPile, "GroundPile");
    pRes->WriteFieldDWORD(pStruct, m_nAppearance, "Appearance");
    pRes->WriteFieldBYTE(pStruct, m_bUseTweakColor, "UseTweakColor");
    pRes->WriteFieldDWORD(pStruct, m_nTweakColor, "TweakColor");
    pRes->WriteFieldSHORT(pStruct, m_nMaxHitPoints, "HP");
    pRes->WriteFieldSHORT(pStruct, GetCurrentHitPoints(TRUE), "CurrentHP");
    pRes->WriteFieldBYTE(pStruct, m_nHardness, "Hardness");
    pRes->WriteFieldBYTE(pStruct, m_nFortSave, "Fort");
    pRes->WriteFieldBYTE(pStruct, m_nWillSave, "Will");
    pRes->WriteFieldBYTE(pStruct, m_nReflexSave, "Ref");
    pRes->WriteFieldBYTE(pStruct, m_bLockable, "Lockable");
    pRes->WriteFieldBYTE(pStruct, m_bLocked, "Locked");
    pRes->WriteFieldBYTE(pStruct, m_bHasInventory, "HasInventory");
    pRes->WriteFieldBYTE(pStruct, m_bKeyRequired, "KeyRequired");
    pRes->WriteFieldBYTE(pStruct, m_nCloseLockDC, "CloseLockDC");
    pRes->WriteFieldBYTE(pStruct, m_bOpen, "Open");
    pRes->WriteFieldBYTE(pStruct, m_bPartyInteract, "PartyInteract");
    if (GetPortraitId() == (unsigned short)-1)
        pRes->WriteFieldCResRef(pStruct, GetPortrait(), "Portrait");
    else
        pRes->WriteFieldWORD(pStruct, GetPortraitId(), "PortraitId");
    pRes->WriteFieldCResRef(pStruct, GetDialogResref(), "Conversation");
    pRes->WriteFieldBYTE(pStruct, m_nBodyBag, "BodyBag");
    pRes->WriteFieldBYTE(pStruct, m_bDieWhenEmpty, "DieWhenEmpty");
    pRes->WriteFieldBYTE(pStruct, GetLightIsOn(), "LightState");
    pRes->WriteFieldCExoLocString(pStruct, m_lsDescription, "Description");
    {
        CResRef cScript(m_sScripts[SCRIPT_ONCLOSED]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnClosed");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONDAMAGED]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnDamaged");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONDEATH]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnDeath");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONDISARM]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnDisarm");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONHEARTBEAT]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnHeartbeat");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONINVDISTURBED]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnInvDisturbed");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONLOCK]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnLock");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONMELEEATTACKED]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnMeleeAttacked");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONOPEN]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnOpen");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONSPELLCASTAT]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnSpellCastAt");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONUNLOCK]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnUnlock");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONUSED]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnUsed");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONUSERDEFINED]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnUserDefined");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONDIALOG]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnDialog");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONENDDIALOGUE]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnEndDialogue");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONTRAPTRIGGERED]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnTrapTriggered");
    }
    {
        CResRef cScript(m_sScripts[SCRIPT_ONFAILTOOPEN]);
        pRes->WriteFieldCResRef(pStruct, cScript, "OnFailToOpen");
    }
    pRes->WriteFieldINT(pStruct, m_nAnimation, "Animation");
    if ((unsigned int)m_pcItemRepository->GetNumItems() > 0)
    {
        pRes->AddList(&lstItems, pStruct, "ItemList");
        for (unsigned int nItem = 0; nItem < m_pcItemRepository->GetNumItems(); nItem++)
        {
            pRes->AddListElement(&itemStruct, &lstItems, 0);
            CSWSItem* pItem = m_pcItemRepository->ItemListGetItem(nItem);
            pRes->WriteFieldDWORD(&itemStruct, pItem->GetId(), "ObjectId");
            pItem->SaveItem(pRes, &itemStruct);
        }
    }

    float fBearing = Yaw(m_vOrientation) * DEG_TO_RAD;
    m_fBearing = fBearing;
    pRes->WriteFieldFLOAT(pStruct, fBearing, "Bearing");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fX, "X");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fY, "Y");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fZ, "Z");
    pRes->WriteFieldBYTE(pStruct, m_bIsBodyBag, "IsBodyBag");
    pRes->WriteFieldBYTE(pStruct, m_bIsBodyBagVisible, "IsBodyBagVisible");
    pRes->WriteFieldBYTE(pStruct, m_bIsCorpse, "IsCorpse");
    pRes->WriteFieldBYTE(pStruct, m_nPCLevelAtSpawn, "PCLevelAtSpawn");
    return TRUE;
}
// PC 0x00589C60 GOG 0x00589CE0 Xbox 0x00223340
void CSWSPlaceable::AddToArea(CSWSArea* pArea, const Vector& vPosition,
                            BOOL bRunScripts)
{
    RemoveFromArea();
    if (pArea != NULL)
    {
        SetArea(pArea);
        SetPosition(vPosition, FALSE, TRUE, FALSE);

        CExoString sModelName;
        int nPreciseUse;
        int nHostile;
        {
            CExoString sColumn("PreciseUse");
            unsigned long nAppearance = m_nAppearance;
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pPlaceables = p2DArrays->m_pPlaceables;
            pPlaceables->GetINTEntry(nAppearance, sColumn, &nPreciseUse);
        }
        BOOL bPreciseUse = nPreciseUse == 1;
        m_bPreciseUse = bPreciseUse;
        {
            CExoString sColumn("Hostile");
            unsigned long nAppearance = m_nAppearance;
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pPlaceables = p2DArrays->m_pPlaceables;
            pPlaceables->GetINTEntry(nAppearance, sColumn, &nHostile);
        }
        BOOL bHostile = nHostile == 1;
        m_bHostile = bHostile;
        {
            CExoString sColumn("ModelName");
            unsigned long nAppearance = m_nAppearance;
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pPlaceables = p2DArrays->m_pPlaceables;
            pPlaceables->GetCExoStringEntry(nAppearance, sColumn, &sModelName);
        }
        CResRef cModelResRef(sModelName);
        m_cSurfaceMesh.m_cModelName = cModelResRef;
        if (m_cSurfaceMesh.LoadMesh(0))
        {
            Vector vMinimum;
            Vector vMaximum;
            m_cSurfaceMesh.m_vWorldPosition = m_vPosition;
            Vector vAxis(0.0f, 0.0f, 1.0f);
            m_cSurfaceMesh.m_qOrientation =
                Quaternion(vAxis,
                           Yaw(m_vOrientation) * DEG_TO_RAD);
            m_cSurfaceMesh.GetMeshBoundingBox(vMinimum, vMaximum);
            if (RenderPlaceableBBox)
                m_cSurfaceMesh.RenderMesh(0, CSWCollisionMesh::RENDER_COLOR_RED,
                    CSWCollisionMesh::RENDER_COLOR_GREEN);
            OBJECT_ID oidObject = m_nId;
            m_nStaticBoundingBox = pArea->AddStaticBoundingBox(
                oidObject, vMinimum, vMaximum);
        }
        GetArea()->AddObjectToArea(m_nId, TRUE);
    }
}
// PC 0x00589F00 GOG 0x00589F80 Xbox 0x002235B0
void CSWSPlaceable::OpenInventory(OBJECT_ID oidOpener, BOOL bAnimate)
{
    if (!m_bOpen && m_bHasInventory)
    {
        if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState != 0)
        {
            SetAnimation(PLACEABLE_ANIMATION_CLOSED);
            return;
        }

        CSWSPlayer* pPlayer =
            g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidOpener);
        if (pPlayer != NULL)
        {
            unsigned int nItemCount = m_pcItemRepository->m_lstItems.num;
            BOOL bHasItems = nItemCount > 0;
            if (NWSPLACEABLE_DEBUG)
            {
                EXOLOG("CSWSPlaceable::OpenInventory() first item %lu\n", m_pcItemRepository->m_lstItems[0]);
            }
            OBJECT_ID oidObject = m_nId;
            g_pAppManager->GetServerExoApp()->GetSWSMessage()
                ->SendServerToPlayerGuiContainerObject_Open(
                    pPlayer, oidObject, bHasItems);

            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OPEN;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, oidOpener, GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT,
                pEvent);

            if (bAnimate)
                SetAnimation(PLACEABLE_ANIMATION_OPEN);
            m_bOpen = TRUE;
        }
        else
        {
            SetAnimation(PLACEABLE_ANIMATION_CLOSED);
        }
    }
}
// PC 0x0058A060 GOG 0x0058A0E0 Xbox 0x002236C0
void CSWSPlaceable::CloseInventory(OBJECT_ID oidCloser, BOOL bUpdatePlayer)
{
    if (m_bOpen)
    {
        if (bUpdatePlayer)
        {
            CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidCloser);
            if (pPlayer != NULL)
            {
                CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
                while (m_pcItemRepository->m_lstItems.num > 0u)
                {
                    unsigned int nItemCount = m_pcItemRepository->m_lstItems.num;
                    CSWSItem* pItem = m_pcItemRepository->ItemListGetItem(nItemCount - 1);
                    if (NWSPLACEABLE_DEBUG)
                    {
                        EXOLOG("CSWSPlaceable::CloseInventory() item %lu\n", m_pcItemRepository->m_lstItems[nItemCount - 1]);
                    }
                    m_pcItemRepository->RemoveItem(pItem);
                    if (pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_DATAPAD)
                    {
                        if (m_sTag.CompareNoCase("lockertsfinv"))
                        {
                            pItem->m_lVarTable.SetLocalBoolean(DATAPAD_READ_BOOLEAN, TRUE);
                        }
                        else
                        {
                            BOOL bRead = pItem->m_lVarTable.GetLocalBoolean(DATAPAD_READ_BOOLEAN);
                            if (!bRead)
                            {
                                pItem->m_lVarTable.SetLocalBoolean(DATAPAD_READ_BOOLEAN, TRUE);
                                CExoString sText;
                                CExoLocString* pDescription = &pItem->m_sDescIdentified;
                                pDescription->GetString(0, &sText, 0);
                                CSWGuiMessageBox* pDatapad =
                                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pDatapad;
                                pDatapad->SetAllowCancel(FALSE);
                                pDatapad->m_lblMessage.m_cText.m_cParams.SetAlignment(9);
                                CResRef cFont("fnt_d16x16");
                                pDatapad->m_lblMessage.m_cText.m_cParams.SetFont(cFont);
                                pDatapad->SetMessage(sText);
                                pDatapad->SetCallback(NULL, NULL, NULL);
                                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(pDatapad, 1, TRUE);
                                g_pAppManager->GetClientExoApp()->SetPausedByCombat(TRUE, 12, FALSE);
                            }
                        }
                    }
                    pCreature->GetItemRepository(TRUE)->AddItem(&pItem, TRUE, TRUE, TRUE);
                    if (pItem != NULL)
                        pItem->SetPossessor(oidCloser, TRUE, TRUE, OBJECT_INVALID);
                }
            }
        }

        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLOSE;
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, oidCloser, GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        SetAnimation(PLACEABLE_ANIMATION_CLOSED);
        m_bOpen = FALSE;
        if (m_bHasInventory && m_bDieWhenEmpty && m_pcItemRepository->m_lstItems.num == 0)
        {
            m_bUseable = FALSE;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, m_nId, m_nId, CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
        }
    }
}
// PC 0x00586F80 GOG 0x00587000 Xbox 0x00220880
void CSWSPlaceable::RemoveFromArea()
{
    if (GetArea() != NULL)
    {
        if (m_nStaticBoundingBox >= 0)
        {
            GetArea()->RemoveStaticBoundingBox(m_nId);
            m_nStaticBoundingBox = -1;
        }
        OBJECT_ID oidObject = m_nId;
        GetArea()->RemoveObjectFromArea(oidObject);
    }

    SetArea(NULL);
    Vector vPosition;
    SetPosition(vPosition, TRUE, TRUE, FALSE);
}
// PC 0x00587000 GOG 0x00587080 Xbox 0x00220900
void CSWSPlaceable::AIUpdate()
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned long nDifferenceDay;
    unsigned long nDifferenceTime;
    unsigned __int64 nTimer = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();

    {
        CServerExoApp* pServerApp = g_pAppManager->GetServerExoApp();
        pServerApp->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    }
    CServerExoApp* pServerApp = g_pAppManager->GetServerExoApp();
    pServerApp->GetWorldTimer()->SubtractWorldTimes(
        nCalendarDay, nTimeOfDay, m_nLastHeartbeatScriptCalendarDay, m_nLastHeartbeatScriptTimeOfDay,
        &nDifferenceDay, &nDifferenceTime);
    if (nDifferenceTime >= HEARTBEAT_INTERVAL)
    {
        if (m_nLastHeartbeatScriptTimeOfDay != 0 && !GetDead())
        {
            if (m_nPCLevelAtSpawn == 0)
            {
                char nPCLevel = 0;
                g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->GetValueNumber(
                    "G_PC_LEVEL", nPCLevel);
                m_nPCLevelAtSpawn = nPCLevel;
            }
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONHEARTBEAT], m_nId, 1);
        }
        m_nLastHeartbeatScriptCalendarDay = nCalendarDay;
        m_nLastHeartbeatScriptTimeOfDay = nTimeOfDay;
    }
    else if (m_nLastHeartbeatScriptTimeOfDay == 0 && !GetDead())
    {
        g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONHEARTBEAT], m_nId, 1);
        m_nLastHeartbeatScriptTimeOfDay = 1;
    }
    UpdateEffectList(nCalendarDay, nTimeOfDay);
    RunActions(nCalendarDay, nTimeOfDay, nTimer);
}
// PC 0x005871B0 GOG 0x00587230 Xbox 0x00220A70
BOOL CSWSPlaceable::RemoveItem(CSWSItem* pItem)
{
    CItemRepository* pRepository = m_pcItemRepository;
    if (pRepository->GetItemInRepository(pItem, FALSE) == 1)
    {
        m_pcItemRepository->RemoveItem(pItem);
        pItem->SetPossessor(OBJECT_INVALID, TRUE, TRUE, OBJECT_INVALID);
        return TRUE;
    }

    return FALSE;
}
// PC 0x00587200 GOG 0x00587280 Xbox 0x00220AC0
BOOL CSWSPlaceable::AcquireItem(CSWSItem** ppItem, OBJECT_ID oidPossessor,
                                BOOL bDisplayFeedback)
{
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    CGameObject* pPossessor = NULL;
    CItemRepository* pRepository = m_pcItemRepository;
    OBJECT_ID oidPreviousPossessor = OBJECT_INVALID;

    OBJECT_ID oidItemPossessor = (*ppItem)->m_oidPossessor;
    if (oidItemPossessor != oidPossessor)
    {
        CGameObject* pItemPossessor =
            g_pAppManager->GetServerExoApp()->GetGameObject(oidItemPossessor);
        CGameObject* pNewPossessor =
            g_pAppManager->GetServerExoApp()->GetGameObject(oidPossessor);
        if (pItemPossessor == NULL ||
            pItemPossessor->AsSWSCreature() == NULL ||
            !pItemPossessor->AsSWSCreature()->GetInParty() ||
            pNewPossessor == NULL ||
            pNewPossessor->AsSWSCreature() == NULL ||
            !pNewPossessor->AsSWSCreature()->GetInParty())
        {
            return FALSE;
        }
    }

    if (pObjectArray->GetGameObject(oidPossessor, &pPossessor) ==
            CGameObjectArray::SUCCESS && pPossessor != NULL)
    {
        oidPreviousPossessor = pPossessor->m_nId;
        if (pPossessor->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
            pPossessor->AsSWSCreature()->RemoveItem(
                *ppItem, TRUE, bDisplayFeedback, ppItem);
        else if (pPossessor->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
            pPossessor->AsSWSPlaceable()->RemoveItem(*ppItem);
        else if (pPossessor->m_nObjectType == SW_OBJECT_TYPE_ITEM)
        {
            int nBaseItem = pPossessor->AsSWSItem()->m_nBaseItem;
            if (g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem)->m_bContainer == TRUE)
            {
                CSWSItem* pContainer = pPossessor->AsSWSItem();
                pContainer->m_pItemRepository->RemoveItem(*ppItem);
            }
        }
    }
    else
        (*ppItem)->RemoveFromArea();

    if (pRepository != NULL)
    {
        pRepository->AddItem(ppItem, TRUE, FALSE, TRUE);
        if (*ppItem != NULL)
            (*ppItem)->SetPossessor(m_nId, TRUE, TRUE, oidPreviousPossessor);
        return TRUE;
    }
    return FALSE;
}
// PC 0x005873C0 GOG 0x00587440 Xbox 0x00220C80
unsigned char CSWSPlaceable::GetDetectDC()
{
    unsigned char nDC = m_nTrapDetectDC;
    int nModifier = 0;
    switch (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDifficultyLevel)
    {
        case 0:
            nModifier = -5;
            break;
        case 2:
            nModifier = 5;
            break;
    }
    nDC += nModifier;
    if (nDC < 1)
    {
        return 1;
    }
    return nDC;
}
// PC 0x00587410 GOG 0x00587490 Xbox 0x00220CD0
unsigned char CSWSPlaceable::GetDisarmDC()
{
    unsigned char nDC = m_nDisarmDC;
    int nModifier = 0;
    switch (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDifficultyLevel)
    {
        case 0:
            nModifier = -5;
            break;
        case 2:
            nModifier = 5;
            break;
    }
    nDC += nModifier;
    if (nDC < 1)
    {
        return 1;
    }
    return nDC;
}
// PC 0x00587460 GOG 0x005874E0 Xbox 0x00220D20
unsigned char CSWSPlaceable::GetOpenLockDC()
{
    unsigned char nDC = 0;
    unsigned char nPercent;
    if (m_nOpenLockDiff == 4)
    {
        char nFixedModifier;
        switch (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDifficultyLevel)
        {
            case 0:
                nFixedModifier = -5;
                break;
            case 1:
                nFixedModifier = 0;
                break;
            case 2:
                nFixedModifier = 5;
                break;
            default:
                nFixedModifier = 0;
                break;
        }
        if (m_nOpenLockDC + nFixedModifier >= 0)
            nDC = m_nOpenLockDC + nFixedModifier;
    }
    else
    {
        char nModifier = 0;
        switch (m_nOpenLockDiff)
        {
            case 0:
                nPercent = 0;
                break;
            case 1:
                nPercent = 30;
                break;
            case 2:
                nPercent = 70;
                break;
            case 3:
                nPercent = 100;
                break;
            default:
                nPercent = 30;
                break;
        }
        switch (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDifficultyLevel)
        {
            case 0:
                nModifier = -5;
                break;
            case 1:
                nModifier = 0;
                break;
            case 2:
                nModifier = 5;
                break;
        }
        nDC = (m_nPCLevelAtSpawn + 7) * (nPercent / 100) + m_nOpenLockDiffMod + nModifier + 21;
    }
    return nDC;
}
// PC 0x00587550 GOG 0x005875D0 Xbox 0x00220E00
Vector CSWSPlaceable::GetNearestActionPoint(const Vector& vPosition)
{
    Vector vActionPoint;
    if (!m_cSurfaceMesh.GetActionPoint(0).IsZero())
    {
        Vector vFirstDistance = vPosition - m_cSurfaceMesh.GetActionPoint(0);
        Vector vSecondDistance = vPosition - m_cSurfaceMesh.GetActionPoint(1);
        if (m_cSurfaceMesh.GetActionPoint(1).IsZero() ||
            vFirstDistance * vFirstDistance < vSecondDistance * vSecondDistance)
            vActionPoint = m_cSurfaceMesh.GetActionPoint(0);
        else
            vActionPoint = m_cSurfaceMesh.GetActionPoint(1);
    }
    else
        vActionPoint = m_vPosition;
    return vActionPoint;
}
// PC 0x005876E0 GOG 0x00587760 Xbox 0x00220FD0
BOOL CSWSPlaceable::AddCastSpellActions(unsigned long nSpellId, int nMultiClass,
                                        const Vector& vTarget,
                                        OBJECT_ID oidTarget, BOOL bFake,
                                        unsigned char nProjectilePathType)
{
    Vector vTargetPosition = vTarget;
    if (oidTarget != OBJECT_INVALID)
    {
        CGameObject* pGameObject =
            g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
        if (pGameObject == NULL)
            return FALSE;
        CSWSObject* pTarget = pGameObject->AsSWSObject();
        if (pTarget != NULL)
        {
            CSWSArea* pArea = pTarget->GetArea();
            if (pArea == GetArea())
                vTargetPosition = pTarget->m_vPosition;
            else
                return FALSE;
        }
    }

    unsigned long nPathType = nProjectilePathType;
    if (bFake)
        nPathType |= SWSOBJECT_CAST_SPELL_FAKE_FLAG;
    AddAction(ACTION_CAST_SPELL, ACTION_GROUP_NEW, ACTION_PARAM_INTEGER,
              &nSpellId, ACTION_PARAM_INTEGER, &nMultiClass,
              ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_FLOAT,
              &vTargetPosition.m_fX, ACTION_PARAM_FLOAT, &vTargetPosition.m_fY,
              ACTION_PARAM_FLOAT, &vTargetPosition.m_fZ, ACTION_PARAM_INTEGER,
              &nPathType, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x005877F0 GOG 0x00587870 Xbox 0x002210E0
unsigned long CSWSPlaceable::AIActionCastSpell(CSWSObjectActionNode* pNode)
{
    Vector vTarget;
    if (GetDead() == TRUE)
        return ACTION_FAILED;

    int nSpellId = (int)pNode->m_pParameter[0];
    OBJECT_ID oidTarget = (OBJECT_ID)pNode->m_pParameter[2];
    float fX;
    memcpy(&fX, &pNode->m_pParameter[3], sizeof(float));
    float fY;
    memcpy(&fY, &pNode->m_pParameter[4], sizeof(float));
    float fZ;
    memcpy(&fZ, &pNode->m_pParameter[5], sizeof(float));
    int nProjectilePathType = (int)pNode->m_pParameter[6];
    vTarget = Vector(fX, fY, fZ);
    BOOL bFake =
        ((unsigned long)pNode->m_pParameter[6] & SWSOBJECT_CAST_SPELL_FAKE_FLAG) != 0;
    unsigned char nSpellType = (unsigned char)nProjectilePathType == 0 ? SPELL_PROJECTILE_HOMING : SPELL_PROJECTILE_PATH;
    if (g_pRules->m_pSpellArray->GetSpell(nSpellId) == NULL)
        return ACTION_FAILED;

    m_vLastSpellTarget = vTarget;
    m_nLastSpellId = nSpellId;
    m_oidLastSpellTarget = oidTarget;
    m_bLastSpellCast = FALSE;
    m_nLastSpellForcePointCost = 0;
    CalculateLastSpellProjectileTime(nProjectilePathType);
    if (bFake)
    {
        CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
        CSWSObject* pTarget;
        if (pObject != NULL && (pTarget = pObject->AsSWSObject()) != NULL)
            BroadcastSafeProjectile(m_nId, oidTarget, m_vPosition, pTarget->m_vPosition,
                m_nLastSpellProjectileTime, nSpellType, nSpellId, 0,
                nProjectilePathType, 0, 0);
        else
            BroadcastSafeProjectile(GetId(), oidTarget, m_vPosition, m_vLastSpellTarget,
                m_nLastSpellProjectileTime, nSpellType, nSpellId, 0,
                nProjectilePathType, 0, 0);
        m_bLastSpellCast = TRUE;
    }
    else
        SpellCastAndImpact(nSpellId, vTarget, oidTarget, CASTING_CLASS_INNATE_FF,
            CGameObjectArray::INVALIDOBJID, FALSE, FALSE, nProjectilePathType, FALSE);
    return ACTION_COMPLETE;
}
#ifndef _XBOX
void CSWSPlaceable::SetLightIsOn(BOOL bLightIsOn)  // PC 0x005879B0 GOG 0x00587A30
{
    if (m_bLightIsOn != bLightIsOn)
    {
        int nLightColor;
        bool bFailed;
        {
            CExoString sColumn("LightColor");
            unsigned long nAppearance = m_nAppearance;
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pPlaceables = p2DArrays->m_pPlaceables;
            bFailed = !pPlaceables->GetINTEntry(nAppearance, sColumn, &nLightColor);
        }
        if (!bFailed)
        {
            m_bLightStateChanged = TRUE;
            m_bLightIsOn = bLightIsOn;
        }
    }
}
#endif
BOOL CSWSPlaceable::GetLightIsOn()  // PC 0x00587A60 GOG 0x00587AE0 Xbox 0x00221350
{
    int nLightColor;
    bool bFailed;
    {
        CExoString sColumn("LightColor");
        unsigned long nAppearance = m_nAppearance;
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pPlaceables = p2DArrays->m_pPlaceables;
        bFailed = !pPlaceables->GetINTEntry(nAppearance, sColumn, &nLightColor);
    }
    if (bFailed)
        return FALSE;

    return m_bLightIsOn;
}
// PC 0x00587B00 GOG 0x00587B80 Xbox 0x002213C0
int CSWSPlaceable::GetBodyBagAppearance()
{
    int nAppearance;
    bool bFailed;
    {
        CExoString sColumn("Appearance");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(p2DArrays->m_pBodyBag);
        C2DA* pBodyBag = p2DArrays->m_pBodyBag;
        bFailed = !pBodyBag->GetINTEntry(m_nBodyBag, sColumn, &nAppearance);
    }
    if (bFailed)
    {
        int nBodyBag;
        {
            CExoString sColumn("BodyBag");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pAppearance = p2DArrays->m_pAppearance;
            bFailed = !pAppearance->GetINTEntry(m_nAppearance, sColumn, &nBodyBag);
        }
        if (bFailed)
            nBodyBag = CTwoDimArrays::BODY_BAG_DEFAULT_ROW;

        {
            CExoString sColumn("Appearance");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pBodyBag);
            C2DA* pBodyBag = p2DArrays->m_pBodyBag;
            bFailed = !pBodyBag->GetINTEntry(nBodyBag, sColumn, &nAppearance);
        }
        if (bFailed)
            nAppearance = CTwoDimArrays::BODY_BAG_DEFAULT_APPEARANCE;
    }

    return (unsigned char)nAppearance;
}
// PC 0x00587C70 GOG 0x00587CF0 Xbox 0x002214F0
BOOL CSWSPlaceable::NoNonWalkPolys(const Vector& vStart, const Vector& vEnd,
                                   const float& fDistance, const float& fWidth,
                                   const float& fHeight,
                                   CWalkHitInfo* pWalkHitInfo)
{
    m_cSurfaceMesh.m_vWorldPosition = m_vPosition;
    m_cSurfaceMesh.m_qOrientation = m_qOrientation;
    return m_cSurfaceMesh.NoNonWalkPolys(vStart, vEnd, fDistance, fWidth,
                                         fHeight, pWalkHitInfo);
}
// PC 0x00587CE0 GOG 0x00587D60 Xbox 0x00221560
void CSWSPlaceable::SetOrientation(const Quaternion& qOrientation)
{
    m_qOrientation = qOrientation;

    Vector vOrientation(
        2.0f * (qOrientation.m_fX * qOrientation.m_fY -
                qOrientation.m_fW * qOrientation.m_fZ),
        1.0f - 2.0f * (qOrientation.m_fX * qOrientation.m_fX +
                       qOrientation.m_fZ * qOrientation.m_fZ),
        0.0f);
    vOrientation = normalize(vOrientation);
    CSWSObject::SetOrientation(vOrientation);
}
// PC 0x00587D80 GOG 0x00587E00 Xbox 0x00221630
void CSWSPlaceable::OnEndDialog(CSWSObject* pObject)
{
    g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONENDDIALOGUE], m_nId,
                                 1);
    m_nComputerUseBonus = 0;
}
// PC 0x00587DB0 GOG 0x00587E30 Xbox 0x00221660
CSWCPlaceable* CSWSPlaceable::GetClientPlaceable()
{
    if (GetClientObject() != NULL)
        return GetClientObject()->AsSWCPlaceable();

    return NULL;
}
// PC 0x0058A330 GOG 0x0058A3B0 Xbox 0x00223970
unsigned long CSWSPlaceable::GetItemCount(BOOL bDropableOnly)
{
    if (!m_bHasInventory)
        return 0;

    CItemRepository* pRepository = m_pcItemRepository;
    int nCount = 0;
    if (pRepository != NULL)
    {
        for (unsigned int i = 0; i < pRepository->GetNumItems(); i++)
        {
            CSWSItem* pItem = pRepository->ItemListGetItem(i);
            if (NWSPLACEABLE_DEBUG)
            {
                EXOLOG("CSWSPlaceable::GetItemCount() item %lu\n", pRepository->m_lstItems[i]);
            }
            if (pItem != NULL &&
                (!bDropableOnly || pItem->m_bDropable != 0))
                nCount++;
        }
    }

    return nCount;
}
// PC 0x0058A390 GOG 0x0058A410 Xbox 0x002239D0
void CSWSPlaceable::ClosePlaceableForAllPlayers()
{
    CExoLinkedListNode* pPosition;
    CSWSPlayer* pPlayer;
    CSWSObject* pPlayerObject;

    CExoLinkedList < CSWSClient >* pPlayerList = g_pAppManager->GetServerExoApp()->GetPlayerList();
    for (pPosition = pPlayerList->GetHeadPos(); pPosition != NULL;
         pPlayerList->GetNext(pPosition))
    {
        pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
        if (pPlayer != NULL)
        {
            pPlayerObject = pPlayer->GetGameObject();
            if (pPlayerObject != NULL &&
                pPlayer->m_pContainerGUI->m_oidContainer == m_nId)
            {
                CloseInventory(pPlayerObject->GetId(), TRUE);
            }
        }
    }
}
// PC 0x0058A7E0 GOG 0x0058A860 Xbox 0x00223D80
void CSWSPlaceable::EventHandler(unsigned long nEventId, OBJECT_ID oidCaller,
                                 void* pEventData, unsigned long nCalendarDay,
                                 unsigned long nTimeOfDay)
{
    if (nEventId == CServerAIMaster::EVENT_FEEDBACK_MESSAGE)
    {
        CSWCCMessageData* pMessageData = (CSWCCMessageData*)pEventData;
        if (pMessageData != NULL)
        {
            CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCaller);
            if (pMessageData->m_nType == CSWCCMessageData::DATA_TYPE_SAVING_THROW)
            {
                if (pCreature != NULL)
                {
                    pCreature->BroadcastSavingThrowData(pMessageData);
                }
                delete pMessageData;
            }
            else if (pMessageData->m_nType == CSWCCMessageData::DATA_TYPE_FEEDBACK)
            {
                if (pCreature != NULL)
                {
                    pCreature->SendFeedbackMessage(pMessageData->GetInteger(0), pMessageData);
                }
                else
                {
                    delete pMessageData;
                }
            }
            else if (pCreature != NULL)
            {
                pCreature->SendFeedbackMessage(pMessageData->GetInteger(0), pMessageData);
            }
            else
            {
                delete pMessageData;
            }
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_ON_MELEE_ATTACKED)
    {
        CSWSCombatAttackData* pAttackData = (CSWSCombatAttackData*)pEventData;
        CSWSCreature* pAttacker = NULL;
        CSWSItem* pWeapon = NULL;

        if (pEventData != NULL)
        {
            CSWCCMessageData* pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(0, oidCaller);
            pMessageData->SetObjectID(1, GetId());
            if (g_bEnableCombatDebugging)
            {
                pMessageData->SetString(0, pAttackData->m_sAttackDebugText);
            }
            pAttacker = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCaller);
            if (pAttacker != NULL)
            {
                pAttacker->BroadcastAttackDataToParty(pMessageData, pAttackData);
                pAttacker->RemoveCombatInvisibilityEffects();
            }
            delete pMessageData;
            SetLastAttackType(pAttackData->m_nAttackType);
            SetLastAttackMode(pAttackData->m_nAttackMode);
            if (pAttackData->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_RIGHTHAND ||
                pAttackData->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_EXTRA_RIGHTHAND)
            {
                pWeapon = pAttacker->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
            }
            else if (pAttackData->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_LEFTHAND)
            {
                pWeapon = pAttacker->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
            }
            else if (pAttackData->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_UNARMED ||
                     pAttackData->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_EXTRA_UNARMED)
            {
                pWeapon = pAttacker->m_pInventory->GetItemInSlot(INVENTORY_SLOT_HANDS);
            }
            else if (pAttackData->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_CREATURE1)
            {
                pWeapon = pAttacker->m_pInventory->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON1);
            }
            else if (pAttackData->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_CREATURE2)
            {
                pWeapon = pAttacker->m_pInventory->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON2);
            }
            else if (pAttackData->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_CREATURE3)
            {
                pWeapon = pAttacker->m_pInventory->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON3);
            }
        }
        else
        {

            pAttacker = (CSWSCreature*)oidCaller;
        }
        m_oidLastAttacker = oidCaller;
        SetLastHostileActor(oidCaller, FALSE);
        if (pAttacker != NULL)
        {
            pAttacker->BroadcastCombatStateToParty(OBJECT_INVALID);
            pAttacker->RemoveCombatInvisibilityEffects();
            if (pWeapon != NULL)
            {
                pAttacker->m_oidLastWeaponAttackedWith = pWeapon->GetId();
            }
            else
            {
                pAttacker->m_oidLastWeaponAttackedWith = OBJECT_INVALID;
            }
        }
        g_pVirtualMachine->RunScript(GetScriptName(SCRIPT_ONMELEEATTACKED), m_nId, 1);
        if (m_nTrapFlag == 1 && pAttacker != NULL)
        {
            Vector vDistance = pAttacker->m_vPosition - m_vPosition;
            if (vDistance * vDistance <= 16.0f)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, oidCaller, GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_ACQUIRE_ITEM)
    {
        CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidCaller);
        if (pItem != NULL)
        {
            AcquireItem(&pItem, OBJECT_INVALID, TRUE);
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_SIGNAL_EVENT)
    {
        CScriptEvent* pScriptEvent = (CScriptEvent*)pEventData;

        switch (pScriptEvent->m_nType)
        {
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_FAIL_TO_OPEN:
            m_oidLastTriggeredBy = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONFAILTOOPEN], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_OPEN:
            m_oidLastOpenedBy = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONOPEN], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_CLOSE:
            m_oidLastClosedBy = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONCLOSED], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_DAMAGED:
            m_oidLastDamager = oidCaller;
            SetLastHostileActor(oidCaller, FALSE);
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONDAMAGED], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_DEATH:
            SetAnimation(PLACEABLE_ANIMATION_DESTROYED);
            m_oidLastKiller = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONDEATH], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_DISARM:
            if (m_nTrapFlag != 0)
            {
                m_nTrapFlag = 0;
                m_oidLastDisarmedBy = oidCaller;
                g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONDISARM], GetId(), 1);
            }
            if (m_poidCreatures.num > 0)
            {
                m_poidCreatures.SetSize(0);
            }
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_HEARTBEAT:
            m_nLastHeartbeatScriptCalendarDay = nCalendarDay;
            m_nLastHeartbeatScriptTimeOfDay = nTimeOfDay;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONHEARTBEAT], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_USED:
            if (m_bUseable)
            {
                m_oidLastUsedBy = oidCaller;
                g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONUSED], GetId(), 1);
            }
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED:
            {
                int nTriggerFlag = pScriptEvent->GetInteger(0);
                BOOL bTriggered = pScriptEvent->GetInteger(1);
                if (pScriptEvent->GetInteger(2) == 0 || bTriggered)
                {
                    CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCaller);
                    if ((pCreature != NULL &&
                         pCreature->GetStats()->GetEffectImmunity(CSWSEffectListHandler::IMMUNITY_TYPE_MINE, NULL)) ||
                        (nTriggerFlag == 0 &&
                         (GetReputation(oidCaller, FALSE) >= MIN_FRIENDLY_REPUTATION || m_nFaction == pCreature->GetStats()->m_nFactionId)) ||
                        m_nTrapFlag == 0)
                    {
                        break;
                    }
                    if (pCreature != NULL)
                    {
                        pCreature->SendFeedbackMessage(FEEDBACK_TRAP_TRIGGERED, NULL);
                    }
                    m_oidLastTriggeredBy = oidCaller;
                    g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONTRAPTRIGGERED], GetId(), 1);
                    if (m_bTrapOneShot)
                    {
                        m_nTrapFlag = 0;
                        if (GetArea() != NULL)
                        {
                            OBJECT_ID oidPlaceable = GetId();
                            CSWSArea* pArea = GetArea();
                            if (pArea->m_pTrapList.Contains(oidPlaceable))
                            {
                                OBJECT_ID oidObject = GetId();
                                CSWSArea* pTrapArea = GetArea();
                                pTrapArea->m_pTrapList.Remove(oidObject);
                            }
                        }
                        CSWSTrigger* pTrapTrigger = m_pTrapTrigger;
                        if (pTrapTrigger != NULL)
                        {
                            pTrapTrigger->SetFadeOutTime(1);
                            pTrapTrigger->RemoveFromArea();
                            delete pTrapTrigger;
                        }
                    }
                    if (m_poidCreatures.num > 0)
                    {
                        m_poidCreatures.SetSize(0);
                    }
                    break;
                }
                CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCaller);
                if (m_nTrapFlag == 0)
                    break;
                int nRoll = pCreature->m_pStats->GetSkillRank(CSWRules::SKILL_DEMOLITIONS, NULL, FALSE) / 20 + 20;
                nRoll += pScriptEvent->GetInteger(3);
                if (nRoll >= GetOpenLockDC())
                {
                    m_bLocked = FALSE;
                    CScriptEvent* pUnlockEvent = new CScriptEvent;
                    pUnlockEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_UNLOCKED;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, pCreature->GetId(), GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pUnlockEvent);
                }
                pCreature->SendFeedbackMessage(FEEDBACK_TRAP_TRIGGERED, NULL);
                m_oidLastTriggeredBy = oidCaller;
                m_nTrapFlag = 0;
                if (GetArea() != NULL)
                {
                    OBJECT_ID oidPlaceable = GetId();
                    CSWSArea* pArea = GetArea();
                    if (pArea->m_pTrapList.Contains(oidPlaceable))
                    {
                        OBJECT_ID oidObject = GetId();
                        CSWSArea* pTrapArea = GetArea();
                        pTrapArea->m_pTrapList.Remove(oidObject);
                    }
                }
                if (m_poidCreatures.num > 0)
                {
                    m_poidCreatures.SetSize(0);
                }
                CSWSTrigger* pTrapTrigger = m_pTrapTrigger;
                if (pTrapTrigger != NULL)
                {
                    unsigned char nTrapType = pTrapTrigger->m_nTrapType;
                    if (nTrapType >= CSWCTrigger::TRAP_FRAGMENTATION_MINE_MINOR && nTrapType <= CSWCTrigger::TRAP_FRAGMENTATION_MINE_DEADLY)
                    {
                        CSWCTrigger* pClientTrigger = pTrapTrigger->GetClientTrigger();
                        Vector vPosition = pClientTrigger->m_vPosition;
                        vPosition.m_fZ -= 2.0f;
                        pClientTrigger->SetPosition(vPosition);
                    }
                    pTrapTrigger->SetFadeOutTime(1);
                    pTrapTrigger->RemoveFromArea();
                    delete pTrapTrigger;
                }
                break;
            }
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_DIALOGUE:
            m_oidLastSpeaker = oidCaller;
            m_nMatchedPos = pScriptEvent->GetInteger(1);
            m_sLastListenText = pScriptEvent->GetString(0);
            g_pAppManager->GetServerExoApp()->SetLastConversation(pScriptEvent->GetString(0));
            m_nConversationType = pScriptEvent->GetInteger(2);
            g_pAppManager->GetServerExoApp()->SetActionConversation(TRUE);
            g_pAppManager->GetServerExoApp()->SetIgnoreConversationStartRange(pScriptEvent->GetInteger(3));
            ClearMatchedExpressionStrings();
            for (int i = 1; i < pScriptEvent->GetInteger(0); i++)
            {
                AddMatchedExpressionString(pScriptEvent->GetString(i));
            }
            if (&m_sScripts[SCRIPT_ONDIALOG] != NULL &&
                (m_sScripts[SCRIPT_ONDIALOG].IsEmpty() || m_sScripts[SCRIPT_ONDIALOG] == "default"))
            {
                m_sScripts[SCRIPT_ONDIALOG] = "k_hen_dialogue01";
            }
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONDIALOG], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_INVENTORY_DISTURBED:
            m_oidLastDisturbed = oidCaller;
            m_nInventoryDisturbType = pScriptEvent->GetInteger(0);
            m_oidInventoryDisturbItem = pScriptEvent->GetObjectID(0);
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONINVDISTURBED], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_LOCKED:
            m_oidLastLockedBy = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONLOCK], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_UNLOCKED:
            m_oidLastUnlockedBy = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONUNLOCK], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_SPELLCASTAT:
            m_oidLastSpellCaster = pScriptEvent->GetObjectID(0);
            m_nLastSpellCastAtMeId = pScriptEvent->GetInteger(0);
            m_bLastSpellCastAtMeHarmful = pScriptEvent->GetInteger(1);
            if (m_bLastSpellCastAtMeHarmful)
            {
                SetLastHostileActor(m_oidLastSpellCaster, FALSE);
                OBJECT_ID oidCaster = m_oidLastSpellCaster;
                CSWSCreature* pCaster = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCaster);
                if (pCaster != NULL)
                {
                    pCaster->BroadcastCombatStateToParty(OBJECT_INVALID);
                    pCaster->SetExcitedState(EXCITED_ACTION_ATTACK);
                    pCaster->RemoveCombatInvisibilityEffects();
                }
            }
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONSPELLCASTAT], GetId(), 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_USER_DEFINED_EVENT:
            m_nCustomScriptEventId = pScriptEvent->GetInteger(0);
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ONUSERDEFINED], GetId(), 1);
            break;
        default:
            break;
        }
        delete pScriptEvent;
    }
    else if (nEventId == CServerAIMaster::EVENT_DESTROY_OBJECT)
    {
        ClosePlaceableForAllPlayers();
        SpawnBodyBag();
        RemoveFromArea();
        if (this != NULL)
        {
            delete this;
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_REMOVE_FROM_AREA)
    {
        RemoveFromArea();
    }
    else if (nEventId == CServerAIMaster::EVENT_APPLY_EFFECT)
    {
        if (pEventData != NULL)
        {
            ApplyEffect((CGameEffect*)pEventData, FALSE, FALSE);
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_REMOVE_EFFECT)
    {
        if (pEventData != NULL)
        {
            RemoveEffectById(*(unsigned __int64*)pEventData);
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_PLAY_ANIMATION)
    {
        if (pEventData != NULL)
        {
            if (!GetDead())
            {
                SetAnimation((int)pEventData);
            }
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_TIMED_EVENT)
    {
        if (pEventData != NULL)
        {
            g_pVirtualMachine->RunScriptSituation(pEventData, GetId(), TRUE);
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_SPELL_IMPACT)
    {
        CSWSSpellScriptData* pSpellData = (CSWSSpellScriptData*)pEventData;
        if (pSpellData != NULL && pSpellData->m_oidCaster == oidCaller)
        {
            m_nLastSpellId = pSpellData->m_nSpellId;
            m_oidLastSpellTarget = pSpellData->m_oidTarget;
            SetSpellTargetPosition(pSpellData->m_vTargetPosition);
            m_nLastSpellForcePointCost = pSpellData->m_nFinalForceCost;
            if (pSpellData->m_oidTarget != OBJECT_INVALID)
            {
                CGameObject* pTarget;
                if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(pSpellData->m_oidTarget,
                                                                                    &pTarget) ==
                        CGameObjectArray::SUCCESS &&
                    pTarget->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
                {
                    CSWSArea* pArea = ((CSWSObject*)pTarget)->GetArea();
                    if (GetArea() == pArea)
                    {
                        SetSpellTargetPosition(((CSWSObject*)pTarget)->m_vPosition);
                    }
                }
            }
            SetEffectSpellId(pSpellData->m_nSpellId);
            m_nSavingThrowSpellId = pSpellData->m_nSpellId;
            g_pVirtualMachine->RunScript(&pSpellData->m_sScript, GetId(), 1);
            SetEffectSpellId(-1);
        }
        delete pEventData;
    }
    else if (nEventId == CServerAIMaster::EVENT_OPEN_OBJECT)
    {
        if (pEventData != NULL)
        {
            OpenInventory(*(OBJECT_ID*)pEventData, FALSE);
            delete (unsigned long*)pEventData;
        }
    }
    return;
}
// PC 0x0058B510 GOG 0x0058B590 Xbox 0x00224AB0
unsigned long CSWSPlaceable::AcquireItemsFromObject(OBJECT_ID oidSource,
                                        BOOL bDropableOnly)
{
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidSource);
    CSWSPlaceable* pPlaceable =
        g_pAppManager->GetServerExoApp()->GetPlaceableByGameObjectID(oidSource);

    if (pCreature == NULL && pPlaceable == NULL)
        return 0;
    if (pCreature != NULL &&
        (pCreature->m_pInventory == NULL ||
         pCreature->GetItemRepository(TRUE) == NULL))
        return 0;
    if (pPlaceable != NULL && pPlaceable->m_pcItemRepository == NULL)
        return 0;

    CItemRepository* pRepository;
    if (pCreature != NULL)
        pRepository = pCreature->GetItemRepository(TRUE);
    else if (pPlaceable != NULL)
    {
        pRepository = pPlaceable->m_pcItemRepository;
        bDropableOnly = FALSE;
    }

    int nCount = 0;
    CSWSItem* pItem;
    CExoArrayList<CSWSItem*> lstItems;
    if (pCreature != NULL)
    {
        for (unsigned char nSlot = 0;
             nSlot < CSWInventory::EQUIPMENT_SLOT_COUNT; nSlot++)
        {
            CSWInventory* pInventory = pCreature->m_pInventory;
            pItem = pInventory->GetItemInSlot(1 << nSlot);
            if (pItem != NULL &&
                (!bDropableOnly || pItem->m_bDropable != 0))
                lstItems.Add(pItem);
        }
    }
    for (unsigned int i = 0; i < pRepository->m_lstItems.num; i++)
    {
        pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL &&
            (!bDropableOnly || pItem->m_bDropable != 0))
            lstItems.Add(pItem);
    }
    for (int j = 0; j < lstItems.num; j++)
    {
        pItem = lstItems[j];
        if (pItem != NULL && AcquireItem(&pItem, oidSource, TRUE))
            nCount++;
    }

    if (pCreature != NULL && (unsigned long)pCreature->GetGold() > 0)
    {
        pItem = new CSWSItem(OBJECT_INVALID);
        CResRef cCredits("g_i_credits001");
        pItem->LoadFromTemplate(cCredits);
        pItem->m_nStackSize = pCreature->GetGold();
        pCreature->SetGold(0);
        AcquireItem(&pItem, OBJECT_INVALID, TRUE);
    }
    return nCount;
}
// PC 0x0057F6F0 GOG 0x0057F770 Xbox 0x00225150
void CSWSPlaceable::DoDamage(int nDamage)
{
    if (!m_bPlotObject)
    {
        CSWSObject::DoDamage(nDamage);
    }
}

// Dead code: not in the PC executable
void CSWSPlaceable::DropItemsIntoArea()
{
    Vector vPosition;

    if (m_bHasInventory && m_pcItemRepository != NULL)
    {
        vPosition = *GetPosition();
        for (unsigned int i = 0; i < m_pcItemRepository->m_lstItems.num; i++)
        {
            CSWSItem* pItem = m_pcItemRepository->ItemListGetItem(i);
            if (m_pcItemRepository->GetItemInRepository(pItem, FALSE) == 1)
            {
                m_pcItemRepository->RemoveItem(pItem);
                pItem->SetPossessor(OBJECT_INVALID, TRUE, TRUE, OBJECT_INVALID);
            }
            pItem->AddToArea(GetArea(), vPosition.m_fX, vPosition.m_fY,
                             vPosition.m_fZ, TRUE);
        }
    }
}

#ifdef _XBOX

void CSWSPlaceable::SetLightIsOn(BOOL bLightIsOn)  // Xbox 0x002212C0
{
    int nLightColor;
    if (m_bLightIsOn == bLightIsOn ||
        !g_pRules->m_p2DArrays->GetPlaceables()->GetINTEntry(GetAppearance(), "LightColor", &nLightColor))
    {
        return;
    }
    m_bLightStateChanged = TRUE;
    m_bLightIsOn = bLightIsOn;
}
#endif
