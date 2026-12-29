#ifndef _CAREAMAP_H_
#define _CAREAMAP_H_

#include "cgui.h"
#include "cobjectid.h"

class CArea;
class CPlayerCreature;
class CAurGUIBitfield;

///////////////////////////////////////////////////////////////////////////////
//  CPanelAreaMap
//
//  The map of the area: the whole screen with a list of its map notes, or a
//  small copy in the corner that follows the player (4764 bytes).
///////////////////////////////////////////////////////////////////////////////

#define AREAMAP_MAX_POINTS      16
#define AREAMAP_FOW_CELL_SIZE   24
#define AREAMAP_NUM_FOW_WORDS   21
#define AREAMAP_ICON_SIZE       16.0f

class CPanelAreaMap : public CGuiPanel
{
public:
    CPanelAreaMap(CManagerWarriors* pManager);
    virtual ~CPanelAreaMap();
    virtual void Draw(float fElapsed);

    void SetMiniMapMode(BOOL bMiniMap);
    void Update();
    void WayPointUpdate(BOOL bFillList);
    void WorldSpaceToMapSpace(const Vector& vWorld, Vector& vMap);
    void WorldSpaceToWindowSpace(const Vector& vWorld, Vector& vWindow);
    int GetFOWCell(int nX, int nY);
    void SetFOWCell(int nX, int nY);
    void OnEnterWaypoint(CGuiControl* pControl, long nParam);
    void OnExitWaypoint(CGuiControl* pControl, long nParam);
    void SelectClosestWaypoint();
    // PC 0x00516860
    void OnBackButton(CGuiControl* pControl, long nParam)
    {
        if (nParam > 0 && !m_bMiniMap)
            SetMiniMapMode(TRUE);
    }
    void ClearFOWCell(int, int);
    void DrawFogOfWar();
    void LoadFogOfWar(CResStruct* pStruct, CResGFF* pRes);
    void MapSpaceToWorldSpace(const Vector&, Vector&);
    void SaveFogOfWar(CResStruct* pStruct, CResGFF* pRes);
    void SetAllFOWCell();

    CGuiLabel m_lblMapImage;                // +212
    CGuiListBox m_lbPoints;                 // +708
    CGuiImage m_cArrow;                     // +2064
    CGuiLabel* m_pReserved2216;             // +2216, not named yet
    CGuiImage m_acPoints[AREAMAP_MAX_POINTS];   // +2220
    CArea* m_pArea;                         // +4652
    CPlayerCreature* m_pPlayer;             // +4656
    unsigned int m_anFOWCells[AREAMAP_NUM_FOW_WORDS];   // +4660
    float m_fScale;                         // +4744
    BOOL m_bMiniMap;                         // +4748
    int m_nNumPoints;                       // +4752
    int m_nMapWidth;                        // +4756
    int m_nMapHeight;                       // +4760
};

///////////////////////////////////////////////////////////////////////////////
//  CMiniMapNote
//
//  What a map note of the mini map keeps: its place on the map as a fraction
//  of the map's size, its name and the object it stands for (32 bytes).
///////////////////////////////////////////////////////////////////////////////

struct CMiniMapNote
{
    CMiniMapNote()
    {
        m_fX = 0.0f;
        m_fY = 0.0f;
    }

    float m_fX;                             // +0
    float m_fY;                             // +4
    CExoLocString m_lsName;                 // +8
    CObjectId m_oidObject;                  // +28
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelAreaMiniMap
//
//  The mini map of the area in the corner of the game screen (2760 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelAreaMiniMap : public CGuiPanel
{
public:
    enum eMapMode
    {
        MAP_MODE_OFF = 0,
        MAP_MODE_SMALL = 1,
        MAP_MODE_LARGE = 2
    };

    CPanelAreaMiniMap(CManagerWarriors* pManager);
    virtual ~CPanelAreaMiniMap();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    virtual void DrawBeforeAllControls(float fElapsed);
    virtual void DrawAfterAllControls(float fElapsed);
    virtual void UpdateFogOfWar();

    void SetMapMode(eMapMode eMode);
    eMapMode GetMapMode() { return m_eMode; }
    void NextMapMode();
    void CleanMapNotes();
    void Update();
    void RepositionMapNotes(CGuiExtent cExtent, float fDelay);
    void SetImage(CResRef& cImage);
    void SetArea(int nRow);
    void SetArea(CExoString sAreaTag);
    void LoadMapNotes(CExoString sAreaTag);
    void HideMapNotes(BOOL bShow, float fDelay);
    void CycleMode();
    BOOL IsOn();

    static eMapMode m_eMode;

    CGuiLabel m_lblMapImage;                // +212
    CGuiLabel m_lblCompass;                 // +708
    CGuiLabel m_lblPlayer;                  // +1204
    CGuiLabel m_lblNorth;                   // +1700
    CGuiLabel m_lblMapNote;                 // +2196
    CExoArrayList<CGuiLabel> m_lMapNotes;   // +2692
    BOOL m_bFlipped;                         // +2704, the map is turned 180 degrees
    CAurGUIBitfield* m_pFogOfWar;           // +2708
    CGuiExtent m_cMapExtent;                // +2712
    float m_fFogOfWarAlpha;                 // +2728
    int m_nWorldLeft;                       // +2732
    int m_nWorldTop;                        // +2736
    float m_fScale;                         // +2740
    int m_nReserved2744;                    // +2744, not named yet
    BOOL m_bMoving;                          // +2748
    BOOL m_bFollowPlayer;                    // +2752
    int m_nNumWaypointNotes;                // +2756
};

#endif
