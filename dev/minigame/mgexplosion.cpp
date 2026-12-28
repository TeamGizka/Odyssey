///////////////////////////////////////////////////////////////////////////////
//  mgexplosion.cpp
//
//  The impact models of the mini-game.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "exobase.h"
#include "../Aurora/aurora.h"
#include "../exosound/exosound.h"
#include "mgexplosion.h"

// PC 0x0068DE70
CMGExplosion::CMGExplosion()
{
    m_pOwner = NULL;
    m_pDoneImpactCallBack = NULL;
}

// PC 0x0068E000
int CMGExplosion::Spawn(char* sModel, Vector& vPosition, CMGObject* pOwner)
{
    int nResult = CMGObject::Spawn(sModel, vPosition, 0.0f, 1, 0, 0, MG_ELEMENT_NONE);

    if (nResult != 0)
    {
        m_pOwner = pOwner;
        m_pDoneImpactCallBack = m_pModel->RegisterStringCallBack(DoneImpact, "doneimpact", this, 10.0f, true);
        m_pModel->PlayAnimation("impact", 1.0f, 1, 0.0f, -1.0f, NULL);
    }

    return nResult;
}

// PC 0x0068DE90
void CMGExplosion::Update(float fDeltaTime)
{
    CMGObject::Update(fDeltaTime);

    if (IsAlive() && m_pOwner != NULL)
    {
        if (m_pOwner->IsAlive())
        {
            m_pModel->SetPosition(m_pOwner->GetPosition());
        }
        else
        {
            m_pOwner = NULL;
        }
    }
}

// PC 0x0068DF20
void CMGExplosion::DoneImpact(CAurObject* pObject, char* sEvent, void* pData, void* pUserData)
{
    CMGExplosion* pThis = (CMGExplosion*)pData;

    pThis->m_pOwner = NULL;

    if (pThis->m_pModel != NULL)
    {
        pThis->m_cSoundCue.Stop(TRUE);
        g_pExoSound->Play3DCue(&pThis->m_cSoundCue, pThis->m_sDeathSound, pThis->GetPosition(), SOUND_CUE_DEFAULT_FLAGS);

        if (pThis->m_pDoneSpawnCallBack != NULL)
        {
            pThis->m_pModel->DeregisterStringCallback(pThis->m_pDoneSpawnCallBack);
            pThis->m_pDoneSpawnCallBack = NULL;
        }

        pThis->m_pModel->DeleteLocalMaterial();
        pThis->Deactivate();
    }
}
