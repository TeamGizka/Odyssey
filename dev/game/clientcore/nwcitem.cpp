#include "exobase.h"
#include "nwcitem.h"
#include "nwccreature.h"
#include "nwsitem.h"
#include "nwrules.h"
#include "clientexoapp.h"
#include "nwcanimbase.h"
#include "nwitem.h"
#include "exobase.h"
#include "clientaimaster.h"
#include "nwcarea.h"
#include "serverexoapp.h"
#include "nwcmodule.h"
#include "guiingame.h"
#include "nwcanimbase.h"
#include "aurlightmanager.h"
#include "exotlktable.h"
#include "worldtimer.h"

static int enableitemgroundalignment = 0;
// PC 0x00646230  Xbox 0x0009F260
CSWCItem::CSWCItem(unsigned long nBaseItem)
    : CSWItem(), CSWCObject(CGameObject::OBJECT_TYPE_ITEM)
{
    m_nLastEquipSlot = -1;
    m_nAttachSlot = INVENTORY_SLOT_INVALID;
    m_oidEquippedBy = OBJECT_INVALID;
    m_nEquipSlot = INVENTORY_SLOT_INVALID;
    m_nInventorySlot = INVENTORY_SLOT_INVALID;
    m_bAttached = FALSE;
    m_nContainerType = 0xff;
    m_nContainerSlot = 0xff;
    m_nBaseItem = nBaseItem;
    m_nRepositoryPosY = 0xff;
    m_nRepositoryPosX = 0xff;
    m_nNumActiveProperties = 0;
    m_pActiveProperties = NULL;
    m_bIdentified = FALSE;
    m_bInRepository = FALSE;
    m_nStackSize = -1;
    m_bCanUse = FALSE;
    m_nArmorClass = 0;
    m_nModelVariation = 1;
    m_oidVisibleOwner = OBJECT_INVALID;
    for (int i = 0; i < 8; i++)
    {
        m_anItemPropertyUsesLeft[i] = 0;
    }
    m_nActivePropertyIndex = INVALID_ACTIVE_PROPERTY_INDEX;
    m_nBodyVariation = 0;
    m_pVisualEffect = NULL;
    m_bVisualEffectLoaded = FALSE;
    m_pPowerSound = NULL;
    m_bPowered = FALSE;
    m_bPowerSoundPlaying = FALSE;
}

#include "appmanager.h"

static inline void TraceClientItem();
#define NWCITEM_TRACE() TraceClientItem()
// PC 0x00646390  Xbox 0x0009F3D0
void CSWCItem::AIUpdate()
{
    unsigned long nDay;
    unsigned long nTime;
    unsigned long nDeltaDay;
    unsigned long nDeltaTime;

    g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(
        &nDay, &nTime);
    g_pAppManager->GetClientExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nLastUpdateDay, m_nLastUpdateTime,
        &nDeltaDay, &nDeltaTime);
    m_nTimeDelta = nDeltaTime;

    UpdatePopUpBubble();
    if (FadeObject())
    {
        CSWCObject* pObject = this;
        CClientAIMaster* pAIMaster =
            g_pAppManager->GetClientExoApp()->GetClientAIMaster();
        pAIMaster->m_lstObjects.RemoveObject(pObject);
        CGameObject* pGameObject;
        OBJECT_ID nId = m_nId;
        if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()->Delete(
                nId, &pGameObject) == CGameObjectArray::SUCCESS &&
            pGameObject != NULL)
        {
            delete this;
            return;
        }
    }

    if (m_pVisualEffect != NULL)
    {
        float fTime = 0.0f;
        m_pVisualEffect->GetAnimation("impact", &fTime, NULL);
        if (fTime == -1.0f)
        {
            m_pVisualEffect->AttachToObject(NULL, "", Gob::ATTACH_NORMAL);
            delete m_pVisualEffect;
            m_pVisualEffect = NULL;
            g_pAppManager->GetClientExoApp()->GetClientAIMaster()->RemoveObject(this);
        }
    }

    m_nLastUpdateDay = nDay;
    m_nLastUpdateTime = nTime;
}
// PC 0x00646500  Xbox 0x0009F540
BOOL CSWCItem::LoadModel(const CResRef& cModel, unsigned char nModel,
                         unsigned char nFlags)
{
    if (m_pAnimBase == NULL)
    {
        m_pAnimBase = new CSWCAnimBase;
        if (m_pAnimBase == NULL)
        {
            return FALSE;
        }
    }

    if (!GetAnimationBase()->LoadModel(cModel, nModel))
    {
        return FALSE;
    }

    CAurObject* pModel = GetAnimationBase()->GetModel(nModel);
    if (pModel != NULL)
    {
        pModel->SetExternalData(this);
        pModel->SetExternalDataType(CGameObject::OBJECT_TYPE_ITEM);
    }
    pModel->SetLightPriority(5);

    if (nModel == CSWCAnimBase::MODEL_SLOT_MAIN)
    {
        m_fHeadHitHeight = 0.5f;
    }

    return TRUE;
}
// PC 0x00646600  Xbox 0x0009F650
int CSWCItem::SetEquippedBy(CSWCCreature* pCreature)
{
    int nEquippedBy = (int)pCreature;
    if (pCreature != NULL)
    {
        nEquippedBy = (int)pCreature->GetId();
        m_oidEquippedBy = nEquippedBy;
    }
    else
    {
        m_oidEquippedBy = OBJECT_INVALID;
    }
    return nEquippedBy;
}
// PC 0x00646630  Xbox 0x0009F680
CSWCCreature* CSWCItem::GetEquippedBy()
{
    OBJECT_ID nEquippedBy = m_oidEquippedBy;
    if (nEquippedBy == OBJECT_INVALID)
    {
        return NULL;
    }
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    return pClientExoApp->GetCreatureByGameObjectID(nEquippedBy);
}

// Dead code: not in the PC executable
void CSWCItem::ToggleContainerState(BOOL bOpen)
{
    g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInput_UseObject(m_nId);
}

// Dead code: not in the PC executable
BOOL CSWCItem::BuildUseSubmenu()
{
    if (m_nNumActiveProperties > 1)
    {
        int nActivateItems = 0;
        for (int i = 0; i < m_nNumActiveProperties; i++)
        {
            if (m_pActiveProperties[i].m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
            {
                nActivateItems++;
            }
        }

        if (nActivateItems > 1)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00646650  Xbox 0x0009F6A0
void CSWCItem::UnloadModel(unsigned char nModel)
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel(nModel);
    }
}
// PC 0x00646660  Xbox 0x0009F6C0
void CSWCItem::SetNumActiveProperties(int nNumActiveProperties)
{
    m_nNumActiveProperties = nNumActiveProperties;
    if (m_pActiveProperties != NULL)
    {
        delete[] m_pActiveProperties;
    }
    m_pActiveProperties = new CSWItemProperty[m_nNumActiveProperties];
}
// PC 0x006466A0  Xbox 0x0009F700
CSWItemProperty* CSWCItem::GetActiveProperty(int nIndex)
{
    if (nIndex < 0 || nIndex >= m_nNumActiveProperties)
    {
        return NULL;
    }
    return m_pActiveProperties + nIndex;
}

// Dead code: not in the PC executable
BOOL CSWCItem::GetActivePropertyByTypeExists(unsigned short nPropertyName, unsigned short nSubtype)
{
    for (int i = 0; i < m_nNumActiveProperties; i++)
    {
        if (m_pActiveProperties[i].m_nPropertyName == nPropertyName &&
            (nSubtype == 0 || m_pActiveProperties[i].m_nSubtype == nSubtype))
        {
            return TRUE;
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
CSWItemProperty* CSWCItem::GetActivePropertyByType(unsigned short nPropertyName, unsigned short nSubtype)
{
    for (int i = 0; i < m_nNumActiveProperties; i++)
    {
        if (m_pActiveProperties[i].m_nPropertyName == nPropertyName)
        {
            if (nSubtype == 0)
            {
                return &m_pActiveProperties[i];
            }
            if (m_pActiveProperties[i].m_nSubtype == nSubtype)
            {
                return &m_pActiveProperties[i];
            }
        }
    }
    return NULL;
}

// Dead code: not in the PC executable
void CSWCItem::ExamineItem()
{
    g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInput_Examine(m_nId);
}

// Dead code: not in the PC executable
void CSWCItem::PlayPickupSound()
{
    g_pExoSound->PlayOneShotSound("it_pickup", CExoSound::SOUND_TYPE_GUI, 0, 0, 0.0f, 0.0f);
}

// PC 0x006466D0  Xbox 0x0009F730
void CSWCItem::PlayDropSound()
{
    CResRef cSound;
    if (GetBaseItem()->m_nItemType >= CSWBaseItem::ITEM_TYPE_ARMOR_FIRST &&
        GetBaseItem()->m_nItemType <= CSWBaseItem::ITEM_TYPE_ARMOR_LAST)
    {
        switch (m_nArmorType)
        {
        case ARMOR_TYPE_CLOTH:
            cSound = "it_materialcloth";
            break;
        case ARMOR_TYPE_LEATHER:
            cSound = "it_armorleather";
            break;
        case ARMOR_TYPE_CHAIN:
            cSound = "it_armorchain";
            break;
        case ARMOR_TYPE_PLATE:
            cSound = "it_armorplate";
            break;
        }
    }
    else
    {
        unsigned char nSoundType =
            g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_nInvSoundType;
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        cSound = pClientExoApp->GetItemDropSound(nSoundType);
    }
    g_pExoSound->PlayOneShotSound(cSound, CExoSound::SOUND_TYPE_GUI,
                                 0, 0, 0.0f, 0.0f);
}
// PC 0x006467E0  Xbox 0x0009F850
int CSWCItem::GetActivePropertySpellID(int nIndex)
{
    if (nIndex >= m_nNumActiveProperties)
    {
        return -1;
    }
    if (m_pActiveProperties[nIndex].m_nPropertyName != CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
    {
        return -1;
    }
    return m_pActiveProperties[nIndex].m_nSubtype;
}
// PC 0x00646810  Xbox 0x0009F880
void CSWCItem::SetStackSize(int nStackSize)
{
    m_nStackSize = nStackSize;
    g_pRules->m_pBaseItemArray->GetBaseItem(m_nBaseItem);
}

enum
{
    ITEM_VISUAL_EFFECT_ACID = 1,
    ITEM_VISUAL_EFFECT_FROST = 2,
    ITEM_VISUAL_EFFECT_ELECTRICAL = 3,
    ITEM_VISUAL_EFFECT_FIRE = 4,
    ITEM_VISUAL_EFFECT_SONIC = 5,
    ITEM_VISUAL_EFFECT_HOLY = 6,
    ITEM_VISUAL_EFFECT_NEGATIVE = 7
};
// Dead code: not in the PC executable
BOOL CSWCItem::LoadVisualEffect(unsigned char nEffect)
{
    CExoString sModel;
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(m_nBaseItem);
    if (pBaseItem == NULL)
    {
        return FALSE;
    }
    sModel = pBaseItem->m_ItemClassResRefChunk;
    switch (nEffect)
    {
    case ITEM_VISUAL_EFFECT_ACID:
        sModel = sModel + "_fxacid";
        break;
    case ITEM_VISUAL_EFFECT_FROST:
        sModel = sModel + "_fxfrost";
        break;
    case ITEM_VISUAL_EFFECT_ELECTRICAL:
        sModel = sModel + "_fxelect";
        break;
    case ITEM_VISUAL_EFFECT_FIRE:
        sModel = sModel + "_fxfire";
        break;
    case ITEM_VISUAL_EFFECT_SONIC:
        sModel = sModel + "_fxsonic";
        break;
    case ITEM_VISUAL_EFFECT_HOLY:
        sModel = sModel + "_fxholy";
        break;
    case ITEM_VISUAL_EFFECT_NEGATIVE:
        sModel = sModel + "_fxneg";
        break;
    default:
        return FALSE;
    }
    if (!m_pAnimBase->LoadModel(CResRef(sModel), MODEL_SLOT_VISUAL_EFFECT))
    {
        return FALSE;
    }
    m_bVisualEffectLoaded = TRUE;
    return TRUE;
}
// PC 0x00646830  Xbox 0x0009F8A0
void CSWCItem::ShowVisualEffect()
{
    if (m_pAnimBase != NULL)
    {
        CAurObject* pModel = GetModel(CSWCAnimBase::MODEL_WINGS, TRUE);
        if (pModel != NULL)
        {
            CAurObject* pHead = GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
            if (pHead != NULL)
            {
                pModel->AttachToObject(pHead, "root", Gob::ATTACH_NORMAL);
            }
        }
    }
}

inline void CSWCItem::HideVisualEffect()
{
    if (m_pAnimBase != NULL)
    {
        CAurObject* pModel = GetModel(CSWCAnimBase::MODEL_WINGS, TRUE);
        if (pModel != NULL)
        {
            pModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            pModel->AttachToScene(NULL);
        }
    }
}
// PC 0x00646880  Xbox 0x0009F8F0
void CSWCItem::SpawnVisualEffect(const CExoString& sModel,
                                 const CExoString& sHook)
{
    if (m_pVisualEffect != NULL)
    {
        delete m_pVisualEffect;
        m_pVisualEffect = NULL;
    }
    m_pVisualEffect = NewCAurObject((char*)sModel.CStr(),
                                         "specialattack", NULL, NULL);
    if (m_pVisualEffect != NULL)
    {
        m_pVisualEffect->AttachToObject(
            GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE), sHook.CStr(), 0);
        m_pVisualEffect->PlayAnimation("impact", 1.0f, 1, 0.0f);
    }
    g_pAppManager->GetClientExoApp()->GetClientAIMaster()->AddObject(this);
}

inline void CSWCItem::ComputeZValue(Vector* pPosition, float fOffset,
                                        Vector* pNormal)
{
    float fZ = 0.0f;
    if (m_pArea != NULL)
    {
        fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
            m_pArea->m_cAreaResRef, *pPosition, TRUE);
    }
    pPosition->m_fZ = fZ + fOffset;
}
// PC 0x00646930  Xbox 0x0009F9A0
void CSWCItem::SetArea(CSWCArea* pArea)
{
    if (pArea != NULL)
    {
        HideVisualEffect();
    }
    else
    {
        ShowVisualEffect();
    }
    BOOL bMoved = (pArea != NULL && m_pArea != pArea);
    CSWCObject::SetArea(pArea);
    if (bMoved)
    {
        SetPosition(m_vPosition);
    }
}
// PC 0x006469B0  Xbox 0x0009FA20
void CSWCItem::SetItemPropertyUsesLeft(int nIndex, unsigned short nUsesLeft)
{
    if (nIndex < 8)
    {
        m_anItemPropertyUsesLeft[nIndex] = nUsesLeft;
        if (nIndex == m_nActivePropertyIndex && nUsesLeft == 0)
        {
            int i;
            for (i = 0; i < 8; i++)
            {
                CSWItemProperty* pProperty = GetActiveProperty(i);
                if (pProperty != NULL && pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM &&
                    m_anItemPropertyUsesLeft[i] > 0)
                {
                    m_nActivePropertyIndex = i;
                    break;
                }
            }
            if (i == 8)
            {
                m_nActivePropertyIndex = -1;
            }
        }
    }
}
// PC 0x00646A30  Xbox 0x0009FAA0
void CSWCItem::UpdateOrientation(const Vector& vNormal)
{
    Quaternion qOrientation;
    float fRoll = 0.0f;
    float fPitch = 0.0f;

    if (g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_nRotateOnGround ==
        CSWBaseItem::GROUND_ROTATION_ROLL)
    {
        fRoll = 90.0f;
    }
    else if (g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_nRotateOnGround ==
             CSWBaseItem::GROUND_ROTATION_PITCH)
    {
        fPitch = 90.0f;
    }

    qOrientation = YawPitchRoll(Yaw(m_vOrientation), fPitch, fRoll);
    if (enableitemgroundalignment != 0)
    {
        qOrientation = RotationArc(Vector(0.0f, 0.0f, 1.0f), vNormal) * qOrientation;
    }
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->SetOrientation(qOrientation);
    }
}
// PC 0x006825F0  Xbox 0x000B3350
void CSWCItem::UnloadModel()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel();
        delete m_pAnimBase;
        m_pAnimBase = NULL;
    }
}
// PC 0x00646BA0  Xbox 0x0009FC20
void CSWCItem::ResolveCreaturePoweredAnimations(BOOL bPower)
{
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->
        GetCreatureByGameObjectID(m_oidEquippedBy);
    if (pCreature != NULL)
    {
        unsigned char nPoweredAnimations = 0;
        if (pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) == GetId())
        {
            nPoweredAnimations = CSWCAnimBase::POWERED_ANIMATION_RIGHTHAND;
        }
        else if (pCreature->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND) == GetId())
        {
            nPoweredAnimations = CSWCAnimBase::POWERED_ANIMATION_LEFTHAND;
        }
        if (pCreature->GetAnimationBase() != NULL)
        {
            if (bPower && !m_bPowered)
            {
                nPoweredAnimations |= pCreature->GetAnimationBase()->m_nPoweredAnimations;
            }
            else if (!bPower && m_bPowered)
            {
                nPoweredAnimations = ~nPoweredAnimations &
                    pCreature->GetAnimationBase()->m_nPoweredAnimations;
            }
            else if (!bPower && !m_bPowered)
            {
                nPoweredAnimations &= ~(CSWCAnimBase::POWERED_ANIMATION_RIGHTHAND |
                    CSWCAnimBase::POWERED_ANIMATION_LEFTHAND);
            }

            if (GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_POWERED_HAND_39 &&
                GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_POWERED_HAND_40 &&
                GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_POWERED_HAND_41)
            {
                nPoweredAnimations |= CSWCAnimBase::POWERED_ANIMATION_OTHER;
            }
            else
            {
                nPoweredAnimations &= ~CSWCAnimBase::POWERED_ANIMATION_OTHER;
            }
            pCreature->GetAnimationBase()->m_nPoweredAnimations = nPoweredAnimations;
        }
    }
}
// PC 0x00646C90  Xbox 0x0009FD10
CSWSItem* CSWCItem::GetServerItem()
{
    if (GetServerObject() != NULL)
    {
        return GetServerObject()->AsSWSItem();
    }
    return NULL;
}
// PC 0x00646CD0  Xbox 0x0009FD50
CSWCItem::~CSWCItem()
{
    NWCITEM_TRACE();
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel(MODEL_SLOT_VISUAL_EFFECT);
    }
    UnloadModel();

    if (m_pActiveProperties != NULL)
    {
        delete[] m_pActiveProperties;
        m_pActiveProperties = NULL;
    }
    if (m_pVisualEffect != NULL)
    {
        m_pVisualEffect->AttachToObject(NULL, "", Gob::ATTACH_NORMAL);
        delete m_pVisualEffect;
        m_pVisualEffect = NULL;
    }
    if (m_pPowerSound != NULL)
    {
        delete m_pPowerSound;
    }
    m_pPowerSound = NULL;
}

// Dead code: not in the PC executable
CSWCItem* CSWCItem::GetItemByID(OBJECT_ID oidItem)
{
    CGameObject* pGameObject;
    if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()->GetGameObject(oidItem, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        return pGameObject->AsSWCItem();
    }
    return NULL;
}

// Dead code: not in the PC executable
void CSWCItem::UnloadVisualEffect()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel(MODEL_SLOT_VISUAL_EFFECT);
    }
}
// PC 0x00646DD0  Xbox 0x0009FE50
void CSWCItem::SetOrientation(const Vector& vOrientation)
{
    NWCITEM_TRACE();
    m_vOrientation = vOrientation;
    Vector vNormal(0.0f, 0.0f, 1.0f);
    if (enableitemgroundalignment && m_pArea)
    {
        Vector vPosition = m_vPosition;
        vPosition.m_fZ = 0.0f;
        ComputeZValue(&vPosition, 0.0f, &vNormal);
    }
    UpdateOrientation(vNormal);
}
// PC 0x00646E70  Xbox 0x0009FEF0
CExoString CSWCItem::GetName(BOOL bFullName)
{
    NWCITEM_TRACE();
    STR_RES strRes;
    CExoString sName;

    if (!bFullName)
    {
        return m_sName;
    }

    if (m_sName.GetLength() > 0 && m_bIdentified)
    {
        return m_sName;
    }

    int nNameStrRef =
        g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_nName;
    g_pTlkTable->Fetch(nNameStrRef, strRes);
    sName = strRes.m_sString;

    if (!m_bIdentified)
    {

        g_pTlkTable->Fetch(0, strRes);
        CExoString sSpace(" ");
        sName = sName + sSpace + strRes.m_sString;
    }

    return sName;
}
// PC 0x00647030  Xbox 0x000A00D0
void CSWCItem::SetPosition(const Vector& vPosition)
{
    NWCITEM_TRACE();
    Vector vNormal(0.0f, 0.0f, 1.0f);
    Vector vNewPosition = vPosition;

    vNewPosition.m_fZ = 0.0f;

    if (enableitemgroundalignment != 0)
    {
        ComputeZValue(&vNewPosition, 0.1f, &vNormal);
    }
    else
    {
        int nStaticTrimeshParts = hitcheck_static_trimesh_parts;
        hitcheck_static_trimesh_parts = 1;
        ComputeZValue(&vNewPosition, 0.1f, &vNormal);
        hitcheck_static_trimesh_parts = nStaticTrimeshParts;
    }

    CSWCObject::SetPosition(vNewPosition);

    if (enableitemgroundalignment != 0)
    {
        if (m_vOrientation * m_vOrientation > 0.00001f)
        {
            UpdateOrientation(vNormal);
        }
    }
}

// Dead code: not in the PC executable
void CSWCItem::ShowFeedbackBubbleText()
{
}

// PC 0x00647130  Xbox 0x000A0200
void CSWCItem::PowerItem(BOOL bPower, BOOL bOverride, BOOL bAnimate,
                         BOOL bSilent)
{
    NWCITEM_TRACE();
    CSWCArea* pModuleArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
    CSWMiniGame* pMiniGame = pModuleArea->m_pMiniGame;
    if (pMiniGame != NULL)
    {
        return;
    }
    if (GetEquippedBy() != NULL &&
        GetEquippedBy()->m_bOverrideLightsaberState == TRUE && !bOverride)
    {
        return;
    }
    if (bPower == TRUE &&
        g_pAppManager->GetClientExoApp()->GetAreaNotReadyToDisplay() == 1 &&
        !g_pAppManager->GetClientExoApp()->GetInGameGui()->IsGlobalFading())
    {
        ResolveCreaturePoweredAnimations(FALSE);
        return;
    }
    ResolveCreaturePoweredAnimations(bPower);
    if (g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_bPoweredItem != TRUE)
    {
        return;
    }
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetCreatureByGameObjectID(m_oidEquippedBy);
    if (bPower != m_bPowered)
    {
        Vector vPosition = GetAnimationBase()->GetModel(
            CSWCAnimBase::MODEL_SLOT_MAIN)->GetPosition();
        if (m_pPowerSound == NULL)
        {
            m_pPowerSound = new CExoSoundSource(
                g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_sPoweredSnd);
            m_pPowerSound->Set3D(TRUE);
            m_pPowerSound->SetPosition(vPosition);
        }
        unsigned short nTransitionAnimation;
        unsigned short nIdleAnimation;
        if (bPower)
        {
            nTransitionAnimation = ITEM_ANIMATION_POWER_UP;
            nIdleAnimation = ITEM_ANIMATION_POWERED;
            if (!bSilent && m_pPowerSound != NULL)
            {
                m_pPowerSound->SetPriorityGroup(CExoSound::PRIORITY_GROUP_POWERED_ITEM);
                m_pPowerSound->SetLooping(TRUE);
                m_pPowerSound->Set3D(TRUE);
                m_pPowerSound->SetPosition(vPosition);
                m_pPowerSound->Play();
            }
        }
        else
        {
            nTransitionAnimation = ITEM_ANIMATION_POWER_DOWN;
            nIdleAnimation = ITEM_ANIMATION_UNPOWERED;
            if (m_pPowerSound != NULL)
            {
                m_pPowerSound->Stop();
            }
        }
        if (bAnimate)
        {
            if (!m_bPowered)
            {
                if (m_pAnimBase->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN) != NULL)
                {
                    m_pAnimBase->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN)->PlayAnimation(
                        "NULL", 1.0f, 0, 0.0f);
                }
                if (!bSilent)
                {
                    g_pExoSound->Play3DOneShotSound(
                        g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_sPowerUpSnd,
                        vPosition, 0.0f, CExoSound::PRIORITY_GROUP_POWERED_ITEM,
                        0, 0, 0.0f, 0.0f);
                }
            }
            else if (!bSilent)
            {
                g_pExoSound->Play3DOneShotSound(
                    g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_sPowerDownSnd,
                    vPosition, 0.0f, CExoSound::PRIORITY_GROUP_POWERED_ITEM,
                    0, 0, 0.0f, 0.0f);
            }
            m_pAnimBase->SetAnimation(nTransitionAnimation, 1.0f,
                                      AnimRun::FLAG_SUPPRESS_KEY_REPORTS, 0.0f);
            m_pAnimBase->SetAnimation(nIdleAnimation, 1.0f,
                                      AnimRun::FLAG_CURRENT_ANIMATION_SUPPRESSED, 0.0f);
        }
        else
        {
            m_pAnimBase->SetAnimation(nIdleAnimation, 1.0f, 0, 0.0f);
        }
    }
    m_bPowered = bPower;
}

static inline void TraceClientItem()
{
}

#ifdef _XBOX
#include "aurconsole.h"
ConsoleFunc ConVenableitemgroundalignment("enableitemgroundalignment", &enableitemgroundalignment);
#endif
