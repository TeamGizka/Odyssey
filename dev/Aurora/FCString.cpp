#include <windows.h>
#include <math.h>
#include <d3d9.h>
#include <d3dx9.h>
#include "aurora.h"
#include "aurrenderdx.h"
#include "aurtexman.h"
#include "fontcache.h"
#include "fcstring.h"
#include "Lti/RenderSystem.h"
#include "Lti\Dx9_State.h"

#define FCSTRING_FVF (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1)
#define FCSTRING_MAX_QUADS 256
#define FCSTRING_MAX_VERTICES (FCSTRING_MAX_QUADS * 4)

#define FCSTRING_SCALE_EPSILON 0.001f
#define FCSTRING_LOAD_TRIES 20
#define FCSTRING_LOAD_SLEEP 10
#define FCSTRING_MAX_LINES 63

struct FCStringVertex
{
    D3DXVECTOR4 m_vPosition;
    D3DCOLOR m_nColor;
    float m_fU;
    float m_fV;
};

float LTI_GetFontScale();
extern float g_ScrXScale;
extern float g_ScrYScale;
enum
{
    FCSTRING_SAVED_ALPHABLENDENABLE = 0,
    FCSTRING_SAVED_SRCBLEND = 1,
    FCSTRING_SAVED_DESTBLEND = 2,
    FCSTRING_SAVED_ALPHATESTENABLE = 3,
    FCSTRING_SAVED_ALPHAREF = 4,
    FCSTRING_SAVED_ALPHAFUNC = 5,
    FCSTRING_SAVED_FILLMODE = 6,
    FCSTRING_SAVED_CULLMODE = 7,
    FCSTRING_SAVED_ZENABLE = 8,
    FCSTRING_SAVED_STENCILENABLE = 9,
    FCSTRING_SAVED_LIGHTING = 11
};
unsigned long g_pFontPalette[256];
IDirect3DPixelShader9* g_lpFontPixelShader = NULL;
IDirect3DVertexShader9* g_lpFontVertexShader = NULL;
IDirect3DVertexDeclaration9* g_lpFontVertexDecl = NULL;
IDirect3DVertexBuffer9* g_lpFontVB = NULL;
CFCStringList* CFCStringBase::ms_plstString = NULL;
DWORD CFCStringBase::ms_adwSavedState[FCSTRING_SAVED_STATES];
CAurTexture* CFCStringBase::m_pPreviousTexture = NULL;

// PC 0x00640470
void FCString_Clean()
{
    if (g_lpFontPixelShader != NULL)
    {
        g_lpFontPixelShader->Release();
        g_lpFontPixelShader = NULL;
    }
    if (g_lpFontVertexShader != NULL)
    {
        g_lpFontVertexShader->Release();
        g_lpFontVertexShader = NULL;
    }
    if (g_lpFontVertexDecl != NULL)
    {
        g_lpFontVertexDecl->Release();
        g_lpFontVertexDecl = NULL;
    }
    if (g_lpFontVB != NULL)
    {
        g_lpFontVB->Release();
        g_lpFontVB = NULL;
    }
}

// Dead code: not in the PC executable
HRESULT CreateShaders(IDirect3DDevice9* pDevice)
{
    return S_OK;
}

// Dead code: not in the PC executable
CFCStringBase::CFCStringBase(CFontCache* pFontCache, unsigned long nWidth, unsigned long nHeight, BOOL bCopyText)
{
    m_pFontCache = pFontCache;
    m_pFontCache->AddRef();
    m_bLoaded = FALSE;
    m_sText = NULL;
    m_nColor = 0;
    m_pMetaFont = NULL;
    m_nWidth = nWidth;
    m_nHeight = nHeight;
    m_cRect.left = 0;
    m_cRect.top = 0;
    m_cRect.right = nWidth;
    m_cRect.bottom = nHeight;
    m_cClipRect = m_cRect;
    m_bCopyText = bCopyText;
    m_fScale = LTI_GetFontScale();
    D3DXMatrixIdentity(&m_mWorld);
    D3DXMatrixScaling(&m_mFlip, 1.0f, -1.0f, 1.0f);
    D3DXMatrixIdentity(&m_mTranslation);
    m_nNumVertices = 0;
    m_pVertexBuffer = 0;
    m_bVisible = TRUE;
    m_nPage = 0;
    m_bUpdate = 1;
}

// Dead code: not in the PC executable
CFCStringBase::~CFCStringBase()
{
    Set(m_pMetaFont, NULL, 0, NULL, NULL);
    m_pFontCache->Release();
}

// Dead code: not in the PC executable
CFCStringBase* CFCStringBase::CreateInstance(CFontCache* pFontCache, unsigned long nWidth, unsigned long nHeight, BOOL bCopyText)
{
    if (ms_plstString == NULL)
    {
        ms_plstString = new CFCStringList;
    }
    CFCStringBase* pString = new CFCStringBase(pFontCache, nWidth, nHeight, bCopyText);
    ms_plstString->push_back(pString);
    return pString;
}

// Dead code: not in the PC executable
void CFCStringBase::DestroyInstance(CFCStringBase* pString)
{
    ms_plstString->remove(pString);
    delete pString;
}

// Dead code: not in the PC executable
void CFCStringBase::ClearList()
{
    if (ms_plstString)
    {
        while (ms_plstString->size() != 0)
        {
            DestroyInstance(ms_plstString->front());
        }
        delete ms_plstString;
        ms_plstString = NULL;
    }
}

// Dead code: not in the PC executable
void CFCStringBase::RenderAll(IDirect3DDevice9* pDevice)
{
    if (ms_plstString)
    {
        IDirect3DTexture9* pLastTexture = NULL;
        for (CFCStringList::iterator it = ms_plstString->begin(); it != ms_plstString->end(); it++)
        {
            IDirect3DTexture9* pTexture = (*it)->m_pFontCache->m_pTexture;
            if (pTexture != pLastTexture)
            {
                pDevice->SetTexture(0, pTexture);
                pLastTexture = pTexture;
            }
            (*it)->Render(pDevice);
        }
    }
}

// PC 0x006404D0
void CFCStringBase::SetRenderStates(IDirect3DDevice9* pDevice, BOOL bSaveStates)
{
    if (bSaveStates == TRUE)
    {
        pDevice->GetRenderState(D3DRS_ALPHABLENDENABLE, &ms_adwSavedState[FCSTRING_SAVED_ALPHABLENDENABLE]);
        pDevice->GetRenderState(D3DRS_SRCBLEND, &ms_adwSavedState[FCSTRING_SAVED_SRCBLEND]);
        pDevice->GetRenderState(D3DRS_DESTBLEND, &ms_adwSavedState[FCSTRING_SAVED_DESTBLEND]);
        pDevice->GetRenderState(D3DRS_ALPHATESTENABLE, &ms_adwSavedState[FCSTRING_SAVED_ALPHATESTENABLE]);
        pDevice->GetRenderState(D3DRS_ALPHAREF, &ms_adwSavedState[FCSTRING_SAVED_ALPHAREF]);
        pDevice->GetRenderState(D3DRS_ALPHAFUNC, &ms_adwSavedState[FCSTRING_SAVED_ALPHAFUNC]);
        pDevice->GetRenderState(D3DRS_FILLMODE, &ms_adwSavedState[FCSTRING_SAVED_FILLMODE]);
        ms_adwSavedState[FCSTRING_SAVED_CULLMODE] = Dx9State::RenderStates[D3DRS_CULLMODE];
        pDevice->GetRenderState(D3DRS_ZENABLE, &ms_adwSavedState[FCSTRING_SAVED_ZENABLE]);
        pDevice->GetRenderState(D3DRS_STENCILENABLE, &ms_adwSavedState[FCSTRING_SAVED_STENCILENABLE]);
        pDevice->GetRenderState(D3DRS_LIGHTING, &ms_adwSavedState[FCSTRING_SAVED_LIGHTING]);
    }
    pDevice->SetPixelShader(NULL);
    pDevice->SetFVF(FCSTRING_FVF);
    pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
    pDevice->SetRenderState(D3DRS_ALPHAREF, 8);
    pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
    pDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    pDevice->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
    pDevice->SetRenderState(D3DRS_STENCILENABLE, FALSE);
    pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
}

// PC 0x00640670
void CFCStringBase::RestoreRenderStates(IDirect3DDevice9* pDevice)
{
    pDevice->SetPixelShader(NULL);
    pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, ms_adwSavedState[FCSTRING_SAVED_ALPHABLENDENABLE]);
    pDevice->SetRenderState(D3DRS_SRCBLEND, ms_adwSavedState[FCSTRING_SAVED_SRCBLEND]);
    pDevice->SetRenderState(D3DRS_DESTBLEND, ms_adwSavedState[FCSTRING_SAVED_DESTBLEND]);
    pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, ms_adwSavedState[FCSTRING_SAVED_ALPHATESTENABLE]);
    pDevice->SetRenderState(D3DRS_ALPHAREF, ms_adwSavedState[FCSTRING_SAVED_ALPHAREF]);
    pDevice->SetRenderState(D3DRS_ALPHAFUNC, ms_adwSavedState[FCSTRING_SAVED_ALPHAFUNC]);
    pDevice->SetRenderState(D3DRS_FILLMODE, ms_adwSavedState[FCSTRING_SAVED_FILLMODE]);
    Dx9State::SetRenderState(D3DRS_CULLMODE, ms_adwSavedState[FCSTRING_SAVED_CULLMODE]);
    pDevice->SetRenderState(D3DRS_ZENABLE, ms_adwSavedState[FCSTRING_SAVED_ZENABLE]);
    pDevice->SetRenderState(D3DRS_STENCILENABLE, ms_adwSavedState[FCSTRING_SAVED_STENCILENABLE]);
    pDevice->SetRenderState(D3DRS_LIGHTING, ms_adwSavedState[FCSTRING_SAVED_LIGHTING]);
}

// Dead code: not in the PC executable
void CFCStringBase::Move(RECT* pRect, RECT* pClipRect)
{
    if (pRect)
    {
        m_cRect = *pRect;
    }
    if (pClipRect)
    {
        m_cClipRect = *pClipRect;
    }
    D3DXMatrixTranslation(&m_mTranslation, -m_cRect.left, m_cRect.top, 0.0f);
}

// Dead code: not in the PC executable
void CFCStringBase::UpdateString(const wchar_t* sNewText)
{
    if (m_sText)
    {
        for (wchar_t* pChar = m_sText; *pChar != 0; pChar++)
        {
            CharPair cPair;
            cPair.m_nFontID = m_pMetaFont->GetFontID(*pChar);
            cPair.m_wChar = *pChar;
            CharInfo* pInfo = m_pFontCache->GetChar(cPair);
            if (pInfo && --pInfo->m_nReferences == 0)
            {
                if (sNewText == NULL || wcschr(sNewText, cPair.m_wChar) == NULL)
                {
                    m_pFontCache->MoveCharToBack(cPair);
                }
            }
        }
    }
}

// Dead code: not in the PC executable
void CFCStringBase::Set(const CMetaFont* pMetaFont, wchar_t* sText, unsigned long nColor, RECT* pRect, RECT* pClipRect)
{
    if (pMetaFont == NULL)
    {
        return;
    }
    m_nNumVertices = 0;
    if (m_bCopyText == TRUE)
    {
        UpdateString(sText);
    }
    if (pRect)
    {
        m_cRect = *pRect;
    }
    else
    {
        m_cRect.left = m_cRect.top = 0;
        m_cRect.right = m_cRect.bottom = 0;
    }
    if (pClipRect)
    {
        m_cClipRect = *pClipRect;
    }
    else
    {
        m_cClipRect.left = m_cClipRect.top = 0;
        m_cClipRect.right = m_cClipRect.bottom = 0;
    }
    m_nColor = nColor;
    m_pMetaFont = pMetaFont;
    if (sText && *sText != 0)
    {
        m_bLoaded = TRUE;
        for (wchar_t* pChar = sText; *pChar != 0; pChar++)
        {
            CharPair cPair;
            cPair.m_nFontID = pMetaFont->GetFontID(*pChar);
            cPair.m_wChar = *pChar;
            CharInfo* pInfo = m_pFontCache->GetChar(cPair);
            if (pInfo)
            {
                pInfo->m_nReferences++;
                if (pInfo->m_nCacheState != 0)
                {
                    m_bLoaded = FALSE;
                }
            }
            else
            {
                pInfo = m_pFontCache->PutInCache(cPair);
                if (pInfo)
                {
                    pInfo->m_nReferences++;
                }
                m_bLoaded = FALSE;
            }
        }
        if (m_bCopyText == TRUE)
        {
            m_sText = (wchar_t*)realloc(m_sText, (wcslen(sText) + 1) * sizeof(wchar_t));
            wcscpy(m_sText, sText);
        }
        else
        {
            m_sText = sText;
        }
    }
    else if (m_bCopyText == TRUE)
    {
        free(m_sText);
        m_sText = NULL;
    }
    else
    {
        m_sText = sText;
    }
}

// Dead code: not in the PC executable
void CFCStringBase::SetScale(float fScale)
{
    if (fabs(fScale - m_fScale) > FCSTRING_SCALE_EPSILON)
    {
        m_nNumVertices = 0;
        m_fScale = fScale * LTI_GetFontScale();
    }
}

// Dead code: not in the PC executable
void CFCStringBase::Show()
{
    m_bVisible = TRUE;
}

// Dead code: not in the PC executable
void CFCStringBase::Hide()
{
    m_bVisible = FALSE;
}

// Dead code: not in the PC executable
void CFCStringBase::RenderThis(IDirect3DDevice9* pDevice)
{
    pDevice->SetTexture(0, m_pFontCache->m_pTexture);
    Render(pDevice);
}

// Dead code: not in the PC executable
bool CFCStringBase::ForceStringLoad()
{
    if (m_sText == NULL)
    {
        return false;
    }
    for (wchar_t* pChar = m_sText; *pChar != 0; pChar++)
    {
        CharPair cPair;
        cPair.m_nFontID = m_pMetaFont->GetFontID(*pChar);
        cPair.m_wChar = *pChar;
        int nTries = FCSTRING_LOAD_TRIES;
        BOOL bLoaded = m_pFontCache->IsCharInCache(cPair);
        while (!bLoaded && nTries > 0)
        {
            if (m_pFontCache->GetChar(cPair) == NULL)
            {
                m_pFontCache->PutInCache(cPair);
            }
            if (SleepEx(FCSTRING_LOAD_SLEEP, TRUE) != WAIT_IO_COMPLETION)
            {
                nTries--;
            }
            bLoaded = m_pFontCache->IsCharInCache(cPair);
        }
        if (nTries <= 0)
        {
            return false;
        }
    }
    return true;
}

// Dead code: not in the PC executable
int CFCStringBase::HowWideForLines(int nLines)
{
    if (m_sText == NULL)
    {
        return 0;
    }
    wchar_t szBreaks[] = L" .,-\t\n";
    wchar_t szChar[2] = { L' ', 0 };
    int nWords = 0;
    float fTotal = 0.0f;
    float fWord = 0.0f;
    for (wchar_t* pChar = m_sText; *pChar != 0; pChar++)
    {
        if (wcsstr(szBreaks, szChar))
        {
            nWords++;
            fTotal += fWord;
            fWord = 0.0f;
        }
        else
        {
            CharPair cPair;
            cPair.m_nFontID = m_pMetaFont->GetFontID(*pChar);
            cPair.m_wChar = *pChar;
            CharInfo* pInfo = m_pFontCache->GetChar(cPair);
            if (pInfo)
            {
                fWord += (pInfo->m_nABCWidthA + pInfo->m_nABCWidthB + pInfo->m_nABCWidthC) * m_fScale;
            }
        }
    }
    return (int)(nLines * (fTotal / nWords));
}

// Dead code: not in the PC executable
int CFCStringBase::HowManyLinesForWidth(int nWidth)
{
    if (m_sText == NULL)
    {
        return 0;
    }
    if (nWidth < 0)
    {
        nWidth = m_nWidth;
    }
    wchar_t szBreaks[] = L" .,-\t\n";
    wchar_t szChar[2] = { L' ', 0 };
    m_pMetaFont->GetHeight();
    int nLines = 0;
    float fLine = 0.0f;
    float fWord = 0.0f;
    for (wchar_t* pChar = m_sText; *pChar != 0; pChar++)
    {
        CharPair cPair;
        cPair.m_nFontID = m_pMetaFont->GetFontID(*pChar);
        cPair.m_wChar = *pChar;
        CharInfo* pInfo = m_pFontCache->GetChar(cPair);
        if (pInfo == NULL || pInfo->m_nCacheState == FONTCACHE_CHAR_NOT_LOADED)
        {
            return 0;
        }
        float fWidth = (pInfo->m_nABCWidthA + pInfo->m_nABCWidthB + pInfo->m_nABCWidthC) * m_fScale;
        szChar[0] = cPair.m_wChar;
        if (wcsstr(szBreaks, szChar))
        {
            fWord = 0.0f;
        }
        if (fLine + fWidth >= nWidth - 0.5f)
        {
            fLine = fWord;
            if (nLines++ >= FCSTRING_MAX_LINES)
            {
                return nLines;
            }
        }
        fLine += fWidth;
        fWord += fWidth;
    }
    return nLines + 1;
}

// Dead code: not in the PC executable
void CFCStringBase::Render(IDirect3DDevice9* pDevice)
{
    OutputDebugStringA("LTI: CFCStringBase::Render() is used, needs to be implemented!\n");
}
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00640770
void DisplayPackedFontTextIfReady(IDirect3DDevice9* pDevice, CFontCache* pFontCache, const CMetaFont* pMetaFont,
                                  wchar_t* sText, unsigned long nColor, float fX, float fY, float fScaleX,
                                  float fScaleY)
{
    if (pFontCache != NULL)
    {
        if (sText == NULL || *sText == 0)
        {
            return;
        }
        wchar_t* pChar = sText;
        //
        int nCount = 0;
        BOOL bNotReady = FALSE;
        CharPair cPair;
        while (pChar != NULL && *pChar != 0)
        {
            cPair.m_nFontID = pMetaFont->GetFontID(*pChar);
            cPair.m_wChar = *pChar;
            CharInfo* pInfo = pFontCache->GetChar(cPair);
            if (pInfo == NULL)
            {
                pFontCache->PutInCache(cPair);
                bNotReady = TRUE;
            }
            else if (pInfo->m_nCacheState != 0)
            {
                bNotReady = TRUE;
            }
            else if (*pChar != L'\n')
            {
                nCount++;
            }
            pChar++;
        }
        if (bNotReady || nCount == 0 || pDevice == NULL || !bInD3dScene)
        {
            return;
        }
        int nVertices = 0;
        FCStringVertex* pVertices;
        HRESULT hResult;
        D3DRender::SetQuadIndexBuffer(FCSTRING_MAX_QUADS);
        if (g_lpFontVB == NULL)
        {
            if (RenderSystem::LogError(hResult = pDevice->CreateVertexBuffer(FCSTRING_MAX_VERTICES * sizeof(FCStringVertex), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, FCSTRING_FVF, D3DPOOL_DEFAULT, &g_lpFontVB, NULL), __FILE__, __LINE__))
            {
                return;
            }
        }
        if (RenderSystem::LogError(hResult = g_lpFontVB->Lock(0, 0, (void**)&pVertices, D3DLOCK_DISCARD), __FILE__, __LINE__))
        {
            return;
        }
        float fCursorX = fX - 0.5f;
        float fCursorY = fY - 0.5f;
        AurTextureBindTID(0, false);
        CFCStringBase::SetRenderStates(pDevice, TRUE);
        pDevice->SetTexture(0, pFontCache->m_pTexture);
        pMetaFont->GetHeight();
        for (pChar = sText; *pChar != 0; pChar++)
        {
            if (nVertices >= FCSTRING_MAX_VERTICES)
            {
                break;
            }
            cPair.m_nFontID = pMetaFont->GetFontID(*pChar);
            cPair.m_wChar = *pChar;
            float fScale;
            if (pMetaFont->IsEaChar(cPair.m_wChar) == TRUE)
            {
                fScale = pMetaFont->m_fEaScale;
            }
            else
            {
                fScale = pMetaFont->m_fScale;
            }
            CharInfo* pInfo = pFontCache->GetChar(cPair);
            if (pInfo == NULL || pInfo->m_nCacheState == FONTCACHE_CHAR_NOT_LOADED)
            {
                g_lpFontVB->Unlock();
                return;
            }
            if (*pChar == L'\n')
            {
                continue;
            }
            fCursorX += pInfo->m_nABCWidthA * g_ScrXScale * fScale * fScaleX;
            float fRight = pInfo->m_nABCWidthB * g_ScrXScale * fScale * fScaleX + fCursorX;
            float fLeftU = (float)pInfo->m_nX / (float)pFontCache->m_nWidth;
            float fRightU = (float)(pInfo->m_nX + pInfo->m_nABCWidthB) / (float)pFontCache->m_nWidth;
            float fTopV = (float)pInfo->m_nY / (float)pFontCache->m_nHeight;
            float fBottomV = (float)(pInfo->m_nY + pFontCache->m_nCellHeight) / (float)pFontCache->m_nHeight;
            float fTop = fCursorY;
            if (pMetaFont->IsEaChar(*pChar) == TRUE)
            {
                fTop = pMetaFont->m_nFlags * g_ScrYScale * fScale * fScaleY + fCursorY;
            }
            float fHeight = pFontCache->m_nCellHeight * g_ScrYScale * fScale * fScaleY;

            pVertices->m_vPosition = D3DXVECTOR4(fCursorX, fTop, 0.0f, 1.0f);
            pVertices->m_nColor = nColor;
            pVertices->m_fU = fLeftU;
            pVertices->m_fV = fTopV;
            pVertices++;
            pVertices->m_vPosition = D3DXVECTOR4(fRight, fTop, 0.0f, 1.0f);
            pVertices->m_nColor = nColor;
            pVertices->m_fU = fRightU;
            pVertices->m_fV = fTopV;
            pVertices++;
            pVertices->m_vPosition = D3DXVECTOR4(fRight, fTop + fHeight, 0.0f, 1.0f);
            pVertices->m_nColor = nColor;
            pVertices->m_fU = fRightU;
            pVertices->m_fV = fBottomV;
            pVertices++;
            pVertices->m_vPosition = D3DXVECTOR4(fCursorX, fTop + fHeight, 0.0f, 1.0f);
            pVertices->m_nColor = nColor;
            pVertices->m_fU = fLeftU;
            pVertices->m_fV = fBottomV;
            pVertices++;
            nVertices += 4;

            CharPair cNext;
            cNext.m_wChar = pChar[1];
            cNext.m_nFontID = pMetaFont->GetFontID(cNext.m_wChar);
            if (cNext.m_wChar != 0)
            {
                CharInfo* pNext = pFontCache->GetChar(cNext);
                if (pNext != NULL && pNext->m_nCacheState == 0)
                {
                    fCursorX += (pInfo->m_nABCWidthB + pInfo->m_nABCWidthC) * g_ScrXScale * fScale * fScaleX;
                }
            }
        }
        g_lpFontVB->Unlock();
        Dx9State::SetStreamSource(0, g_lpFontVB, 0, sizeof(FCStringVertex));
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
        if (RenderSystem::LogError(hResult = pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, nVertices, 0, nVertices >> 1), __FILE__, __LINE__))
        {
            DebugBreak();
        }
        CFCStringBase::RestoreRenderStates(pDevice);
    }
}

HRESULT GetTextExtent(CFontCache* pFontCache, const CMetaFont* pMetaFont, wchar_t* sText, float* pfWidth,
                      float* pfHeight, float fScaleX, float fScaleY)
{
    if (pMetaFont == NULL || pFontCache == NULL || pfWidth == NULL || pfHeight == NULL)
    {
        return S_OK;
    }
    *pfWidth = 0.0f;
    *pfHeight = pMetaFont->GetHeight();
    if (sText == NULL)
    {
        return S_OK;
    }
    CharPair cPair;
    for (; *sText != 0; sText++)
    {
        cPair.m_nFontID = pMetaFont->GetFontID(*sText);
        cPair.m_wChar = *sText;
        float fScale;
        if (pMetaFont->IsEaChar(*sText) == TRUE)
        {
            fScale = pMetaFont->m_fEaScale;
        }
        else
        {
            fScale = pMetaFont->m_fScale;
        }
        CharInfo* pInfo = pFontCache->GetChar(cPair);
        if (pInfo == NULL || pInfo->m_nCacheState != 0)
        {
            return E_FAIL;
        }
        *pfWidth += (pInfo->m_nABCWidthA + pInfo->m_nABCWidthB + pInfo->m_nABCWidthC) * fScaleX * fScale;
    }
    return S_OK;
}

