#ifndef _CGUIEVENTSCHEDULER_H_
#define _CGUIEVENTSCHEDULER_H_

///////////////////////////////////////////////////////////////////////////////
//  cguieventscheduler.h
//
//  Timed changes of an interface object: moves, fades, rotations, image
//  animations and sounds, each starting at a time and running for a time.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"

class CGuiExtent;
class CGuiObject;
class CGuiDrawable;
class CGuiPanel;

enum GuiEventType
{
    GUI_EVENT_TYPE_REPLACE = 0,
    GUI_EVENT_TYPE_APPEND = 1,
    GUI_EVENT_TYPE_REPLACE_LATER = 2
};

#define GUI_EVENT_LIST_MOVE     0x01
#define GUI_EVENT_LIST_ANIMATE  0x02
#define GUI_EVENT_LIST_FADE     0x04
#define GUI_EVENT_LIST_ROTATE   0x08
#define GUI_EVENT_LIST_SOUND    0x10
#define GUI_EVENT_LIST_ALL      0xFF

#define GUI_EVENT_TIME_FOREVER  3.4028235e38f

struct CGuiEventMove;
struct CGuiEventAnimate;
struct CGuiEventFade;
struct CGuiEventRotate;
struct CGuiEventSound;

class CGuiEventScheduler
{
public:
    CGuiEventScheduler();
    virtual ~CGuiEventScheduler();

    void CleanLists(unsigned short nLists, float fTime);
    void AddEventMove(const CGuiExtent& cFrom, const CGuiExtent& cTo,
                      float fDuration, float fDelay, GuiEventType nType);
    void AddEventFade(float fFrom, float fTo, float fDuration, float fDelay,
                      float fUnused, GuiEventType nType);
    void AddEventSound(const CExoString& sSound, float fDelay,
                       GuiEventType nType);
    int GetNumPendingEvents();
    void Update(CGuiObject* pObject, float fElapsed);
    void UpdateAnimations(CGuiDrawable* pDrawable, float fElapsed);
    void UpdateAlpha(CGuiDrawable* pDrawable, float fElapsed);
    void UpdateRotate(CGuiDrawable* pDrawable, float fElapsed);
    void Update(CGuiDrawable* pDrawable, float fElapsed);
    void Update(CGuiPanel* pPanel, float fElapsed);

    float m_fTime;
    CExoArrayList<CGuiEventMove*> m_lMoveEvents;
    CExoArrayList<CGuiEventAnimate*> m_lAnimateEvents;
    CExoArrayList<CGuiEventFade*> m_lFadeEvents;
    CExoArrayList<CGuiEventRotate*> m_lRotateEvents;
    CExoArrayList<CGuiEventSound*> m_lSoundEvents;
};

#endif
