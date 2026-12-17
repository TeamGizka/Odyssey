#include <windows.h>
#include <d3d9.h>
#include "aurora.h"
#include "fontcache.h"
#include "fcstring.h"
#include "Lti/RenderSystem.h"
#include "Lti/Dx9_State.h"

#define FCSTRING_FVF (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1)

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

IDirect3DPixelShader9* g_lpFontPixelShader = NULL;
IDirect3DVertexShader9* g_lpFontVertexShader = NULL;
IDirect3DVertexDeclaration9* g_lpFontVertexDecl = NULL;
IDirect3DVertexBuffer9* g_lpFontVB = NULL;

unsigned long CFCStringBase::ms_adwSavedState[FCSTRING_SAVED_STATES];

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

// PC 0x006404D0
void CFCStringBase::SetRenderStates(IDirect3DDevice9* pDevice, int bSaveStates)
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

// TODO 0x00640770 DisplayPackedFontTextIfReady (1491 bytes, proven lines L1727 L1732 L1916 of this file)
