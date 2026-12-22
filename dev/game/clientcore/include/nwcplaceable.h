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

    enum { LOAD_MODEL_FLAGS_PLACEABLE = 0x0a,
           STRREF_CANNOT_SET_MINES = 47861, STRREF_LOCK = 48180, TUTORIAL_SET_MINE = 2 };
#ifndef _XBOX
#endif

    CSWCPlaceable();
    virtual ~CSWCPlaceable();
    // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    virtual CSWCPlaceable* AsSWCPlaceable()
    {
        return this;
    }
    // PC 0x006D96B0 GOG 0x006DB220 Xbox 0x0009B430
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
    virtual int IsHostile();
    virtual unsigned char GetReticlePoint(Vector& vPoint);
    virtual float GetCanSeeHeight();

    void AddFireAndForgetAnimation(unsigned short nAnimation, void* pData,
                                  unsigned short nFlags);
    void UsePlaceable(unsigned long oidUser, CSWCCreature* pCreature);
    void BashPlaceable(unsigned long oidUser, CSWCCreature* pCreature);
    BOOL LoadLight();
    void UnloadLight();
    void ActionMenuSecurity(unsigned long oidUser, CSWCCreature* pCreature);
    void GetTargetActions(CSWCCreature* pCreature, int nMenu,
                          CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    CSWSPlaceable* GetServerPlaceable();
    void SetAppearance(int nAppearance);
    int GetAppearance() { return m_nAppearance; }
    void AnimationUpdate();
    void HilightPlaceable(BOOL bHilight);
    void ToggleLockState();
    void ShowFeedbackBubbleText();

    CExoString m_sName;
    CExoString m_sTag;
    int m_nAppearance;

    BOOL m_bPlotObject;
    BOOL m_bLockable;
    BOOL m_bLocked;
    BOOL m_bNotBlastable;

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

    void MenuActionUseItem(unsigned long oidItem, CSWCCreature* pCreature);
    void MenuActionSetPlaceableMine(unsigned long oidItem, CSWCCreature* pCreature);
    void GetUseItems(CSWCCreature* pCreature, CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void GetPlaceableInterfaceMines(CSWCCreature* pCreature,
                                    CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    int ActionMenuExamine(unsigned long oidTarget, CSWCCreature* pCreature);
    int ActionMenuGiveItem(unsigned long oidTarget, CSWCCreature* pCreature);
    int MenuActionUseComputerSpike(unsigned long oidTarget, CSWCCreature* pCreature);
    void SetMineIcon(unsigned char nIcon);
};

#endif
