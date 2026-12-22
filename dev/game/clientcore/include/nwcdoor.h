#ifndef __NWCDOOR_H__
#define __NWCDOOR_H__

#include "exobase.h"
#include "exoresman.h"
#include "nwcobject.h"

class CSWCCreature;
class CSWGuiInterfaceAction;
class CSWSDoor;

class CSWCDoor : public CSWCObject
{
public:

    enum DoorState
    {
        DOOR_STATE_CLOSED = 0,
        DOOR_STATE_OPEN1 = 1,
        DOOR_STATE_OPEN2 = 2,

        DOOR_STATE_DESTROYED = 3
    };

    static const int MODEL_CALLBACK_DELAY = 9999;

    enum { NETWORK_MODEL_LOAD_FLAGS = 5 };

    enum
    {
        INITIAL_APPEARANCE_TYPE = 255,
        INITIAL_GENERIC_TYPE = 255,
        STRREF_CANNOT_SET_MINES = 47861,
        STRREF_DOOR = 48089,
        TUTORIAL_SET_MINE = 2,
        ACTION_DOOR_SABER = 1031,
        GUI_STRING_DOOR_SABER = 48208
    };

    CSWCDoor();
    virtual ~CSWCDoor();
    // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    virtual CSWCDoor* AsSWCDoor()
    {
        return this;
    }
    // PC 0x006D96B0 GOG 0x006DB220 Xbox 0x0009B430
    virtual CExoString GetName()
    {
        return m_sDescription;
    }
    virtual void AIUpdate();
    virtual BOOL LoadModel(const CResRef& cModel, unsigned char nModel,
                           unsigned char nFlags);
    virtual void UnloadModel();
    virtual void UnloadModel(unsigned char nModel);
    // PC 0x0066FC40 GOG 0x0066F9E0
    BOOL GetIsOpen()
    {
        return ((CSWCObject*)this)->GetCurrentAnimation() == DOOR_ANIMATION_OPEN1 ||
               ((CSWCObject*)this)->GetCurrentAnimation() == DOOR_ANIMATION_OPEN2;
    }
    void SetIsAreaTransition(BOOL bAreaTransition);
    int SetAnimationWithoutTrigger(unsigned short nAnimation);
    void SetState(unsigned char nState);
    void ToggleDoorState(unsigned long oidDoor, CSWCCreature* pCreature);
    void AddFireAndForgetAnimation(unsigned short nAnimation, void* pData,
                                   unsigned short nFlags);
    void MenuActionSecurity(unsigned long oidDoor, CSWCCreature* pCreature);
    void MenuActionBash(unsigned long oidDoor, CSWCCreature* pCreature);
    void GetTargetActions(CSWCCreature* pCreature, int nMenu,
                         CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    CSWSDoor* GetServerDoor();
    void AnimationUpdate();
    void UpdateAreaTransitionDisplay();
    void HilightDoor(BOOL bHilight);
    unsigned char GetState();
    void ToggleLockState();
    // PC 0x007343D0 GOG 0x007340E0
    CExoString GetTransitionDestination()
    {
        return m_sTransitionDestination;
    }

    CExoString m_sDescription;

    BOOL m_bLocked;
    BOOL m_bNotBlastable;
    BOOL m_bLockable;

    BOOL m_bNoVisibleModel;

    BOOL m_bTrapDetected;
    BOOL m_bTrap;
    BOOL m_bUseable;
    unsigned char m_nState;

    BOOL m_bHilighted;
    unsigned char m_nAppearanceType;
    unsigned char m_nGenericType;

    int m_nDoorData;
    BOOL m_bAreaTransition;

    CExoString m_sModel;
    BOOL m_bStatic;
    CExoString m_sTransitionDestination;

    void GetUseItems(CSWCCreature* pCreature, CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void DoorSaber(unsigned long oidDoor, CSWCCreature* pCreature);
    void MenuActionSetDoorMine(unsigned long oidItem, CSWCCreature* pCreature);
    void GetDoorInterfaceMines(CSWCCreature* pCreature,
                               CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    int ActionMenuExamine(unsigned long oidTarget, CSWCCreature* pCreature);
    void SetMineIcon(unsigned char nIcon);
};

#endif
