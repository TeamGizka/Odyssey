#ifndef AURGUI_H
#define AURGUI_H

///////////////////////////////////////////////////////////////////////////////
//  aurgui.h
//
//  The interface drawing of the renderer: images, strings and viewports, as
//  the game's interface screens use them.
///////////////////////////////////////////////////////////////////////////////

class Vector;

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

class AurGUIDrawData
{
public:
    AurGUIDrawData();

    void SetExtent(int nX, int nY, int nWidth, int nHeight);
    void SetTiles(float fTilesX, float fTilesY);
    void SetTransforms(unsigned char nMapping, float fRotation, bool bRotateCentered);
    void SetColor(const Vector& vColor, float fAlpha);

    float m_fX;
    float m_fY;
    float m_fWidth;
    float m_fHeight;
    unsigned char m_nMapping;
    float m_fRotation;
    bool m_bRotateCentered;
    float m_vColor[3];
    float m_fAlpha;
    float m_fTilesX;
    float m_fTilesY;
    bool m_bTiled;
    bool m_bWrap;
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

    virtual ~CAurGUIImage() {}

    virtual void SetTexture(char* sTexture) = 0;
    virtual int GetImageHeight() = 0;
    virtual int GetImageWidth() = 0;
    virtual int GetNumX() = 0;
    virtual int GetNumY() = 0;
    virtual int GetImageTID() = 0;
    virtual void Draw(const AurGUIDrawData& cData) = 0;
    virtual void* GetMaterial() = 0;
    virtual void DrawUnbuffered(const AurGUIDrawData& cData) = 0;
    virtual void DrawBuffered(const AurGUIDrawData& cData) = 0;

    static void FlushBuffer(float fAlpha);
};

class CAurGUIImageInternal : public CAurGUIImage
{
};

class CAurGUIString
{
public:
    virtual ~CAurGUIString() {}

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
};

CAurGUIImageInternal* NewCAurGUIImage(char* sTexture);
CAurGUIStringInternal* NewCAurGUIString(char* sString, char* sFont, const Vector& vColor);
void AurGUIStartLayer();
void AurGUIStopLayer();
int AurGUISetupViewport(int nX, int nY, int nWidth, int nHeight,
                        const Vector& vColor, bool bScissor, float fAlpha);
void AurGUICloseViewport();
void AurGUIGetScreenSize(int& nWidth, int& nHeight);

#endif
