#ifndef __NWCPLACEABLE_H__
#define __NWCPLACEABLE_H__

class CResRef;
class CSWCArea;
class Vector;
#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"
#include "nwcobject.h"
#include "nwmessage.h"
#include "nwsobject.h"
#include "aurmodel.h"
#include "nwcmodule.h"
#include "nwcarea.h"
#include "nwsplaceable.h"

class CSWCCreature;
class CSWCAnimBasePlaceable;
class CAurObject;

class CSWCPlaceable : public CSWCObject
{
public:

    enum { LOAD_MODEL_FLAGS_PLACEABLE = 0x0a };

    CSWCPlaceable();
    virtual ~CSWCPlaceable();
    // PC 0x00641DB0
    virtual CSWCPlaceable* AsSWCPlaceable()
    {
        return this;
    }
    // PC 0x006823C0  Xbox 0x000B7530
    virtual CExoString GetName()
    {
        return m_sName;
    }
    virtual void AIUpdate();
    virtual BOOL LoadModel(const CResRef& cModel, unsigned char nModel,
                           unsigned char nFlags);
    virtual void UnloadModel();
    virtual void UnloadModel(unsigned char nModel);
    virtual BOOL SetAnimation(unsigned short nAnimation, int nFlags, int nParam);
    virtual BOOL ApplyShadowBlob();
    void ShowFeedbackBubbleText();
    void SetMineIcon(unsigned char nIcon);
    virtual BOOL IsHostile();
    virtual unsigned char GetReticlePoint(Vector& vPoint);
    virtual float GetCanSeeHeight();

    void AddFireAndForgetAnimation(unsigned short nAnimation, void* pData,
                                  unsigned short nFlags);
    void UsePlaceable(OBJECT_ID oidUser, CSWCCreature* pCreature);
    void BashPlaceable(OBJECT_ID oidUser, CSWCCreature* pCreature);
    void ToggleLockState();
    BOOL LoadLight();
    void UnloadLight();
    void ActionMenuSecurity(OBJECT_ID oidUser, CSWCCreature* pCreature);
    void ActionMenuExamine(OBJECT_ID oidUser, CSWCCreature* pCreature);
    void MenuActionUseComputerSpike(OBJECT_ID oidItem, CSWCCreature* pCreature);
    void ActionMenuGiveItem(OBJECT_ID oidItem, CSWCCreature* pCreature);
    void GetTargetActions(CSWCCreature* pCreature, int nMenu,
                          CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    CSWSPlaceable* GetServerPlaceable();
    void SetAppearance(unsigned char nAppearance);
    void AnimationUpdate();
    void HilightPlaceable(BOOL bHilight);

    CExoString m_sName;
    CExoString m_sTag;
    unsigned char m_nAppearance;

    BOOL m_bPlotObject;
    BOOL m_bLockable;
    BOOL m_bLocked;

    BOOL m_bTrap;
    BOOL m_bHasDescription;
    BOOL m_bTrapDetected;
    BOOL m_bUseable;
    BOOL m_bSelectable;
    BOOL m_bTrapDisarmable;
    int m_nTrapType;
    int m_nTrapDisarmDC;
    BOOL m_bHilighted;
    int m_nHilightTime;
    CExoString m_sModel;
    CAurObject* m_pLight;
#ifdef _XBOX

    void MenuActionUseItem(OBJECT_ID oidItem, CSWCCreature* pCreature);
    void GetUseItems(CSWCCreature* pCreature, CExoArrayList<CSWGuiInterfaceAction>& lstActions);
#endif
};

#endif
