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
        INITIAL_GENERIC_TYPE = 255
    };

    CSWCDoor();
    virtual ~CSWCDoor();
    // PC 0x00641DB0
    virtual CSWCDoor* AsSWCDoor()
    {
        return this;
    }
    // PC 0x006823C0
    virtual CExoString GetName()
    {
        return m_sName;
    }
    virtual void AIUpdate();
    virtual BOOL LoadModel(const CResRef& cModel, unsigned char nModel,
                           unsigned char nFlags);
    virtual void UnloadModel();
    virtual void UnloadModel(unsigned char nModel);
    // PC 0x0061F790
    BOOL GetIsOpen()
    {
        return ((CSWCObject*)this)->GetCurrentAnimation() == DOOR_ANIMATION_OPEN1 ||
               ((CSWCObject*)this)->GetCurrentAnimation() == DOOR_ANIMATION_OPEN2;
    }
    void SetIsAreaTransition(BOOL bAreaTransition);
    BOOL SetAnimationWithoutTrigger(unsigned short nAnimation);
    void SetState(unsigned char nState);
    void ToggleDoorState(OBJECT_ID oidDoor, CSWCCreature* pCreature);
    void ToggleLockState();
    void AddFireAndForgetAnimation(unsigned short nAnimation, void* pData,
                                   unsigned short nFlags);
    void MenuActionSecurity(OBJECT_ID oidDoor, CSWCCreature* pCreature);
    void ActionMenuExamine(OBJECT_ID oidDoor, CSWCCreature* pCreature);
    void MenuActionBash(OBJECT_ID oidDoor, CSWCCreature* pCreature);
    void GetTargetActions(CSWCCreature* pCreature, int nMenu,
                         CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    CSWSDoor* GetServerDoor();
    void AnimationUpdate();
    void UpdateAreaTransitionDisplay();
    void HilightDoor(BOOL bHilight);
    void SetMineIcon(unsigned char nIcon);
    unsigned char GetState();
    // PC 0x006C7D20  Xbox 0x000F4780
    CExoString GetTransitionDestination()
    {
        return m_sTransitionDestination;
    }

    CExoString m_sName;

    BOOL m_bLocked;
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
#ifdef _XBOX

    void GetUseItems(CSWCCreature* pCreature, CExoArrayList<CSWGuiInterfaceAction>& lstActions);
#endif
};

#endif
