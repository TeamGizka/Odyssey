#ifndef _CPANELMODELVIEW_H_
#define _CPANELMODELVIEW_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;
class CAurObject;
class CRoom;

///////////////////////////////////////////////////////////////////////////////
//  CModelViewData
//
//  The model a model view shows: the row of the players table it came from,
//  its model and its height above the floor of the room (28 bytes).
///////////////////////////////////////////////////////////////////////////////

struct CModelViewData
{
    CModelViewData()
    {
        m_bValid = FALSE;
    }

    BOOL m_bValid;                          // +0
    int m_nRow;                             // +4
    CExoString m_sModel;                    // +8
    BOOL m_bFemale;                          // +20
    float m_fOffset;                        // +24
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelModelView
//
//  A panel that shows a model in a room of its own, placed by the panels
//  that hold it (4136 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelModelView : public CGuiPanel
{
public:
    enum eCustomModelAnimation
    {
        CUSTOM_MODEL_ANIMATION_BODY = 0,
        CUSTOM_MODEL_ANIMATION_MIND = 1,
        CUSTOM_MODEL_ANIMATION_SPIRIT = 2,
        CUSTOM_MODEL_ANIMATION_GREET = 3
    };

    CPanelModelView(CManagerWarriors* pManager);
    virtual ~CPanelModelView();

    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);

    void LoadRoom();
    void SetupModelInRoom(CExoString sModel);
    void SetAnimation(eCustomModelAnimation nAnimation);
    void SetBorder(CExoString sBorder);
    void SetOffsetOfModel();
    void RepositionCamera();
    void ShowDisable(BOOL bShow);
    void SetModel(CExoString sModel);
    void SetModel(int nModel);
    void GetModelData(int nModel);
    int FindParent(CGuiPanel* pPanel);
    CGuiPanel* GetCurrentParent();
    void AddParentPanel(CGuiPanel* pPanel);
    void RemoveParentPanel(CGuiPanel* pPanel);
    void LoadModelFromAppearance(int);

    CGui3DSceneView m_cSceneView;           // +212
    CGuiLabel m_lblBorder;                  // +368
    CGuiLabel m_lblLevelUp;                 // +864
    CGuiLabel m_lblAlignment;               // +1360
    CGuiSlider m_slAlignment;               // +1856
    CGuiLabel m_lblDisable;                 // +2588
    CGuiLabel m_lblDisableText;             // +3084
    CGuiLabel m_lblDelayCover;              // +3580
    CGamePause m_cGamePause;                // +4076
    CAurObject* m_pModel;                   // +4080
    CRoom* m_pRoom;                         // +4084
    CModelViewData* m_pModelData;           // +4088
    BOOL m_bNoIdle;                          // +4092
    int m_nModelType;                       // +4096
    CExoArrayList<CGuiPanel*> m_lParents;   // +4100
    BOOL m_bAlignmentRoom;                   // +4112
    BOOL m_bModelChanged;                    // +4116
    CExoString m_sRoom;                     // +4120
    float m_fDelay;                         // +4132
};

#endif
