#ifndef _CWORLDMAP_H_
#define _CWORLDMAP_H_

#include "cguicontrol.h"

class C2DA;
class CAurGUIBitfield;

///////////////////////////////////////////////////////////////////////////////
//  CWorldMapAreaStorage
//
//  One area of worldmapinfo.2da on the world map: its button, where it sits on
//  the map and the part of the world it covers (788 bytes).
///////////////////////////////////////////////////////////////////////////////

struct CWorldMapAreaStorage
{
    CGuiButton m_cButton;                   // +0
    CGuiExtent m_cMapExtent;                // +708, the button on the world map
    CGuiExtent m_cWorldExtent;              // +724, the area in world units
    CResRef m_cAreaMap;                     // +740, the image of the area map
    STRREF m_nNameStrRef;                   // +756
    CExoString m_sTag;                      // +760
    int m_nRow;                             // +772, the row of worldmapinfo.2da
    BOOL m_bAllowQuickTravel;               // +776
    BOOL m_bFlipped;                         // +780, the area map is turned 180 degrees
    float m_fFogOfWarAlpha;                 // +784
    BOOL IsExplored() const { return m_fFogOfWarAlpha > 0.95f; }
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelWorldMap
//
//  The world map page of the in-game ring: the world map with its areas, and
//  the map of one area with its map notes.
///////////////////////////////////////////////////////////////////////////////

#define WORLDMAP_VIEW_WORLD     0
#define WORLDMAP_VIEW_AREA      1
#define WORLDMAP_NUM_CLOUDS     4
#define AREA_STATE_NOT_VISITED      0
#define AREA_STATE_VISITED          1
#define AREA_STATE_INACTIVE         2
#define AREA_STATE_INVISIBLE        3

class CPanelWorldMap : public CGuiPanel
{
public:
    CPanelWorldMap(CManagerWarriors* pManager);
    virtual ~CPanelWorldMap();
    virtual void SetActiveControl(CGuiControl* pControl, BOOL bPlaySound = FALSE);
    virtual void Draw(float fElapsed);
    virtual void DrawBeforeAllControls(float fElapsed);
    virtual void DrawAfterAllControls(float fElapsed);

    void OnLegend(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnSwapViewButton(CGuiControl* pControl, long nParam);
    void OnSetDefaultArea(CGuiControl* pControl, long nParam);
    void OnMouseMove(CGuiControl* pControl, long nParam);
    void OnPlayerMovementX(CGuiControl* pControl, long nParam);
    void OnPlayerMovementY(CGuiControl* pControl, long nParam);
    void AreaUpdate();
    void Update();
    CGuiExtent GetMaxScreenSize(int nArea);
    void GetAreaMapNotes(CExoString sArea);
    void DisplayAreaMap(BOOL bShow, BOOL bAnimate, int nArea);
    void DisplayWorldMap(BOOL bShow, BOOL bAnimate);
    void MovePlayerIcon(int nX, int nY, BOOL bAbsolute = FALSE);
    void OnSetDefaultButton(CGuiControl* pControl, long nParam);
    void SetCurrentMapNote(int nMapNote);
    void SetCurrentArea(int nArea);
    void OnSetNextArea(CGuiControl* pControl, long nParam);
    void OnSetPrevArea(CGuiControl* pControl, long nParam);
    int FindClosestArea();
    int FindClosestMapNote();
    void DrawFogOfWar();
    void OnA(CGuiControl* pControl, long nParam);
    void OnEnterArea(CGuiControl* pControl, long nParam);
    void DisplayConfirmationGui(CGuiControl* pControl, long nParam);
    void DisplayErrorMessage(STRREF nStrRef);
    void TravelToArea(CGuiControl* pControl, long nParam);
    void OnErrorMessageConfirmation(CGuiControl* pControl, long nParam);
    void PlacePlayerInArea();
    BOOL IsMapNoteExploredTo(int nMapNote);
    void FadeWorldMapAreas(BOOL bShow, float fDelay);
    void SetToArea(CExoString sArea);
    void SetToArea(int nArea);
    void ShowWorldMap();
    void GetAreaCoords(int nArea, int* pX, int* pY);
    CGuiExtent ConvertAreaToScreen(CGuiExtent& cExtent);
    void InitClouds();
    void ApplyGravity(int, int);
    void FindArea(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnX(CGuiControl* pControl, long nParam);
    void SnapToArea();
    void WorldSpaceToWindowSpace(const Vector&, Vector&);

    int m_nViewMode;                        // +212, WORLDMAP_VIEW_*
    CGuiLabel m_lblBackground;              // +216
    CGuiLabel m_lblTitleArea;               // +712
    CGuiLabel m_lblMapImage;                // +1208
    CGuiLabel m_lblAreaMap;                 // +1704
    CExoArrayList<CWorldMapAreaStorage*> m_lAreas;  // +2200
    CExoArrayList<CGuiLabel> m_lMapNotes;   // +2212
    CExoArrayList<int> m_lMapNoteDrawn;     // +2224
    CExoArrayList<CGuiLabel> m_lClouds;     // +2236
    CGuiLabel m_lblLegend;                  // +2248
    CGuiLabel m_lblPlayer;                  // +2744
    CGuiLabel m_lblSelect;                  // +3240
    CGuiButton m_btnLegend;                 // +3736
    CGuiButton m_btnBack;                   // +4444
    CGuiButton m_btnToggle;                 // +5152
    bool m_bMoveCursor;                     // +5860
    bool m_bTravelFromRing;                 // +5861
    CGuiLabel m_lblText;                    // +5864
    BOOL m_bDrawText;                        // +6360
    CGuiLabel m_lblPlayerArea;              // +6364
    CGuiLabel m_lblMapNote;                 // +6860
    CGuiLabel m_lblCloud;                   // +7356
    CGuiLabel m_lblLegendBar;               // +7852
    CGuiLabel m_lblWorld;                   // +8348
    CGuiLabel m_lblTextNA;                  // +8844
    BOOL m_bFlipped;                         // +9340
    int m_nAreaMapShown;                    // +9344
    int m_nCurrentArea;                     // +9348
    int m_nCurrentMapNote;                  // +9352
    int m_nWorldWidth;                      // +9356
    int m_nWorldHeight;                     // +9360
    C2DA* m_pWorldMapTable;                 // +9364
    int m_nPlayerX;                         // +9368
    int m_nPlayerY;                         // +9372
    BOOL m_bUpdateSelection;                 // +9376
    int m_nPlayerArea;                      // +9380
    CGuiExtent m_cAreaMapExtent;            // +9384
    int m_nNumWaypointNotes;                // +9400
    CAurGUIBitfield* m_pFogOfWar;           // +9404
};

#endif
