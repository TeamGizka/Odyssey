#include "nwcanimbase.h"
// PC 0x006EA4A0 GOG 0x006EA160 Xbox 0x000B55F0
CSWBehaviorAttachSound::CSWBehaviorAttachSound(CAurObject* pObject,
                                               CAurObject* pParent,
                                               CAurPart* pPart,
                                               const CResRef& cResRef)
    : CAurBehaviorAttach(pObject, pParent, pPart)
{
    m_resSound = cResRef;
    m_pSoundSource = new CExoStreamingSoundSource;
    m_pSoundSource->SetLooping(TRUE);
    m_pSoundSource->Set3D(TRUE);
    m_pSoundSource->SetPriorityGroup(25);
    m_pSoundSource->SetDistance(20.0f, 150.0f);
}
// PC 0x006EA570 GOG 0x006EA230 Xbox 0x000B56A0
int CSWBehaviorAttachSound::Control(float fTimeStep)
{
    int nResult = CAurBehaviorAttach::Control(fTimeStep);
    Vector vPosition = m_pObject->GetPosition();
    m_pSoundSource->SetPosition(vPosition);
    return nResult;
}
// PC 0x006EA5B0 GOG 0x006EA270 Xbox 0x000B56E0
BOOL CSWBehaviorAttachSound::PlaySoundA()
{
    BOOL bResult = m_pSoundSource->IsPlaying();
    if (bResult == 0)
    {
        return m_pSoundSource->Play(m_resSound, RESTYPE_WAV, FALSE, FALSE, FALSE);
    }
    return bResult;
}
// PC 0x006EA5E0 GOG 0x006EA2A0
CSWBehaviorAttachSound::~CSWBehaviorAttachSound()
{
    if (m_pSoundSource != 0)
    {
        m_pSoundSource->Stop();
        delete m_pSoundSource;
        m_pSoundSource = 0;
    }
}
