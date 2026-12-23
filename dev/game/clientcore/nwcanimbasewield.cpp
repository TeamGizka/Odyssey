#include "nwcitem.h"
#include "appmanager.h"
#include "nwcanimbasewield.h"
#include "exobase.h"
#include "gameobjectarray.h"
#include "nwitem.h"
#include "clientexoapp.h"

// PC 0x006F45C0 GOG 0x006F41B0 Xbox 0x000C3110
CSWCAnimBaseWield::CSWCAnimBaseWield()
{
    m_nRightItemId = CGameObjectArray::INVALIDOBJID;
    m_nLeftItemId = CGameObjectArray::INVALIDOBJID;
    m_nAnimationType = ANIMATION_TYPE_WIELD;
    m_bWieldLimited = FALSE;
    m_resHiddenRight = "";
    m_resHiddenLeft = "";
    m_pHiddenRightModel = NULL;
    m_pHiddenLeftModel = NULL;
    m_bItemsHidden = FALSE;
    m_bHeadItemHidden = FALSE;
    m_bTorchLit = FALSE;
    m_pTorchSound = NULL;
}
// PC 0x006F46C0 GOG 0x006F4460 Xbox 0x000C3360
BOOL CSWCAnimBase::AddAnimationFlag(int nFlag)
{
    return AddAnimationFlagInternal(m_pModel, nFlag);
}
// PC 0x006F46E0 GOG 0x006F4480 Xbox 0x000C3380
BOOL CSWCAnimBase::RemoveAnimationFlag(int nFlag)
{
    return RemoveAnimationFlagInternal(m_pModel, nFlag);
}
// PC 0x006F4700 GOG 0x006F42B0 Xbox 0x000C31E0
CSWCAnimBaseWield::~CSWCAnimBaseWield()
{
    if (m_pTorchSound != 0)
    {
        delete m_pTorchSound;
        m_pTorchSound = 0;
    }
    if (m_pHiddenRightModel != 0)
    {
        m_pHiddenRightModel->AttachToObject(0, 0, Gob::ATTACH_NORMAL);
        m_pHiddenRightModel->AttachToScene(0);
        delete m_pHiddenRightModel;
        m_pHiddenRightModel = 0;
    }
    if (m_pHiddenLeftModel != 0)
    {
        m_pHiddenLeftModel->AttachToObject(0, 0, Gob::ATTACH_NORMAL);
        m_pHiddenLeftModel->AttachToScene(0);
        delete m_pHiddenLeftModel;
        m_pHiddenLeftModel = 0;
    }
    UnloadModel();
}
// PC 0x006F47F0 GOG 0x006F43A0 Xbox 0x000C32A0
void CSWCAnimBaseWield::SetWieldLimited(BOOL bLimited)
{
    m_bWieldLimited = bLimited;
}

// PC 0x006F4800 GOG 0x006F44A0 Xbox 0x000C33A0
BOOL CSWCAnimBaseWield::SetAnimationInternal(CAurObject* pObject,
                                             unsigned short nAnimation,
                                             float fSpeed, int nFlags,
                                             float fBlend)
{
    if (fSpeed == 0.0f)
    {
        fSpeed = 1.0f;
    }

    CSWCItem* pRightItem =
        g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(m_nRightItemId);
    CSWCItem* pLeftItem =
        g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(m_nLeftItemId);
    if (pRightItem != NULL || pLeftItem != NULL)
    {
        CExoString sAnimation = GetAnimationName(nAnimation);
        if (pRightItem != NULL)
        {
            CSWBaseItem* pBaseItem = pRightItem->GetBaseItem();
            if (pBaseItem->m_nItemType != CSWBaseItem::ITEM_TYPE_TORCH)
            {
                CAurObject* pModel1 = pRightItem->GetModel(MODEL_SLOT_MAIN, TRUE);
                if (pModel1 != NULL)
                {
                    pModel1->PlayAnimation(sAnimation.CStr(), fSpeed, nFlags, fBlend);
                }
                CAurObject* pModel2 = pRightItem->GetModel(MODEL_SLOT_HEAD, TRUE);
                if (pModel2 != NULL)
                {
                    pModel2->PlayAnimation(sAnimation.CStr(), fSpeed, nFlags, fBlend);
                }
                CAurObject* pModel3 = pRightItem->GetModel(MODEL_TAIL, TRUE);
                if (pModel3 != NULL)
                {
                    pModel3->PlayAnimation(sAnimation.CStr(), fSpeed, nFlags, fBlend);
                }
            }
        }
        if (pLeftItem != NULL)
        {
            CAurObject* pModel1 = pLeftItem->GetModel(MODEL_SLOT_MAIN, TRUE);
            if (pModel1 != NULL)
            {
                pModel1->PlayAnimation(sAnimation.CStr(), fSpeed, nFlags, fBlend);
            }
            CAurObject* pModel2 = pLeftItem->GetModel(MODEL_SLOT_HEAD, TRUE);
            if (pModel2 != NULL)
            {
                pModel2->PlayAnimation(sAnimation.CStr(), fSpeed, nFlags, fBlend);
            }
            CAurObject* pModel3 = pLeftItem->GetModel(MODEL_TAIL, TRUE);
            if (pModel3 != NULL)
            {
                pModel3->PlayAnimation(sAnimation.CStr(), fSpeed, nFlags, fBlend);
            }
        }
    }
    return CSWCAnimBaseTW::SetAnimationInternal(pObject, nAnimation, fSpeed,
                                                nFlags, fBlend);
}
// PC 0x006F4A70 GOG 0x006F43B0 Xbox 0x000C32B0
int CSWCAnimBaseWield::SetAnimationOnSubObjectInternal(
    CAurObject* pObject, unsigned char nSubObject, unsigned short nAnimation,
    float fSpeed, int nFlags, float fBlend)
{
    if (nSubObject != 0xFF)
    {
        return 0;
    }
    return SetAnimationInternal(pObject, nAnimation, fSpeed, nFlags, fBlend);
}
// PC 0x006F5250 GOG 0x006F4E70 Xbox 0x000C3CC0
CAurObject* CSWCAnimBaseWield::GetModel(unsigned char nSlot)
{
    switch (nSlot)
    {
    case MODEL_SLOT_RIGHT_ITEM:
        return GetItemAurObject(m_nRightItemId, ITEM_MODEL_MAIN);
    case MODEL_SLOT_RIGHT_ITEM_PART3:
        return GetItemAurObject(m_nRightItemId, ITEM_MODEL_PART3);
    case MODEL_SLOT_RIGHT_ITEM_PART2:
        return GetItemAurObject(m_nRightItemId, ITEM_MODEL_PART2);
    case MODEL_SLOT_RIGHT_ITEM_PART1:
        return GetItemAurObject(m_nRightItemId, ITEM_MODEL_PART1);
    case MODEL_SLOT_LEFT_ITEM:
        return GetItemAurObject(m_nLeftItemId, ITEM_MODEL_MAIN);
    case MODEL_SLOT_LEFT_ITEM_PART3:
        return GetItemAurObject(m_nLeftItemId, ITEM_MODEL_PART3);
    case MODEL_SLOT_LEFT_ITEM_PART2:
        return GetItemAurObject(m_nLeftItemId, ITEM_MODEL_PART2);
    case MODEL_SLOT_LEFT_ITEM_PART1:
        return GetItemAurObject(m_nLeftItemId, ITEM_MODEL_PART1);
    }
    return CSWCAnimBaseTW::GetModel(nSlot);
}
// PC 0x006F5340 GOG 0x006F4F60 Xbox 0x000C3DB0
BOOL CSWCAnimBaseWield::Wield(OBJECT_ID nItemId, const CExoString& sAttach,
                              unsigned char nHand, float fScale)
{
    CSWCItem* pItem =
        g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(nItemId);
    CAurObject* pNewModel;
    if (pItem == NULL)
    {
        pNewModel = NULL;
    }
    else
    {
        pNewModel = pItem->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
    }

    if (nHand == 0)
    {
        CSWCItem* pOldItem =
            g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(
                m_nRightItemId);
        CAurObject* pOldModel;
        if (pOldItem == NULL)
        {
            pOldModel = NULL;
        }
        else
        {
            pOldModel = pOldItem->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
        }
        if (nItemId != m_nRightItemId && pOldModel != NULL)
        {
            CSWCItem* pRightItem =
                g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                    m_nRightItemId);
            if (pRightItem != NULL &&
                pRightItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_TORCH)
            {
                pOldModel->PlayAnimation("unequip", 1.0f, 3, 0.0f);
                m_bTorchLit = FALSE;
            }
            CSWCItem* pDropped =
                g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                    m_nRightItemId);
            if (pDropped != NULL && pDropped->GetEquippedBy() == NULL)
            {
                pOldModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
                pOldModel->AttachToScene(NULL);
                pOldModel->SetObjectScale(1.0f, 1);
            }
        }
        if (pNewModel != NULL)
        {
            if (!m_bWieldLimited ||
                g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                    nItemId) != NULL)
            {
                pNewModel->AttachToObject(m_pModel, (char*)sAttach.CStr(), Gob::ATTACH_NORMAL);
                pNewModel->SetObjectScale(fScale, 1);
                m_sRightAttach = sAttach;
                CSWCItem* pNewItem =
                    g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                        nItemId);
                if (pNewItem != NULL &&
                    pNewItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_TORCH)
                {
                    pNewModel->PlayAnimation("equip", 1.0f, 3, 0.0f);
                    m_bTorchLit = TRUE;
                }
            }
        }
        else
        {
            if (m_nRightItemId != m_nLeftItemId && pOldModel != NULL)
            {
                CSWCItem* pDropped =
                    g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                        m_nRightItemId);
                if (pDropped != NULL && pDropped->GetEquippedBy() == NULL)
                {
                    pOldModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
                    pOldModel->AttachToScene(NULL);
                    pOldModel->SetObjectScale(1.0f, 1);
                }
            }
            m_sRightAttach = "";
        }
        m_nRightItemId = nItemId;
    }
    else if (nHand == 1)
    {
        CSWCItem* pOldItem =
            g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(
                m_nLeftItemId);
        CAurObject* pOldModel;
        if (pOldItem == NULL)
        {
            pOldModel = NULL;
        }
        else
        {
            pOldModel = pOldItem->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
        }
        if (nItemId != m_nLeftItemId && pOldModel != NULL)
        {
            CSWCItem* pDropped =
                g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                    m_nLeftItemId);
            if (pDropped != NULL && pDropped->GetEquippedBy() == NULL)
            {
                pOldModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
                pOldModel->AttachToScene(NULL);
                pOldModel->SetObjectScale(1.0f, 1);
            }
        }
        if (pNewModel != NULL)
        {
            if (ItemIsValid(nItemId))
            {
                pNewModel->AttachToObject(m_pModel, (char*)sAttach.CStr(), Gob::ATTACH_NORMAL);
                pNewModel->SetObjectScale(fScale, 1);
                m_sLeftAttach = sAttach;
            }
        }
        else
        {
            if (m_nLeftItemId != m_nRightItemId && pOldModel != NULL)
            {
                CSWCItem* pDropped =
                    g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                        m_nLeftItemId);
                if (pDropped != NULL && pDropped->GetEquippedBy() == NULL)
                {
                    pOldModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
                    pOldModel->AttachToScene(NULL);
                    pOldModel->SetObjectScale(1.0f, 1);
                }
            }
            m_sLeftAttach = "";
        }
        m_nLeftItemId = nItemId;
    }
    else
    {
        return FALSE;
    }
    RefreshHilite();
    return TRUE;
}
// PC 0x006F57D0 GOG 0x006F53C0 Xbox 0x000C4210
BOOL CSWCAnimBaseWield::LoadModel(const CResRef& sResRef, unsigned char nType)
{
    if (CSWCAnimBaseTW::LoadModel(sResRef, nType))
    {
        ReAttachWieldedObjects();
        return TRUE;
    }
    return FALSE;
}
// PC 0x006F56D0 GOG 0x006F52F0 Xbox 0x000C4140
void CSWCAnimBaseWield::ReAttachWieldedObjects()
{
    CAurObject* pRightModel = GetItemAurObject(m_nRightItemId, CSWCObject::MODEL_SLOT_DEFAULT);
    if (pRightModel != NULL)
    {
        pRightModel->AttachToObject(m_pModel, m_sRightAttach.CStr(), Gob::ATTACH_NORMAL);
    }
    CAurObject* pLeftModel = GetItemAurObject(m_nLeftItemId, CSWCObject::MODEL_SLOT_DEFAULT);
    if (pLeftModel != NULL)
    {
        pLeftModel->AttachToObject(m_pModel, m_sLeftAttach.CStr(), Gob::ATTACH_NORMAL);
    }
    RefreshHilite();
}
// PC 0x006F4AB0 GOG 0x006F4710 Xbox 0x000C35F0
CAurObject* CSWCAnimBaseWield::GetItemAurObject(OBJECT_ID nItemId,
                                                unsigned char nSlot)
{
    CSWCItem* pItem =
        g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(nItemId);
    if (pItem == NULL)
    {
        return NULL;
    }
    return pItem->GetModel(nSlot, TRUE);
}
// PC 0x006F4AE0 GOG 0x006F4740 Xbox 0x000C3620
BOOL CSWCAnimBaseWield::ItemIsValid(OBJECT_ID nItemId)
{
    if (!m_bWieldLimited)
    {
        return TRUE;
    }
    return g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(nItemId) !=
           NULL;
}
// PC 0x006F4B10 GOG 0x006F4770 Xbox 0x000C3650
void CSWCAnimBaseWield::HideWieldedItems(const CResRef& sRight,
                                         const CResRef& sLeft)
{
    CExoString sModel;

    CSWCItem* pRightItem =
        g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(m_nRightItemId);
    if (pRightItem != NULL)
    {
        CAurObject* pModel = pRightItem->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
        if (pModel != NULL)
        {
            pModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            pModel->AttachToScene(NULL);
            if (m_pTorchSound != NULL)
            {
                m_pTorchSound->Stop();
            }
        }
    }

    CSWCItem* pLeftItem =
        g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(m_nLeftItemId);
    if (pLeftItem != NULL)
    {
        CAurObject* pModel = pLeftItem->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
        if (pModel != NULL)
        {
            pModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            pModel->AttachToScene(NULL);
        }
    }

    if (m_resHiddenRight != sRight)
    {
        if (m_pHiddenRightModel != NULL)
        {
            m_pHiddenRightModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            m_pHiddenRightModel->AttachToScene(NULL);
            delete m_pHiddenRightModel;
            m_pHiddenRightModel = NULL;
        }
        if (*const_cast<CResRef&>(sRight).GetResRef() != 0)
        {
            sRight.CopyToString(sModel);
            m_pHiddenRightModel =
                NewCAurObject((char*)sModel.CStr(), "dummyright", 0, 0);
            if (m_pHiddenRightModel != NULL)
            {
                m_pHiddenRightModel->AttachToObject(m_pModel, "rhand", Gob::ATTACH_NORMAL);
            }
        }
        m_resHiddenRight = sRight;
    }

    if (m_resHiddenLeft != sLeft)
    {
        if (m_pHiddenLeftModel != NULL)
        {
            m_pHiddenLeftModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            m_pHiddenLeftModel->AttachToScene(NULL);
            delete m_pHiddenLeftModel;
            m_pHiddenLeftModel = NULL;
        }
        if (*const_cast<CResRef&>(sLeft).GetResRef() != 0)
        {
            sLeft.CopyToString(sModel);
            m_pHiddenLeftModel =
                NewCAurObject((char*)sModel.CStr(), "dummyleft", 0, 0);
            if (m_pHiddenLeftModel != NULL)
            {
                m_pHiddenLeftModel->AttachToObject(m_pModel, "lhand", Gob::ATTACH_NORMAL);
            }
        }
        m_resHiddenLeft = sLeft;
    }

    m_bItemsHidden = TRUE;
}
// PC 0x006F4D50 GOG 0x006F49B0 Xbox 0x000C3860
void CSWCAnimBaseWield::ShowWieldedItems()
{
    if (m_bItemsHidden)
    {
        if (m_pHiddenRightModel != NULL)
        {
            m_pHiddenRightModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            m_pHiddenRightModel->AttachToScene(NULL);
            delete m_pHiddenRightModel;
            m_pHiddenRightModel = NULL;
        }
        if (m_pHiddenLeftModel != NULL)
        {
            m_pHiddenLeftModel->AttachToObject(NULL, NULL, Gob::ATTACH_NORMAL);
            m_pHiddenLeftModel->AttachToScene(NULL);
            delete m_pHiddenLeftModel;
            m_pHiddenLeftModel = NULL;
        }

        CSWCItem* pRightItem =
            g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                m_nRightItemId);
        if (pRightItem != NULL)
        {
            CAurObject* pModel = pRightItem->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
            if (pModel != NULL)
            {
                pModel->AttachToObject(m_pModel, m_sRightAttach.CStr(),
                                       0);
            }
            if (m_pTorchSound != NULL)
            {
                m_pTorchSound->Play();
            }
        }

        CSWCItem* pLeftItem =
            g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                m_nLeftItemId);
        if (pLeftItem != NULL)
        {
            CAurObject* pModel = pLeftItem->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
            if (pModel != NULL)
            {
                pModel->AttachToObject(m_pModel, m_sLeftAttach.CStr(),
                                       0);
            }
        }

        RefreshHilite();
        m_resHiddenRight = "";
        m_resHiddenLeft = "";
        m_bItemsHidden = FALSE;
    }
}
// PC 0x006F4EB0 GOG 0x006F43F0
void CSWCAnimBaseWield::TurnOnShadows()
{
    CSWCAnimBase::TurnOnShadows();
}
// PC 0x006F4EC0 GOG 0x006F4400
void CSWCAnimBaseWield::TurnOffShadows()
{
    CSWCAnimBase::TurnOffShadows();
}
// PC 0x006F4ED0 GOG 0x006F4B10 Xbox 0x000C39C0
void CSWCAnimBaseWield::UpdateSound(BOOL bPlaying)
{
    if (bPlaying && m_bTorchLit)
    {
        if (m_pTorchSound == NULL)
        {
            m_pTorchSound = new CExoSoundSource("al_cv_firetorch1");
            if (m_pTorchSound == NULL)
            {
                return;
            }
            m_pTorchSound->Set3D(TRUE);
            m_pTorchSound->SetPriorityGroup(6);
            m_pTorchSound->SetVolume(10);
            m_pTorchSound->SetLooping(TRUE);
            m_pTorchSound->Play();
        }
        if (m_pTorchSound != NULL)
        {
            CSWCItem* pItem =
                g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                    m_nRightItemId);
            if (pItem != NULL && pItem->GetModel(ITEM_MODEL_MAIN, TRUE) != NULL)
            {
                m_pTorchSound->SetPosition(
                    pItem->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE)->GetPosition(), 0.0f);
            }
            else if (m_pModel != NULL)
            {
                m_pTorchSound->SetPosition(m_pModel->GetPosition(), 0.0f);
            }
        }
    }
    else
    {
        if (m_pTorchSound != NULL)
        {
            delete m_pTorchSound;
            m_pTorchSound = NULL;
        }
    }
}
// PC 0x006F5070 GOG 0x006F4CB0 Xbox 0x000C3B00
void CSWCAnimBaseWield::EnableDistortion()
{
    CAurObject* pLeftModel = GetItemAurObject(m_nLeftItemId, CSWCObject::MODEL_SLOT_DEFAULT);
    if (pLeftModel != NULL)
    {
        pLeftModel->EnableDistortion();
    }
    CAurObject* pRightModel = GetItemAurObject(m_nRightItemId, CSWCObject::MODEL_SLOT_DEFAULT);
    if (pRightModel != NULL)
    {
        pRightModel->EnableDistortion();
    }
    CSWCAnimBase::EnableDistortion();
}

// PC 0x006F5100 GOG 0x006F4D40 Xbox 0x000C3B90
void CSWCAnimBaseWield::DisableDistortion()
{
    CAurObject* pLeftModel = GetItemAurObject(m_nLeftItemId, CSWCObject::MODEL_SLOT_DEFAULT);
    if (pLeftModel != NULL)
    {
        pLeftModel->DisableDistortion();
    }
    CAurObject* pRightModel = GetItemAurObject(m_nRightItemId, CSWCObject::MODEL_SLOT_DEFAULT);
    if (pRightModel != NULL)
    {
        pRightModel->DisableDistortion();
    }
    CSWCAnimBase::DisableDistortion();
}
