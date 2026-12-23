#ifndef __NWCITEM_H__
#define __NWCITEM_H__

class CExoSoundSource;
class CSWCAnimBase;
class CSWSItem;
class Vector;
#include "nwitem.h"
#include "nwcobject.h"
#include "exoresman.h"

class CSWCCreature;
class CSWItemProperty;
class CAurObject;

class CSWCItem : public CSWItem, public CSWCObject
{
public:

    enum { INVALID_ACTIVE_PROPERTY_INDEX = -1 };

    static const unsigned char MODEL_SLOT_VISUAL_EFFECT = 252;

    CSWCItem(unsigned long nBaseItem);
    virtual ~CSWCItem();
    // PC 0x0069CC00 GOG 0x0069C9B0 Xbox 0x001EC1D0
    virtual CSWCItem* AsSWCItem()
    {
        return this;
    }

    virtual void AIUpdate();
    virtual BOOL LoadModel(const CResRef& cModel, unsigned char nModel,
                           unsigned char nFlags);
    virtual void UnloadModel();
    virtual void UnloadModel(unsigned char nModel);
    virtual void SetPosition(const Vector& vPosition);
    void ShowFeedbackBubbleText();
    virtual void SetOrientation(const Vector& vOrientation);
    virtual void SetArea(CSWCArea* pArea);
    static CSWCItem* GetItemByID(OBJECT_ID oidItem);

    void ComputeZValue(Vector* pPosition, float fHeight, Vector* pNormal);
    void UpdateOrientation(const Vector& vOrientation);

    void SetEquippedBy(CSWCCreature* pCreature);
    CSWCCreature* GetEquippedBy();
    void ToggleContainerState(BOOL bOpen);
    BOOL BuildUseSubmenu();
    int GetArmorClass() { return m_nArmorClass; }
    int GetNumActiveProperties() { return m_nNumActiveProperties; }
    void SetNumActiveProperties(int nNumActiveProperties);
    CSWItemProperty* GetActiveProperty(int nIndex);
    BOOL GetActivePropertyByTypeExists(unsigned short nPropertyName, unsigned short nSubtype);
    CSWItemProperty* GetActivePropertyByType(unsigned short nPropertyName, unsigned short nSubtype);
    void ExamineItem();
    void PlayPickupSound();
    int GetActivePropertySpellID(int nIndex);
    void SetStackSize(int nStackSize);
    BOOL LoadVisualEffect(unsigned char nEffect);
    void UnloadVisualEffect();
    void PlayDropSound();
    void ShowVisualEffect();
    void HideVisualEffect();
    void SpawnVisualEffect(const CExoString& sModel, const CExoString& sHook);
    void SetItemPropertyUsesLeft(int nIndex, unsigned short nUsesLeft);
    CSWSItem* GetServerItem();
    CExoString GetName(BOOL bFullName = TRUE);
    void PowerItem(BOOL bPower, BOOL bOverride, BOOL bAnimate, BOOL bSilent);
    void ResolveCreaturePoweredAnimations(BOOL bPower);

    enum ArmorType
    {
        ARMOR_TYPE_LEATHER = 0,
        ARMOR_TYPE_CHAIN = 1,
        ARMOR_TYPE_PLATE = 2,
        ARMOR_TYPE_CLOTH = 3
    };

    int m_nArmorClass;
    unsigned char m_nArmorType;
    BOOL m_bIdentified;
    BOOL m_bStolen;
    unsigned char m_nModelVariation;
    unsigned char m_nBodyVariation;
    unsigned char m_nTextureVar;
    int m_nNumActiveProperties;
    CSWItemProperty* m_pActiveProperties;
    CResRef m_cModelResRef;
    CResRef m_cIconResRef;
    BOOL m_bAttached;
    int m_nAttachSlot;
    int m_nLastEquipSlot;
    int m_nEquipSlot;
    int m_nInventorySlot;
    unsigned char m_nContainerSlot;
    unsigned char m_nContainerType;

    unsigned char m_nRepositoryPosX;
    unsigned char m_nRepositoryPosY;
    OBJECT_ID m_oidEquippedBy;

    OBJECT_ID m_oidVisibleOwner;
    BOOL m_bInRepository;
    unsigned short m_anItemPropertyUsesLeft[8];
    unsigned char m_nActivePropertyIndex;
    int m_nCost;
    int m_nStackSize;
    BOOL m_bCanUse;

    CExoString m_sName;
    CAurObject* m_pVisualEffect;
    BOOL m_bVisualEffectLoaded;
    BOOL m_bPowered;
    BOOL m_bPowerSoundPlaying;
    CExoSoundSource* m_pPowerSound;
};

#endif
