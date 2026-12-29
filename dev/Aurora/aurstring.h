#ifndef AURSTRING_H
#define AURSTRING_H

#include "aurmodel.h"

#define AURSTRING_PIXELS_PER_UNIT 100.0f
#define AURSTRING_UNITS_PER_PIXEL 0.01f
#define AURSTRING_UNLIMITED_HEIGHT -0.00001f
#define AURSTRING_DEFAULT_LINE_HEIGHT 16.0f
#define AURSTRING_MAX_LINES 0x100000

class CCacheFontManager;
class CStringItem;
class CCaret;

struct CStringColor
{
    CStringColor(float fRed = 1.0f, float fGreen = 1.0f, float fBlue = 1.0f, float fAlpha = 1.0f)
    {
        m_fRed = fRed;
        m_fGreen = fGreen;
        m_fBlue = fBlue;
        m_fAlpha = fAlpha;
    }
    float m_fRed;
    float m_fGreen;
    float m_fBlue;
    float m_fAlpha;
};

extern CStringColor g_cSavedCol;

struct CFCStringInfo
{
    unsigned long m_nColor;
    float m_fHeight;
    float m_fBaselineHeight;
    float m_fScaleX;
    float m_fScaleY;
};

class CAurFont
{
public:
    CAurFont(char* sFontName);
    CAurFont(int nFont, char cPassword);
    ~CAurFont();
    static void ForceAsynchReadsToFinish();
    bool CreateCFCString(bool bForce);
    int TextOutA(char* sText, int nLength, int nX, int nY);
    void CalculateVisibleStringLengthAndWidth(CStringItem* pItem, float fMaxWidth, bool bWrap);
    void UpdateCaret(CCaret* pCaret, char* sText, float fPosition, bool bWrap);
    void CleanFontManager();

    static List<CAurFont*> s_LoadedFontList;
    static CCacheFontManager m_cCacheFontManager;

    int m_nLoadedFontIndex;
    int m_nPasswordFontIndex;
    char m_sFontName[16];
    int m_nRefCount;
    int m_nFontID;
    CFCStringInfo* m_pStringInfo;
};

struct CAurStringDisplayInfo
{
    int m_nTopLine;
    int m_nVisibleLines;
    int m_nLinesShown;
    float m_fWidth;
    float m_fHeight;
    float m_fDepth;
    float m_fMaxWidth;
    float m_fMaxHeight;
    bool m_bPixelScrolling;
    float m_fLineWidth;
    float m_fLineHeight;
};

class CAurString
{
public:
    void DieWithoutParent();
    CAurString() {}
    virtual ~CAurString() {}
    virtual CAurBehavior* AttachToObject(CAurObject* pObject, char* sPart, int nFlags) = 0;
    virtual CAurBehavior* AttachToPart(CAurObject* pObject, CAurPart* pPart, int nFlags) = 0;
    virtual BOOL AttachCornersToObjects(CAurObject* pObject, char* sPart1, char* sPart2) = 0;
    virtual int SetPositionOffset(Vector vOffset) = 0;
    virtual Vector SetPosition(Vector vPosition) = 0;
    virtual void AttachModel(CAurObject* pModel, int nIndex) = 0;
    virtual CAurObject* GetAttachedModel(int nIndex) = 0;
    virtual void* GetExternalData() = 0;
    virtual void SetExternalData(void* pData) = 0;
    virtual int SetFont(char* sFontName) = 0;
    virtual int SetFontPassword(char* sFontName, char cPassword) = 0;
    virtual int GetCurrentFontIndex() = 0;
    virtual void SetAlignment(float fAlignment) = 0;
    virtual void SetAlignmentVertical(float fAlignment) = 0;
    virtual void SetColorDefault(float fRed, float fGreen, float fBlue, float fAlpha) = 0;
    virtual void SetIndexedColor(int nIndex, float fRed, float fGreen, float fBlue, float fAlpha) = 0;
    virtual int ScrollToLine(int nLine) = 0;
    virtual int ScrollToPixel(int nPixel) = 0;
    virtual float GetLinePixelWidth(int nLine) = 0;
    virtual float GetLinePixelHeight(int nLine) = 0;
    virtual void SetLinePixelHeight(int nLine, float fHeight) = 0;
    virtual void RefreshDisplay() = 0;
    virtual CAurStringDisplayInfo* GetDisplayInfo() = 0;
    virtual void SetMaxWidth(float fWidth) = 0;
    virtual void SetMaxHeight(float fHeight) = 0;
    virtual int SetText(char* sText) = 0;
    virtual int AddText(char* sText) = 0;
    virtual char* GetTextLine(int nLine) = 0;
    virtual int GetTextLineCount() = 0;
    virtual int GetLineState(int nLine) = 0;
    virtual void SetLineState(int nLine, int nState) = 0;
    virtual void SetTextWrapping(bool bWrap) = 0;
    virtual void SetLineColor(int nLine, int nColor) = 0;
    virtual int GetLineColor(int nLine) = 0;
    virtual int GetNumColors() = 0;
    virtual void AddLine(char* sLine) = 0;
    virtual void InsertLine(char* sLine, int nLine) = 0;
    virtual void DeleteLine(int nLine) = 0;
    virtual void SetLine(int nLine, char* sLine) = 0;
    virtual bool InsertTextAtCaret(char* sText) = 0;
    virtual bool DeleteTextAtCaret(int nCount) = 0;
    virtual int GetCaretLinePos() = 0;
    virtual bool SetCaretLinePos(int nLine) = 0;
    virtual int GetCaretColumnPos() = 0;
    virtual bool SetCaretColumnPos(int nColumn) = 0;
    virtual int MoveCaretTo(Vector vPosition) = 0;
    virtual void SetCaretVisible(bool bVisible) = 0;
    virtual int SuggestDeleteCurrentFont() = 0;
    virtual void** GetStringsArray() = 0;
    virtual void SetColorSelected(float fRed, float fGreen, float fBlue, float fAlpha) = 0;
};

class CStringItem
{
public:
    CStringItem() : m_sString(0), m_pAttachedGob(0)
    {
        m_nLength = 0;
        m_nVisibleLength = 0;
        m_nState = 0;
        m_nColor = 0;
        m_fWidth = 0.0f;
        m_fHeight = 0.0f;
        m_fBaseline = 0.0f;
    }
    virtual ~CStringItem()
    {
        if (m_sString)
        {
            delete[] m_sString;
        }
    }
    virtual void Render(CAurFont* pFont);
    void SetString(char* sString, int nLength);
    void AppendString(char* sString, int nLength);
    void InsertString(char* sString, int nLength, int nPosition);
    void DeleteChars(int nPosition, int nCount);
    void PrependString(char* sString, int nLength);
    int GetLength() { return m_nLength; }
    int GetVisibleLength() { return m_nVisibleLength; }

    char* m_sString;
    int m_nLength;
    int m_nVisibleLength;
    short m_nState;
    short m_nColor;
    float m_fWidth;
    float m_fHeight;
    float m_fBaseline;
    Gob* m_pAttachedGob;
};

class CCaret
{
public:
    CCaret() : m_sCaret("["), m_nLinePos(0), m_nColumnPos(0), m_fPosition(0.0f) {}

    char* m_sCaret;
    int m_nLinePos;
    int m_nColumnPos;
    float m_fPosition;
};

class StringGob : public Gob, public CAurString
{
public:
    StringGob(int nMaxLength);
    virtual ~StringGob();
    virtual void Render();
    virtual CAurBehavior* AttachToObject(CAurObject* pObject, char* sPart, int nFlags);
    virtual CAurBehavior* AttachToPart(CAurObject* pObject, CAurPart* pPart, int nFlags);
    virtual Vector SetPosition(Vector vPosition)
    {
        m_vPosition = vPosition;
        return vPosition;
    }
    virtual void* GetExternalData() { return m_pExternalData; }
    virtual void SetExternalData(void* pData) { m_pExternalData = pData; }  // PC 0x0064A460
    virtual CAurObject* HitCheck(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pInfo);
    virtual void GetMinimumBoundingBox(Vector& vMinimum, Vector& vMaximum) {}
    virtual CAurObject* AsCAurObject() { return 0; }
    virtual StringGob* AsString() { return this; }
    virtual BOOL AttachCornersToObjects(CAurObject* pObject, char* sPart1, char* sPart2);
    virtual int SetPositionOffset(Vector vOffset);
    virtual void AttachModel(CAurObject* pModel, int nIndex);
    virtual CAurObject* GetAttachedModel(int nIndex);
    virtual int SetFont(char* sFontName);
    virtual int SetFontPassword(char* sFontName, char cPassword);
    virtual int SuggestDeleteCurrentFont();
    virtual int GetCurrentFontIndex() { return m_pFont->m_nLoadedFontIndex; }  // PC 0x0064A470
    virtual void SetAlignment(float fAlignment) { m_fAlignment = fAlignment; }  // PC 0x0064A480
    virtual void SetAlignmentVertical(float fAlignment) { m_fAlignmentVertical = fAlignment; }  // PC 0x0064A490
    virtual float GetAlignment();
    virtual float GetAlignmentVertical();
    virtual char* GetFontName();
    virtual void GetColorDefault(float& fRed, float& fGreen, float& fBlue, float& fAlpha);
    virtual void SetMaxWidth(float fWidth) { m_DisplayInfo.m_fWidth = fWidth; }  // PC 0x0064A4A0
    virtual void SetMaxHeight(float fHeight) { m_DisplayInfo.m_fHeight = fHeight; }  // PC 0x0064A4B0
    virtual int GetTextLineCount() { return m_lstStrings.m_nCount; }  // PC 0x0064A4C0
    virtual int SetText(char* sText);
    virtual int AddText(char* sText);
    virtual char* GetTextLine(int nLine);
    virtual CAurStringDisplayInfo* GetDisplayInfo() { return &m_DisplayInfo; }  // PC 0x0064A4D0
    virtual void SetColorDefault(float fRed, float fGreen, float fBlue, float fAlpha);
    virtual void SetIndexedColor(int nIndex, float fRed, float fGreen, float fBlue, float fAlpha);
    virtual void SetTextWrapping(bool bWrap) { m_bTextWrapping = bWrap; }  // PC 0x0064A4E0
    virtual void SetCaretVisible(bool bVisible) { m_bCaretVisible = bVisible; }  // PC 0x0064A4F0
    // PC 0x0064A500
    virtual void SetColorSelected(float fRed, float fGreen, float fBlue, float fAlpha)
    {
        SetIndexedColor(1, fRed, fGreen, fBlue, fAlpha);
    }
    virtual int GetLineState(int nLine) { return m_lstStrings[nLine]->m_nState; }  // PC 0x0064A570
    virtual int GetNumColors() { return m_lstColors.m_nCount; }
    virtual float GetLinePixelWidth(int nLine);
    virtual float GetLinePixelHeight(int nLine);
    virtual void SetLinePixelHeight(int nLine, float fHeight);
    virtual void SetLineState(int nLine, int nState) { m_lstStrings[nLine]->m_nState = nState; }  // PC 0x0064A590
    virtual void SetLineColor(int nLine, int nColor) { m_lstStrings[nLine]->m_nColor = nColor; }  // PC 0x0064A5B0
    virtual void AddLine(char* sLine);
    virtual void InsertLine(char* sLine, int nLine);
    virtual void DeleteLine(int nLine);
    virtual void SetLine(int nLine, char* sLine);
    virtual bool InsertTextAtCaret(char* sText);
    virtual bool DeleteTextAtCaret(int nCount);
    virtual int GetCaretLinePos() { return m_Caret.m_nLinePos; }
    virtual bool SetCaretLinePos(int nLine);
    virtual int GetCaretColumnPos() { return m_Caret.m_nColumnPos; }
    virtual bool SetCaretColumnPos(int nColumn);
    virtual int ScrollToLine(int nLine);
    virtual int ScrollToPixel(int nPixel);
    virtual void** GetStringsArray() { return (void**)m_lstStrings.m_pList; }
    virtual int MoveCaretTo(Vector vPosition);
    virtual int GetLineColor(int nLine) { return m_lstStrings[nLine]->m_nColor; }  // PC 0x0064A5D0
    virtual void RefreshDisplay() { RecalcDisplayData(); }  // PC 0x0064AEC0
    void RecalcDisplayData();
    void DeleteText();
    void ShowAsManyLinesAsYouCan_Temp();

    bool m_bTextWrapping;
    CAurFont* m_pFont;
    CCaret m_Caret;
    float m_fAlignment;
    float m_fAlignmentVertical;
    List<CStringItem*> m_lstStrings;
    int m_nMaxLength;
    bool m_bCaretVisible;
    List<CStringColor> m_lstColors;
    CAurStringDisplayInfo m_DisplayInfo;

private:
    int WrapLines(int nLine);
    int UnWrapLines(int nLine);
};

#endif
