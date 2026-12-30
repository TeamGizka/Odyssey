#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "aurora.h"
#include "aurstring.h"
#include "aurgui.h"
#include "aurrenderdx.h"
#include "xfontmanager.h"
#include "fontcache.h"
#include "exosynch.h"

#define AURFONT_GLYPH_WIDTH 16
#define AURFONT_GLYPH_HALF_WIDTH 8.0f
#define AURFONT_INV_GLYPH_WIDTH 0.0625f
#define AURFONT_MAX_TEXT 1024
#define AURFONT_NO_WIDTH_LIMIT 1000000.0f
#define AURFONT_WIDTH_TOLERANCE (0.001f * 0.01f)
#define AURFONT_DEFAULT_COLOR 255

float LTI_GetFontScale();

extern void* g_csForceLoad;

List<CAurFont*> CAurFont::s_LoadedFontList;
CStringColor g_cSavedCol;
CCacheFontManager CAurFont::m_cCacheFontManager;

// PC 0x005D9E50
void AurFinishPostStringAsynchReads()
{
    CAurFont::ForceAsynchReadsToFinish();
}

// PC 0x005D99C0
void CAurFont::ForceAsynchReadsToFinish()
{
    CreateCriticalSection(&g_csForceLoad);
    LockCriticalSection(&g_csForceLoad);

    for (int i = 0; i < m_cCacheFontManager.m_nNumFonts; i++)
    {
        m_cCacheFontManager.CreateInstance(i);
        if (m_cCacheFontManager.GetFontCache(i))
        {
            m_cCacheFontManager.GetMetaFont(i);
            m_cCacheFontManager.GetFontCache(i);
            while (CFontCache::m_iOutstandingResourceRequests > 0)
            {
                CResourceLoader::ProcessRequests();
                SleepEx(1, TRUE);
            }
        }
    }

    UnlockCriticalSection(&g_csForceLoad);
}

// PC 0x005DA020
void AurDeleteAllFonts()
{
    for (int i = CAurFont::s_LoadedFontList.GetSize() - 1; i >= 0; i--)
    {
        if (CAurFont::s_LoadedFontList[i])
        {
            delete CAurFont::s_LoadedFontList[i];
        }
    }
    CAurGUIStringInternal::CleanFontManager();
    CAurFont::m_cCacheFontManager.Clean();
    CAurFont::s_LoadedFontList.SetSize(0);
}

void CAurFont::CleanFontManager()
{
    m_cCacheFontManager.Clean();
}

// PC 0x005D9EF0
CAurFont::CAurFont(char* sFontName)
{
    if (sFontName == NULL)
    {
        m_nFontID = -1;
        memset(m_sFontName, 0, sizeof(m_sFontName));
    }
    else
    {
        m_nFontID = m_cCacheFontManager.LoadFont(sFontName);
        strncpy(m_sFontName, sFontName, sizeof(m_sFontName));
        m_sFontName[sizeof(m_sFontName) - 1] = 0;
    }
    m_nPasswordFontIndex = 0;
    m_nRefCount = 0;
    m_pStringInfo = NULL;
    m_nLoadedFontIndex = s_LoadedFontList.GetSize();
    s_LoadedFontList.Add(this);
}

// PC 0x005D9F90
CAurFont::CAurFont(int nFont, char cPassword)
{
    if (nFont == -1)
    {
        m_nFontID = -1;
        memset(m_sFontName, 0, sizeof(m_sFontName));
    }
    else
    {
        m_nFontID = nFont;
        safestrcpy(m_sFontName, m_cCacheFontManager.GetFontName(nFont), sizeof(m_sFontName));
    }
    m_pStringInfo = NULL;
    m_nRefCount = 0;
    m_nLoadedFontIndex = s_LoadedFontList.GetSize();
    s_LoadedFontList.Add(this);
}

// PC 0x005D9E60
CAurFont::~CAurFont()
{
    if (m_nLoadedFontIndex >= 0)
    {
        for (int i = m_nLoadedFontIndex + 1; i < s_LoadedFontList.GetSize(); i++)
        {
            s_LoadedFontList[i]->m_nLoadedFontIndex--;
        }
        s_LoadedFontList.DelIndex(m_nLoadedFontIndex);
    }
    if (m_pStringInfo)
    {
        delete m_pStringInfo;
    }
    m_pStringInfo = NULL;
}

// PC 0x005D9A60
bool CAurFont::CreateCFCString(bool bForce)
{
    if (m_pStringInfo == NULL)
    {
        m_pStringInfo = new CFCStringInfo();
        m_pStringInfo->m_nColor = AURFONT_DEFAULT_COLOR;
        m_pStringInfo->m_fBaselineHeight = 0;
        m_pStringInfo->m_fHeight = m_cCacheFontManager.GetMetaFont(m_nFontID)
                                       ? m_cCacheFontManager.GetMetaFont(m_nFontID)->GetHeight()
                                       : 0.0f;
        m_pStringInfo->m_fScaleX = 1.0f;
        m_pStringInfo->m_fScaleY = 1.0f;
    }
    return true;
}

// PC 0x005D9AF0
int CAurFont::TextOutA(char* sText, int nLength, int nX, int nY)
{
    wchar_t sWideText[AURFONT_MAX_TEXT];
    if (nLength < 0)
    {
        nLength = 0;
    }
    else if (nLength > sizeof(sWideText) / sizeof(sWideText[0]) - 1)
    {
        nLength = sizeof(sWideText) / sizeof(sWideText[0]) - 1;
    }
    mbstowcs(sWideText, sText, nLength);
    sWideText[nLength] = 0;
    if (!CreateCFCString(true))
    {
        return 0;
    }
    int nRed;
    int nGreen;
    int nBlue;
    int nAlpha;
    roundToInt(nRed, g_cSavedCol.m_fRed * 255.0f);
    roundToInt(nGreen, g_cSavedCol.m_fGreen * 255.0f);
    roundToInt(nBlue, g_cSavedCol.m_fBlue * 255.0f);
    roundToInt(nAlpha, g_cSavedCol.m_fAlpha * 255.0f);
    unsigned long nColor = (((((nAlpha << 8) | nRed) << 8) | nGreen) << 8) | nBlue;

    CreateCriticalSection(&g_csForceLoad);
    LockCriticalSection(&g_csForceLoad);
    CResourceLoader::ProcessRequests();
    m_cCacheFontManager.GetFontCache(m_nFontID);
    while (CFontCache::m_iOutstandingResourceRequests > 0)
    {
        SleepEx(1, TRUE);
        m_cCacheFontManager.GetFontCache(m_nFontID);
    }
    UnlockCriticalSection(&g_csForceLoad);

    IDirect3DDevice9* pDevice = D3DRender::cm_lpd3dDevice;
    DisplayPackedFontTextIfReady(pDevice, m_cCacheFontManager.GetFontCache(m_nFontID),
                                 m_cCacheFontManager.GetMetaFont(m_nFontID), sWideText, nColor,
                                 (float)nX, (float)nY, LTI_GetFontScale(), LTI_GetFontScale());
    return nLength;
}

// PC 0x005D9CF0
void CAurFont::CalculateVisibleStringLengthAndWidth(CStringItem* pItem, float fMaxWidth, bool bWrap)
{
    if (pItem->m_fBaseline < m_pStringInfo->m_fBaselineHeight)
    {
        pItem->m_fBaseline = m_pStringInfo->m_fBaselineHeight;
    }
    if (pItem->m_fHeight - pItem->m_fBaseline < m_pStringInfo->m_fHeight - m_pStringInfo->m_fBaselineHeight)
    {
        pItem->m_fHeight = m_pStringInfo->m_fHeight + pItem->m_fBaseline - m_pStringInfo->m_fBaselineHeight;
    }
    int nLength = strlen(pItem->m_sString);
    float fLimit = fMaxWidth == 0.0f ? AURFONT_NO_WIDTH_LIMIT : fMaxWidth + AURFONT_WIDTH_TOLERANCE;
    float fWidth = (float)(nLength * AURFONT_GLYPH_WIDTH);
    if (fWidth <= fLimit)
    {
        pItem->m_fWidth = fWidth;
        pItem->m_nVisibleLength = nLength;
    }
    else
    {
        roundToInt(pItem->m_nVisibleLength, fLimit * AURFONT_INV_GLYPH_WIDTH);
        pItem->m_fWidth = (float)(pItem->GetVisibleLength() * AURFONT_GLYPH_WIDTH);
    }
}

// PC 0x005D9DD0
void CAurFont::UpdateCaret(CCaret* pCaret, char* sText, float fPosition, bool bWrap)
{
    int nLength = strlen(sText);
    float fCaret = 0.0f;
    for (int i = 0; i < nLength; i++)
    {
        if (fCaret + AURFONT_GLYPH_HALF_WIDTH > fPosition || i == pCaret->m_nColumnPos ||
            (!bWrap && sText[i] == '\n'))
        {
            pCaret->m_fPosition = fCaret;
            pCaret->m_nColumnPos = i;
            return;
        }
        fCaret += (float)AURFONT_GLYPH_WIDTH;
    }
    pCaret->m_fPosition = fCaret;
    pCaret->m_nColumnPos = nLength;
}
