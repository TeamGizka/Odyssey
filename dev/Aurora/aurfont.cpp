#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <new>
#include <string.h>
#include <d3d9.h>
#include "exobase.h"
#include "aurlist.h"
#include "aurora.h"
#include "aurrenderdx.h"
#include "aurstring.h"
#include "fcstring.h"
#include "Lti/Dx9_State.h"
#include "Lti/RenderSystem.h"

static unsigned int g_nFontNum = -1;
static bool g_bUseTexturedFont = true;
bool g_bPrintfUseRightSide = true;
CStringColor g_cDefCol(1.0f, 1.0f, 1.0f, 1.0f);
CStringColor g_cDefCol2(1.0f, 1.0f, 1.0f, 1.0f);
static StringGob* g_pStringObj;
int initialized = 0;
int g_bEnableAurPostString;
List<char*> TraceStrings;
List<PostedString*> posts;

extern int g_ltiShowHud;
int countreset();

// PC 0x005E4480
void AurInitFont()
{
    g_bUseTexturedFont = true;
    g_pStringObj = new StringGob(1);
    g_nFontNum = g_pStringObj->SetFont("fnt_console");
    initialized = 1;
}

// PC 0x005E4510
void AurFreeFont()
{
    if (initialized != 0)
    {
        initialized = 0;
        if (g_pStringObj != NULL)
        {
            delete g_pStringObj;
        }
        g_pStringObj = NULL;
    }
}

// PC 0x005E4540
void SetConsoleFontColor(char* szColors)
{
    g_cDefCol = CStringColor(1.0f, 1.0f, 1.0f, 1.0f);
    g_cDefCol2 = CStringColor(1.0f, 1.0f, 1.0f, 1.0f);
    if (sscanf(szColors, "%f %f %f %f %f %f %f %f",
               &g_cDefCol.m_fRed, &g_cDefCol.m_fGreen, &g_cDefCol.m_fBlue, &g_cDefCol.m_fAlpha,
               &g_cDefCol2.m_fRed, &g_cDefCol2.m_fGreen, &g_cDefCol2.m_fBlue, &g_cDefCol2.m_fAlpha) < 5)
    {
        g_cDefCol2 = g_cDefCol;
    }
}

// PC 0x005E4640
void PrintStringScreenPos_UseCacheFont(char* szString, int nX, int nY)
{
    if (szString != NULL && *szString != 0)
    {
        CAurFont::s_LoadedFontList[g_nFontNum]->TextOutA(szString, strlen(szString), nX, nY);
    }
}

// PC 0x005E4680
void AurPrintString(char* szString, int nColumn, int nRow)
{
    int aViewport[4];
    int nRows;
    int nColumns;

    if (g_bEnableAurPostString == 0)
    {
        if (!RenderSystem::r_settings.m_bFrameBufferEffects)
        {
            return;
        }
        if ((szString[0] != 'F' || szString[1] != 'P' || szString[2] != 'S') &&
            (szString[0] != 'M' || szString[1] != 'o' || szString[2] != 'u'))
        {
            return;
        }
    }

    D3DRender::GetViewPort(aViewport);
    if (aViewport[2] >= 300 && aViewport[3] >= 100)
    {
        nRows = aViewport[3] / 14;
        nColumns = aViewport[2] / 10;
        if (nRow >= nRows)
        {
            nRow = nRows - 1;
        }
        if (nRow < 0)
        {
            nRow += nRows;
            if (nRow < 0)
            {
                nRow = 0;
            }
        }
        if (nColumn < 0)
        {
            nColumn = nColumn + nColumns - strlen(szString) + 1;
        }
        if ((int)(nColumn + strlen(szString)) > nColumns)
        {
            nColumn = nColumns - strlen(szString);
        }
        if (nColumn < 0)
        {
            nColumn = 0;
        }
        Dx9State::SetRenderState(D3DRS_LIGHTING, FALSE);
        if (initialized == 0)
        {
            AurInitFont();
        }
        PrintStringScreenPos_UseCacheFont(szString, nColumn * (g_nScreenWidth / nColumns),
                                          nRow * (g_nScreenHeight / nRows));
        Dx9State::SetRenderState(D3DRS_LIGHTING, TRUE);
    }
}

// PC 0x005E4860
void PostedString::Post()
{
    float fElapsedRatio;
    float fRed;
    float fGreen;
    float fBlue;
    float fAlpha;
    CStringColor cOldColor;

    if (m_fDuration > 0.0f)
    {
        fElapsedRatio = (m_fDuration - m_fTimeRemaining) / m_fDuration;
    }
    else
    {
        fElapsedRatio = 0.0f;
    }
    fAlpha =
        fElapsedRatio * m_fEndAlpha + (1.0f - fElapsedRatio) * m_fStartAlpha;
    fBlue = fElapsedRatio * m_fEndBlue + (1.0f - fElapsedRatio) * m_fStartBlue;
    fGreen =
        (1.0f - fElapsedRatio) * m_fStartGreen + fElapsedRatio * m_fEndGreen;
    fRed = fElapsedRatio * m_fEndRed + (1.0f - fElapsedRatio) * m_fStartRed;
    D3DRender::SetColor4f(fRed, fGreen, fBlue, fAlpha);
    cOldColor = g_cSavedCol;
    g_cSavedCol.m_fRed =
        fElapsedRatio * m_fEndRed + (1.0f - fElapsedRatio) * m_fStartRed;
    g_cSavedCol.m_fGreen =
        (1.0f - fElapsedRatio) * m_fStartGreen + fElapsedRatio * m_fEndGreen;
    g_cSavedCol.m_fBlue =
        fElapsedRatio * m_fEndBlue + (1.0f - fElapsedRatio) * m_fStartBlue;
    g_cSavedCol.m_fAlpha =
        fElapsedRatio * m_fEndAlpha + (1.0f - fElapsedRatio) * m_fStartAlpha;
    AurPrintString(m_szString, m_nColumn, m_nRow);
    g_cSavedCol = cOldColor;
    m_fTimeRemaining -= DeltaT;
    if (m_fDuration > 0.0f)
    {
        if (m_fTimeRemaining < 0.0f)
        {
            posts.Remove(this);
            delete this;
        }
    }
}

// PC 0x005E4A40
void AurStringsFree()
{
    int i;
    PostedString* pPostedString;
    char* szTrace;

    i = posts.m_nCount;
    while (i != 0)
    {
        pPostedString = posts.m_pList[--i];
        if (pPostedString != NULL)
        {
            posts.Remove(pPostedString);
            delete pPostedString;
        }
    }
    posts.allocate(0);
    posts.m_nCount = 0;

    i = TraceStrings.m_nCount;
    while (i != 0)
    {
        szTrace = TraceStrings.m_pList[--i];
        if (szTrace != NULL)
        {
            TraceStrings.Remove(szTrace);
            delete szTrace;
        }
    }
    TraceStrings.allocate(0);
    TraceStrings.m_nCount = 0;
}

// PC 0x005E4BD0
void AurRenderStrings()
{
    int i;

    if (g_ltiShowHud != 0)
    {
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
        D3DRender::PushCurrentMatrix();
        D3DRender::LoadMatrixIdentity();
        D3DRender::SetOrthoTransform(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
        D3DRender::LoadMatrixIdentity();
        CFCStringBase::SetRenderStates(D3DRender::cm_lpd3dDevice, TRUE);
        i = posts.m_nCount;
        while (i != 0)
        {
            posts.m_pList[--i]->Post();
        }
        CFCStringBase::RestoreRenderStates(D3DRender::cm_lpd3dDevice);
        countreset();
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
        D3DRender::PopCurrentMatrix();
    }
}

// PC 0x005E4CA0
PostedString::PostedString(char* szString, int nColumn, int nRow,
                           float fDuration)
{
    int i;
    PostedString* pPostedString;
    safestrcpy(m_szString, szString, sizeof(m_szString));
    m_fDuration = fDuration;
    m_fTimeRemaining = fDuration;
    m_nColumn = nColumn;
    m_nRow = nRow;
    i = posts.m_nCount;
    m_nLength = strlen(szString);
    while (i != 0)
    {
        pPostedString = posts.m_pList[--i];
        if ((pPostedString->m_nColumn <= m_nColumn &&
             posts.m_pList[i]->m_nColumn + posts.m_pList[i]->m_nLength >= m_nColumn) ||
            (m_nColumn <= pPostedString->m_nColumn &&
             m_nColumn + m_nLength >= pPostedString->m_nColumn))
        {
            if (pPostedString->m_nRow == m_nRow)
            {
                if (pPostedString != NULL)
                {
                    posts.Remove(pPostedString);
                    delete pPostedString;
                }
            }
        }
    }
    posts.Add(this);
    m_fStartRed = g_cDefCol.m_fRed;
    m_fStartGreen = g_cDefCol.m_fGreen;
    m_fStartBlue = g_cDefCol.m_fBlue;
    m_fStartAlpha = g_cDefCol.m_fAlpha;
    m_fEndRed = g_cDefCol2.m_fRed;
    m_fEndGreen = g_cDefCol2.m_fGreen;
    m_fEndBlue = g_cDefCol2.m_fBlue;
    m_fEndAlpha = g_cDefCol2.m_fAlpha;
}
//

// PC 0x005E4E30
void AurPostString(char* szString, int nColumn, int nRow, float fDuration)
{
    new PostedString(szString, nColumn, nRow, fDuration);
}
