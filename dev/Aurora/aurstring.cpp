#include <stdio.h>
#include <new>
#include <string.h>
#include <math.h>
#include "aurmodel.h"
#include "auremitter.h"
#include "aurstring.h"
#include "aurbehavior.h"
#include "aurrenderdx.h"

#define CARET_COLOR_RED 1.0f
#define CARET_COLOR_GREEN 0.9f
#define CARET_COLOR_BLUE 0.2f
#define CARET_DEPTH_OFFSET 0.0009999999f
#define CARET_FAR_POSITION 1000000.0f
#define CARET_FAR_COLUMN 1000000
#define PIXEL_ALIGN_BIAS 1000000.0f

char g_szNextStringName[256] = "string0";
int g_nStringCount;

static inline void AlignToPixel(float& fValue)
{
    int nPixel;
    roundToInt(nPixel, fValue * AURSTRING_PIXELS_PER_UNIT + (PIXEL_ALIGN_BIAS + 0.5f));
    fValue = ((float)nPixel - PIXEL_ALIGN_BIAS) * AURSTRING_UNITS_PER_PIXEL;
}

// PC 0x00648080
void CStringItem::SetString(char* sString, int nLength)
{
    char* sOld = m_sString;
    m_sString = new char[nLength + 1];
    m_sString[nLength] = 0;
    strncpy(m_sString, sString, nLength);
    if (sOld)
    {
        delete[] sOld;
    }
}

// PC 0x006480D0
void CStringItem::AppendString(char* sString, int nLength)
{
    char* sOld = m_sString;
    int nOldLength = strlen(sOld);
    m_sString = new char[nOldLength + nLength + 1];
    m_sString[nOldLength + nLength] = 0;
    strncpy(m_sString, sOld, nOldLength);
    strncpy(m_sString + nOldLength, sString, nLength);
    if (sOld)
    {
        delete[] sOld;
    }
}

// PC 0x00648140
void CStringItem::InsertString(char* sString, int nLength, int nPosition)
{
    char* sOld = m_sString;
    int nOldLength = strlen(sOld);
    m_sString = new char[nOldLength + nLength + 1];
    m_sString[nOldLength + nLength] = 0;
    strncpy(m_sString, sOld, nPosition);
    strncpy(m_sString + nPosition, sString, nLength);
    strncpy(m_sString + nPosition + nLength, sOld + nPosition, nOldLength - nPosition);
    if (sOld)
    {
        delete[] sOld;
    }
}

// PC 0x006481D0
void CStringItem::DeleteChars(int nPosition, int nCount)
{
    char* sOld = m_sString;
    int nOldLength = strlen(sOld);
    m_sString = new char[nOldLength - nCount + 1];
    m_sString[nOldLength - nCount] = 0;
    strncpy(m_sString, sOld, nPosition);
    strncpy(m_sString + nPosition, sOld + nPosition + nCount, nOldLength - nPosition - nCount);
    if (sOld)
    {
        delete[] sOld;
    }
}

// PC 0x00648250
void CStringItem::Render(CAurFont* pFont)
{
    pFont->TextOutA(m_sString, m_nVisibleLength, 0, 0);
}

// PC 0x00648270
CAurBehavior* StringGob::AttachToPart(CAurObject* pObject, CAurPart* pPart, int nFlags)
{
    return Gob::AttachToPart(pObject, pPart, nFlags, 3);
}

// PC 0x00648290
CAurBehavior* StringGob::AttachToObject(CAurObject* pObject, char* sPart, int nFlags)
{
    return Gob::AttachToObject(pObject, sPart, nFlags, 3);
}

// PC 0x006482B0
float StringGob::GetAlignment()
{
    return m_fAlignment;
}

// PC 0x006482C0
float StringGob::GetAlignmentVertical()
{
    return m_fAlignmentVertical;
}

// PC 0x006482D0
char* StringGob::GetFontName()
{
    if (m_pFont)
    {
        return m_pFont->m_sFontName;
    }
    return "";
}

// PC 0x006482F0
int StringGob::SetPositionOffset(Vector vOffset)
{
    CAurBehavior* pBehavior = GetBehavior(-1);
    if (pBehavior == 0 || pBehavior->GetType() != CAurBehavior::TYPE_ATTACH_TRANSLATE)
    {
        return 0;
    }
    ((CAurBehaviorAttachTranslate*)pBehavior)->m_vTranslation = vOffset;
    return 1;
}

// PC 0x006483F0
void StringGob::Render()
{
    D3DRender::PushCurrentMatrix();
    D3DRender::Translate(m_vPosition.m_fX, m_vPosition.m_fY, m_vPosition.m_fZ);
    Quaternion& qOrientation = m_qOrientation;
    Vector vAxis = qOrientation.axis();
    float fAngle = 2.0f * (float)atan2(sqrt(qOrientation.m_fX * qOrientation.m_fX +
                                             qOrientation.m_fY * qOrientation.m_fY +
                                             qOrientation.m_fZ * qOrientation.m_fZ),
                                        qOrientation.m_fW);
    D3DRender::Rotate(fAngle, vAxis.m_fX, vAxis.m_fY, vAxis.m_fZ);

    BOOL bLighting = D3DRender::IsEnabled(Aurora::ENABLE_LIGHTING);
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);

    float fTotalHeight = 0.0f;
    float fLastOffset = 0.0f;
    g_cSavedCol = m_lstColors[0];
    D3DRender::SetColorv(&g_cSavedCol.m_fRed);
    int nColor = 0;
    D3DRender::Translate(0.0f, m_DisplayInfo.m_fMaxHeight - (m_DisplayInfo.m_fHeight - m_DisplayInfo.m_fMaxWidth) * m_fAlignmentVertical + 0.001f, 0.0f);
    int nLine = m_DisplayInfo.m_nTopLine;
    for (int i = 0; i < m_DisplayInfo.m_nVisibleLines; i++)
    {
        if (nLine >= m_lstStrings.m_nCount)
        {
            break;
        }
        CStringItem* pItem = m_lstStrings[nLine];
        float fOffset = (m_DisplayInfo.m_fWidth - pItem->m_fWidth) * m_fAlignment - fLastOffset;
        AlignToPixel(fOffset);
        D3DRender::Translate(fOffset, -pItem->m_fBaseline, 0.0f);
        fLastOffset += fOffset;
        if (pItem->m_pAttachedGob)
        {
            pItem->m_pAttachedGob->Render();
        }
        if (nColor != pItem->m_nColor)
        {
            nColor = pItem->m_nColor;
            g_cSavedCol = m_lstColors[nColor];
            D3DRender::SetColorv(&g_cSavedCol.m_fRed);
        }
        m_pFont->TextOutA(pItem->m_sString, pItem->GetVisibleLength(), 0, 0);
        if (nLine == m_Caret.m_nLinePos && m_bCaretVisible)
        {
            D3DRender::PushAttrib(1);
            D3DRender::SetColor4f(CARET_COLOR_RED, CARET_COLOR_GREEN, CARET_COLOR_BLUE, 1.0f);
            D3DRender::Translate(m_Caret.m_fPosition, 0.0f, CARET_DEPTH_OFFSET);
            m_pFont->TextOutA(m_Caret.m_sCaret, 1, 0, 0);
            D3DRender::Translate(-m_Caret.m_fPosition, 0.0f, -CARET_DEPTH_OFFSET);
            D3DRender::PopAttrib();
        }
        D3DRender::Translate(0.0f, -(pItem->m_fHeight - pItem->m_fBaseline), 0.0f);
        nLine++;
        fTotalHeight += pItem->m_fHeight;
    }
    if (nLine == m_Caret.m_nLinePos && fTotalHeight + m_pFont->m_pStringInfo->m_fHeight < m_DisplayInfo.m_fHeight && m_bCaretVisible)
    {
        D3DRender::SetColor4f(CARET_COLOR_RED, CARET_COLOR_GREEN, CARET_COLOR_BLUE, 1.0f);
        D3DRender::Translate(m_Caret.m_fPosition, -m_pFont->m_pStringInfo->m_fBaselineHeight, CARET_DEPTH_OFFSET);
        m_pFont->TextOutA(m_Caret.m_sCaret, 1, 0, 0);
        D3DRender::Translate(-m_Caret.m_fPosition, 0.0f, -CARET_DEPTH_OFFSET);
    }
    if (bLighting)
    {
        D3DRender::Enable(Aurora::ENABLE_LIGHTING);
    }
    D3DRender::PopCurrentMatrix();
    D3DRender::SetColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

// PC 0x00648840
int StringGob::SetFontPassword(char* sFontName, char cPassword)
{
    int nFont = SetFont(sFontName);
    if (m_pFont)
    {
        m_pFont->m_nRefCount--;
        m_pFont = 0;
    }
    CAurFont* pFont = CAurFont::s_LoadedFontList[nFont];
    if (pFont->m_nPasswordFontIndex)
    {
        m_pFont = pFont;
        m_pFont->m_nRefCount++;
        return CAurFont::s_LoadedFontList[nFont]->m_nPasswordFontIndex;
    }
    m_pFont = new CAurFont(nFont, cPassword);
    m_pFont->m_nRefCount++;
    CAurFont::s_LoadedFontList[nFont]->m_nPasswordFontIndex = CAurFont::s_LoadedFontList.m_nCount - 1;
    return CAurFont::s_LoadedFontList.m_nCount - 1;
}

// PC 0x00648910
int StringGob::SuggestDeleteCurrentFont()
{
    CAurFont* pFont = m_pFont;
    m_pFont = 0;
    if (--pFont->m_nRefCount == 0)
    {
        delete pFont;
        return 1;
    }
    return 0;
}

// PC 0x00648940
void StringGob::DeleteText()
{
    for (int nLine = m_lstStrings.m_nCount - 1; nLine >= 0; nLine--)
    {
        if (m_lstStrings[nLine])
        {
            delete m_lstStrings[nLine];
        }
        m_lstStrings.DelIndex(nLine);
    }
    m_DisplayInfo.m_nTopLine = 0;
    m_DisplayInfo.m_nVisibleLines = 0;
}

// PC 0x006489C0
void StringGob::DeleteLine(int nLine)
{
    if (m_lstStrings[nLine])
    {
        delete m_lstStrings[nLine];
    }
    m_lstStrings.DelIndex(nLine);
    if (nLine < m_DisplayInfo.m_nTopLine)
    {
        m_DisplayInfo.m_nTopLine--;
    }
    if (m_DisplayInfo.m_nTopLine + m_DisplayInfo.m_nVisibleLines > m_lstStrings.m_nCount)
    {
        m_DisplayInfo.m_nVisibleLines = m_lstStrings.m_nCount - m_DisplayInfo.m_nTopLine;
    }
}

// PC 0x00648A20
int StringGob::SetText(char* sText)
{
    DeleteText();
    AddText(sText);
    if (m_Caret.m_nLinePos >= m_lstStrings.m_nCount)
    {
        m_Caret.m_nLinePos = m_lstStrings.m_nCount > 0 ? m_lstStrings.m_nCount - 1 : 0;
        m_Caret.m_nColumnPos = CARET_FAR_COLUMN;
    }
    if ((unsigned int)m_Caret.m_nLinePos < (unsigned int)m_lstStrings.m_nCount)
    {
        char* sLine = m_lstStrings[m_Caret.m_nLinePos]->m_sString;
        if ((int)strlen(sLine) < m_Caret.m_nColumnPos)
        {
            m_pFont->UpdateCaret(&m_Caret, sLine, CARET_FAR_POSITION, false);
        }
    }
    return 1;
}

// PC 0x00648AA0
void StringGob::GetColorDefault(float& fRed, float& fGreen, float& fBlue, float& fAlpha)
{
    fRed = m_lstColors[0].m_fRed;
    fGreen = m_lstColors[0].m_fGreen;
    fBlue = m_lstColors[0].m_fBlue;
    fAlpha = m_lstColors[0].m_fAlpha;
}

// PC 0x00648AE0
void StringGob::SetColorDefault(float fRed, float fGreen, float fBlue, float fAlpha)
{
    m_lstColors[0].m_fRed = fRed;
    m_lstColors[0].m_fGreen = fGreen;
    m_lstColors[0].m_fBlue = fBlue;
    m_lstColors[0].m_fAlpha = fAlpha;
}

// PC 0x00648B10
char* StringGob::GetTextLine(int nLine)
{
    return m_lstStrings[nLine]->m_sString;
}

// PC 0x00648B20
float StringGob::GetLinePixelWidth(int nLine)
{
    return m_lstStrings[nLine]->m_fWidth * AURSTRING_PIXELS_PER_UNIT;
}

// PC 0x00648B40
float StringGob::GetLinePixelHeight(int nLine)
{
    return m_lstStrings[nLine]->m_fHeight * AURSTRING_PIXELS_PER_UNIT;
}

// PC 0x00648B60
void StringGob::SetLinePixelHeight(int nLine, float fHeight)
{
    m_lstStrings[nLine]->m_fHeight = fHeight * AURSTRING_UNITS_PER_PIXEL;
}

// PC 0x00648B80
CAurObject* StringGob::HitCheck(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pInfo)
{
    vStart = -m_qOrientation * (vStart - m_vPosition);
    vEnd = -m_qOrientation * (vEnd - m_vPosition);
    Vector aVertices[4];
    aVertices[0] = Vector(-m_DisplayInfo.m_fLineWidth, 0.0f, 0.0f);
    aVertices[1] = Vector(-m_DisplayInfo.m_fLineWidth, -m_DisplayInfo.m_fHeight, 0.0f);
    aVertices[2] = Vector(m_DisplayInfo.m_fLineWidth + m_DisplayInfo.m_fWidth, -m_DisplayInfo.m_fHeight, 0.0f);
    aVertices[3] = Vector(m_DisplayInfo.m_fLineWidth + m_DisplayInfo.m_fWidth, 0.0f, 0.0f);
    if (!polyhit(aVertices, 4, vStart, vEnd, &vEnd, 0))
    {
        return 0;
    }
    CAurObject* pResult = this;
    if (pHit != 0)
    {
        *pHit = m_vPosition + m_qOrientation * vEnd;
    }
    float fLastOffset = 0.0f;
    float fTop = -(m_DisplayInfo.m_fHeight - m_DisplayInfo.m_fMaxWidth) * m_fAlignmentVertical + m_DisplayInfo.m_fMaxHeight;
    vStart = -m_qOrientation * (vStart - Vector(0.0f, fTop, 0.0f));
    vEnd = -m_qOrientation * (vEnd - Vector(0.0f, fTop, 0.0f));
    int nLine = m_DisplayInfo.m_nTopLine;
    for (int i = 0; i < m_DisplayInfo.m_nVisibleLines; i++)
    {
        if (nLine >= m_lstStrings.m_nCount)
        {
            break;
        }
        CStringItem* pItem = m_lstStrings[nLine];
        float fWidth = pItem->m_fWidth;
        float fOffset = (m_DisplayInfo.m_fWidth - fWidth) * m_fAlignment;
        float fPixels = fOffset - fLastOffset;
        fPixels *= AURSTRING_PIXELS_PER_UNIT;
        int nPixel;
        roundToInt(nPixel, fPixels);
        fPixels = (float)nPixel * AURSTRING_UNITS_PER_PIXEL;
        vStart = -m_qOrientation * (vStart - Vector(fPixels, -pItem->m_fBaseline, 0.0f));
        vEnd = -m_qOrientation * (vEnd - Vector(fPixels, -pItem->m_fBaseline, 0.0f));
        fLastOffset = fOffset;
        if (pItem->m_pAttachedGob != 0)
        {
            CAurObject* pObject = pItem->m_pAttachedGob->HitCheck(vStart, vEnd, pHit, pInfo);
            if (pObject != 0)
            {
                pResult = pObject;
            }
        }
        vStart = -m_qOrientation * (vStart - Vector(0.0f, -(pItem->m_fHeight - pItem->m_fBaseline), 0.0f));
        vEnd = -m_qOrientation * (vEnd - Vector(0.0f, -(pItem->m_fHeight - pItem->m_fBaseline), 0.0f));
        nLine++;
    }
    return pResult;
}

// PC 0x00649A00
int StringGob::MoveCaretTo(Vector vPosition)
{
    Vector vLocal = -m_qOrientation * (vPosition - m_vPosition);
    vLocal.m_fY -= m_DisplayInfo.m_fMaxHeight;
    int nTopLine = m_DisplayInfo.m_nTopLine;
    int nLine = nTopLine - 1;
    float fLineTop = (m_DisplayInfo.m_fHeight - m_DisplayInfo.m_fMaxWidth) * m_fAlignmentVertical;
    while (-vLocal.m_fY >= fLineTop)
    {
        if (nLine + 1 >= nTopLine + m_DisplayInfo.m_nVisibleLines || nLine + 1 >= m_lstStrings.m_nCount)
        {
            break;
        }
        nLine++;
        fLineTop += m_lstStrings[nLine]->m_fHeight;
    }
    if (-vLocal.m_fY >= fLineTop)
    {
        nLine++;
    }
    if (nLine < m_DisplayInfo.m_nTopLine)
    {
        nLine = m_DisplayInfo.m_nTopLine;
    }
    if (nLine >= m_DisplayInfo.m_nTopLine)
    {
        if (nLine < m_lstStrings.m_nCount)
        {
            float fOffset = (m_DisplayInfo.m_fWidth - m_lstStrings[nLine]->m_fWidth) * m_fAlignment;
            m_Caret.m_nLinePos = nLine;
            m_Caret.m_nColumnPos = -1;
            m_pFont->UpdateCaret(&m_Caret, m_lstStrings[nLine]->m_sString, vLocal.m_fX - fOffset, false);
            return 1;
        }
        nLine = m_lstStrings.m_nCount - 1;
        if (nLine >= 0)
        {
            m_Caret.m_nLinePos = nLine;
            m_Caret.m_nColumnPos = -1;
            m_pFont->UpdateCaret(&m_Caret, m_lstStrings[nLine]->m_sString, CARET_FAR_POSITION, false);
        }
        else
        {
            m_Caret.m_nLinePos = 0;
            m_Caret.m_nColumnPos = 0;
            m_Caret.m_fPosition = 0.0f;
        }
        return 0;
    }
    m_Caret.m_nLinePos = -1;
    m_Caret.m_fPosition = 0.0f;
    return 0;
}

// PC 0x00649C30
void StringGob::ShowAsManyLinesAsYouCan_Temp()
{
    float fTotal = 0.0f;
    m_DisplayInfo.m_fMaxWidth = 0.0f;
    float fMaxHeight;
    if (m_DisplayInfo.m_fHeight > AURSTRING_UNLIMITED_HEIGHT / 2.0f)
    {
        fMaxHeight = m_DisplayInfo.m_fHeight + 0.001f;
    }
    else
    {
        fMaxHeight = 10000000.0f;
    }
    m_DisplayInfo.m_nVisibleLines = 0;
    int nLine;
    if (!m_DisplayInfo.m_bPixelScrolling)
    {
        for (nLine = m_DisplayInfo.m_nTopLine; nLine < m_lstStrings.m_nCount && nLine >= 0; nLine++)
        {
            fTotal = m_lstStrings[nLine]->m_fHeight + m_DisplayInfo.m_fMaxWidth;
            if (fTotal <= fMaxHeight)
            {
                m_DisplayInfo.m_nVisibleLines++;
                m_DisplayInfo.m_fMaxWidth = fTotal;
            }
            else
            {
                break;
            }
        }
        m_DisplayInfo.m_nLinesShown = m_DisplayInfo.m_nVisibleLines;
        for (nLine = m_DisplayInfo.m_nTopLine - 1; nLine >= 0; nLine--)
        {
            fTotal += m_lstStrings[nLine]->m_fHeight;
            if (fTotal <= fMaxHeight)
            {
                m_DisplayInfo.m_nLinesShown++;
            }
            else
            {
                break;
            }
        }
    }
    else
    {
        for (nLine = m_DisplayInfo.m_nTopLine; nLine < m_lstStrings.m_nCount; nLine++)
        {
            fTotal = m_lstStrings[nLine]->m_fHeight + m_DisplayInfo.m_fMaxWidth;
            if (fTotal <= fMaxHeight + m_DisplayInfo.m_fMaxHeight)
            {
                m_DisplayInfo.m_fMaxWidth = fTotal;
                m_DisplayInfo.m_nVisibleLines++;
            }
            else
            {
                m_DisplayInfo.m_fMaxWidth = fTotal;
                m_DisplayInfo.m_nVisibleLines++;
                break;
            }
        }
        m_DisplayInfo.m_nLinesShown = m_DisplayInfo.m_nVisibleLines;
        for (nLine = m_DisplayInfo.m_nTopLine - 1; nLine >= 0; nLine--)
        {
            fTotal += m_lstStrings[nLine]->m_fHeight;
            if (fTotal <= fMaxHeight + m_DisplayInfo.m_fMaxHeight)
            {
                m_DisplayInfo.m_nLinesShown++;
            }
            else
            {
                m_DisplayInfo.m_nLinesShown++;
                break;
            }
        }
    }
}

// PC 0x00649E90
bool StringGob::SetCaretLinePos(int nLine)
{
    if (nLine < 0 || nLine > m_lstStrings.m_nCount)
    {
        return false;
    }
    if (nLine == m_lstStrings.m_nCount)
    {
        if (m_lstStrings.m_nCount < 1)
        {
            m_Caret.m_nLinePos = nLine;
            m_Caret.m_nColumnPos = 0;
            m_Caret.m_fPosition = 0.0f;
            return true;
        }
        char* sLine = m_lstStrings[m_lstStrings.m_nCount - 1]->m_sString;
        int nLength = strlen(sLine);
        if (nLength > 0 && sLine[nLength - 1] == '\n' && nLine < m_nMaxLength)
        {
            m_Caret.m_nLinePos = nLine;
            m_Caret.m_nColumnPos = 0;
            m_Caret.m_fPosition = 0.0f;
            return true;
        }
        return false;
    }
    float fPosition;
    if (m_Caret.m_nLinePos >= 0 && m_Caret.m_nLinePos < m_lstStrings.m_nCount)
    {
        fPosition = (m_DisplayInfo.m_fWidth - m_lstStrings[m_Caret.m_nLinePos]->m_fWidth) * m_fAlignment;
    }
    else
    {
        fPosition = 0.0f;
    }
    fPosition += m_Caret.m_fPosition;
    float fOffset = (m_DisplayInfo.m_fWidth - m_lstStrings[nLine]->m_fWidth) * m_fAlignment;
    m_Caret.m_nLinePos = nLine;
    m_Caret.m_nColumnPos = -1;
    m_pFont->UpdateCaret(&m_Caret, m_lstStrings[nLine]->m_sString, fPosition - fOffset, false);
    if (nLine < m_DisplayInfo.m_nTopLine)
    {
        m_DisplayInfo.m_nTopLine = nLine;
    }
    else if (nLine > m_DisplayInfo.m_nTopLine + m_DisplayInfo.m_nVisibleLines - 1)
    {
        m_DisplayInfo.m_nTopLine = nLine - m_DisplayInfo.m_nVisibleLines + 1;
    }
    return true;
}

// PC 0x00649FA0
bool StringGob::SetCaretColumnPos(int nColumn)
{
    if (nColumn < 0)
    {
        if (SetCaretLinePos(GetCaretLinePos() - 1))
        {
            return SetCaretColumnPos(nColumn + strlen(m_lstStrings[m_Caret.m_nLinePos]->m_sString));
        }
        return false;
    }
    if (GetCaretLinePos() >= m_lstStrings.m_nCount)
    {
        m_Caret.m_fPosition = 0.0f;
        m_Caret.m_nColumnPos = 0;
        return true;
    }
    char* sLine = m_lstStrings[m_Caret.m_nLinePos]->m_sString;
    int nLength = strlen(sLine);
    if (nColumn > nLength || (nColumn == nLength && nColumn > 0 && sLine[nColumn - 1] == '\n'))
    {
        int nLineLength = strlen(sLine);
        if (SetCaretLinePos(GetCaretLinePos() + 1))
        {
            return SetCaretColumnPos(nColumn - nLineLength);
        }
        m_Caret.m_nColumnPos = nLineLength;
    }
    else
    {
        m_Caret.m_nColumnPos = nColumn;
    }
    m_pFont->UpdateCaret(&m_Caret, m_lstStrings[m_Caret.m_nLinePos]->m_sString, CARET_FAR_POSITION, true);
    return true;
}

// PC 0x0064A0C0
int StringGob::ScrollToLine(int nLine)
{
    if (nLine > m_lstStrings.m_nCount)
    {
        nLine = m_lstStrings.m_nCount;
    }
    else if (nLine < 0)
    {
        nLine = 0;
    }
    if (m_DisplayInfo.m_nTopLine + m_DisplayInfo.m_nVisibleLines == m_lstStrings.m_nCount &&
        nLine < m_DisplayInfo.m_nTopLine)
    {
        m_DisplayInfo.m_nTopLine = nLine;
        ShowAsManyLinesAsYouCan_Temp();
        return nLine;
    }
    m_DisplayInfo.m_nTopLine = nLine;
    return nLine;
}

// PC 0x0064A110
void StringGob::AttachModel(CAurObject* pModel, int nIndex)
{
    m_lstStrings[nIndex]->m_pAttachedGob = (Gob*)pModel;
}

// PC 0x0064A130
CAurObject* StringGob::GetAttachedModel(int nIndex)
{
    Gob* pGob = m_lstStrings[nIndex]->m_pAttachedGob;
    if (pGob)
    {
        return pGob->AsCAurObject();
    }
    return 0;
}

// PC 0x0064A160
int StringGob::ScrollToPixel(int nPixel)
{
    m_DisplayInfo.m_bPixelScrolling = true;
    float fPixel = (float)nPixel * AURSTRING_UNITS_PER_PIXEL;
    if (fPixel >= m_DisplayInfo.m_fDepth)
    {
        m_DisplayInfo.m_fMaxHeight = 0.0f;
        ScrollToLine(m_lstStrings.m_nCount - 1);
        return -1;
    }
    int nLine;
    float fTotal = 0.0f;
    m_DisplayInfo.m_fMaxHeight = 0.0f;
    for (nLine = 0; nLine < m_lstStrings.m_nCount; nLine++)
    {
        if (fTotal + m_lstStrings[nLine]->m_fHeight > fPixel)
        {
            m_DisplayInfo.m_fMaxHeight = fPixel - fTotal;
            ShowAsManyLinesAsYouCan_Temp();
            break;
        }
        fTotal += m_lstStrings[nLine]->m_fHeight;
    }
    ScrollToLine(nLine);
    return -1;
}

// PC 0x0064A3B0
StringGob::~StringGob()
{
    DeleteText();
    if (m_pFont)
    {
        m_pFont->m_nRefCount--;
        m_pFont = 0;
    }
}

// PC 0x0064A460
void StringGob::SetExternalData(void* pData)
{
    m_pExternalData = pData;
}

// PC 0x0064A470
int StringGob::GetCurrentFontIndex()
{
    return m_pFont->m_nLoadedFontIndex;
}

// PC 0x0064A480
void StringGob::SetAlignment(float fAlignment)
{
    m_fAlignment = fAlignment;
}

// PC 0x0064A490
void StringGob::SetAlignmentVertical(float fAlignment)
{
    m_fAlignmentVertical = fAlignment;
}

// PC 0x0064A4A0
void StringGob::SetMaxWidth(float fWidth)
{
    m_DisplayInfo.m_fWidth = fWidth;
}

// PC 0x0064A4B0
void StringGob::SetMaxHeight(float fHeight)
{
    m_DisplayInfo.m_fHeight = fHeight;
}

// PC 0x0064A4C0
int StringGob::GetTextLineCount()
{
    return m_lstStrings.m_nCount;
}

// PC 0x0064A4D0
CAurStringDisplayInfo* StringGob::GetDisplayInfo()
{
    return &m_DisplayInfo;
}

// PC 0x0064A4E0
void StringGob::SetTextWrapping(bool bWrap)
{
    m_bTextWrapping = bWrap;
}

// PC 0x0064A4F0
void StringGob::SetCaretVisible(bool bVisible)
{
    m_bCaretVisible = bVisible;
}

// PC 0x0064A500
void StringGob::SetColorSelected(float fRed, float fGreen, float fBlue, float fAlpha)
{
    SetIndexedColor(1, fRed, fGreen, fBlue, fAlpha);
}

// PC 0x0064A570
int StringGob::GetLineState(int nLine)
{
    return m_lstStrings[nLine]->m_nState;
}

// PC 0x0064A590
void StringGob::SetLineState(int nLine, int nState)
{
    m_lstStrings[nLine]->m_nState = nState;
}

// PC 0x0064A5B0
void StringGob::SetLineColor(int nLine, int nColor)
{
    m_lstStrings[nLine]->m_nColor = nColor;
}

// PC 0x0064A5D0
int StringGob::GetLineColor(int nLine)
{
    return m_lstStrings[nLine]->m_nColor;
}

// PC 0x0064A5F0
void StringGob::RecalcDisplayData()
{
    m_DisplayInfo.m_fDepth = 0.0f;
    for (int nLine = 0; nLine < m_lstStrings.m_nCount; nLine++)
    {
        m_pFont->CalculateVisibleStringLengthAndWidth(m_lstStrings[nLine], m_DisplayInfo.m_fWidth, false);
        m_DisplayInfo.m_fDepth += m_lstStrings[nLine]->m_fHeight;
    }
    ShowAsManyLinesAsYouCan_Temp();
}

// PC 0x0064A660
int StringGob::WrapLines(int nLine)
{
    int nLength;
    int nCurrent = nLine;
    for (;;)
    {
        char* sString = m_lstStrings[nCurrent]->m_sString;
        nLength = strlen(sString);
        m_pFont->CalculateVisibleStringLengthAndWidth(m_lstStrings[nCurrent], m_DisplayInfo.m_fWidth, m_bTextWrapping);
        int nBreak = m_lstStrings[nCurrent]->m_nVisibleLength;
        if (sString[nBreak] == ' ')
        {
            nBreak++;
        }
        if (sString[nBreak] == '\n')
        {
            nBreak++;
        }
        if (nBreak == 0 && nLength != 0)
        {
            return -1;
        }
        if (nBreak == 0 || nBreak == nLength || m_lstStrings.m_nCount == m_nMaxLength || !m_bTextWrapping)
        {
            return 0;
        }
        int nNext = nCurrent + 1;
        if (m_lstStrings.m_nCount <= nNext)
        {
            CStringItem* pNew = new CStringItem();
            pNew->m_nLength = m_lstStrings[nCurrent]->m_nLength;
            pNew->m_nVisibleLength = m_lstStrings[nCurrent]->m_nVisibleLength;
            pNew->m_nState = m_lstStrings[nCurrent]->m_nState;
            pNew->m_fWidth = m_lstStrings[nCurrent]->m_fWidth;
            pNew->SetString(&sString[nBreak], nLength - nBreak);
            m_lstStrings.Add(pNew);
        }
        else
        {
            CStringItem* pNext = m_lstStrings[nNext];
            int nCount = nLength - nBreak;
            char* sOld = pNext->m_sString;
            int nOldLength = strlen(sOld);
            pNext->m_sString = new char[nOldLength + nCount + 1];
            pNext->m_sString[nOldLength + nCount] = 0;
            strncpy(pNext->m_sString, &sString[nBreak], nCount);
            strncpy(pNext->m_sString + nCount, sOld, nOldLength);
            if (sOld)
            {
                delete[] sOld;
            }
        }
        m_lstStrings[nCurrent]->SetString(sString, nBreak);
        nCurrent = nNext;
    }
}
//
//
//
//

// PC 0x0064A8D0
int StringGob::UnWrapLines(int nLine)
{
    m_lstStrings[nLine]->m_fHeight = 0.0f;
    m_lstStrings[nLine]->m_fBaseline = 0.0f;
    m_pFont->CalculateVisibleStringLengthAndWidth(m_lstStrings[nLine], m_DisplayInfo.m_fWidth, false);
    int nNext = nLine + 1;
    if (nNext != m_lstStrings.m_nCount &&
        m_lstStrings[nLine]->m_sString[m_lstStrings[nLine]->GetLength() + m_lstStrings[nLine]->GetVisibleLength()] != '\n')
    {
        m_lstStrings[nLine]->AppendString(m_lstStrings[nNext]->m_sString, strlen(m_lstStrings[nNext]->m_sString));
        m_lstStrings[nNext]->SetString("", 0);
        m_lstStrings[nNext]->m_fHeight = 0.0f;
        m_lstStrings[nNext]->m_fBaseline = 0.0f;
        m_pFont->CalculateVisibleStringLengthAndWidth(m_lstStrings[nNext], m_DisplayInfo.m_fWidth, false);
        WrapLines(nLine);
        if (m_lstStrings[nNext]->m_sString[0] == '\0')
        {
            DeleteLine(nNext);
        }
    }
    return 0;
}

// PC 0x0064A9F0
bool StringGob::InsertTextAtCaret(char* sText)
{
    if (m_Caret.m_nLinePos >= 0)
    {
        if (m_Caret.m_nLinePos >= m_lstStrings.m_nCount)
        {
            if (m_Caret.m_nLinePos >= m_nMaxLength)
            {
                return false;
            }
            m_lstStrings.Add(new CStringItem());
            m_Caret.m_nLinePos = m_lstStrings.m_nCount - 1;
            int nLength = strlen(sText);
            m_lstStrings[m_Caret.m_nLinePos]->SetString(sText, nLength);
            WrapLines(m_Caret.m_nLinePos);
            ShowAsManyLinesAsYouCan_Temp();
            SetCaretColumnPos(nLength + GetCaretColumnPos());
        }
        else
        {
            int nLength = strlen(sText);
            m_lstStrings[m_Caret.m_nLinePos]->InsertString(sText, nLength, m_Caret.m_nColumnPos);
            WrapLines(m_Caret.m_nLinePos);
            if (!m_bTextWrapping)
            {
                CStringItem* pItem = m_lstStrings[m_Caret.m_nLinePos];
                int nItemLength = strlen(pItem->m_sString);
                int nVisibleLength = pItem->GetVisibleLength();
                if (nItemLength > nVisibleLength)
                {
                    pItem->DeleteChars(nVisibleLength, nItemLength - nVisibleLength);
                }
            }
            ShowAsManyLinesAsYouCan_Temp();
            SetCaretColumnPos(nLength + GetCaretColumnPos());
        }
        return true;
    }
    return false;
}

// PC 0x0064AB40
bool StringGob::DeleteTextAtCaret(int nCount)
{
    int nLine = m_Caret.m_nLinePos;
    if (nLine < 0 || nLine >= m_lstStrings.m_nCount)
    {
        return false;
    }
    int nDelete = nCount;
    int nLength = strlen(m_lstStrings[nLine]->m_sString);
    if (nLength < m_Caret.m_nColumnPos + nCount)
    {
        nDelete = nLength - m_Caret.m_nColumnPos;
    }
    if (nLength == nDelete)
    {
        DeleteLine(nLine);
    }
    else
    {
        m_lstStrings[nLine]->DeleteChars(m_Caret.m_nColumnPos, nDelete);
        UnWrapLines(m_Caret.m_nLinePos);
    }
    SetCaretColumnPos(m_Caret.m_nColumnPos);
    return true;
}

// PC 0x0064ABC0
void StringGob::AddLine(char* sLine)
{
    CStringItem* pItem = new CStringItem();
    m_lstStrings.Add(pItem);
    int nLine = m_lstStrings.m_nCount - 1;
    pItem->SetString(sLine, strlen(sLine));
    if (m_pFont)
    {
        pItem->m_fHeight = 0.0f;
        pItem->m_fBaseline = 0.0f;
        m_pFont->CalculateVisibleStringLengthAndWidth(pItem, m_DisplayInfo.m_fWidth, false);
        WrapLines(nLine);
    }
    ShowAsManyLinesAsYouCan_Temp();
}

// PC 0x0064ACC0
void StringGob::InsertLine(char* sLine, int nLine)
{
    CStringItem* pItem = new CStringItem();
    m_lstStrings.Insert(pItem, nLine);
    pItem->SetString(sLine, strlen(sLine));
    if (m_pFont)
    {
        pItem->m_fHeight = 0.0f;
        pItem->m_fBaseline = 0.0f;
        m_pFont->CalculateVisibleStringLengthAndWidth(pItem, m_DisplayInfo.m_fWidth, false);
    }
    ShowAsManyLinesAsYouCan_Temp();
}

// PC 0x0064ADA0
void StringGob::SetLine(int nLine, char* sLine)
{
    bool bAdded = false;
    while (m_lstStrings.m_nCount <= nLine)
    {
        m_lstStrings.Add(new CStringItem());
        bAdded = true;
    }
    CStringItem* pItem = m_lstStrings[nLine];
    pItem->SetString(sLine, strlen(sLine));
    if (m_pFont)
    {
        pItem->m_fHeight = 0.0f;
        pItem->m_fBaseline = 0.0f;
        m_pFont->CalculateVisibleStringLengthAndWidth(pItem, m_DisplayInfo.m_fWidth, false);
    }
    if (bAdded)
    {
        ShowAsManyLinesAsYouCan_Temp();
    }
}

// PC 0x0064AEC0
void StringGob::RefreshDisplay()
{
    RecalcDisplayData();
}

// PC 0x0064AED0
StringGob::StringGob(int nMaxLength)
    : Gob(g_szNextStringName)
{
    sprintf(g_szNextStringName, "string%d", ++g_nStringCount);
    m_bTextWrapping = (nMaxLength != 1);
    if (CAurFont::s_LoadedFontList.m_nCount)
    {
        m_pFont = CAurFont::s_LoadedFontList[0];
        CAurFont::s_LoadedFontList[0]->m_nRefCount++;
    }
    else
    {
        m_pFont = 0;
    }
    m_lstColors.SetSize(1);
    m_DisplayInfo.m_nTopLine = 0;
    m_DisplayInfo.m_nVisibleLines = 0;
    m_nMaxLength = nMaxLength;
    m_fAlignment = 0.0f;
    m_fAlignmentVertical = 0.0f;
    m_DisplayInfo.m_fWidth = 0.0f;
    m_DisplayInfo.m_fHeight = AURSTRING_UNLIMITED_HEIGHT;
    m_DisplayInfo.m_fMaxWidth = 0.0f;
    m_DisplayInfo.m_bPixelScrolling = false;
    m_DisplayInfo.m_fMaxHeight = 0.0f;
    m_DisplayInfo.m_fLineWidth = 0.0f;
    m_bCaretVisible = false;
    if (nMaxLength > 0)
    {
        m_lstStrings.allocate(m_nMaxLength);
    }
    if (m_nMaxLength < 0)
    {
        m_nMaxLength = AURSTRING_MAX_LINES;
    }
}

// PC 0x0064B080
int StringGob::SetFont(char* sFontName)
{
    if (m_pFont)
    {
        m_pFont->m_nRefCount--;
        m_pFont = 0;
    }
    int nFont;
    for (nFont = 0; nFont < CAurFont::s_LoadedFontList.m_nCount; nFont++)
    {
        if (!strncmp(CAurFont::s_LoadedFontList[nFont]->m_sFontName, sFontName, sizeof(m_pFont->m_sFontName)))
        {
            m_pFont = CAurFont::s_LoadedFontList[nFont];
            break;
        }
    }
    if (!m_pFont)
    {
        m_pFont = new CAurFont(sFontName);
    }
    m_pFont->m_nRefCount++;
    RecalcDisplayData();
    if (m_pFont->m_pStringInfo)
    {
        m_DisplayInfo.m_fLineHeight = m_pFont->m_pStringInfo->m_fHeight * AURSTRING_PIXELS_PER_UNIT;
    }
    else
    {
        m_DisplayInfo.m_fLineHeight = AURSTRING_DEFAULT_LINE_HEIGHT;
    }
    return nFont;
}

// PC 0x0064B180
BOOL StringGob::AttachCornersToObjects(CAurObject* pObject, char* sPart1, char* sPart2)
{
    Part* pPart1 = pObject->GetPart(sPart1);
    Part* pPart2 = pObject->GetPart(sPart2);
    Quaternion qRelative = pObject->GetOrientation() * -pPart1->m_qOrientation;
    Quaternion qWorld;
    Vector vCorner1(0.0f, 0.0f, 0.0f);
    Vector vCorner2(0.0f, 0.0f, 0.0f);
    pPart1->GetWorld(vCorner1, qWorld);
    pPart2->GetWorld(vCorner2, qWorld);
    Vector vSize = qRelative * (vCorner2 - vCorner1);
    m_DisplayInfo.m_fWidth = vSize.GetX() > 0.0f ? vSize.m_fX : -vSize.m_fX;
    m_DisplayInfo.m_fHeight = vSize.m_fY > 0.0f ? vSize.m_fY : -vSize.m_fY;
    if (m_pFont != 0)
    {
        RecalcDisplayData();
    }
    return Gob::AttachToObject(pObject, sPart1, 0, 3) != 0;
}

// PC 0x0064B430
int StringGob::AddText(char* sText)
{
    int nLine = m_lstStrings.m_nCount - 1;
    if (nLine < 0)
    {
        AddLine(sText);
        return 1;
    }
    CStringItem* pItem = m_lstStrings[nLine];
    pItem->AppendString(sText, strlen(sText));
    m_pFont->CalculateVisibleStringLengthAndWidth(pItem, m_DisplayInfo.m_fWidth, false);
    if (m_bTextWrapping)
    {
        WrapLines(nLine);
        ShowAsManyLinesAsYouCan_Temp();
    }
    return 1;
}

// PC 0x0064B4B0
void StringGob::SetIndexedColor(int nIndex, float fRed, float fGreen, float fBlue, float fAlpha)
{
    if (nIndex >= m_lstColors.m_nCount)
    {
        m_lstColors.SetSize(nIndex + 1);
    }
    m_lstColors[nIndex].m_fRed = fRed;
    m_lstColors[nIndex].m_fGreen = fGreen;
    m_lstColors[nIndex].m_fBlue = fBlue;
    m_lstColors[nIndex].m_fAlpha = fAlpha;
}
