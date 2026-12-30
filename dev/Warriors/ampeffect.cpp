///////////////////////////////////////////////////////////////////////////////
//  AmpEffect.cpp: the brighten curves of the screen, from AMP files on a stack
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"

#include "../Aurora/aurora.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurrenderdx.h"
#include "ampeffect.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"

#define AMP_DEFAULT_FADE            0.8f

float CAmpEffect::m_fEffectStackBlendTimes[AMPEFFECT_MAX_EFFECTS];
int CAmpEffect::m_nNumActive = 0;
CInterpNodeBase* CAmpEffect::m_pInterpOff = NULL;
CResRef CAmpEffect::m_rrEffectStack[AMPEFFECT_MAX_EFFECTS];

// PC 0x00501620
BOOL CAmpEffect::Create(const CResRef& cResRef, float fBlendTime)
{
    unsigned char nRed[AMP_CURVE_SIZE];
    unsigned char nGreen[AMP_CURVE_SIZE];
    unsigned char nBlue[AMP_CURVE_SIZE];

    if (!g_pAppBase->GetCampaign() || !g_pAppBase->GetCampaign()->GetActiveArea())
    {
        return FALSE;
    }
    if (!cResRef.IsValid())
    {
        return FALSE;
    }
    if (m_nNumActive >= AMPEFFECT_MAX_EFFECTS - 1)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CAmpEffect::Create(): Stack Overflow");
        return FALSE;
    }

    BOOL bLoaded = LoadAmpFileToArrays(cResRef, nRed, nGreen, nBlue);
    if (bLoaded)
    {
        m_fEffectStackBlendTimes[m_nNumActive] = fBlendTime;
        m_rrEffectStack[m_nNumActive++] = cResRef;
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->SetBrightenEnabled(true);
        D3DRender::SetBrightenCurves(nRed, nGreen, nBlue, fBlendTime);
        if (m_pInterpOff)
        {
            g_pAppBase->m_cInterpManager.Remove(m_pInterpOff);
            delete m_pInterpOff;
            m_pInterpOff = NULL;
        }
    }
    return bLoaded;
}

// PC 0x005017B0
void CAmpEffect::ClearAll()
{
    unsigned char nLinear[AMP_CURVE_SIZE];

    m_nNumActive = 0;
    for (int i = 0; i < AMP_CURVE_SIZE; i++)
    {
        nLinear[i] = i;
    }
    D3DRender::SetBrightenCurves(nLinear, nLinear, nLinear, AMP_DEFAULT_FADE);
    if (m_pInterpOff)
    {
        g_pAppBase->m_cInterpManager.Remove(m_pInterpOff);
        delete m_pInterpOff;
        m_pInterpOff = NULL;
    }
}

// PC 0x00501930
void CAmpEffect::RemoveTop()
{
    if (m_nNumActive == 0)
    {
        ClearAll();
    }
    else
    {
        Remove(m_rrEffectStack[m_nNumActive - 1]);
    }
}

// PC 0x00501850
void CAmpEffect::Remove(CResRef& cResRef)
{
    if (!cResRef.IsValid())
    {
        return;
    }

    BOOL bTop = FALSE;
    for (int i = 0; i < m_nNumActive; i++)
    {
        if (m_rrEffectStack[i] == cResRef)
        {
            if (i == m_nNumActive - 1)
            {
                bTop = TRUE;
            }
            for (int j = i; j < m_nNumActive - 1; j++)
            {
                m_rrEffectStack[j] = m_rrEffectStack[j + 1];
                m_fEffectStackBlendTimes[j] = m_fEffectStackBlendTimes[j + 1];
            }
            m_nNumActive--;
            break;
        }
    }

    if (m_nNumActive == 0)
    {
        ClearAll();
    }
    else if (bTop)
    {
        Create(m_rrEffectStack[m_nNumActive - 1], m_fEffectStackBlendTimes[m_nNumActive - 1]);
    }
}

// PC 0x005012E0
BOOL CAmpEffect::LoadAmpFileToArrays(const CResRef& cResRef, unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue)
{
    if (!pRed || !pGreen || !pBlue || !cResRef.IsValid())
    {
        return FALSE;
    }

    CRes* pRes = new CRes;
    g_pExoResMan->SetResObject(cResRef, RESTYPE_AMP, pRes);
    if (!pRes->Demand())
    {
        pRes->Release();
        if (!g_pExoResMan->ReleaseResObject(pRes))
        {
            delete pRes;
        }
        return FALSE;
    }

    unsigned int nSize = pRes->GetSize();
    if (nSize < 3 * AMP_CURVE_SIZE || nSize > 5 * AMP_CURVE_SIZE)
    {
        pRes->Release();
        if (!g_pExoResMan->ReleaseResObject(pRes))
        {
            delete pRes;
        }
        return FALSE;
    }

    unsigned char* pData = (unsigned char*)pRes->GetData();
    if (nSize == 3 * AMP_CURVE_SIZE)
    {
        memcpy(pRed, pData, AMP_CURVE_SIZE);
        memcpy(pGreen, pData + AMP_CURVE_SIZE, AMP_CURVE_SIZE);
        memcpy(pBlue, pData + 2 * AMP_CURVE_SIZE, AMP_CURVE_SIZE);
    }
    else
    {
        // a curve for the three colours together comes first
        unsigned char nMaster[AMP_CURVE_SIZE];
        memcpy(nMaster, pData, AMP_CURVE_SIZE);
        memcpy(pRed, pData + AMP_CURVE_SIZE, AMP_CURVE_SIZE);
        memcpy(pGreen, pData + 2 * AMP_CURVE_SIZE, AMP_CURVE_SIZE);
        memcpy(pBlue, pData + 3 * AMP_CURVE_SIZE, AMP_CURVE_SIZE);
        for (int i = 0; i < AMP_CURVE_SIZE; i++)
        {
            pRed[i] = nMaster[pRed[i]];
            pGreen[i] = nMaster[pGreen[i]];
            pBlue[i] = nMaster[pBlue[i]];
        }
    }

    pRes->Release();
    if (!g_pExoResMan->ReleaseResObject(pRes))
    {
        delete pRes;
    }
    return TRUE;
}
