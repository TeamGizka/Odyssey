#ifndef AURGUI_H
#define AURGUI_H

#include <d3d9.h>
#include "aurmaterial.h"
#include "aurlist.h"

class Vector;
struct RenderVertexVT;
class CCacheFontManager;
class CAurTexture;

void AurAddTextureToDelayFree(CAurTexture* pTexture);

enum
{
    VIEWPORT_X = 0,
    VIEWPORT_Y = 1,
    VIEWPORT_WIDTH = 2,
    VIEWPORT_HEIGHT = 3,
    VIEWPORT_SCISSOR = 4
};

enum
{
    ALIGNMENT_LEFT = 0x01,
    ALIGNMENT_HCENTER = 0x02,
    ALIGNMENT_RIGHT = 0x04,
    ALIGNMENT_HORIZONTAL = 0x07,
    ALIGNMENT_TOP = 0x08,
    ALIGNMENT_VCENTER = 0x10,
    ALIGNMENT_BOTTOM = 0x20,
    ALIGNMENT_VERTICAL = 0x38
};

#define AURGUI_MAX_VIEWPORTS 10

class AurGUIGlobals
{
public:
    static short cm_nCurrentViewport;
    static float cm_fViewportAlpha[AURGUI_MAX_VIEWPORTS];
    static short cm_nViewportStack[AURGUI_MAX_VIEWPORTS][5];
};

class AurGUIDrawData
{
public:
    AurGUIDrawData();

    void SetExtent(int nX, int nY, int nWidth, int nHeight);
    void SetTiles(float fTilesX, float fTilesY);
    void SetTransforms(unsigned char nMapping, float fRotation, bool bRotateCentered);
    void SetColor(const Vector& vColor, float fAlpha);

    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;
    unsigned char m_nMapping;
    float m_fRotation;
    bool m_bRotateCentered;
    Vector m_vColor;
    float m_fAlpha;
    float m_fTilesX;
    float m_fTilesY;
    bool m_bBuffered;
    bool m_bSplitHalves;
    bool m_bSmooth;
};

class CAurGUIImage
{
public:

    enum GUIImageMapping
    {
        GUI_IMAGE_MAPPING_NORMAL = 0,
        GUI_IMAGE_MAPPING_MIRRORED = 4,
        GUI_IMAGE_MAPPING_REVERSED = 8,
        GUI_IMAGE_MAPPING_MASK = 12
    };

    CAurGUIImage()
    {
    }

    virtual ~CAurGUIImage()
    {
    }

    virtual void SetTexture(char* sTexture) = 0;
    virtual int GetImageHeight() = 0;
    virtual int GetImageWidth() = 0;
    virtual int GetNumX() = 0;
    virtual int GetNumY() = 0;
    virtual int GetImageTID() = 0;
    virtual void Draw(float fAlpha) = 0;
    virtual void Draw(const AurGUIDrawData& cData) = 0;

    static void FlushBuffer(float fAlpha);

    static CBaseMaterial* cm_pMaterial;
    static float cm_fAlpha;
    static int cm_nGUITID;
    static int cm_nGUIBufferSizeUsed;
    static bool cm_bIsVTC;
    static float cm_fGUIBuffer[];
};

class CAurGUIImageInternal : public CAurGUIImage
{
public:
    CAurGUIImageInternal();
    CAurGUIImageInternal(char* sTexture);
    virtual ~CAurGUIImageInternal();

    virtual void SetTexture(char* sTexture);
    virtual int GetImageHeight();
    virtual int GetImageWidth();
    virtual int GetNumX();
    virtual int GetNumY();
    virtual int GetImageTID();
    // PC 0x005DC730
    virtual void Draw(float fAlpha)
    {
        AurGUIDrawData cData;
        cData.SetExtent(0, 0, GetImageWidth(), GetImageHeight());
        cData.m_fAlpha = fAlpha;
        Draw(cData);
    }
    virtual void Draw(const AurGUIDrawData& cData);
    virtual void DrawUnbuffered(const AurGUIDrawData& cData);
    virtual void DrawBuffered(const AurGUIDrawData& cData);

    CBaseMaterial* GetMaterial()
    {
        return &m_cMaterial;
    }

    void ClearTextures()
    {
        if (m_cMaterial.m_pTexture0)
            AurAddTextureToDelayFree(m_cMaterial.m_pTexture0);
        m_cMaterial.ClearTextures();
    }

    static int* SetupDrawingTransforms(int* pnCorners, float fX, float fY, float fWidth, float fHeight,
                                int nMapping, float fRotation, bool bRotateCentered);
    void SetupDrawingVertices(RenderVertexVT* pVertices, int& nVertices, int* pnCorners,
                              float fX, float fY, float fWidth, float fHeight,
                              float fTilesX, float fTilesY, bool bSplitHalves, bool bBuffered);

    CBaseMaterial m_cMaterial;
    int m_nImageWidth;
    int m_nImageHeight;
    int m_nNumX;
    int m_nNumY;
    int m_nImageTID;
};

class CAurGUIBitfield : public CAurGUIImage
{
public:
    virtual int GetArrayWidth() = 0;
    virtual int GetArrayHeight() = 0;
    virtual void GetBits(int* pBits) = 0;
    virtual void GetBitsToBitfield(unsigned int** ppBitfield) = 0;
    virtual void ResizeArray(int nWidth, int nHeight) = 0;
    virtual void SetBits(int* pBits) = 0;
    virtual void SetBitsFromBitfield(unsigned int** ppBitfield) = 0;
    virtual void SetBitsFromBitfield(unsigned int** ppBitfield, int nX, int nY,
                                     int nWidth, int nHeight) = 0;
};

class CAurGUIBitfieldInternal : public CAurGUIImageInternal, public CAurGUIBitfield
{
public:
    CAurGUIBitfieldInternal()
    {
        m_pTexture = NULL;
        m_nArrayWidth = 0;
        m_nArrayHeight = 0;
    }
    // PC 0x005DC6C0
    virtual ~CAurGUIBitfieldInternal()
    {
        if (m_pTexture)
            m_pTexture->Release();
    }

    virtual void SetTexture(char* sTexture)
    {
    }
    virtual int GetImageHeight()
    {
        return m_nArrayHeight;
    }
    virtual int GetImageWidth()
    {
        return m_nArrayWidth;
    }
    virtual int GetNumX()
    {
        return 1;
    }
    virtual int GetNumY()
    {
        return 1;
    }
    virtual int GetImageTID()
    {
        return -1;
    }
    virtual void Draw(float fAlpha)
    {
        CAurGUIImageInternal::Draw(fAlpha);
    }
    virtual void Draw(const AurGUIDrawData& cData)
    {
        CAurGUIImageInternal::Draw(cData);
    }
    virtual void DrawUnbuffered(const AurGUIDrawData& cData);
    virtual void DrawBuffered(const AurGUIDrawData& cData)
    {
        DrawUnbuffered(cData);
    }

    virtual int GetArrayWidth();
    virtual int GetArrayHeight();
    virtual void GetBits(int* pBits);
    virtual void GetBitsToBitfield(unsigned int** ppBitfield);
    virtual void ResizeArray(int nWidth, int nHeight);
    virtual void SetBits(int* pBits);
    virtual void SetBitsFromBitfield(unsigned int** ppBitfield);
    virtual void SetBitsFromBitfield(unsigned int** ppBitfield, int nX, int nY,
                                     int nWidth, int nHeight);

    IDirect3DTexture9* m_pTexture;
    int m_nArrayWidth;
    int m_nArrayHeight;
};

class CAurGUIString
{
public:
    CAurGUIString()
    {
    }

    virtual ~CAurGUIString()
    {
    }

    virtual Vector GetColor() = 0;
    virtual void SetColor(const Vector& vColor) = 0;
    virtual void SetScale(float fScale) = 0;
    virtual float GetScale() = 0;
    virtual short GetStringSize() = 0;
    virtual void SetStringSize(short nSize) = 0;
    virtual void SetString(char* sString) = 0;
    virtual void SetAlignment(unsigned char nAlignment) = 0;
    virtual unsigned char GetAlignment() = 0;
    virtual void SetAlignmentVertical(unsigned char nAlignment) = 0;
    virtual int GetAlignmentVertical() = 0;
    virtual void SetAlignmentHorizontal(unsigned char nAlignment) = 0;
    virtual int GetAlignmentHorizontal() = 0;
    virtual void SetCursorIndex(short nIndex) = 0;
    virtual short GetCursorIndex() = 0;
    virtual void DisableCursor() = 0;
    virtual char* GetFontTexture() = 0;
    virtual void SetFontTexture(char* sFont) = 0;
    virtual int GetFontPixelHeight() = 0;
    virtual void WrapStrings(int nWidth) = 0;
    virtual int GetIdealPixelHeight(int nWidth) = 0;
    virtual int GetIdealPixelWidth(int nWidth) = 0;
    virtual int GetNumLines() = 0;
    virtual void GetPositionBoundingRect(int& nX, int& nY) = 0;
    virtual void SetPositionBoundingRect(int nX, int nY) = 0;
    virtual void GetPositionBoundingRect(float& fX, float& fY) = 0;
    virtual void SetPositionBoundingRect(float fX, float fY) = 0;
    virtual void GetSizeBoundingRect(int& nWidth, int& nHeight) = 0;
    virtual void SetSizeBoundingRect(int nWidth, int nHeight) = 0;
    virtual void GetSizeBoundingRect(float& fWidth, float& fHeight) = 0;
    virtual void SetSizeBoundingRect(float fWidth, float fHeight) = 0;
    virtual void Draw() = 0;
    virtual void Draw(float fAlpha) = 0;
};

class CAurGUIStringInternal : public CAurGUIString
{
public:
    CAurGUIStringInternal(char* sString, char* sFont, Vector vColor);
    virtual ~CAurGUIStringInternal();

    virtual Vector GetColor()
    {
        return m_vColor;
    }
    virtual void SetColor(const Vector& vColor)
    {
        m_vColor = vColor;
    }
    virtual void SetScale(float fScale)
    {
        m_fScale = fScale;
    }
    // PC 0x005DBF60
    virtual float GetScale()
    {
        return m_fScale;
    }
    virtual short GetStringSize()
    {
        return m_nStringSize;
    }
    virtual void SetStringSize(short nSize);
    virtual void SetString(char* sString);
    virtual void SetAlignment(unsigned char nAlignment)
    {
        m_nAlignmentBits = nAlignment;
    }
    virtual unsigned char GetAlignment()
    {
        return m_nAlignmentBits;
    }
    virtual void SetAlignmentVertical(unsigned char nAlignment)
    {
        m_nAlignmentBits = nAlignment | (m_nAlignmentBits & ALIGNMENT_HORIZONTAL);
    }
    virtual int GetAlignmentVertical()
    {
        return m_nAlignmentBits & ALIGNMENT_VERTICAL;
    }
    virtual void SetAlignmentHorizontal(unsigned char nAlignment)
    {
        m_nAlignmentBits = nAlignment | (m_nAlignmentBits & ALIGNMENT_VERTICAL);
    }
    virtual int GetAlignmentHorizontal()
    {
        return m_nAlignmentBits & ALIGNMENT_HORIZONTAL;
    }
    virtual void SetCursorIndex(short nIndex)
    {
        m_nCursorIndex = nIndex;
    }
    virtual short GetCursorIndex()
    {
        return m_nCursorIndex;
    }
    virtual void DisableCursor()
    {
        m_nCursorIndex = -1;
    }
    virtual char* GetFontTexture();
    virtual void SetFontTexture(char* sFont);
    virtual int GetFontPixelHeight();
    virtual void WrapStrings(int nWidth);
    virtual int GetIdealPixelHeight(int nWidth);
    virtual int GetIdealPixelWidth(int nWidth);
    virtual int GetNumLines()
    {
        return m_lstLineLength.m_nCount;
    }
    virtual void GetPositionBoundingRect(int& nX, int& nY)
    {
        nX = m_nPositionX;
        nY = m_nPositionY;
    }
    virtual void SetPositionBoundingRect(int nX, int nY)
    {
        m_nPositionX = nX;
        m_nPositionY = nY;
    }
    virtual void GetPositionBoundingRect(float& fX, float& fY);
    virtual void SetPositionBoundingRect(float fX, float fY);
    virtual void GetSizeBoundingRect(int& nWidth, int& nHeight)
    {
        nWidth = m_nWidth;
        nHeight = m_nHeight;
    }
    virtual void SetSizeBoundingRect(int nWidth, int nHeight)
    {
        m_nWidth = nWidth;
        m_nHeight = nHeight;
    }
    virtual void GetSizeBoundingRect(float& fWidth, float& fHeight);
    virtual void SetSizeBoundingRect(float fWidth, float fHeight);
    virtual void Draw()
    {
        Draw(1.0f);
    }
    virtual void Draw(float fAlpha);

    static void CleanFontManager();
    static void ForceAsynchReadsToFinish();
    bool ForceLoad();

    static CCacheFontManager* m_cCacheFontManager;

    int m_nPositionX;
    int m_nPositionY;
    int m_nWidth;
    int m_nHeight;
    float m_fScale;
    wchar_t* m_sString;
    int m_nFont;
    Vector m_vColor;
    int m_nStringSize;
    List<int> m_lstLineWidth;
    List<int> m_lstLineLength;
    short m_nCursorIndex;
    unsigned char m_nAlignmentBits;
};

CAurGUIImageInternal* NewCAurGUIImage(char* sTexture);
CAurGUIBitfield* NewCAurGUIBitfield();
CAurGUIStringInternal* NewCAurGUIString(char* sString, char* sFont, const Vector& vColor);
void AurFinishGuiStringAsynchReads();
void AurGUIPerFrameSetup();
extern bool bWrapThatGui;
void AurGUIStartLayer();
void AurGUIStopLayer();
void AurGUIRestoreSettings();
int AurGUISetupViewport(int nX, int nY, int nWidth, int nHeight,
                        const Vector& vColor, bool bScissor, float fAlpha);
void AurGUICloseViewport();
bool AurGUISetupRenderViewport();
void AurGUICloseRenderViewport();

#endif
