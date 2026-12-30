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
inline void D3DRender::GetViewPort(int* pViewport)
{
    D3DVIEWPORT9 viewport;
    HRESULT hResult = cm_lpd3dDevice->GetViewport(&viewport);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    pViewport[0] = viewport.X;
    pViewport[1] = viewport.Y;
    pViewport[1] = g_nScreenHeight - viewport.Height - viewport.Y;
    pViewport[2] = viewport.Width;
    pViewport[3] = viewport.Height;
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
__forceinline void D3DRender::Clear(unsigned long nFlags)
{
    HRESULT hResult = cm_lpd3dDevice->Clear(0, NULL,
                                            ((nFlags & CLEAR_COLOR) ? D3DCLEAR_TARGET : 0) |
                                            ((nFlags & CLEAR_DEPTH_STENCIL) ? D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL : 0) |
                                            ((nFlags & CLEAR_STENCIL) ? D3DCLEAR_STENCIL : 0),
                                            cm_pfClearColor, 1.0f, cm_dwClearStencil);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
}
//
// PC 0x005E4F00
inline void D3DRender::SetAlphaFunc(Aurora::AuroraCompareFuncs nFunc, float fReference)
{
    DWORD nReference = (DWORD)(fReference * 255.0f);
    SetRenderState(D3DRS_ALPHAFUNC, cmpTranslationTable[nFunc]);
    SetRenderState(D3DRS_ALPHAREF, nReference);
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
    if (stencilOpTranslationTable[nFail] != cm_eStencilFailState)
    {
        SetRenderState(D3DRS_STENCILFAIL, stencilOpTranslationTable[nFail]);
        cm_eStencilFailState = stencilOpTranslationTable[nFail];
    }
    if (stencilOpTranslationTable[nZFail] != cm_eStencilZFailState)
    {
        SetRenderState(D3DRS_STENCILZFAIL, stencilOpTranslationTable[nZFail]);
        cm_eStencilZFailState = stencilOpTranslationTable[nZFail];
    }
    if (stencilOpTranslationTable[nPass] != cm_eStencilPassState)
    {
        SetRenderState(D3DRS_STENCILPASS, stencilOpTranslationTable[nPass]);
        cm_eStencilPassState = stencilOpTranslationTable[nPass];
    }
}
//
// PC 0x005E5100
inline void D3DRender::SetStencilFunc(Aurora::AuroraCompareFuncs nFunc, int nReference, unsigned int nMask)
{
    SetRenderState(D3DRS_STENCILFUNC, cmpTranslationTable[nFunc]);
    SetRenderState(D3DRS_STENCILREF, nReference);
    SetRenderState(D3DRS_STENCILMASK, nMask);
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
//
//
//
//
//
// PC 0x005E51F0
inline void D3DRender::SetFrontFace(int nWinding)
{
    SetRenderState(D3DRS_CULLMODE, cullTranslationTable[nWinding]);
}
//
inline void D3DRender::SetStencilMask(unsigned int nMask)
{
    SetRenderState(D3DRS_STENCILWRITEMASK, nMask);
}
//
// PC 0x005E5270
inline void D3DRender::SetPixelShaderConstant(unsigned int nRegister, const float* pfConstant, unsigned int nCount)
{
    cm_lpd3dDevice->SetPixelShaderConstantF(nRegister, pfConstant, nCount);
}

// PC 0x005DF060
inline void D3DRender::SetPolygonRenderMode(int nFace, Aurora::AuroraFillModes nFillMode)
{
    SetRenderState(D3DRS_FILLMODE, fillTranslationTable[nFillMode]);
}
//
inline void D3DRender::SetDepthFunc(Aurora::AuroraCompareFuncs nFunc)
{
    SetRenderState(D3DRS_ZFUNC, cmpTranslationTable[nFunc]);
}
//
__forceinline void D3DRender::SetDepthMask(BOOL bWrite)
{
    SetRenderState(D3DRS_ZWRITEENABLE, bWrite);
}
//
inline void D3DRender::SetColorMask(unsigned char bRed, unsigned char bGreen, unsigned char bBlue, unsigned char bAlpha)
{
    SetRenderState(D3DRS_COLORWRITEENABLE, (bRed ? D3DCOLORWRITEENABLE_RED : 0) | (bGreen ? D3DCOLORWRITEENABLE_GREEN : 0) |
                                           (bBlue ? D3DCOLORWRITEENABLE_BLUE : 0) | (bAlpha ? D3DCOLORWRITEENABLE_ALPHA : 0));
}

// PC 0x005C7810
inline void D3DRender::Rotate(float fAngle, float fX, float fY, float fZ)
{
    D3DXVECTOR3 vAxis(fX, fY, fZ);
    switch (cm_dwCurrentTransformState)
    {
    case Aurora::TRANSFORM_PROJECTION:
        cm_pViewStack->RotateAxisLocal(&vAxis, fAngle);
        break;
    case Aurora::TRANSFORM_MODELVIEW:
        cm_pWorldStack->RotateAxisLocal(&vAxis, fAngle);
        break;
    case Aurora::TRANSFORM_TEXTURE:
        cm_pTextureStack->RotateAxisLocal(&vAxis, fAngle);
        break;
    }
}

// PC 0x005C7890
inline void D3DRender::Translate(float fX, float fY, float fZ)
{
    switch (cm_dwCurrentTransformState)
    {
    case Aurora::TRANSFORM_PERSPECTIVE:
        cm_pProjectionStack->TranslateLocal(fX, fY, fZ);
        break;
    case Aurora::TRANSFORM_MODELVIEW:
        cm_pWorldStack->TranslateLocal(fX, fY, fZ);
        break;
    case Aurora::TRANSFORM_PROJECTION:
        cm_pViewStack->TranslateLocal(fX, fY, fZ);
        break;
    case Aurora::TRANSFORM_TEXTURE:
        cm_pTextureStack->TranslateLocal(fX, fY, fZ);
        break;
    }
}

// PC 0x005C7920
inline void D3DRender::MultMatrix(const float* pMatrix)
{
    D3DXMATRIX mMatrix(pMatrix);
    switch (cm_dwCurrentTransformState)
    {
    case Aurora::TRANSFORM_MODELVIEW:
        cm_pWorldStack->MultMatrixLocal(&mMatrix);
        break;
    case Aurora::TRANSFORM_PROJECTION:
        cm_pViewStack->MultMatrixLocal(&mMatrix);
        break;
    case Aurora::TRANSFORM_TEXTURE:
        cm_pTextureStack->MultMatrixLocal(&mMatrix);
        break;
    case Aurora::TRANSFORM_PERSPECTIVE:
        cm_pProjectionStack->MultMatrixLocal(&mMatrix);
        break;
    }
}

// PC 0x005C79B0
inline void D3DRender::Scale(float fX, float fY, float fZ)
{
    if (fX != 1.0f || fY != 1.0f || fZ != 1.0f)
    {
        switch (cm_dwCurrentTransformState)
        {
        case Aurora::TRANSFORM_MODELVIEW:
            cm_pWorldStack->ScaleLocal(fX, fY, fZ);
            break;
        case Aurora::TRANSFORM_PROJECTION:
            cm_pViewStack->ScaleLocal(fX, fY, fZ);
            break;
        case Aurora::TRANSFORM_TEXTURE:
            cm_pTextureStack->ScaleLocal(fX, fY, fZ);
            break;
        case Aurora::TRANSFORM_PERSPECTIVE:
            cm_pProjectionStack->ScaleLocal(fX, fY, fZ);
            break;
        }
    }
}

extern const DWORD blendTranslationTable[];

// PC 0x005C7A80
inline void D3DRender::SetBlendFunc(Aurora::AuroraBlendModes nSource, Aurora::AuroraBlendModes nDestination)
{
    if (nSource != nCurrentSrcBlendMode || nDestination != nCurrentDstBlendMode)
    {
        nCurrentSrcBlendMode = nSource;
        nCurrentDstBlendMode = nDestination;
        Dx9State::SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        Dx9State::SetRenderState(D3DRS_SRCBLEND, blendTranslationTable[nSource]);
        Dx9State::SetRenderState(D3DRS_DESTBLEND, blendTranslationTable[nDestination]);
    }
}

// PC 0x005C7B50
inline D3DXMATRIX* D3DRender::GetCurrentMatrix()
{
    switch (cm_dwCurrentTransformState)
    {
    case Aurora::TRANSFORM_PERSPECTIVE:
        return cm_pProjectionStack->GetTop();
    case Aurora::TRANSFORM_MODELVIEW:
        return cm_pWorldStack->GetTop();
    case Aurora::TRANSFORM_PROJECTION:
        return cm_pViewStack->GetTop();
    case Aurora::TRANSFORM_TEXTURE:
        return cm_pTextureStack->GetTop();
    }
    return NULL;
}

// PC 0x005C7BB0
inline void D3DRender::LoadMatrix(const float* pMatrix)
{
    D3DXMATRIX mMatrix(pMatrix);
    switch (cm_dwCurrentTransformState)
    {
    case Aurora::TRANSFORM_PERSPECTIVE:
        cm_pProjectionStack->LoadMatrix(&mMatrix);
        break;
    case Aurora::TRANSFORM_PROJECTION:
        cm_pViewStack->LoadMatrix(&mMatrix);
        break;
    case Aurora::TRANSFORM_TEXTURE:
        cm_pTextureStack->LoadMatrix(&mMatrix);
        break;
    default:
        cm_pWorldStack->LoadMatrix(&mMatrix);
        break;
    }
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
// A capability with no Direct3D render state maps to D3DRS_FORCE_DWORD.
__forceinline void D3DRender::Enable(Aurora::AuroraEnableEnums nCap)
{
    D3DRENDERSTATETYPE eState = enableTranslationTable[nCap];
    if (eState == D3DRS_FORCE_DWORD)
    {
        if (nCap == Aurora::ENABLE_VERTEX_PROGRAM)
            cm_bEnabledVertexProgram = true;
        else if (nCap == Aurora::ENABLE_CULL_FACE)
            SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    }
    else
        SetRenderState(eState, TRUE);
}

__forceinline void D3DRender::Disable(Aurora::AuroraEnableEnums nCap)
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
            SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    }
    else
        SetRenderState(eState, FALSE);
}

__forceinline bool D3DRender::IsEnabled(Aurora::AuroraEnableEnums nCap)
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
            cm_fViewPortYShift = (float)nHeight / (float)(g_nScreenHeight - nY);
        }
        else
        {
            cm_fViewPortYShift = 1.0f;
        }
        if (nX + nWidth > g_nScreenWidth)
        {
            cm_fViewPortXShift = (float)nWidth / (float)(g_nScreenWidth - nX);
        }
        else
        {
            cm_fViewPortXShift = 1.0f;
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
        OnViewportChanged();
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
        if (cm_fViewPortXShift != 1.0f || cm_fViewPortYShift != 1.0f)
        {
            D3DXMATRIX mScale;
            D3DXMatrixScaling(&mScale, cm_fViewPortXShift, cm_fViewPortYShift, 1.0f);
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

inline void D3DRender::TransformTextureMatrix(float fAngle)
{
    if (fAngle != 0.0f)
    {
        int nMode = cm_dwCurrentTransformState;
        SetMatrixMode(Aurora::TRANSFORM_TEXTURE);
        PushCurrentMatrix();
        LoadMatrixIdentity();
        Rotate(fAngle, 0.0f, 0.0f, 1.0f);
        SetMatrixMode(nMode);
    }
}
