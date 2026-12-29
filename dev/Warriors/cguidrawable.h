#ifndef _CGUIDRAWABLE_H_
#define _CGUIDRAWABLE_H_

///////////////////////////////////////////////////////////////////////////////
//  cguidrawable.h
//
//  The drawable pieces of the interface: extents, borders, images, texts and
//  scenes, with the parameters they are built from.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "cguieventscheduler.h"

class CGuiTextParams;
class CGuiImageParams;
class CGuiBorderParams;
class CGuiDrawable;
class CGuiText;
class CGuiImage;
class CGuiBorder;
class CGuiIndicator;
class CGuiObject;
class CGuiControl;
class CResGFF;
class CResStruct;
class CAurScene;
class CAurCamera;
class CAurObject;
class CAurGUIStringInternal;
class CAurGUIImageInternal;
class CPlayerCreature;
class CRoom;

///////////////////////////////////////////////////////////////////////////////
//  CGuiExtent
///////////////////////////////////////////////////////////////////////////////
class CGuiExtent
{
public:

    CGuiExtent()
    {
        m_nLeft = m_nTop = m_nWidth = m_nHeight = 0;
    }

    CGuiExtent(int nLeft, int nTop, int nWidth, int nHeight)
    {
        m_nLeft = nLeft;
        m_nTop = nTop;
        m_nWidth = nWidth;
        m_nHeight = nHeight;
    }

    int Load(CResGFF* pGFF, CResStruct& cStruct);

    static CGuiExtent Intersection(const CGuiExtent& extentFirst,
                                   const CGuiExtent& extentSecond);
    static CGuiExtent Union(const CGuiExtent& extentFirst,
                            const CGuiExtent& extentSecond);

    BOOL Contains(int nX, int nY) const;

    int GetRight() const { return m_nLeft + m_nWidth; }
    int GetBottom() const { return m_nTop + m_nHeight; }

    int m_nLeft;
    int m_nTop;
    int GetTop() const { return m_nTop; }
    int m_nWidth;
    int m_nHeight;
};

///////////////////////////////////////////////////////////////////////////////
//  IRoomSettingsReader
//
//  What a room's camera and fade settings are read against: the area, the
//  minigame and the interface scenes.
///////////////////////////////////////////////////////////////////////////////
class IRoomSettingsReader
{
public:
    virtual ~IRoomSettingsReader() {}
    virtual CAurScene* RSRGetScene() = 0;
    virtual CAurCamera* RSRGetCamera() = 0;
    virtual CPlayerCreature* RSRGetPlayerCreature() = 0;
    virtual BOOL RSRAllowFadingSettings() = 0;
};

#define GUI_TEXT_ALIGNMENT_DEFAULT 9

///////////////////////////////////////////////////////////////////////////////
//  CGuiTextParams
///////////////////////////////////////////////////////////////////////////////
class CGuiTextParams
{
public:

    enum { ALIGNMENT_CENTER = 0x12, ALIGNMENT_DIALOG_REPLY = 34,
           ALIGNMENT_ITEM_COUNT = 0x22 };

    CGuiTextParams();
    CGuiTextParams(const CExoString& sText, const CResRef& cFont, const Vector& vColor, int nAlignment, float fAlpha);
    CGuiTextParams(unsigned int nStrRef, const CResRef& cFont, const Vector& vColor, int nAlignment, float fAlpha);
    CGuiTextParams(const CGuiTextParams& cParams);
    CGuiTextParams& operator=(const CGuiTextParams& cParams);
    void SetFont(const CResRef& cFont);
    void SetStrRef(unsigned long nStrRef);
    void SetTextObject(CGuiText* pText);
    void SetText(const CExoString& sText);
    void SetAlignment(int nAlignment);
    void SetColor(const Vector& vColor);
    void SetLocString(CExoLocString& lsText, int nStrRef);

    CExoString m_sText;
    unsigned int m_nStrRef;
    CResRef m_cFont;
    Vector m_vColor;
    float m_fAlpha;
    unsigned long m_nAlignment : 6;
    unsigned long m_bHilightText : 1;
    unsigned long m_nTextFlagsUnused : 25;
    CGuiText* m_pText;
};

#define GUI_IMAGE_DRAW_STYLE_NORMAL 0
#define GUI_IMAGE_DRAW_STYLE_FLIP_VERTICAL 4
#define GUI_IMAGE_DRAW_STYLE_FLIP_HORIZONTAL 8

///////////////////////////////////////////////////////////////////////////////
//  CGuiImageParams
///////////////////////////////////////////////////////////////////////////////
class CGuiImageParams
{
public:

    static const int ALIGNMENT_DEFAULT = 18;

    enum
    {
        ALIGNMENT_LEFT = 1,
        ALIGNMENT_HCENTER = 2,
        ALIGNMENT_RIGHT = 4,
        ALIGNMENT_HORIZONTAL = 7,
        ALIGNMENT_TOP = 8,
        ALIGNMENT_VCENTER = 16,
        ALIGNMENT_BOTTOM = 32,
        ALIGNMENT_VERTICAL = 0x38
    };

    CGuiImageParams(const CResRef& cImage, BOOL bTiled = FALSE, int nFlipStyle = 0,
                    float fRotation = 0.0f, int nAlignment = ALIGNMENT_DEFAULT, float fAlpha = 1.0f,
                    const Vector& vColor = Vector(1.0f, 1.0f, 1.0f));
    CGuiImageParams(const CGuiImageParams& cParams);
    CGuiImageParams& operator=(const CGuiImageParams& cParams);
    void SetImage(const CResRef& cImage, BOOL bForceReload);
    // PC 0x00513D10
    void SetImage(const CResRef& cImage)
    {
        SetImage(cImage, 0);
    }
    void SetImageObject(CGuiImage* pImage);
    void SetAlignment(int nAlignment);
    void SetDrawStyle(int nDrawStyle);
    void SetFlipStyle(int nFlipStyle) { m_nFlipStyle = nFlipStyle; }

    CResRef m_cImage;
    float m_fRotation;
    float m_fAlpha;
    Vector m_vColor;
    unsigned long m_bPulsing : 1;
    unsigned long m_bTiled : 1;
    unsigned long m_nFlipStyle : 4;
    unsigned long m_nAlignment : 6;
    unsigned long m_nImageFlagsUnused : 20;
    CGuiImage* m_pImage;
};

#define GUI_BORDER_FILL_MODE_TILE 0
#define GUI_BORDER_FILL_MODE_CENTER 1
#define GUI_BORDER_FILL_MODE_STRETCH 2

///////////////////////////////////////////////////////////////////////////////
//  CGuiBorderParams
///////////////////////////////////////////////////////////////////////////////
class CGuiBorderParams
{
public:

    CGuiBorderParams(const CResRef& cCorner, const CResRef& cEdge,
                     const CResRef& cFill, int nFillMode, int nBorderDim,
                     float fAlpha, const Vector& vColor, int nInnerOffset);
    CGuiBorderParams(const CGuiBorderParams& cParams);
    int GetBorderDim() const;
    CGuiBorderParams& operator=(const CGuiBorderParams& cParams);
    void SetCornerImage(const CResRef& cImage, BOOL bForceReload);
    // PC 0x0051E720
    void SetCornerImage(const CResRef& cImage) { SetCornerImage(cImage, 0); }
    void SetAlpha(float fAlpha) { m_fHilightAlpha = fAlpha; }

    void SetEdgeImage(const CResRef& cImage, BOOL bForceReload);
    // PC 0x0051E730
    void SetEdgeImage(const CResRef& cImage) { SetEdgeImage(cImage, 0); }


    void SetFillImage(const CResRef& cImage, BOOL bForceReload);
    void SetFillImage(const CResRef& cImage)
    {
        SetFillImage(cImage, 0);
    }
    void SetPulsingAlpha(BOOL bPulsing, BOOL bLowAlpha, BOOL bHighAlpha);
    void SetBorder(CGuiBorder* pBorder)
    {
        m_pBorder = pBorder;
        if (pBorder != NULL)
        {
            SetCornerImage(m_cCornerImage, 1);
            SetEdgeImage(m_cEdgeImage, 1);
            SetFillImage(m_cFillImage, 1);
        }
    }

    int GetInnerOffset() const { return m_nInnerOffset; }
    void SetColor(const Vector& vColor) { m_vColor = vColor; }
    void SetFillMode(int nFillMode) { m_nFillStyle = nFillMode; }

    int m_nBorderDim;
    int m_nInnerOffset;
    float m_fRotation;
    float m_fHilightAlpha;
    Vector m_vColor;
    unsigned long m_nFillStyle : 2;
    unsigned long m_bPulsing : 1;
    unsigned long m_bLowAlpha : 1;
    unsigned long m_bHighAlpha : 1;
    unsigned long m_bRoundTilesX : 1;
    unsigned long m_bRoundTilesY : 1;
    unsigned long m_nBorderFlagsUnused : 25;
    CResRef m_cCornerImage;
    CResRef m_cEdgeImage;
    CResRef m_cFillImage;
    CGuiBorder* m_pBorder;
    int m_b6VertexPoly;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiDrawable
///////////////////////////////////////////////////////////////////////////////
class CGuiDrawable
{
public:

    virtual ~CGuiDrawable() {}
    virtual void SetExtent(const CGuiExtent& cExtent)
    {
        m_cExtent = cExtent;
    }
    virtual int GetIdealHeight()
    {
        return m_cExtent.m_nHeight;
    }
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct,
                      const CExoString& sName) = 0;
    virtual CGuiBorder* AsCGuiBorder()
    {
        return NULL;
    }
    virtual CGuiText* AsCGuiText()
    {
        return NULL;
    }

    static void UpdatePulsing(float fElapsed);
    static float m_fPulsingAlpha;
    static float m_fAlphaPulseTimer;
    static BOOL m_bAlphaPulsingUp;
    static Vector NO_COLOURING;

    CGuiExtent m_cExtent;
    CGuiEventScheduler m_cEventScheduler;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiBorder
///////////////////////////////////////////////////////////////////////////////
class CGuiBorder : public CGuiDrawable
{
public:
    CGuiBorderParams& GetParams()
    {
        return m_cParams;
    }
    CGuiBorder();
    virtual ~CGuiBorder();
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct,
                      const CExoString& sName);
    virtual CGuiBorder* AsCGuiBorder()
    {
        return this;
    }

    void Initialize(const CGuiExtent& cExtent,
                    const CGuiBorderParams& cParams);
    CGuiBorder& operator=(CGuiBorder& cBorder);
    CGuiExtent GetInnerExtent();
    void FillTile(int nHeight, int nWidth, int nX, int nY,
                  float fAlpha, const Vector& vColor);
    void FillCenter(int nHeight, int nWidth, int nX, int nY,
                    float fAlpha, const Vector& vColor);
    void SetFillImage(const CResRef& cImage) { m_cParams.SetFillImage(cImage); }
    int GetBorderDim() { return m_cParams.GetBorderDim(); }
    CGuiBorderParams m_cParams;
    BOOL m_bShrinkFill;
    CAurGUIImageInternal* m_pCornerImage;
    CAurGUIImageInternal* m_pEdgeImage;
    CAurGUIImageInternal* m_pFillImage;
    bool m_bRotateCentered;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiImage
///////////////////////////////////////////////////////////////////////////////
class CGuiImage : public CGuiDrawable
{
public:
    CGuiImage();
    virtual ~CGuiImage();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct,
                      const CExoString& sName);

    void Initialize(const CGuiExtent& cExtent,
                    const CGuiImageParams& cParams);
    CGuiExtent GetImageExtent();

    CGuiExtent m_cImageExtent;
    CAurGUIImageInternal* m_pImageObject;
    CGuiImageParams m_cParams;
};

inline void CGuiImageParams::SetAlignment(int nAlignment)
{
    m_nAlignment = nAlignment;
    if (m_pImage != NULL)
    {
        m_pImage->SetExtent(m_pImage->m_cExtent);
    }
}

inline void CGuiImageParams::SetDrawStyle(int nDrawStyle)
{
    m_bTiled = nDrawStyle;
    if (m_pImage != NULL)
    {
        m_pImage->SetExtent(m_pImage->m_cExtent);
    }
}

inline void CGuiImageParams::SetImageObject(CGuiImage* pImage)
{
    m_pImage = pImage;
    if (m_pImage != NULL)
    {
        SetImage(m_cImage, 1);
        SetAlignment(m_nAlignment);
        SetDrawStyle(m_bTiled);
    }
}

///////////////////////////////////////////////////////////////////////////////
//  CGuiText
///////////////////////////////////////////////////////////////////////////////
class CGuiText : public CGuiDrawable
{
public:
    CGuiText();
    virtual ~CGuiText();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct,
                      const CExoString& sName);
    virtual CGuiText* AsCGuiText()
    {
        return this;
    }
    void SetStrRef(unsigned int nStrRef) { m_cParams.SetStrRef(nStrRef); }
    void SetText(const CExoString& sText) { m_cParams.SetText(sText); }
    void SetAlignment(int nAlignment) { m_cParams.SetAlignment(nAlignment); }
    unsigned int GetStrRef() { return m_cParams.m_nStrRef; }
    CGuiText& operator=(CGuiText& cText);
    void Initialize(const CGuiExtent& cExtent, const CGuiTextParams& cParams);
    void WrapString();
    int GetIdealHeight(int nWidth);
    int GetIdealWidth(int nWidth);
    int GetFontHeight();

    CAurGUIStringInternal* m_pString;
    CGuiTextParams m_cParams;
};

#define GUI_INDICATOR_BOTTOM        1
#define GUI_INDICATOR_RIGHT         2
#define GUI_INDICATOR_TOP_LEFT      0
#define GUI_INDICATOR_BOTTOM_LEFT   GUI_INDICATOR_BOTTOM
#define GUI_INDICATOR_TOP_RIGHT     GUI_INDICATOR_RIGHT
#define GUI_INDICATOR_BOTTOM_RIGHT  (GUI_INDICATOR_BOTTOM | GUI_INDICATOR_RIGHT)

///////////////////////////////////////////////////////////////////////////////
//  CGuiIndicatorParams
///////////////////////////////////////////////////////////////////////////////
class CGuiIndicatorParams
{
public:
    CGuiIndicatorParams(const CResRef& cCorner, const CResRef& cEdge, const CResRef& cTerminator, int nStart,
                        BOOL bStartTerminator, int nEnd, BOOL bEndTerminator, float fAlpha);
    CGuiIndicatorParams(const CGuiIndicatorParams& cParams);
    CGuiIndicatorParams& operator=(const CGuiIndicatorParams& cParams);
    void SetIndicator(CGuiIndicator* pIndicator);
    void SetCornerImage(const CResRef& cImage, BOOL bForceReload);
    void SetEdgeImage(const CResRef& cImage, BOOL bForceReload);
    void SetTerminatorImage(const CResRef& cImage, BOOL bForceReload);

    unsigned long m_bStartTerminator : 1;
    unsigned long m_bEndTerminator : 1;
    unsigned long m_bReserved2 : 1;         // never set or read
    unsigned long m_nStart : 6;             // the corner of the extent the line starts at
    unsigned long m_nEnd : 6;               // the corner it ends at
    float m_fAlpha;
    CResRef m_cCornerImage;
    CResRef m_cEdgeImage;
    CResRef m_cTerminatorImage;
    CGuiIndicator* m_pIndicator;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiIndicator
//
//  A line from one corner of its extent to another, straight or with a joint.
///////////////////////////////////////////////////////////////////////////////
class CGuiIndicator : public CGuiDrawable
{
public:
    CGuiIndicator();
    virtual ~CGuiIndicator();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct,
                      const CExoString& sName)
    {
    }

    void Initialize(const CGuiExtent& cExtent, const CGuiIndicatorParams& cParams);
    CGuiIndicator& operator=(CGuiIndicator& cIndicator);
    void DrawStraightHorzLine();
    void DrawStraightVertLine();
    void DrawJointedLine();

    CGuiIndicatorParams m_cParams;
    CAurGUIImageInternal* m_pEdgeImage;
    CAurGUIImageInternal* m_pCornerImage;
    CAurGUIImageInternal* m_pTerminatorImage;
};

#define GUI_SCENE_MAX_ACTIVE_LAYOUTS 8

///////////////////////////////////////////////////////////////////////////////
//  CGuiScene
///////////////////////////////////////////////////////////////////////////////
class CGuiScene : public CGuiDrawable, public IRoomSettingsReader
{
public:
    CGuiScene();
    virtual ~CGuiScene();
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct,
                      const CExoString& sName)
    {
    }
    virtual CAurCamera* RSRGetCamera()
    {
        return NULL;
    }
    virtual CPlayerCreature* RSRGetPlayerCreature()
    {
        return NULL;
    }
    virtual CAurScene* RSRGetScene()
    {
        return m_pScene;
    }
    virtual BOOL RSRAllowFadingSettings()
    {
        return FALSE;
    }

    void DereferenceLayout(CExoString& sLayout);
    CAurObject* AddModel(const CExoString& sModel, int nModel);
    BOOL AddModel(CAurObject* pModel, int nModel, BOOL bAttach);
    int RemoveModel(int nModel, BOOL bDestroy);
    int IsLayoutLoaded(CExoString& sLayout);
    int GetFreeLayoutIndex();
    void ReferenceLayout(CExoString& sLayout);
    int LoadLayout(CExoString& sLayout);
    CRoom* ActivateCameraParms();
    BOOL ActivateCameraParms(CRoom* pRoom);
    Vector GetModelAttachPoint(CRoom* pRoom);
    Quaternion GetModelOrientation(CRoom* pRoom);
    void PointCameraAtPosition(Vector vPosition, float fHeight,
                               Vector* pCameraPosition);
    void PointCameraAtObject(CAurObject*, float, Vector*);

    int GetNumModels() { return m_lModels.num; }
    CAurObject* GetModel(int nModel)
    {
        if (nModel >= 0 && nModel < m_lModels.num)
        {
            return m_lModels[nModel];
        }
        return NULL;
    }
    CRoom* GetRooms() { return m_pRooms; }  // name inferred: no symbol in the Android or Mac builds
protected:
    static CExoString m_szActiveLayouts[GUI_SCENE_MAX_ACTIVE_LAYOUTS];
    static int m_nActiveLayoutRefCount[GUI_SCENE_MAX_ACTIVE_LAYOUTS];
    static int m_nNumActiveLayouts;
public:
    CAurScene* m_pScene;
    CAurCamera* m_pCamera;
    CExoArrayList<CAurObject*> m_lModels;
    CRoom* m_pRooms;
    CRoom* m_pActiveRoom;
    int m_nRooms;
    CExoString m_sLayout;
    Vector m_vColor;
};

#endif
