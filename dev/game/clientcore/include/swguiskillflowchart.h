#ifndef __SWGUISKILLFLOWCHART_H__
#define __SWGUISKILLFLOWCHART_H__

#include "swguicontrol.h"
#include "swguidrawable.h"
#include "swgui.h"
class CSWCCreatureStats;
class CSWGuiExtent;
class CSWGuiManager;
class CSWSCreatureStats;

class CSWGuiInGameSkillEntry : public CSWGuiLabelHilight
{
public:
    virtual void SetExtent(const CSWGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    virtual void Initialize(const CSWGuiExtent& cExtent,  // PC 0x006049D0 GOG 0x006049B0 Xbox 0x000FFC10
                                           CSWGuiLabelHilight* pProto)
    {
        EXOXBOXASSERT(0);
    }
    virtual void Initialize(const CSWGuiExtent& cExtent,  // PC 0x00693D50 GOG 0x00693AC0 Xbox 0x000FFC00
                            const CSWGuiTextParams& cText,
                            const CSWGuiBorderParams& cBorder,
                            const CSWGuiBorderParams& cHilite)
    {
        EXOXBOXASSERT(0);
    }
#ifdef _XBOX
    virtual void Initialize(CSWGuiText& cText, CSWGuiBorder& cBorder,
                            CSWGuiBorder& cHilite, int nSkill,
                            const Vector& vColor, const Vector& vHiliteColor);
#else
    virtual void Initialize(CSWGuiText& cText, CSWGuiBorder& cBorder,
                            CSWGuiBorder& cHilite, int nSkill);
#endif

    void SetSkill(unsigned long nSkill, unsigned char nState);

    enum AbilityType { ABILITY_SKILL = 0, ABILITY_FEAT = 1, ABILITY_POWER = 2 };

    CSWGuiBorder m_cNormal;
    CSWGuiBorder m_cHilite;
    CSWGuiBorder m_cSelection;
};

class CSWGuiSkillInfoBox : public CSWGuiPanel
{
public:
    CSWGuiSkillInfoBox(CSWGuiManager* pManager);
    virtual ~CSWGuiSkillInfoBox();
    virtual void HandleInputEvent(int nEvent, int nState);
    virtual void OnPanelRemoved();
    void SetCallback(CSWGuiObject* pObject, CSWGuiHandler pfnCallback);
    void SetSkillList(const CExoArrayList<unsigned long>& lSkills,
                      unsigned char nState);
    void SetMessage(unsigned long nStrRef)
    {
        m_lblMessage.m_cText.m_cParams.SetStrRef(nStrRef);
    }

    CSWGuiListBox m_lbSkills;
    CSWGuiLabel m_lblMessage;
#ifdef _XBOX
    CSWGuiLabel m_lblA;
    CSWGuiLabel m_lblOk;
#else
    CSWGuiButton m_btnOk;
#endif
    CSWGuiHandler m_pCallback;
    CSWGuiObject* m_pCallbackObject;

    enum { MAX_SKILL_ENTRIES = 20 };
    CSWGuiInGameSkillEntry m_aSkillEntries[MAX_SKILL_ENTRIES];
};

class CSWGuiFlowSkillStruct
{
public:
    CSWGuiImage m_cLeftImage;
    CSWGuiImage m_cRightImage;
    unsigned long m_nSkill;
    unsigned char m_nStatus;
    unsigned long m_bSelected : 1;
    // PC 0x0073ABF0 GOG 0x0073A950
    CSWGuiFlowSkillStruct()
    {
    }
    ~CSWGuiFlowSkillStruct()  // PC 0x0073AC40 GOG 0x0073A9A0
    {
    }
};

class CSWGuiSkillFlow : public CSWGuiControl
{
public:

    static const unsigned long SKILL_INVALID = -1;
    static const int FLOW_WIDTH = 262;
#ifdef _XBOX
    static const int FLOW_HEIGHT = 40;
    static const int SKILL_ICON_SIZE = 36;
#else
    static const int FLOW_HEIGHT = 44;
    static const int SKILL_ICON_SIZE = 40;
#endif

    CSWGuiSkillFlow();
    void Clear();
    virtual void SetExtent(const CSWGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    SWGUI_PCVIRTUAL CSWGuiSkillFlow* AsSkillFlow()  // PC 0x00698BD0 GOG 0x00698980
    {
        return this;
    }

    void SetSkillStatus(unsigned char nSkill, unsigned char nStatus);
    int GetSkillIDIndex(unsigned long nSkill);

    enum SkillStatus
    {
        STATUS_AVAILABLE = 0,
        STATUS_GRANTED = 1,
        STATUS_GRANTED_ALTERNATE = 2,
        STATUS_UNAVAILABLE = 3,
        STATUS_CHOSEN = 4,
        STATUS_YELLOW_DIM_ARROW = 5,
        STATUS_YELLOW = 6
    };
    unsigned int SkillHitCheckMouse(int nX, int nY);
    void SetSkillSelected(unsigned char nSkill, BOOL bSelected);

    void SetSkillInfo(unsigned char nIndex, unsigned long nSkill,
                      const CResRef& resIcon)
    {
        m_aSkills[nIndex].m_nSkill = nSkill;
        m_aSkills[nIndex].m_cLeftImage.m_cParams.SetImage(resIcon, FALSE);
    }

    CSWGuiFlowSkillStruct m_aSkills[3];
    CSWGuiImage m_aArrows[2];
};

class CSWGuiSkillFlowChart
{
public:
    static const unsigned char USER_TYPE_FORM = 6;
    static const unsigned long FORCE_POWER_FORCE_SIGHT = 176;
    static const unsigned long FORCE_POWER_FORCE_CRUSH = 177;
    static const unsigned long FORCE_POWER_PRECOGNITION = 178;
    static const unsigned long FORCE_POWER_FORCE_ENLIGHTENMENT = 180;
    static const unsigned long FORCE_POWER_BREATH_CONTROL = 270;

    CSWGuiSkillFlowChart();
    ~CSWGuiSkillFlowChart();
    int ClearChart();
    void SetSkillStatus(unsigned long nSkill, unsigned char nStatus);
    int SetSkillStatusAll(unsigned char nStatus);
    unsigned char GetSkillStatus(unsigned long nSkill);
    int SetTopLeft();
    int HandleInput(int nEvent);
    void CreatePowerChart(CSWSCreatureStats* pStats, BOOL bAllPowers);
    void CreateFeatChart(CSWSCreatureStats* pStats);
    void CreateFeatChart(CSWCCreatureStats* pStats, BOOL bBonusFeats);
    void BuildSortedFeatList(CExoArrayList<unsigned short>& cFeats);
    void BuildSortedPowerList(CExoArrayList<unsigned long>& lstPowers);

    int GetSelected();
    void SetSelectedSkill(unsigned long nSkill);
    void AddPowerSet(unsigned long nPower1, unsigned long nPower2,
                     unsigned long nPower3, BOOL bSecret);
    void AddFeatSet(unsigned long nFeat1, unsigned long nFeat2,
                    unsigned long nFeat3);

    CExoArrayList<CSWGuiSkillFlow*> m_cFlows;
    unsigned char m_nSelectedCol;
    unsigned char m_nSelectedRow;
};

#endif
