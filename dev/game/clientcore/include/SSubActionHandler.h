#ifndef SSUBACTIONHANDLER_H
#define SSUBACTIONHANDLER_H

#include "ECRecycler.h"
#include "saicommand.h"

#define SUBACTION_ID_MELEE_ATTACK                   1
#define SUBACTION_ID_RANGED_ATTACK                  2
#define SUBACTION_ID_REACTION                       3
#define SUBACTION_ID_MOVE_TO_CLOSEST_USE_POINT      4
#define SUBACTION_ID_CHANGE_BLEND_TREE              5
#define SUBACTION_ID_AIMING                         6
#define SUBACTION_ID_CONJURE                        7
#define SUBACTION_ID_CAST                           8
#define SUBACTION_ID_INITIATE_DIALOG                12
#define SUBACTION_ID_TURN_ATTACK                    13
#define SUBACTION_ID_MOVE_TO_POINT                  14
#define SUBACTION_ID_MOVE_TO_OBJECT                 15
#define SUBACTION_ID_DRIVE                          16
#define SUBACTION_ID_DROP_ITEM                      17
#define SUBACTION_ID_PICKUP_ITEM                    18
#define SUBACTION_ID_EQUIP_ITEM                     19
#define SUBACTION_ID_UNEQUIP_ITEM                   20
#define SUBACTION_ID_USE_OBJECT                     21
#define SUBACTION_ID_SWITCH_WEAPON_SET              22
#define SUBACTION_ID_FORCE_FOLLOW_OBJECT            27
#define SUBACTION_ID_DO_FUNCTION                    29
#define SUBACTION_ID_GIVE_ITEM                      30
#define SUBACTION_ID_TAKE_ITEM                      31
#define SUBACTION_ID_JUMP_TO_OBJECT                 32
#define SUBACTION_ID_JUMP_TO_POINT                  33
#define SUBACTION_ID_SPEAK                          34
#define SUBACTION_ID_SPEAK_STRREF                   35
#define SUBACTION_ID_WAIT                           36
#define SUBACTION_ID_PLAY_ANIMATION                 37
#define SUBACTION_ID_PLAY_SOUND                     38
#define SUBACTION_ID_CHANGE_FACING_OBJECT           39
#define SUBACTION_ID_CHANGE_FACING_POINT            40
#define SUBACTION_ID_CHECK_FORCE_FOLLOW             41
#define SUBACTION_ID_TURN                           42
#define SUBACTION_ID_CHECK_MOVE_TO_OBJECT           44
#define SUBACTION_ID_CHECK_MOVE_TO_OBJECT_RADIUS    45
#define SUBACTION_ID_CHECK_MOVE_TO_POINT            46
#define SUBACTION_ID_FLY                            47
#define SUBACTION_ID_SHEATHING                      48
#define SUBACTION_ID_DO_EVENT                       49
#define SUBACTION_ID_COMMAND_CORE                   50
#define SUBACTION_ID_EXECUTE_EFFECT                 51
#define SUBACTION_ID_MOVE_TO_MULTIPLE_POINTS        52
#define SUBACTION_ID_INTERACT                       53

class CCObject;

class CSubActionController
{
public:
    virtual ~CSubActionController() {}
    virtual void InitializeSubActions() = 0;
    virtual int RunSubAction(CCObject* pObject, CSAISubAction* pSubAction) = 0;
};

class CSSubActionHandler : public CSubActionController
{
public:
    typedef int (CSSubActionHandler::*SubActionFunction)(CSAISubAction* pSubAction, CCObject* pObject);

    CSSubActionHandler();
    virtual ~CSSubActionHandler();
    virtual void InitializeSubActions();
    virtual int RunSubAction(CCObject* pObject, CSAISubAction* pSubAction);

    CSAISubAction* NewSubAction()
    {
        return m_SubActions.New();
    }

    void FreeSubAction(CSAISubAction* pSubAction)
    {
        m_SubActions.Free(pSubAction);
    }

    ECBase::ECRecycler<CSAISubAction> m_SubActions;
    SubActionFunction*                m_pRunSubAction;
    SubActionFunction*                m_pRunCommandCore;
    unsigned char                     m_aHandlerState[120];
};

#endif // SSUBACTIONHANDLER_H
