#include <d3d9.h>
#include <math.h>
#include <string.h>
#include "aurgui.h"
#include "aurrenderdx.h"
#include "aurtexman.h"
#include "aurstring.h"
#include "aurvertexprog.h"
#include "xfontmanager.h"
#include "fontcache.h"
#include "exosynch.h"
#include "Lti/RenderSystem.h"
#include "Lti\Dx9_State.h"

extern float g_ScrXScale;
extern float g_ScrYScale;
#include "Lti/RenderSystem.h"
float LTI_GetFontScale();

short AurGUIGlobals::cm_nCurrentViewport;
short AurGUIGlobals::cm_nViewportStack[AURGUI_MAX_VIEWPORTS][5];
float AurGUIGlobals::cm_fViewportAlpha[AURGUI_MAX_VIEWPORTS];

float CAurGUIImage::cm_fGUIBuffer[2048];
int CAurGUIImage::cm_nGUIBufferSizeUsed = 0;
int CAurGUIImage::cm_nGUITID = 0;
CBaseMaterial* CAurGUIImage::cm_pMaterial = NULL;
bool CAurGUIImage::cm_bIsVTC = false;
float CAurGUIImage::cm_fAlpha = 1.0f;

bool g_bGUIRenderViewportSet = false;
int g_rgnGUIRenderOldViewport[4];
void* g_csForceLoad = NULL;

CCacheFontManager* CAurGUIStringInternal::m_cCacheFontManager = &CAurFont::m_cCacheFontManager;

// PC 0x005DA140
void AurGUIViewport(int nX, int nY, int nWidth, int nHeight)
{
    if (nX < 0)
    {
        nWidth += nX;
        nX = 0;
    }
    else if (nX + nWidth >= g_nScreenWidth)
    {
        nWidth = g_nScreenWidth - nX;
    }
    if (nY < 0)
    {
        nHeight += nY;
        nY = 0;
    }
    else if (nY + nHeight >= g_nScreenHeight)
    {
        nHeight = g_nScreenHeight - nY;
    }

    D3DVIEWPORT9 viewport;
    viewport.X = nX;
    viewport.Y = nY;
    viewport.Width = nWidth;
    viewport.Height = nHeight;
    viewport.MinZ = 0.0f;
    viewport.MaxZ = 1.0f;
    D3DRender::cm_lpd3dDevice->SetViewport(&viewport);
    D3DRender::OnViewportChanged();
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    D3DRender::LoadMatrixIdentity();
}

// PC 0x005DA1E0
static float GetViewportAlpha()
{
    float fAlpha = 1.0f;
    for (int i = 0; i <= AurGUIGlobals::cm_nCurrentViewport; i++)
        fAlpha *= AurGUIGlobals::cm_fViewportAlpha[i];
    return fAlpha;
}

// PC 0x005DBEC0
void AurFinishGuiStringAsynchReads()
{
    CAurGUIStringInternal::ForceAsynchReadsToFinish();
}

// PC 0x005DA240
void AurGUIPerFrameSetup()
{
    int aViewport[4];

    D3DRender::GetViewPort(aViewport);
    AurGUIGlobals::cm_nViewportStack[0][VIEWPORT_X] = aViewport[0];
    AurGUIGlobals::cm_nViewportStack[0][VIEWPORT_Y] = aViewport[1];
    AurGUIGlobals::cm_nViewportStack[0][VIEWPORT_WIDTH] = aViewport[2];
    AurGUIGlobals::cm_nViewportStack[0][VIEWPORT_HEIGHT] = aViewport[3];
    AurGUIGlobals::cm_nViewportStack[0][VIEWPORT_SCISSOR] = 0;
    AurGUIGlobals::cm_fViewportAlpha[AurGUIGlobals::cm_nCurrentViewport] = 1.0f;
    VertexProgram::EnableCache(false);
    VertexProgram::EnableNullShader();
}

// PC 0x005DA2B0
void AurGUIStartLayer()
{
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    D3DRender::Disable(Aurora::ENABLE_DEPTH_TEST);
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    D3DRender::PushCurrentMatrix();
    D3DRender::LoadMatrixIdentity();
    D3DRender::SetOrthoTransform(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);
    D3DRender::SetTransform(Aurora::TRANSFORM_PERSPECTIVE);
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    D3DRender::LoadMatrixIdentity();
    D3DRender::SetTransform(Aurora::TRANSFORM_PROJECTION);
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::LoadMatrixIdentity();
    D3DRender::SetTransform(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::Enable(Aurora::ENABLE_BLEND);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
}

// PC 0x005DA410
void AurGUIStopLayer()
{
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    D3DRender::PopCurrentMatrix();
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::Enable(Aurora::ENABLE_LIGHTING);
    D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
}

// PC 0x005DA4B0
void AurGUIRestoreSettings()
{
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    D3DRender::Disable(Aurora::ENABLE_DEPTH_TEST);
    D3DRender::Enable(Aurora::ENABLE_BLEND);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
}

float GetFontUnstretchWidth()
{
    return g_ScrYScale / g_ScrXScale;
}

// PC 0x005DA590
int AurGUISetupViewport(int nX, int nY, int nWidth, int nHeight,
                        const Vector& vColor, bool bScissor, float fAlpha)
{
    if (nWidth <= 0 || nHeight <= 0)
    {
        return 0;
    }

    short nViewportX = AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_X] + (int)(nX * g_ScrXScale);
    short nViewportY = AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_Y] + (int)(nY * g_ScrYScale);
    AurGUIGlobals::cm_nCurrentViewport++;
    short* pViewport = AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport];
    pViewport[VIEWPORT_X] = nViewportX;
    pViewport[VIEWPORT_Y] = nViewportY;
    pViewport[VIEWPORT_WIDTH] = (short)(nWidth * g_ScrXScale);
    pViewport[VIEWPORT_HEIGHT] = (short)(nHeight * g_ScrYScale);
    pViewport[VIEWPORT_SCISSOR] = bScissor;
    AurGUIGlobals::cm_fViewportAlpha[AurGUIGlobals::cm_nCurrentViewport] = fAlpha;

    if (!equal(vColor, Vector(-1.0f, -1.0f, -1.0f)))
    {
        int nRed;
        int nGreen;
        int nBlue;
        int nAlpha;
        roundToInt(nRed, vColor.m_fX * 255.0f);
        roundToInt(nGreen, vColor.m_fY * 255.0f);
        roundToInt(nBlue, vColor.m_fZ * 255.0f);
        roundToInt(nAlpha, fAlpha * 255.0f);
        DWORD nColor = (nAlpha << 24) | (nRed << 16) | (nGreen << 8) | nBlue;

        RenderVertexVTC aVertices[4];
        aVertices[0].color = nColor;
        aVertices[0].position[0] = 0.0f;
        aVertices[0].position[1] = 0.0f;
        aVertices[0].position[2] = 0.0f;
        aVertices[1].color = nColor;
        aVertices[1].position[0] = 1.0f;
        aVertices[1].position[1] = 0.0f;
        aVertices[1].position[2] = 0.0f;
        aVertices[2].color = nColor;
        aVertices[2].position[0] = 1.0f;
        aVertices[2].position[1] = 1.0f;
        aVertices[2].position[2] = 0.0f;
        aVertices[3].color = nColor;
        aVertices[3].position[0] = 0.0f;
        aVertices[3].position[1] = 1.0f;
        aVertices[3].position[2] = 0.0f;
        D3DRender::DrawGuiElement(true, aVertices, 4, NULL, NULL, 0, NULL);
    }
    if (bScissor)
    {
        D3DRender::Clear(CLEAR_DEPTH_STENCIL);
        D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
    }

    return 1;
}

// PC 0x005DA890
void AurGUICloseViewport()
{
    AurGUIGlobals::cm_nCurrentViewport--;
    if (AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_SCISSOR] != 0)
    {
        D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
    }
    else
    {
        D3DRender::Disable(Aurora::ENABLE_DEPTH_TEST);
    }
}

// PC 0x005DA940
bool AurGUISetupRenderViewport()
{
    short* pViewport = AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport];
    int nX = pViewport[VIEWPORT_X];
    int nY = pViewport[VIEWPORT_Y];
    int nWidth = pViewport[VIEWPORT_WIDTH];
    int nHeight = pViewport[VIEWPORT_HEIGHT];

    if (nX > g_nScreenWidth || nY > g_nScreenHeight || nX + nWidth < 0 || nY + nHeight < 0)
    {
        return false;
    }

    g_bGUIRenderViewportSet = true;
    D3DRender::GetViewPort(g_rgnGUIRenderOldViewport);
    AurGUIViewport(nX, nY, nWidth, nHeight);
    return true;
}

// PC 0x005DA9C0
void AurGUICloseRenderViewport()
{
    g_bGUIRenderViewportSet = false;
    AurGUIViewport(g_rgnGUIRenderOldViewport[0], g_rgnGUIRenderOldViewport[1],
                   g_rgnGUIRenderOldViewport[2], g_rgnGUIRenderOldViewport[3]);
}

void AurGUIGetScreenSize(int& nWidth, int& nHeight)
{
    nWidth = AurGUIGlobals::cm_nViewportStack[0][VIEWPORT_WIDTH];
    nHeight = AurGUIGlobals::cm_nViewportStack[0][VIEWPORT_HEIGHT];
}

// PC 0x005DA9F0
void CAurGUIStringInternal::CleanFontManager()
{
    if (g_csForceLoad)
        FreeCriticalSection(&g_csForceLoad);
}

// PC 0x005DCBD0
CAurGUIStringInternal::CAurGUIStringInternal(char* sString, char* sFont, Vector vColor)
{
    if (sFont == NULL)
    {
        m_nFont = -1;
    }
    else
    {
        m_nFont = m_cCacheFontManager->LoadFont(sFont);
    }

    m_nStringSize = MultiByteToWideChar(CP_UTF8, 0, sString, -1, m_sString, 0);
    m_sString = new wchar_t[m_nStringSize];
    MultiByteToWideChar(CP_UTF8, 0, sString, -1, m_sString, m_nStringSize);
    m_sString[m_nStringSize - 1] = 0;
    m_vColor = vColor;
    m_nCursorIndex = -1;
    m_nAlignmentBits = ALIGNMENT_LEFT | ALIGNMENT_TOP;
    m_nPositionX = 0;
    m_nPositionY = 0;
    m_nWidth = 0;
    m_nHeight = 0;
    m_fFontScale = LTI_GetFontScale();
    m_cCacheFontManager->CreateInstance(m_nFont);
    m_lstLineWidth.m_nCount = 0;
    m_lstLineLength.m_nCount = 0;
}

// PC 0x005DAA10
void CAurGUIStringInternal::ForceAsynchReadsToFinish()
{
    CreateCriticalSection(&g_csForceLoad);
    LockCriticalSection(&g_csForceLoad);

    for (int i = 0; i < m_cCacheFontManager->m_nNumFonts; i++)
    {
        m_cCacheFontManager->CreateInstance(i);
        if (m_cCacheFontManager->GetFontCache(i))
        {
            m_cCacheFontManager->GetMetaFont(i);
            m_cCacheFontManager->GetFontCache(i);
            while (CFontCache::m_iOutstandingResourceRequests > 0)
            {
                CResourceLoader::ProcessRequests();
                SleepEx(1, TRUE);
            }
        }
    }

    UnlockCriticalSection(&g_csForceLoad);
}

// PC 0x005DBED0
CAurGUIStringInternal::~CAurGUIStringInternal()
{
    delete[] m_sString;
    m_sString = 0;
    m_nPositionX = 0;
    m_nPositionY = 0;
    m_nWidth = 0;
    m_nHeight = 0;
}

// PC 0x005DAAB0
char* CAurGUIStringInternal::GetFontTexture()
{
    return m_cCacheFontManager->GetFontName(m_nFont);
}

// PC 0x005DAAC0
void CAurGUIStringInternal::SetFontTexture(char* sFont)
{
    int nFont = m_cCacheFontManager->LoadFont(sFont);
    if (m_nFont != nFont)
    {
        m_nFont = nFont;
        m_lstLineWidth.m_nCount = 0;
        m_lstLineLength.m_nCount = 0;
    }
}

// PC 0x005DAAF0
int CAurGUIStringInternal::GetFontPixelHeight()
{
    float fHeight = m_cCacheFontManager->GetMetaFont(m_nFont)->GetHeight();
    return (int)(LTI_GetFontScale() * fHeight);
}

// PC 0x005DAB40
void CAurGUIStringInternal::SetStringSize(short nSize)
{
    if (nSize > (short)m_nStringSize)
    {
        wchar_t* sNew = new wchar_t[nSize + 1];
        wcscpy(sNew, m_sString);
        delete[] m_sString;
        m_sString = sNew;
    }
    else
    {
        m_sString[nSize] = 0;
    }
    m_nStringSize = wcslen(m_sString);
    m_lstLineWidth.m_nCount = 0;
    m_lstLineLength.m_nCount = 0;
}

// PC 0x005DABB0
void CAurGUIStringInternal::SetString(char* sString)
{
    int nLength = MultiByteToWideChar(CP_UTF8, 0, sString, -1, m_sString, 0);
    if ((unsigned int)nLength > (unsigned int)m_nStringSize)
    {
        delete[] m_sString;
        m_sString = new wchar_t[nLength];
    }
    MultiByteToWideChar(CP_UTF8, 0, sString, -1, m_sString, nLength);
    m_nStringSize = nLength;
    m_sString[nLength - 1] = 0;
    m_cCacheFontManager->CreateInstance(m_nFont);
    m_lstLineWidth.m_nCount = 0;
    m_lstLineLength.m_nCount = 0;
}

void CAurGUIStringInternal::SetString(wchar_t* sString)
{
    int nLength = wcslen(sString);
    if ((unsigned int)nLength > (unsigned int)m_nStringSize)
    {
        delete[] m_sString;
        m_sString = new wchar_t[nLength + 1];
    }
    wcscpy(m_sString, sString);
    m_nStringSize = nLength;
    m_sString[nLength] = 0;
    m_cCacheFontManager->CreateInstance(m_nFont);
    m_lstLineWidth.m_nCount = 0;
    m_lstLineLength.m_nCount = 0;
}

// PC 0x005DAC30
void CAurGUIStringInternal::GetPositionBoundingRect(float& fX, float& fY)
{
    fX = (float)m_nPositionX /
         AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH];
    fY = (float)m_nPositionY /
         AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT];
}

// PC 0x005DAC80
void CAurGUIStringInternal::SetPositionBoundingRect(float fX, float fY)
{
    m_nPositionX =
        (int)(AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH] * fX);
    m_nPositionY =
        (int)(AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT] * fY);
}

// PC 0x005DAD00
void CAurGUIStringInternal::GetSizeBoundingRect(float& fWidth, float& fHeight)
{
    fWidth = (float)m_nWidth /
             AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH];
    fHeight = (float)m_nHeight /
              AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT];
}

// PC 0x005DAD50
void CAurGUIStringInternal::SetSizeBoundingRect(float fWidth, float fHeight)
{
    m_nWidth =
        (int)(AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH] * fWidth);
    m_nHeight =
        (int)(AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT] * fHeight);
}

// PC 0x005DADD0
bool CAurGUIStringInternal::ForceLoad()
{
    CreateCriticalSection(&g_csForceLoad);
    bool bLoaded = false;
    LockCriticalSection(&g_csForceLoad);

    CFontCache* pFontCache = m_cCacheFontManager->GetFontCache(m_nFont);
    if (pFontCache)
    {
        bLoaded = true;
        CMetaFont* pMetaFont = m_cCacheFontManager->GetMetaFont(m_nFont);
        while (pFontCache->PreloadChars(m_sString, pMetaFont))
        {
            CResourceLoader::ProcessRequests();
            if (CFontCache::m_iOutstandingResourceRequests > 0)
                SleepEx(1, TRUE);
        }
    }

    UnlockCriticalSection(&g_csForceLoad);
    return bLoaded;
}

int CAurGUIStringInternal::GetCharacterWidth(wchar_t wChar, int nFont)
{
    CMetaFont* pMetaFont = m_cCacheFontManager->GetMetaFont(nFont);
    CFontCache* pFontCache = m_cCacheFontManager->GetFontCache(nFont);
    int nWidth = (int)(pMetaFont->GetHeight() * 0.5f);
    CharPair cPair;
    cPair.m_nFontID = pMetaFont->GetFontID(wChar);
    cPair.m_wChar = wChar;
    CharInfo* pInfo = pFontCache->GetChar(cPair);
    if (pInfo && pInfo->m_nCacheState != FONTCACHE_CHAR_NOT_LOADED)
    {
        nWidth = pInfo->m_nABCWidthA + pInfo->m_nABCWidthB + pInfo->m_nABCWidthC;
        if (nWidth == 0)
            nWidth = (int)(pMetaFont->GetHeight() * 0.5f);
    }
    return nWidth;
}

int CAurGUIStringInternal::GetSubStringPixelWidth(wchar_t* pStart, wchar_t* pEnd)
{
    CMetaFont* pMetaFont = m_cCacheFontManager->GetMetaFont(m_nFont);
    CFontCache* pFontCache = m_cCacheFontManager->GetFontCache(m_nFont);
    const wchar_t* pChar = WordWrap_FindNonWhiteSpaceForward(pStart);
    if (pChar == NULL)
        pChar = pStart;
    const wchar_t* pLast = FindNonWhiteSpaceBackward(pEnd, pStart);

    float fWidth = 0.0f;
    CharPair cPair;
    for (; pChar <= pLast && *pChar; pChar++)
    {
        cPair.m_nFontID = pMetaFont->GetFontID(*pChar);
        cPair.m_wChar = *pChar;
        CharInfo* pInfo = pFontCache->GetChar(cPair);
        float fFontScale = !pMetaFont->IsEaChar(cPair.m_wChar) ? pMetaFont->m_fScale : pMetaFont->m_fEaScale;
        fWidth += (pInfo->m_nABCWidthA + pInfo->m_nABCWidthB + pInfo->m_nABCWidthC) * m_fFontScale * (fFontScale * (g_ScrYScale / g_ScrXScale));
    }
    return (int)ceil(fWidth);
}

// PC 0x005DCD10
void CAurGUIStringInternal::WrapStrings(int nWidth)
{
    if (m_nPositionX != 0 || m_nWidth != 0)
    {
        if (m_sString && *m_sString)
        {
            wchar_t* pChar = m_sString;
            CharPair cPair;
            m_lstLineWidth.m_nCount = 0;
            m_lstLineLength.m_nCount = 0;
            if (ForceLoad())
            {
                CMetaFont* pMetaFont = m_cCacheFontManager->GetMetaFont(m_nFont);
                CFontCache* pFontCache = m_cCacheFontManager->GetFontCache(m_nFont);
                int nLastBreak = 0;
                int nIndex = 0;
                float fLineWidth = 0.0f;
                float fCharWidth = 0.0f;
                float fWordWidth = 0.0f;
                float fMaxWidth = 0.0f;
                int nWrapWidth = nWidth < 0 ? m_nWidth : nWidth;
                float fWidth = (float)nWrapWidth;
                float fHeight = pMetaFont->GetHeight();
                m_lstLineLength.Add(0);
                while (pChar)
                {
                    if (*pChar == 0)
                        break;

                    cPair.m_nFontID = pMetaFont->GetFontID(*pChar);
                    cPair.m_wChar = *pChar;
                    CharInfo* pInfo = pFontCache->GetChar(cPair);
                    if (pInfo == NULL || pInfo->m_nCacheState == FONTCACHE_CHAR_NOT_LOADED)
                        return;

                    float fFontScale;
                    if (!pMetaFont->IsEaChar(cPair.m_wChar))
                        fFontScale = pMetaFont->m_fScale;
                    else
                        fFontScale = pMetaFont->m_fEaScale;
                    int nABCWidth = pInfo->m_nABCWidthA + pInfo->m_nABCWidthB + pInfo->m_nABCWidthC;
                    fCharWidth = nABCWidth * m_fFontScale * fFontScale;
                    if (fCharWidth == 0.0f)
                        fCharWidth = fHeight * 0.5f;

                    BOOL bNewLine = *pChar == L'\n';
                    if (bNewLine ||
                        WordWrap_CanBreakLineAt(pChar, m_sString + m_lstLineLength[m_lstLineLength.m_nCount - 1]))
                    {
                        nLastBreak = nIndex;
                        fWordWidth = 0.0f;
                        if (bNewLine && pChar[1] == 0)
                            break;
                    }

                    if (fLineWidth + fCharWidth >= fWidth - 6.0f || bNewLine)
                    {
                        if (nLastBreak == 0)
                        {
                            m_lstLineLength.Add(nIndex + bNewLine);
                            m_lstLineWidth.Add((int)fLineWidth);
                            fWordWidth = 0.0f;
                            nLastBreak = nIndex;
                        }
                        else
                        {
                            wchar_t wBreak = m_sString[nLastBreak];
                            if (wBreak == L'\t' || wBreak == L'\r' || wBreak == L' ' || wBreak == 0x3000)
                                m_lstLineLength.Add(nLastBreak + 1);
                            else
                                m_lstLineLength.Add(nLastBreak);
                            m_lstLineWidth.Add((int)(fLineWidth - fWordWidth));
                            nLastBreak = 0;
                        }
                        if (fLineWidth > fMaxWidth)
                            fMaxWidth = fLineWidth;
                        fLineWidth = fWordWidth;

                        int nSkipped = 0;
                        do
                        {
                            wchar_t wSpace = *pChar;
                            if (wSpace != L'\t' && wSpace != L'\r' && wSpace != L' ' && wSpace != 0x3000)
                                break;
                            pChar++;
                            nSkipped++;
                        } while (pChar);
                        if (nSkipped > 0)
                        {
                            nIndex += nSkipped - 1;
                            pChar--;
                        }
                    }

                    fLineWidth += fCharWidth;
                    fWordWidth += fCharWidth;
                    if (!pChar)
                        break;
                    pChar++;
                    nIndex++;
                }

                int nLineWidth = (int)fLineWidth;
                m_lstLineWidth.Add(nLineWidth);
            }
        }
    }
}

// PC 0x005DD130
int CAurGUIStringInternal::GetIdealPixelHeight(int nWidth)
{
    if (nWidth == -1)
    {
        if (m_lstLineLength.m_nCount)
            return m_lstLineLength.m_nCount * (int)(float)GetFontPixelHeight();

        List<int> lstSavedWidth(m_lstLineWidth);
        List<int> lstSavedLength(m_lstLineLength);
        WrapStrings(-1);
        short nLines = (short)m_lstLineLength.m_nCount;
        m_lstLineLength = lstSavedLength;
        m_lstLineWidth = lstSavedWidth;
        return nLines * (int)(float)GetFontPixelHeight();
    }

    List<int> lstSavedWidth(m_lstLineWidth);
    List<int> lstSavedLength(m_lstLineLength);
    WrapStrings(nWidth);
    short nLines = (short)m_lstLineLength.m_nCount;
    m_lstLineLength = lstSavedLength;
    m_lstLineWidth = lstSavedWidth;
    return nLines * (int)(float)GetFontPixelHeight();
}

// PC 0x005DD300
int CAurGUIStringInternal::GetIdealPixelWidth(int nLines)
{
    CMetaFont* pMetaFont = m_cCacheFontManager->GetMetaFont(m_nFont);
    CFontCache* pFontCache = m_cCacheFontManager->GetFontCache(m_nFont);
    int nWidth = 0;
    if (!ForceLoad())
    {
        return nWidth;
    }
    float fTotalWidth = 0.0f;
    wchar_t* pChar;
    CharPair cPair;
    pChar = m_sString;
        while (*pChar)
    {
        cPair.m_nFontID = pMetaFont->GetFontID(*pChar);
        cPair.m_wChar = *pChar;
        float fFontScale = !pMetaFont->IsEaChar(cPair.m_wChar) ? pMetaFont->m_fScale : pMetaFont->m_fEaScale;
        CharInfo* pInfo = pFontCache->GetChar(cPair);
        if (*pChar != L'\n' && pInfo)
            fTotalWidth += fFontScale * ((pInfo->m_nABCWidthA + pInfo->m_nABCWidthB + pInfo->m_nABCWidthC) * m_fFontScale);
            pChar++;
    }

    int nTotalWidth = (int)ceil(fTotalWidth);
    nWidth = (int)ceil((nTotalWidth + 1.0f) / nLines);
    if (nWidth < 30)
        nWidth = 30;

    List<int> lstLineWidth(m_lstLineWidth);
    List<int> lstLineLength(m_lstLineLength);
    WrapStrings(nWidth);
    if (m_lstLineLength.m_nCount > nLines)
    {
        pChar = m_sString;
        for (int i = 0; i < m_lstLineLength.m_nCount - 1; i++)
        {
            if (m_lstLineLength[i] > 0)
            {
                if (i == 0)
                    pChar += m_lstLineLength[i];
                else
                    pChar += m_lstLineLength[i] - m_lstLineLength[i - 1];
            }
            else
            {
                pChar += -m_lstLineLength[i];
            }
        }

        float fRestWidth = 0.0f;
        for (; *pChar; pChar++)
        {
            cPair.m_nFontID = pMetaFont->GetFontID(*pChar);
            cPair.m_wChar = *pChar;
            float fFontScale = !pMetaFont->IsEaChar(cPair.m_wChar) ? pMetaFont->m_fScale : pMetaFont->m_fEaScale;
            CharInfo* pInfo = pFontCache->GetChar(cPair);
            fRestWidth += fFontScale * ((pInfo->m_nABCWidthA + pInfo->m_nABCWidthB + pInfo->m_nABCWidthC) * m_fFontScale);
        }

        int nRestWidth = (int)ceil(fRestWidth);
        if (nRestWidth < 5)
        {
            nWidth += nRestWidth;
        }
        else
        {
            int nHigh = nRestWidth + nWidth + 5;
            int nLow = nWidth;
            while (true)
            {
                int nTry = (nLow + 1 + nHigh) / 2;
                WrapStrings(nTry);
                if (m_lstLineLength.m_nCount > nLines)
                {
                    nLow = nTry;
                }
                else
                {
                    if (nTry - (nLow + 1) <= 5)
                    {
                        nWidth = nTry;
                        break;
                    }
                    nHigh = nTry;
                }
            }
        }
    }
    m_lstLineWidth = lstLineWidth;
    m_lstLineLength = lstLineLength;
    return nWidth;
}

// PC 0x005DC0B0
void CAurGUIStringInternal::Draw(float fAlpha)
{
    static wchar_t szTempBuffer[128];

    if (m_nPositionX == 0 && m_nWidth == 0)
        return;
    if (m_sString == NULL || *m_sString == 0)
        return;
    if (m_lstLineWidth.m_nCount == 0)
    {
        WrapStrings(-1);
        if (m_lstLineWidth.m_nCount == 0)
            return;
    }

    D3DVIEWPORT9 oldViewport;
    D3DRender::cm_lpd3dDevice->GetViewport(&oldViewport);

    DWORD nScreenWidth = g_nScreenWidth;
    DWORD nScreenHeight = g_nScreenHeight;
    D3DVIEWPORT9 viewport;
    viewport.X = 0;
    viewport.Y = 0;
    viewport.Width = nScreenWidth;
    viewport.Height = nScreenHeight;
    viewport.MinZ = 0.0f;
    viewport.MaxZ = 1.0f;
    DWORD nViewportX = AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_X];
    DWORD nViewportY = AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_Y];
    DWORD nRight = min(nScreenWidth, nViewportX + AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH]);
    viewport.Width = nRight - nViewportX;
    DWORD nBottom = min(nScreenHeight, nViewportY + AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT]);
    viewport.Height = nBottom - nViewportY;
    viewport.X = nViewportX;
    viewport.Y = nViewportY;
    if (nViewportX > nScreenWidth || nViewportY > nScreenHeight)
        return;
    D3DRender::cm_lpd3dDevice->SetViewport(&viewport);

    int nRed;
    int nGreen;
    int nBlue;
    int nAlpha;
    roundToInt(nRed, m_vColor.m_fX * 255.0f);
    roundToInt(nGreen, m_vColor.m_fY * 255.0f);
    roundToInt(nBlue, m_vColor.m_fZ * 255.0f);
    roundToInt(nAlpha, GetViewportAlpha() * fAlpha * 255.0f);
    unsigned long nColor = (nAlpha << 24) | (nRed << 16) | (nGreen << 8) | nBlue;

    float fLineHeight = GetFontPixelHeight() * g_ScrYScale;
    int nOffset = 0;
    float fY = m_nPositionY * g_ScrYScale;
    int nY;
    roundToInt(nY, fY);
    int nTop = AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_Y];
    nY += nTop;
    fY += nTop;
    if (m_nAlignmentBits & ALIGNMENT_VCENTER)
    {
        float fSpace = (m_nHeight - GetFontPixelHeight() * GetNumLines()) * g_ScrYScale * 0.5f;
        fY += fSpace;
        roundToInt(nOffset, fSpace);
        nY += nOffset;
    }
    else if (m_nAlignmentBits & ALIGNMENT_BOTTOM)
    {
        float fSpace = (m_nHeight - GetFontPixelHeight() * GetNumLines()) * g_ScrYScale;
        fY += fSpace;
        roundToInt(nOffset, fSpace);
        nY += nOffset;
    }

    for (int i = 0; i < m_lstLineLength.m_nCount; i++)
    {
        if (nY > (int)(viewport.Y + viewport.Height))
            break;

        if (-fLineHeight > fY || m_lstLineWidth[i] == 0)
        {
            fY += fLineHeight;
            roundToInt(nY, fY);
        }
        else
        {
            int nLineWidth = m_lstLineWidth[i];
            int nX = (int)(m_nPositionX * g_ScrXScale) +
                     AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_X];
            if (m_nAlignmentBits & ALIGNMENT_HCENTER)
            {
                nOffset = (int)((m_nWidth - nLineWidth) * g_ScrXScale * 0.5f);
                nX += nOffset;
            }
            else if (m_nAlignmentBits & ALIGNMENT_RIGHT)
            {
                nOffset = (int)((m_nWidth - nLineWidth) * g_ScrXScale);
                if (nOffset > 0)
                    nX += nOffset;
            }

            int nLength;
            if (i + 1 >= m_lstLineLength.m_nCount)
                nLength = m_nStringSize - m_lstLineLength[i];
            else
                nLength = m_lstLineLength[i + 1] - m_lstLineLength[i];
            if (nLength > 127)
                nLength = 127;
            memcpy(szTempBuffer, m_sString + m_lstLineLength[i], nLength * sizeof(wchar_t));
            szTempBuffer[nLength] = 0;
            LPDIRECT3DDEVICE9 pDevice = D3DRender::cm_lpd3dDevice;
            DisplayPackedFontTextIfReady(pDevice,
                                         m_cCacheFontManager->GetFontCache(m_nFont),
                                         m_cCacheFontManager->GetMetaFont(m_nFont),
                                         szTempBuffer, nColor, (float)nX, (float)nY, m_fFontScale, m_fFontScale);
            fY += fLineHeight;
            roundToInt(nY, fY);
        }
    }

    D3DRender::cm_lpd3dDevice->SetViewport(&oldViewport);
}

// PC 0x005DAE70
CAurGUIImageInternal::CAurGUIImageInternal()
{
    m_nImageTID = -1;
    m_nNumY = -1;
    m_nNumX = -1;
    m_nImageWidth = -1;
    m_nImageHeight = -1;
}

// PC 0x005DD6C0
CAurGUIImageInternal::CAurGUIImageInternal(char* sTexture)
{
    SetTexture(sTexture);
}

CAurGUIImageInternal::CAurGUIImageInternal(CAurTexture* pTexture)
{
    m_cMaterial.InitializeTextures(pTexture->GetName(), NULL, NULL, NULL);
    m_nImageTID = -1;
    m_nNumY = -1;
    m_nNumX = -1;
    m_nImageWidth = -1;
    m_nImageHeight = -1;
}

// PC 0x005DC580
CAurGUIImageInternal::~CAurGUIImageInternal()
{
    if (cm_pMaterial == &m_cMaterial)
    {
        FlushBuffer(cm_fAlpha);
        cm_nGUITID = 0;
        cm_pMaterial = 0;
    }
    ClearTextures();
}

// PC 0x005DAED0
void CAurGUIImageInternal::SetupDrawingTransforms(int* pnCorners, float fX, float fY,
                                                  float fWidth, float fHeight, int nMapping,
                                                  float fRotation, bool bRotateCentered)
{
    if (fRotation < 0.0f)
        fRotation += 360.0f;
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::PushCurrentMatrix();
    D3DRender::LoadMatrixIdentity();

    int nTopLeft;
    int nTopRight;
    int nBottomRight;
    int nBottomLeft;
    switch (nMapping & GUI_IMAGE_MAPPING_MASK)
    {
    case GUI_IMAGE_MAPPING_NORMAL:
        nTopLeft = 0;
        nTopRight = 1;
        nBottomRight = 2;
        nBottomLeft = 3;
        break;
    case GUI_IMAGE_MAPPING_MIRRORED:
        nTopLeft = 1;
        nTopRight = 0;
        nBottomRight = 3;
        nBottomLeft = 2;
        break;
    case GUI_IMAGE_MAPPING_REVERSED:
        nTopLeft = 3;
        nTopRight = 2;
        nBottomRight = 1;
        nBottomLeft = 0;
        break;
    default:
        nTopLeft = 2;
        nTopRight = 3;
        nBottomRight = 0;
        nBottomLeft = 1;
        break;
    }

    if (!bRotateCentered)
    {
        if (fRotation == 0.0f)
        {
            pnCorners[0] = nTopLeft;
            pnCorners[1] = nTopRight;
            pnCorners[2] = nBottomRight;
            pnCorners[3] = nBottomLeft;
            return;
        }
        if (fRotation == 90.0f)
        {
            pnCorners[nTopLeft] = 1;
            pnCorners[nTopRight] = 2;
            pnCorners[nBottomRight] = 3;
            pnCorners[nBottomLeft] = 0;
            return;
        }
        if (fRotation == 180.0f)
        {
            pnCorners[nTopLeft] = 2;
            pnCorners[nTopRight] = 3;
            pnCorners[nBottomRight] = 0;
            pnCorners[nBottomLeft] = 1;
            return;
        }
        if (fRotation == 270.0f)
        {
            pnCorners[nTopLeft] = 3;
            pnCorners[nTopRight] = 0;
            pnCorners[nBottomRight] = 1;
            pnCorners[nBottomLeft] = 2;
            return;
        }
    }

    pnCorners[0] = nTopLeft;
    pnCorners[1] = nTopRight;
    pnCorners[2] = nBottomRight;
    pnCorners[3] = nBottomLeft;

    short* pViewport = AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport];
    int nViewportWidth = pViewport[VIEWPORT_WIDTH];
    int nViewportHeight = pViewport[VIEWPORT_HEIGHT];

    float fCenterX;
    float fCenterY;
    if (!bRotateCentered)
    {
        fCenterX = fWidth * 0.5f + fX;
        fCenterY = 1.0f - (fHeight * 0.5f + fY);
    }
    else
    {
        fCenterX = 0.5f;
        fCenterY = 0.5f;
    }

    D3DRender::Translate(fCenterX, fCenterY, 0.0f);
    float fScaleY = (float)nViewportHeight;
    float fScaleX = (float)nViewportWidth;
    D3DRender::Scale(1.0f / fScaleX, 1.0f / fScaleY, 1.0f);
    D3DRender::Rotate(fRotation * DEG_TO_RAD, 0.0f, 0.0f, 1.0f);
    D3DRender::Scale(fScaleX, fScaleY, 1.0f);
    D3DRender::Translate(-fCenterX, -fCenterY, 0.0f);
}

void CAurGUIImageInternal::FinishDrawingTransforms()
{
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::PopCurrentMatrix();
}

// PC 0x005DB170
void CAurGUIImageInternal::SetupDrawingVertices(RenderVertexVT* pVertices, int& nVertices,
                                                int* pnCorners, float fX, float fY,
                                                float fWidth, float fHeight,
                                                float fTilesX, float fTilesY,
                                                bool bSplitHalves, bool bSmooth)
{
    float fHalfTexelU = 0.5f / GetImageWidth();
    float fHalfTexelV = 0.5f / GetImageHeight();

    RenderVertexVT* pVertex = &pVertices[pnCorners[0]];
    pVertex->u = 0.0f;
    pVertex->v = fTilesY;
    pVertex = &pVertices[pnCorners[1]];
    pVertex->u = 0.0f;
    pVertex->v = 0.0f;
    pVertex = &pVertices[pnCorners[2]];
    pVertex->u = fTilesX;
    pVertex->v = 0.0f;
    pVertex = &pVertices[pnCorners[3]];
    pVertex->u = fTilesX;
    pVertex->v = fTilesY;

    if (!bSplitHalves)
    {
        nVertices = 4;
    }
    else
    {
        nVertices = 8;
        pVertices[4].u = pVertices[3].u;
        pVertices[4].v = pVertices[3].v;
        pVertices[5].u = pVertices[2].u;
        pVertices[5].v = pVertices[2].v;
        pVertices[6].u = pVertices[1].u;
        pVertices[6].v = pVertices[1].v;
        pVertices[7].u = pVertices[0].u;
        pVertices[7].v = pVertices[0].v;
    }

    if (pVertices[3].u < pVertices[0].u || pVertices[1].u < pVertices[0].u)
        fHalfTexelU = -fHalfTexelU;
    if (pVertices[3].v < pVertices[0].v || pVertices[1].v < pVertices[0].v)
        fHalfTexelV = -fHalfTexelV;

    for (int i = 0; i < nVertices; i++)
    {
        pVertices[i].u += fHalfTexelU;
        pVertices[i].v += fHalfTexelV;
    }

    if (!bSplitHalves)
    {
        float fTop = 1.0f - fY;
        pVertex = &pVertices[0];
        pVertex->position[0] = fX;
        pVertex->position[1] = fTop;
        pVertex->position[2] = 0.0f;
        float fBottom = 1.0f - (fY + fHeight);
        pVertex = &pVertices[1];
        pVertex->position[0] = fX;
        pVertex->position[1] = fBottom;
        pVertex->position[2] = 0.0f;
        pVertex = &pVertices[2];
        pVertex->position[0] = fX + fWidth;
        pVertex->position[1] = fBottom;
        pVertex->position[2] = 0.0f;
        pVertex = &pVertices[3];
        pVertex->position[0] = fX + fWidth;
        pVertex->position[1] = fTop;
        pVertex->position[2] = 0.0f;
    }
    else
    {
        float fTop = 1.0f - fY;
        pVertex = &pVertices[0];
        pVertex->position[0] = fX;
        pVertex->position[1] = fTop;
        pVertex->position[2] = 0.0f;
        float fBottom = 1.0f - (fY + fHeight);
        pVertex = &pVertices[1];
        pVertex->position[0] = fX;
        pVertex->position[1] = fBottom;
        pVertex->position[2] = 0.0f;
        float fMiddle = fWidth * 0.5f + fX;
        pVertex = &pVertices[2];
        pVertex->position[0] = fMiddle;
        pVertex->position[1] = fBottom;
        pVertex->position[2] = 0.0f;
        pVertex = &pVertices[3];
        pVertex->position[0] = fMiddle;
        pVertex->position[1] = fTop;
        pVertex->position[2] = 0.0f;
        pVertex = &pVertices[4];
        pVertex->position[0] = fMiddle;
        pVertex->position[1] = fTop;
        pVertex->position[2] = 0.0f;
        pVertex = &pVertices[5];
        pVertex->position[0] = fMiddle;
        pVertex->position[1] = fBottom;
        pVertex->position[2] = 0.0f;
        pVertex = &pVertices[6];
        pVertex->position[0] = fX + fWidth;
        pVertex->position[1] = fBottom;
        pVertex->position[2] = 0.0f;
        pVertex = &pVertices[7];
        pVertex->position[0] = fX + fWidth;
        pVertex->position[1] = fTop;
        pVertex->position[2] = 0.0f;
    }
}

CAurGUIBitfieldInternal::CAurGUIBitfieldInternal()
{
    m_pTexture = NULL;
    m_nArrayWidth = 0;
    m_nArrayHeight = 0;
}

int CAurGUIBitfieldInternal::GetArrayWidth()
{
    return m_nArrayWidth;
}

// PC 0x005DB380
int CAurGUIBitfieldInternal::GetArrayHeight()
{
    return m_nArrayHeight;
}

CAurGUIBitfield* CAurGUIBitfield::CreateInstance()
{
    return new CAurGUIBitfieldInternal();
}

// PC 0x005DC6C0
CAurGUIBitfieldInternal::~CAurGUIBitfieldInternal()
{
    if (m_pTexture)
        m_pTexture->Release();
}

// PC 0x005DB390
void CAurGUIBitfieldInternal::GetBits(int* pBits)
{
    IDirect3DTexture9* pTexture = m_pTexture;
    if (pTexture)
    {
        D3DLOCKED_RECT rect;
        pTexture->LockRect(0, &rect, NULL, 0);
        rect.Pitch >>= 1;
        unsigned short* pData = (unsigned short*)rect.pBits;
        for (int y = 0; y < m_nArrayHeight; y++)
        {
            for (int x = 0; x < m_nArrayWidth; x++)
            {
                pBits[x + y * m_nArrayWidth] = pData[x + rect.Pitch * y] != 0;
            }
        }
        pTexture->UnlockRect(0);
    }
}

// PC 0x005DB420
void CAurGUIBitfieldInternal::ResizeArray(int nWidth, int nHeight)
{
    IDirect3DTexture9* pTexture;
    if (m_pTexture)
    {
        pTexture = m_pTexture;
        pTexture->Release();
        m_pTexture = NULL;
        m_nArrayWidth = 0;
        m_nArrayHeight = 0;
    }
    IDirect3DDevice9* pDevice = D3DRender::cm_lpd3dDevice;
    if (nWidth > 0 && nHeight > 0)
    {
        m_nArrayWidth = nWidth;
        m_nArrayHeight = nHeight;
        pDevice->CreateTexture(nWidth, nHeight, 1, 0, D3DFMT_A1R5G5B5,
                                                 D3DPOOL_MANAGED, &pTexture, NULL);
        m_pTexture = pTexture;
    }
}

// PC 0x005DB490
void CAurGUIBitfieldInternal::SetBits(int* pBits)
{
    IDirect3DTexture9* pTexture = m_pTexture;
    if (pTexture)
    {
        D3DLOCKED_RECT rect;
        pTexture->LockRect(0, &rect, NULL, 0);
        rect.Pitch >>= 1;
        short* pData = (short*)rect.pBits;
        for (int y = 0; y < m_nArrayHeight; y++)
        {
            for (int x = 0; x < m_nArrayWidth; x++)
            {
                pData[x + rect.Pitch * y] = pBits[x + y * m_nArrayWidth] ? -1 : 0;
            }
        }
        pTexture->UnlockRect(0);
    }
}

// PC 0x005DB520
void CAurGUIBitfieldInternal::SetBitsFromBitfield(unsigned int** ppBitfield)
{
    SetBitsFromBitfield(ppBitfield, 0, 0, m_nArrayWidth, m_nArrayHeight);
}

// PC 0x005DB540
void CAurGUIBitfieldInternal::SetBitsFromBitfield(unsigned int** ppBitfield, int nX, int nY,
                                                  int nWidth, int nHeight)
{
    if (m_pTexture)
    {
        IDirect3DTexture9* pTexture = m_pTexture;
        D3DLOCKED_RECT rect;
        pTexture->LockRect(0, &rect, NULL, 0);
        rect.Pitch >>= 1;
        unsigned short* pData = (unsigned short*)rect.pBits;
        int nStartX = nX < 0 ? 0 : nX;
        int nStartY = nY < 0 ? 0 : nY;
        int nEndX = m_nArrayWidth < nWidth ? m_nArrayWidth : nWidth;
        int nEndY = m_nArrayHeight < nHeight ? m_nArrayHeight : nHeight;
        for (int y = nStartY; y < nEndY; y++)
        {
            for (int x = nStartX; x < nEndX; x++)
            {
                pData[x + rect.Pitch * y] = ((ppBitfield[y][x >> 5] & (1 << (x & 31))) != 0) - 1;
            }
        }
        pTexture->UnlockRect(0);
    }
}

// PC 0x005DB640
void CAurGUIBitfieldInternal::GetBitsToBitfield(unsigned int** ppBitfield)
{
    IDirect3DTexture9* pTexture = m_pTexture;
    if (pTexture)
    {
        D3DLOCKED_RECT rect;
        pTexture->LockRect(0, &rect, NULL, 0);
        unsigned short* pData = (unsigned short*)rect.pBits;
        rect.Pitch >>= 1;
        for (int y = 0; y < m_nArrayHeight; y++)
        {
            for (int x = 0; x < m_nArrayWidth; x++)
            {
                if (pData[x + rect.Pitch * y] == 0)
                {
                    ppBitfield[y][x >> 5] |= 1 << (x & 31);
                }
                else
                {
                    ppBitfield[y][x >> 5] &= ~(1 << (x & 31));
                }
            }
        }
        pTexture->UnlockRect(0);
    }
}

// PC 0x005DB700
void CAurGUIBitfieldInternal::DrawUnbuffered(const AurGUIDrawData& cData)
{
    if (m_nArrayWidth > 0 && m_nArrayHeight > 0)
    {
        float fX = cData.m_nX / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH];
        float fY = cData.m_nY / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT];
        float fWidth = cData.m_nWidth / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH];
        float fHeight = cData.m_nHeight / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT];

        int anCorners[4];
        SetupDrawingTransforms(anCorners, fX, fY, fWidth, fHeight, cData.m_nMapping,
                               cData.m_fRotation, cData.m_bRotateCentered);
        RenderVertexVT aVertices[8];
        int nVertices;
        SetupDrawingVertices(aVertices, nVertices, anCorners, fX, fY, fWidth, fHeight,
                             cData.m_fTilesX, cData.m_fTilesY, cData.m_bSplitHalves, cData.m_bSmooth);

        int nColor;
        if (equal(cData.m_vColor, Vector(-1.0f, -1.0f, -1.0f)))
        {
            float fAlpha = GetViewportAlpha() * cData.m_fAlpha;
            nColor = ((int)(fAlpha * 255.0f) << 24) | 0xFFFFFF;
        }
        else
        {
            int nRed;
            int nGreen;
            int nBlue;
            int nAlpha;
            roundToInt(nRed, cData.m_vColor.m_fX * 255.0f);
            roundToInt(nGreen, cData.m_vColor.m_fY * 255.0f);
            roundToInt(nBlue, cData.m_vColor.m_fZ * 255.0f);
            roundToInt(nAlpha, GetViewportAlpha() * cData.m_fAlpha * 255.0f);
            nColor = (nAlpha << 24) | (nRed << 16) | (nGreen << 8) | nBlue;
        }

        D3DRender::DrawGuiElement(false, aVertices, nVertices, NULL, NULL, nColor, m_pTexture);
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
        D3DRender::PopCurrentMatrix();
    }
}

// PC 0x005DC730
void CAurGUIImageInternal::Draw(float fAlpha)
{
    AurGUIDrawData cData;
    cData.SetExtent(0, 0, GetImageWidth(), GetImageHeight());
    cData.m_fAlpha = fAlpha;
    Draw(cData);
}

// PC 0x005DB920
void CAurGUIImageInternal::Draw(const AurGUIDrawData& cData)
{
    if (RenderSystem::r_settings.m_nAntiAliasing)
        Dx9State::SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, FALSE);

    if (cData.m_bBuffered)
        DrawBuffered(cData);
    else
        DrawUnbuffered(cData);

    if (RenderSystem::r_settings.m_nAntiAliasing)
        Dx9State::SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, TRUE);
}

// PC 0x005DB9C0
void CAurGUIImageInternal::DrawUnbuffered(const AurGUIDrawData& cData)
{
    float fX = cData.m_nX / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH];
    float fY = cData.m_nY / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT];
    float fWidth = cData.m_nWidth / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH];
    float fHeight = cData.m_nHeight / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT];
    int anCorners[4];
    SetupDrawingTransforms(anCorners, fX, fY, fWidth, fHeight, cData.m_nMapping,
                           cData.m_fRotation, cData.m_bRotateCentered);
    RenderVertexVT aVertices[8];
    int nVertices;
    SetupDrawingVertices(aVertices, nVertices, anCorners, fX, fY, fWidth, fHeight,
                         cData.m_fTilesX, cData.m_fTilesY, cData.m_bSplitHalves, cData.m_bSmooth);

    int nColor;
    if (equal(cData.m_vColor, Vector(-1.0f, -1.0f, -1.0f)))
    {
        float fAlpha = GetViewportAlpha() * cData.m_fAlpha;
        nColor = ((int)(fAlpha * 255.0f) << 24) | 0xFFFFFF;
    }
    else
    {
        int nRed;
        int nGreen;
        int nBlue;
        int nAlpha;
        roundToInt(nRed, cData.m_vColor.m_fX * 255.0f);
        roundToInt(nGreen, cData.m_vColor.m_fY * 255.0f);
        roundToInt(nBlue, cData.m_vColor.m_fZ * 255.0f);
        roundToInt(nAlpha, GetViewportAlpha() * cData.m_fAlpha * 255.0f);
        nColor = (nAlpha << 24) | (nRed << 16) | (nGreen << 8) | nBlue;
    }

    D3DRender::DrawGuiElement(false, aVertices, nVertices, &m_cMaterial, NULL, nColor, NULL);
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::PopCurrentMatrix();
}

// PC 0x005DC7D0
void CAurGUIImageInternal::DrawBuffered(const AurGUIDrawData& cData)
{
    float fX = cData.m_nX / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH];
    float fY = cData.m_nY / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT];
    float fWidth = cData.m_nWidth / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH];
    float fHeight = cData.m_nHeight / (float)AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT];
    bool bColored = cData.m_vColor.m_fX != -1.0f || cData.m_vColor.m_fY != -1.0f ||
                    cData.m_vColor.m_fZ != -1.0f;

    if (m_nImageTID == -1)
        m_nImageTID = AurTextureGetTID(m_cMaterial.m_pTexture0);
    int nTID = m_nImageTID;

    int nFloats = (bColored ? 6 : 4) * (cData.m_bSplitHalves ? 8 : 4);
    if (nTID != cm_nGUITID || bColored != cm_bIsVTC || cData.m_fAlpha != cm_fAlpha ||
        cm_nGUIBufferSizeUsed + nFloats >= 2048)
    {
        FlushBuffer(cm_fAlpha);
        cm_nGUITID = nTID;
        cm_pMaterial = &m_cMaterial;
        cm_bIsVTC = bColored;
        cm_fAlpha = cData.m_fAlpha;
    }

    int anCorners[4];
    SetupDrawingTransforms(anCorners, fX, fY, fWidth, fHeight, cData.m_nMapping,
                           cData.m_fRotation, cData.m_bRotateCentered);
    RenderVertexVT aVertices[8];
    int nVertices;
    SetupDrawingVertices(aVertices, nVertices, anCorners, fX, fY, fWidth, fHeight,
                         cData.m_fTilesX, cData.m_fTilesY, cData.m_bSplitHalves, cData.m_bSmooth);

    float* pBuffer = &cm_fGUIBuffer[cm_nGUIBufferSizeUsed];
    if (!bColored)
    {
        for (int i = 0; i < nVertices; i++)
        {
            *(Vector*)pBuffer = *(Vector*)aVertices[i].position;
            memcpy(&pBuffer[3], &aVertices[i].u, 2 * sizeof(float));
            pBuffer += 5;
        }
    }
    else
    {
        float fAlpha = GetViewportAlpha() * cData.m_fAlpha;
        unsigned int nColor = ((int)(fAlpha * 255.0f) << 24) |
                              ((int)(cData.m_vColor.m_fX * 255.0f) << 16) |
                              ((int)(cData.m_vColor.m_fY * 255.0f) << 8) |
                              (int)(cData.m_vColor.m_fZ * 255.0f);
        for (int i = 0; i < nVertices; i++)
        {
            *(Vector*)pBuffer = *(Vector*)aVertices[i].position;
            *(int*)&pBuffer[3] = nColor;
            memcpy(&pBuffer[4], &aVertices[i].u, 2 * sizeof(float));
            pBuffer += 6;
        }
    }
    cm_nGUIBufferSizeUsed += nFloats;

    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::PopCurrentMatrix();
}

// PC 0x005DCAD0
void CAurGUIImageInternal::SetTexture(char* sTexture)
{
    ClearTextures();
    m_cMaterial.InitializeTextures(sTexture, NULL, NULL, NULL);
    m_nImageTID = -1;
    m_nNumY = -1;
    m_nNumX = -1;
    m_nImageWidth = -1;
    m_nImageHeight = -1;
}

// PC 0x005DBBD0
void CAurGUIImage::FlushBuffer(float fAlpha)
{
    if (cm_nGUIBufferSizeUsed > 0)
    {
        AurTextureMakeCurrent();
        if (cm_bIsVTC)
        {
            D3DRender::DrawGuiElement(true, cm_fGUIBuffer, cm_nGUIBufferSizeUsed / 6, cm_pMaterial, NULL, 0, NULL);
        }
        else
        {
            unsigned long nColor = ((int)(255.0f * (GetViewportAlpha() * fAlpha)) << 24) | 0xFFFFFF;
            D3DRender::DrawGuiElement(false, cm_fGUIBuffer, cm_nGUIBufferSizeUsed / 5, cm_pMaterial, NULL, nColor, NULL);
        }
    }
    cm_nGUIBufferSizeUsed = 0;
}

// PC 0x005DBC90
int CAurGUIImageInternal::GetImageHeight()
{
    if (m_nImageHeight != -1)
    {
        return m_nImageHeight;
    }
    if (m_cMaterial.m_pTexture0->IsFullyLoaded())
    {
        m_nImageHeight = m_cMaterial.m_pTexture0->GetHeight();
        return m_nImageHeight;
    }
    return m_cMaterial.m_pTexture0->GetHeight();
}

// PC 0x005DBCC0
int CAurGUIImageInternal::GetImageWidth()
{
    if (m_nImageWidth != -1)
    {
        return m_nImageWidth;
    }
    if (m_cMaterial.m_pTexture0->IsFullyLoaded())
    {
        m_nImageWidth = m_cMaterial.m_pTexture0->GetWidth();
        return m_nImageWidth;
    }
    return m_cMaterial.m_pTexture0->GetWidth();
}

// PC 0x005DBCF0
int CAurGUIImageInternal::GetNumX()
{
    if (m_nNumX != -1)
    {
        return m_nNumX;
    }
    if (m_cMaterial.m_pTexture0->IsFullyLoaded())
    {
        m_nNumX = m_cMaterial.m_pTexture0->GetNumX();
        return m_nNumX;
    }
    return m_cMaterial.m_pTexture0->GetNumX();
}

// PC 0x005DBD20
int CAurGUIImageInternal::GetNumY()
{
    if (m_nNumY != -1)
    {
        return m_nNumY;
    }
    if (m_cMaterial.m_pTexture0->IsFullyLoaded())
    {
        m_nNumY = m_cMaterial.m_pTexture0->GetNumY();
        return m_nNumY;
    }
    return m_cMaterial.m_pTexture0->GetNumY();
}

void CAurGUIImageInternal::ClearTextures()
{
    if (m_cMaterial.m_pTexture0)
        AurAddTextureToDelayFree(m_cMaterial.m_pTexture0);
    m_cMaterial.ClearTextures();
}

// PC 0x005DBD50
int CAurGUIImageInternal::GetImageTID()
{
    return m_nImageTID;
}

// PC 0x005DD770
CAurGUIImageInternal* NewCAurGUIImage(char* sTexture)
{
    if (sTexture == NULL)
        return new CAurGUIImageInternal();
    return new CAurGUIImageInternal(sTexture);
}

// PC 0x005DCB20
CAurGUIBitfield* NewCAurGUIBitfield()
{
    return new CAurGUIBitfieldInternal();
}

// PC 0x005DD800
CAurGUIStringInternal* NewCAurGUIString(char* sString, char* sFont, const Vector& vColor)
{
    return new CAurGUIStringInternal(sString, sFont, vColor);
}

void AurStringsClearBuffer()
{
}

void AurStringsRenderBuffer()
{
}

// PC 0x005DBD60
AurGUIDrawData::AurGUIDrawData()
{
    m_nX = 0;
    m_nY = 0;
    m_nWidth = 0;
    m_nHeight = 0;
    m_nMapping = 0;
    m_fRotation = 0.0f;
    m_bRotateCentered = false;
    for (int i = 0; i < 3; i++)
    {
        ((float*)&m_vColor)[i] = -1.0f;
    }
    m_fAlpha = 1.0f;
    m_fTilesX = 1.0f;
    m_fTilesY = 1.0f;
    m_bBuffered = false;
    m_bSplitHalves = false;
}

// PC 0x005DBDB0
void AurGUIDrawData::SetExtent(int nX, int nY, int nWidth, int nHeight)
{
    m_nX = (int)(nX * g_ScrXScale);
    m_nY = (int)(nY * g_ScrYScale);
    m_nWidth = (int)(nWidth * g_ScrXScale);
    m_nHeight = (int)(nHeight * g_ScrYScale);
}

// PC 0x005DBE50
void AurGUIDrawData::SetTiles(float fTilesX, float fTilesY)
{
    m_fTilesX = fTilesX;
    m_fTilesY = fTilesY;
}

// PC 0x005DBE70
void AurGUIDrawData::SetTransforms(unsigned char nMapping, float fRotation, bool bRotateCentered)
{
    m_nMapping = nMapping;
    m_fRotation = fRotation;
    m_bRotateCentered = bRotateCentered;
}

// PC 0x005DBE90
void AurGUIDrawData::SetColor(const Vector& vColor, float fAlpha)
{
    m_vColor = vColor;
    m_fAlpha = fAlpha;
}
