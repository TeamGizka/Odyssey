///////////////////////////////////////////////////////////////////////////////
//  fafinterp.cpp
//
//  The values the game fades over time: fire and forget interpolations.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/aurrenderdx.h"
#include "fafinterp.h"
#include "ampeffect.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
void SetClearColor(float fRed, float fGreen, float fBlue, float fAlpha);

// PC 0x00474390
void FadeFogNear(float fNear, CAurScene* pScene)
{
    float fOldNear;
    float fFar;
    pScene->GetFogRange(fOldNear, fFar);
    pScene->SetFogRange(fNear, fFar);
}

// PC 0x004743C0
void FadeFogFar(float fFar, CAurScene* pScene)
{
    float fNear;
    float fOldFar;
    pScene->GetFogRange(fNear, fOldFar);
    pScene->SetFogRange(fNear, fFar);
}

// PC 0x004743F0
void FadeFogColor(Vector vColor, CAurScene* pScene)
{
    pScene->SetFogColor(vColor);
    SetClearColor(vColor.m_fX, vColor.m_fY, vColor.m_fZ, 1.0f);
}

// Dead code: not in the PC executable
void FadeGOBAlpha(float fAlpha, Gob* pObject)
{
    pObject->SetModAlpha(fAlpha);
}

// PC 0x00474420
void FadeCAurObjectAlpha(float fAlpha, CAurObject* pObject)
{
    pObject->SetModAlpha(fAlpha);
}

// PC 0x00474440
void FadePixelFlareColor(Vector vColor, CAurScene* pScene)
{
    Vector vOldColor;
    float fCutoff;
    D3DRender::GetPixelFlareThreshhold(&vOldColor.m_fX, &vOldColor.m_fY, &vOldColor.m_fZ, &fCutoff);
    D3DRender::SetPixelFlareThreshhold(vColor.m_fX, vColor.m_fY, vColor.m_fZ, fCutoff);
}

// PC 0x00474490
void FadePixelFlareCutoff(float fCutoff, CAurScene* pScene)
{
    Vector vColor;
    float fOldCutoff;
    D3DRender::GetPixelFlareThreshhold(&vColor.m_fX, &vColor.m_fY, &vColor.m_fZ, &fOldCutoff);
    D3DRender::SetPixelFlareThreshhold(vColor.m_fX, vColor.m_fY, vColor.m_fZ, fCutoff);
}

// PC 0x004744E0
void SetCAurCameraViewAngle(float fViewAngle, CAurCamera* pCamera)
{
    pCamera->SetViewAngle(fViewAngle);
}

// PC 0x004744F0
void FadeSaturation(float fSaturation, void* pData)
{
    if (fSaturation == 1.0f)
    {
        g_pAppBase->SetGlobalSaturation(Vector(1.0f, 1.0f, 1.0f), 1.0f);
    }
    else
    {
        Vector vColor;
        float fOldSaturation;
        g_pAppBase->GetGlobalSaturation(vColor, fOldSaturation);
        g_pAppBase->SetGlobalSaturation(vColor, fSaturation);
    }
}

// Dead code: not in the PC executable
void DisableBrightening(float fValue, void* pData)
{
    if (fValue == 1.0f)
    {
        if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetActiveArea())
        {
            g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->SetBrightenEnabled(false);
        }
        CAmpEffect::m_pInterpOff = NULL;
    }
}

// PC 0x00474580
void CInterpManager::Update(float fDeltaTime)
{
    for (int i = m_lNodes.num - 1; i >= 0; i--)
    {
        CInterpNodeBase* pNode = m_lNodes[i];
        if (pNode->Update(fDeltaTime) >= 1.0f)
        {
            m_lNodes.DelIndex(i);
            delete pNode;
        }
    }
}

//
//
//
//
//

// PC 0x004745F0
void CInterpManager::AddOrReplace(CInterpNodeBase* pNode)
{
    void* pSetFunction = pNode->GetSetFunction();
    void* pData = pNode->GetDataPointer();
    if (!pSetFunction)
    {
        EXOASSERT(FALSE);
    }
    else
    {
        int i = m_lNodes.num - 1;
        while (i >= 0)
        {
            CInterpNodeBase* pOldNode = m_lNodes[i];
            if (pOldNode->GetSetFunction() == pSetFunction && pOldNode->GetDataPointer() == pData)
            {
                m_lNodes.DelIndex(i);
                delete pOldNode;
            }
            i--;
        }
    }
    Add(pNode);
}

// PC 0x004746B0
void CInterpManager::Clean()
{
    for (int i = m_lNodes.num - 1; i >= 0; i--)
    {
        CInterpNodeBase* pNode = m_lNodes[i];
        m_lNodes.DelIndex(i);
        delete pNode;
    }
    m_lNodes.SetSize(0);
}
