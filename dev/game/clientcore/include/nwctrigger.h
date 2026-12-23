#ifndef __NWCTRIGGER_H__
#define __NWCTRIGGER_H__

#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"
#include "nwcobject.h"

class CSWCCreature;
class CSWGuiInterfaceAction;
class CSWSArea;
class PartTrigger;

class CSWCTrigger : public CSWCObject
{
public:

    enum { LOAD_MODEL_FLAGS_TRIGGER = 9 };
    enum RenderMode { RENDER_TRIGGER = 1, RENDER_AREA_TRANSITION = 2 };

    enum { STRREF_MINE = 1421 };

    enum TriggerAnimation
    {
        TRIGGER_ANIMATION_EXPLODE = 0x15c,
        TRIGGER_ANIMATION_DISARM = 0x15d
    };

    CSWCTrigger();
    virtual ~CSWCTrigger();
    // PC 0x00641DB0
    virtual CSWCTrigger* AsSWCTrigger()
    {
        return this;
    }
    // PC 0x006912B0  Xbox 0x000B94A0
    virtual CExoString GetName()
    {
        return m_sName;
    }
    virtual void AIUpdate();
    virtual BOOL LoadModel(const CResRef& cModel, unsigned char nModel,
                           unsigned char nFlags);
    virtual void UnloadModel();
    virtual void UnloadModel(unsigned char nModel);
    virtual BOOL IsHostile()  // PC 0x006912E0  Xbox 0x000B94D0
    {
        return m_bHostile;
    }
    virtual unsigned char GetReticlePoint(Vector& vPoint);

    void AddFireAndForgetAnimation(unsigned short nAnimation, void* pData,
                                   unsigned short nFlags);
    void UpdateTriggerColor(int nMode);
    void DisplayTrigger(BOOL bDisplay);
    void SetCursor(unsigned char nTrigger);
    void SetMineIcon(unsigned char nIcon);
    void UpdatePosition();
    unsigned char GetCenter(Vector& vCenter);
    void ActionMenuDisableMine(unsigned long nAction, CSWCCreature* pCreature);
    void ActionMenuRecoverMine(unsigned long nAction, CSWCCreature* pCreature);
    CSWSTrigger* GetServerTrigger();
    void GetTargetActions(CSWCCreature* pCreature, int nMenu,
                          CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void AnimationUpdate();
    BOOL LineSegmentIntersectTrigger(const Vector& vStart, const Vector& vEnd,
                                     Vector* pvHit);
    void AddToRenderList(int nMode);
    void RemoveFromRenderList();
    void SpecialDisplayTrigger(BOOL bDisplay);
    BOOL CheckWindingOrder();
    BOOL InTrigger(const Vector& vPoint);
    void ReverseOrder();
    void UpdateAreaTransitionDisplay();

    int m_nInitialValue;
    CExoString m_sName;
    BOOL m_bTrap;
    BOOL m_bAreaTransition;
    BOOL m_bDisplayed;
    BOOL m_bHostile;
    float m_fHighlightFade;
    unsigned char m_aLinkedToModule[0x10];
    unsigned short m_nCursor;
    int m_nNumVertices;
    Vector* m_pvVertices;
    PartTrigger* m_pPartTrigger;
    unsigned long m_nRemoveTimer;
    CExoString m_sTag;
    char m_cTriggerType;
};

#endif
