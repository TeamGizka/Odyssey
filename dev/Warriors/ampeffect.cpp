///////////////////////////////////////////////////////////////////////////////
//  AmpEffect.cpp: the brighten curves of the screen, from AMP files on a stack
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exoresman.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurrenderdx.h"
#include "ampeffect.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"

#define AMP_DEFAULT_FADE            0.8f

float CAmpEffect::m_fBlendTimes[AMPEFFECT_MAX_EFFECTS];
int CAmpEffect::m_nNumEffects;
CInterpNodeBase* CAmpEffect::m_pInterpNode;
CResRef CAmpEffect::m_cResRefs[AMPEFFECT_MAX_EFFECTS];

// PC 0x00501620
int CAmpEffect::Create(const CResRef& cResRef, float fBlendTime)
{
    unsigned char nRed[AMP_CURVE_SIZE];
    unsigned char nGreen[AMP_CURVE_SIZE];
    unsigned char nBlue[AMP_CURVE_SIZE];

    if (!g_pAppBase->m_pCampaign || !g_pAppBase->GetCampaign()->GetActiveArea())
    {
        return FALSE;
    }
    if (!cResRef.IsValid())
    {
        return FALSE;
    }
    if (m_nNumEffects >= AMPEFFECT_MAX_EFFECTS - 1)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CAmpEffect::Create(): Stack Overflow");
        return FALSE;
    }

    BOOL bLoaded = LoadAmpFileToArrays(cResRef, nRed, nGreen, nBlue);
    if (bLoaded)
    {
        m_fBlendTimes[m_nNumEffects] = fBlendTime;
        m_cResRefs[m_nNumEffects++] = cResRef;
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->SetBrightenEnabled(true);
        D3DRender::SetBrightenCurves(nRed, nGreen, nBlue, fBlendTime);
        if (m_pInterpNode)
        {
            g_pAppBase->m_cInterpManager.Remove(m_pInterpNode);
            delete m_pInterpNode;
            m_pInterpNode = NULL;
        }
    }
    return bLoaded;
}

// PC 0x005017B0
void CAmpEffect::ClearAll()
{
    unsigned char nLinear[AMP_CURVE_SIZE];

    m_nNumEffects = 0;
    for (int i = 0; i < AMP_CURVE_SIZE; i++)
    {
        nLinear[i] = i;
    }
    D3DRender::SetBrightenCurves(nLinear, nLinear, nLinear, AMP_DEFAULT_FADE);
    if (m_pInterpNode)
    {
        g_pAppBase->m_cInterpManager.Remove(m_pInterpNode);
        delete m_pInterpNode;
        m_pInterpNode = NULL;
    }
}

// PC 0x00501930
void CAmpEffect::RemoveTop()
{
    if (m_nNumEffects == 0)
    {
        ClearAll();
    }
    else
    {
        Remove(m_cResRefs[m_nNumEffects - 1]);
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
    for (int i = 0; i < m_nNumEffects; i++)
    {
        if (m_cResRefs[i] == cResRef)
        {
            if (i == m_nNumEffects - 1)
            {
                bTop = TRUE;
            }
            for (int j = i; j < m_nNumEffects - 1; j++)
            {
                m_cResRefs[j] = m_cResRefs[j + 1];
                m_fBlendTimes[j] = m_fBlendTimes[j + 1];
            }
            m_nNumEffects--;
            break;
        }
    }

    if (m_nNumEffects == 0)
    {
        ClearAll();
    }
    else if (bTop)
    {
        Create(m_cResRefs[m_nNumEffects - 1], m_fBlendTimes[m_nNumEffects - 1]);
    }
}

// PC 0x005012E0
int CAmpEffect::LoadAmpFileToArrays(const CResRef& cResRef, unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue)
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
