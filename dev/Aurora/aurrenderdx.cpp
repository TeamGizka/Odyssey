// aurrenderdx.cpp: inline code of the Direct3D renderer, included by aurrenderdx.h.
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
inline void D3DRender::GetViewPort(int* pViewPort)
{
    D3DVIEWPORT9 viewport;
    HRESULT hResult = cm_lpd3dDevice->GetViewport(&viewport);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    pViewPort[0] = viewport.X;
    pViewPort[1] = viewport.Y;
    pViewPort[1] = g_nScreenHeight - viewport.Height - viewport.Y;
    pViewPort[2] = viewport.Width;
    pViewPort[3] = viewport.Height;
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
inline void D3DRender::Clear(DWORD nFlags)
{
    HRESULT hResult = cm_lpd3dDevice->Clear(0, NULL, nFlags, cm_pfClearColor, 1.0f,
                                            cm_dwClearStencil);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
}
//
inline void D3DRender::SetStencilMask(unsigned int nMask)
{
    Dx9State::SetRenderState(D3DRS_STENCILWRITEMASK, nMask);
}
//
// PC 0x005E4F00
inline void D3DRender::SetAlphaFunc(Aurora::AuroraCompareFuncs nFunc, float fReference)
{
    DWORD nReference = (DWORD)(fReference * 255.0f);
    Dx9State::SetRenderState(D3DRS_ALPHAFUNC, cmpTranslationTable[nFunc]);
    Dx9State::SetRenderState(D3DRS_ALPHAREF, nReference);
}
//
// PC 0x005E4FA0
inline void D3DRender::ResetTextureStages()
{
    cm_lpd3dDevice->SetTexture(0, NULL);
    cm_lpd3dDevice->SetTexture(1, NULL);
    cm_lpd3dDevice->SetTexture(2, NULL);
    cm_lpd3dDevice->SetTexture(3, NULL);
    SetCurrentStageTID(0, 0);
    SetCurrentStageTID(1, 0);
    SetCurrentStageTID(2, 0);
    SetCurrentStageTID(3, 0);
}
//
// PC 0x005E5010
inline void D3DRender::SetStencilOp(Aurora::AuroraStencilOps nFail, Aurora::AuroraStencilOps nZFail,
                                    Aurora::AuroraStencilOps nPass)
{
    if (stencilOpTranslationTable[nFail] != cm_nPrevStencilFail)
    {
        Dx9State::SetRenderState(D3DRS_STENCILFAIL, stencilOpTranslationTable[nFail]);
        cm_nPrevStencilFail = stencilOpTranslationTable[nFail];
    }
    if (stencilOpTranslationTable[nZFail] != cm_nPrevStencilZFail)
    {
        Dx9State::SetRenderState(D3DRS_STENCILZFAIL, stencilOpTranslationTable[nZFail]);
        cm_nPrevStencilZFail = stencilOpTranslationTable[nZFail];
    }
    if (stencilOpTranslationTable[nPass] != cm_nPrevStencilPass)
    {
        Dx9State::SetRenderState(D3DRS_STENCILPASS, stencilOpTranslationTable[nPass]);
        cm_nPrevStencilPass = stencilOpTranslationTable[nPass];
    }
}
//
// PC 0x005E5100
inline void D3DRender::SetStencilFunc(Aurora::AuroraCompareFuncs nFunc, int nReference, unsigned int nMask)
{
    Dx9State::SetRenderState(D3DRS_STENCILFUNC, cmpTranslationTable[nFunc]);
    Dx9State::SetRenderState(D3DRS_STENCILREF, nReference);
    Dx9State::SetRenderState(D3DRS_STENCILMASK, nMask);
}
//
// PC 0x005E51A0
inline void D3DRender::SetVertexShaderConstant(unsigned int nRegister, float fX, float fY, float fZ, float fW)
{
    float afConstant[4];
    afConstant[0] = fX;
    afConstant[1] = fY;
    afConstant[2] = fZ;
    afConstant[3] = fW;
    cm_lpd3dDevice->SetVertexShaderConstantF(nRegister, afConstant, 1);
}
//
// PC 0x005E5270
inline void D3DRender::SetPixelShaderConstant(unsigned int nRegister, const float* pfConstant, unsigned int nCount)
{
    cm_lpd3dDevice->SetPixelShaderConstantF(nRegister, pfConstant, nCount);
}
//
// PC 0x005E51F0
inline void D3DRender::SetFrontFace(int nWinding)
{
    Dx9State::SetRenderState(D3DRS_CULLMODE, cullTranslationTable[nWinding]);
}
//
// PC 0x005DF060
inline void D3DRender::SetPolygonRenderMode(int nFace, Aurora::AuroraFillModes nFillMode)
{
    Dx9State::SetRenderState(D3DRS_FILLMODE, fillTranslationTable[nFillMode]);
}
//
inline void D3DRender::SetDepthFunc(Aurora::AuroraCompareFuncs nFunc)
{
    Dx9State::SetRenderState(D3DRS_ZFUNC, cmpTranslationTable[nFunc]);
}
//
inline void D3DRender::SetDepthMask(int bWrite)
{
    Dx9State::SetRenderState(D3DRS_ZWRITEENABLE, bWrite);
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
// A capability with no Direct3D render state maps to D3DRS_FORCE_DWORD.
inline void D3DRender::Enable(Aurora::AuroraEnableEnums nCap)
{
    D3DRENDERSTATETYPE eState = enableTranslationTable[nCap];
    if (eState == D3DRS_FORCE_DWORD)
    {
        if (nCap == Aurora::ENABLE_VERTEX_PROGRAM)
            cm_bEnabledVertexProgram = true;
        else if (nCap == Aurora::ENABLE_CULL_FACE)
            Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    }
    else
        Dx9State::SetRenderState(eState, TRUE);
}

inline void D3DRender::Disable(Aurora::AuroraEnableEnums nCap)
{
    D3DRENDERSTATETYPE eState = enableTranslationTable[nCap];
    if (eState == D3DRS_FORCE_DWORD)
    {
        if (nCap == Aurora::ENABLE_VERTEX_PROGRAM)
            cm_bEnabledVertexProgram = false;
        else if (nCap == Aurora::ENABLE_TEXTURE_2D)
        {
            cm_lpd3dDevice->SetTexture(cm_uiCurrentStage, NULL);
            SetCurrentStageTID(cm_uiCurrentStage, 0);
        }
        else if (nCap == Aurora::ENABLE_CULL_FACE)
            Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    }
    else
        Dx9State::SetRenderState(eState, FALSE);
}

inline bool D3DRender::IsEnabled(Aurora::AuroraEnableEnums nCap)
{
    D3DRENDERSTATETYPE eState = enableTranslationTable[nCap];
    if (eState == D3DRS_FORCE_DWORD)
        return true;
    DWORD nValue;
    HRESULT hResult = cm_lpd3dDevice->GetRenderState(eState, &nValue);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    return nValue != 0;
}
// PC 0x005E0A30
inline void D3DRender::SetViewPortLight(int nX, int nY, int nWidth, int nHeight)
{
    if (cm_lpd3dDevice)
    {
        D3DVIEWPORT9 viewport;
        memset(&viewport, 0, sizeof(viewport));
        viewport.MinZ = 0.0f;
        viewport.MaxZ = 1.0f;
        if (nY + nHeight > g_nScreenHeight)
        {
            cm_fViewPortScaleY = (float)nHeight / (float)(g_nScreenHeight - nY);
        }
        else
        {
            cm_fViewPortScaleY = 1.0f;
        }
        if (nX + nWidth > g_nScreenWidth)
        {
            cm_fViewPortScaleX = (float)nWidth / (float)(g_nScreenWidth - nX);
        }
        else
        {
            cm_fViewPortScaleX = 1.0f;
        }
        int nOffsetX = 0;
        int nOffsetY = 0;
        if (nX != 0 || nY != 0)
        {
            nOffsetY = cm_listViewPortStack[cm_listViewPortStack.m_nCount - 1].Y;
            nOffsetX = cm_listViewPortStack[cm_listViewPortStack.m_nCount - 1].X;
        }
        int nVisibleHeight;
        if (nOffsetY + nY + nHeight > g_nScreenHeight)
        {
            nVisibleHeight = g_nScreenHeight - nOffsetY - nY;
        }
        else
        {
            nVisibleHeight = nHeight;
        }
        int nVisibleWidth;
        if (nOffsetX + nX + nWidth > g_nScreenWidth)
        {
            nVisibleWidth = g_nScreenWidth - nOffsetX - nX;
        }
        else
        {
            nVisibleWidth = nWidth;
        }
        viewport.X = nOffsetX + nX;
        viewport.Y = g_nScreenHeight - nVisibleHeight - nOffsetY - nY;
        viewport.Width = nVisibleWidth;
        viewport.Height = nVisibleHeight;
        if (nX == 0 && nY == 0)
        {
            cm_listViewPortStack.SetSize(0);
            cm_listViewPortStack.Add(viewport);
        }
        else
        {
            cm_listViewPortStack.Add(viewport);
        }
        cm_lpd3dDevice->SetViewport(&viewport);
        OnViewPortChanged();
    }
}

// PC 0x00598CD0
inline void D3DRender::LoadMatrixIdentity()
{
    switch (cm_dwCurrentTransformState)
    {
    case Aurora::TRANSFORM_MODELVIEW:
        cm_pWorldStack->LoadIdentity();
        break;
    case Aurora::TRANSFORM_PROJECTION:
        cm_pViewStack->LoadIdentity();
        if (cm_fViewPortScaleX != 1.0f || cm_fViewPortScaleY != 1.0f)
        {
            D3DXMATRIX mScale;
            D3DXMatrixScaling(&mScale, cm_fViewPortScaleX, cm_fViewPortScaleY, 1.0f);
            cm_pViewStack->MultMatrixLocal(&mScale);
        }
        break;
    case Aurora::TRANSFORM_TEXTURE:
        cm_pTextureStack->LoadIdentity();
        break;
    case Aurora::TRANSFORM_PERSPECTIVE:
        cm_pProjectionStack->LoadIdentity();
        break;
    }
}

// PC 0x0059A3B0
inline void D3DRender::DeleteTextures(unsigned int nCount, const unsigned int* pTextures)
{
    for (unsigned int i = 0; i < nCount; i++)
    {
        IDirect3DBaseTexture9* pTexture = cm_listTextureList.m_pList[pTextures[i]];
        cm_listTextureList.m_pList[pTextures[i]] = 0;
        if (pTexture != 0)
        {
            for (int nStage = 0; nStage < 4; nStage++)
            {
                IDirect3DBaseTexture9* pBound = 0;
                cm_lpd3dDevice->GetTexture(nStage, &pBound);
                if (pBound != 0)
                {
                    if (pBound == pTexture)
                    {
                        cm_lpd3dDevice->SetTexture(nStage, 0);
                        cm_nD3DCurrentTID[nStage] = 0;
                    }
                    pBound->Release();
                }
            }
            pTexture->Release();
        }
        if (cm_listTextureInfo.m_pList[pTextures[i]] != 0)
        {
            delete cm_listTextureInfo.m_pList[pTextures[i]];
            cm_listTextureInfo.m_pList[pTextures[i]] = 0;
        }
    }
}
