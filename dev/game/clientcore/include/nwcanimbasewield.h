#ifndef __NWCANIMBASEWIELD_H__
#define __NWCANIMBASEWIELD_H__

class CAurObject;
class CResRef;
#include "exobase.h"
#include "exoresman.h"
#include "nwcanimbase.h"

class CExoSoundSource;

class CSWCAnimBaseWield : public virtual CSWCAnimBaseTW
{
public:
    CSWCAnimBaseWield();
    virtual ~CSWCAnimBaseWield();

    virtual CAurObject* GetModel(unsigned char nSlot);
    virtual BOOL LoadModel(const CResRef& sResRef, unsigned char nType);
    virtual BOOL Wield(unsigned long nItemId, const CExoString& sAttach, unsigned char nHand, float fScale);
    virtual void HideWieldedItems(const CResRef& sRight, const CResRef& sLeft);
    virtual void ShowWieldedItems();
    virtual void HideHeadItem()  // PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
    {
    }
    virtual void ShowHeadItem()  // PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
    {
    }
    virtual void SetWieldLimited(BOOL bLimited);
    virtual void TurnOnShadows();
    virtual void TurnOffShadows();
    virtual void UpdateSound(BOOL bPlaying);
    virtual void EnableDistortion();
    virtual void DisableDistortion();
    virtual int SetAnimationInternal(CAurObject* pObject, unsigned short nAnimation, float fSpeed, int nFlags, float fBlend);
    virtual int SetAnimationOnSubObjectInternal(CAurObject* pObject, unsigned char nSubObject, unsigned short nAnimation, float fSpeed, int nFlags, float fBlend);

    CAurObject* GetItemAurObject(unsigned long nItemId, unsigned char nSlot);
    BOOL ItemIsValid(unsigned long nItemId);
    void ReAttachWieldedObjects();

    CResRef m_resHiddenRight;
    CResRef m_resHiddenLeft;
    CExoString m_sRightAttach;
    CExoString m_sLeftAttach;
    CAurObject* m_pHiddenRightModel;
    CAurObject* m_pHiddenLeftModel;
    unsigned long m_nRightItemId;
    unsigned long m_nLeftItemId;
    BOOL m_bWieldLimited;
    BOOL m_bItemsHidden;
    BOOL m_bHeadItemHidden;
    BOOL m_bTorchLit;
    CExoSoundSource* m_pTorchSound;
};

#endif
