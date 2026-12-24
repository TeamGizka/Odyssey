#ifndef __SWGUILEVELUPPANEL_H__
#define __SWGUILEVELUPPANEL_H__

#include "swguicontrol.h"
class CSWGuiControl;
class CSWGuiManager;
#include "swguiingamecharacter.h"
#include "swguifeatschargen.h"
#include "exobase.h"
#include "swgui.h"
#include "swguiskillflowchart.h"
#include "nwccreaturestats.h"

class CSWGuiLevelUpPanel;

class CSWGuiLevelUpPanel : public CSWGuiPanel
{
public:

    enum LevelUpState
    {
        STATE_ABILITIES,
        STATE_SKILLS,
        STATE_FEATS,
        STATE_POWERS,
        STATE_ACCEPT,
        STATE_COUNT
    };
    enum { STRREF_FEATS_GRANTED = 42258, STRREF_POWERS_GRANTED = 111635 };

    void CancelledByChild();
    void NewAbilityScores(int nStr, int nDex, int nCon, int nWis, int nInt,
                          int nCha, int nRemaining);
    void AbilitySelectionCompleted();

    CSWCCreature* m_pCreature;
    CSWGuiLevelUpCharGen* m_pParent;
    CSWGuiLabelHilight m_aHilights[STATE_COUNT];
    CSWGuiLabel m_aNumbers[STATE_COUNT];
    CSWGuiButton m_aSteps[STATE_COUNT];
#ifndef _XBOX
    CSWGuiButton m_btnBack;
    CSWGuiButton m_btnCancel;
#endif
    int m_nState;
    int m_nFirstState;
    int m_anStateUsed[STATE_COUNT];
    BOOL m_bCanCancel;
    BOOL m_bShowGrantedFeats;
    BOOL m_bShowGrantedPowers;
    CSWGuiLevelUpPanel(CSWGuiManager* pManager, OBJECT_ID nCreature);
    virtual void HandleInputEvent(int nEvent, int nState);
    virtual void OnPanelAdded();
    void ChangeState(BOOL bBack);
    void OnSelectPowersButton(CSWGuiControl* pControl);
    void OnSelectFeatsButton(CSWGuiControl* pControl);
    void OnSelectSkillsButton(CSWGuiControl* pControl);
    void OnSelectAbilitiesButton(CSWGuiControl* pControl);
    void FeatSelectionCompleted();
    void SkillSelectionCompleted();
    void PowersSelectionCompleted();
#ifndef _XBOX
    void OnCancelPressed(CSWGuiControl* pControl);
    void SetCanCancel(BOOL bCanCancel);
#else
    void SetCanCancel(BOOL bCanCancel) { m_bCanCancel = bCanCancel; }
#endif
    void ShowGrantedPowers(CSWGuiControl* pControl);
    void PlayGame();
    void OnSelectAcceptButton(CSWGuiControl* pControl);
    void ClearAbilities();
    void ClearFeats();
    void ClearPowers();
    void ClearSkills();
};

#endif
