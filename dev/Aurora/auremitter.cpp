#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "auremitter.h"
#include "aurmodel.h"
#include "aurscene.h"
#include "aurcamera.h"
#include "aurmaterial.h"
#include "aurwindmanager.h"
#include "aurvertexprog.h"
#include "Lti/Dx9_State.h"

int totalparticles = 0;
int totalemitters = 0;
int totalanimatedparticles = 0;
int totalrenderedparticles = 0;
int totaldeferedparticles = 0;
int enableemitters = 1;

void* PartEmitter::cm_pvParticlePoolBuffer = 0;
int PartEmitter::cm_nPoolSize = 0;
List<Particle*> PartEmitter::cm_lstDeadParticles;
List<Particle*> PartEmitter::cm_lstToBeDeletedParticles;

#define EMITTER_UNSET_COLOR_KEY_TIME 255.0f
#define EMITTER_INITIAL_ELAPSED_TIME 10000.0f
#define EMITTER_DEAD_PARTICLES_PER_EMITTER 50
#define EMITTER_MIN_DEAD_PARTICLES 100
#define EMITTER_MAX_DEAD_PARTICLES 1000
#define EMITTER_DEAD_POOL_SHRINK_SIZE 500

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

// PC 0x0062FA40
void Detonate(CAurObject* pObject, char* sEvent, void* pData, void* pUserData)
{
    static_cast<PartEmitter*>(pData)->m_bDetonated = 1;
}

// PC 0x0062FA50
unsigned char MdlNodeEmitter::IsAlwaysAnimating()
{
    unsigned char bbAlwaysAnimating = (unsigned char)m_EmitterFlags.m_bAlwaysAnimating;
    return bbAlwaysAnimating;
}

// PC 0x0062FA60
unsigned char MdlNodeEmitter::IsSortedAsRenderable()
{
    unsigned char bbSortedAsRenderable = (unsigned char)m_EmitterFlags.m_bSortedAsRenderable;
    return bbSortedAsRenderable;
}

// PC 0x0062FA70
unsigned char MdlNodeEmitter::IsSortedAsParticle()
{
    unsigned char bbSortedAsParticle = (unsigned char)m_EmitterFlags.m_bSortedAsParticle;
    return bbSortedAsParticle;
}

// PC 0x0062FA80
void MdlNodeEmitter::EnablePointToPoint()
{
    m_EmitterFlags.m_bPointToPoint = 1;
}

// PC 0x0062FA90
void MdlNodeEmitter::EnablePointToPointSel()
{
    m_EmitterFlags.m_bPointToPointSel = 1;
}

// PC 0x0062FAA0
void MdlNodeEmitter::EnableAffectedByWind()
{
    m_EmitterFlags.m_bAffectedByWind = 1;
}

// PC 0x0062FAB0
void MdlNodeEmitter::EnableTinted()
{
    m_EmitterFlags.m_bTinted = 1;
}

// PC 0x0062FAC0
void MdlNodeEmitter::EnableBouncing()
{
    m_EmitterFlags.m_bBouncing = 1;
}

// PC 0x0062FAD0
void MdlNodeEmitter::EnableRandom()
{
    m_EmitterFlags.m_bRandom = 1;
}

// PC 0x0062FAE0
void MdlNodeEmitter::EnableRandomOrder()
{
    m_EmitterFlags.m_bRandomOrder = 1;
}

// PC 0x0062FAF0
void MdlNodeEmitter::EnableInheriting()
{
    m_EmitterFlags.m_bInheriting = 1;
}

// PC 0x0062FB00
void MdlNodeEmitter::EnableInheritingLocal()
{
    m_EmitterFlags.m_bInheritingLocal = 1;
}

// PC 0x0062FB10
void MdlNodeEmitter::EnableInheritingPart()
{
    m_EmitterFlags.m_bInheritingPart = 1;
}

// PC 0x0062FB20
void MdlNodeEmitter::EnableInheritingVelocity()
{
    m_EmitterFlags.m_bInheritingVelocity = 1;
}

// PC 0x0062FB30
void MdlNodeEmitter::EnableSplat()
{
    m_EmitterFlags.m_bSplat = 1;
}

// PC 0x0062FB40
void MdlNodeEmitter::EnableDistortion()
{
    m_EmitterFlags.m_bDistortion = 1;
}

// PC 0x0062FB50
void MdlNodeEmitter::EnableAlwaysAnimating()
{
    m_EmitterFlags.m_bAlwaysAnimating = 1;
}

// PC 0x0062FB60
void MdlNodeEmitter::EnableSortedAsRenderable(bool bEnable)
{
    if (bEnable)
        m_EmitterFlags.m_bSortedAsRenderable = 1;
    else
        m_EmitterFlags.m_bSortedAsRenderable = 0;
}

// PC 0x0062FB80
void MdlNodeEmitter::EnableSortedAsParticle(bool bEnable)
{
    if (bEnable)
        m_EmitterFlags.m_bSortedAsParticle = 1;
    else
        m_EmitterFlags.m_bSortedAsParticle = 0;
}

// PC 0x0062FBA0
void PartEmitter::ResetDefaultValues()
{
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pNode;
    m_fAlphaStart = pNode->m_fAlphaStart;
    m_fAlphaMid = pNode->m_fAlphaMid;
    m_fAlphaEnd = pNode->m_fAlphaEnd;
    m_fXSizeStart = pNode->m_fXSizeStart;
    m_fXSizeMid = pNode->m_fXSizeMid;
    m_fXSizeEnd = pNode->m_fXSizeEnd;
    m_fYSizeStart = pNode->m_fYSizeStart;
    m_fYSizeMid = pNode->m_fYSizeMid;
    m_fYSizeEnd = pNode->m_fYSizeEnd;
    m_fPercentStart = pNode->m_fPercentStart;
    m_fPercentMid = pNode->m_fPercentMid;
    m_fPercentEnd = pNode->m_fPercentEnd;
    m_vColorStart = pNode->m_vColorStart;
    m_vColorMid = pNode->m_vColorMid;
    m_vColorEnd = pNode->m_vColorEnd;
    m_fFrameStart = pNode->m_fFrameStart;
    m_fFrameEnd = pNode->m_fFrameEnd;
    m_fBirthRate = pNode->m_fBirthRate;
    m_fBounceCoefficient = pNode->m_fBounceCoefficient;
    m_fCombineTime = pNode->m_fCombineTime;
    m_fDrag = pNode->m_fDrag;
    m_fFramesPerSecond = pNode->m_fFramesPerSecond;
    m_fMass = pNode->m_fMass;
    m_fGravity = pNode->m_fGravity;
    m_fLifeTime = pNode->m_fLifeTime;
    m_fPointToPointBezier2 = pNode->m_fPointToPointBezier2;
    m_fPointToPointBezier3 = pNode->m_fPointToPointBezier3;
    m_fParticleRotation = pNode->m_fParticleRotation;
    m_fVelocityRandom = pNode->m_fVelocityRandom;
    m_fSpread = pNode->m_fSpread;
    m_fThreshold = pNode->m_fThreshold;
    m_fVelocity = pNode->m_fVelocity;
    m_fXSize = pNode->m_fXSize;
    m_fYSize = pNode->m_fYSize;
    m_fBlurLength = pNode->m_fBlurLength;
    m_fLightningDelay = pNode->m_fLightningDelay;
    m_fLightningRadius = pNode->m_fLightningRadius;
    m_fLightningScale = pNode->m_fLightningScale;
    m_fLightningSubDivisions = pNode->m_fLightningSubDivisions;
    m_fLightningZigZag = pNode->m_fLightningZigZag;
    m_fBirthRateRandom = pNode->m_fBirthRateRandom;
    m_fTargetSize = pNode->m_fTargetSize;
    m_fNumControlPoints = pNode->m_fNumControlPoints;
    m_fControlPointRadius = pNode->m_fControlPointRadius;
    m_fControlPointDelay = pNode->m_fControlPointDelay;
    m_fTangentSpread = pNode->m_fTangentSpread;
    m_fTangentLength = pNode->m_fTangentLength;
    m_bDetonated = pNode->m_bDetonate;
    Part::ResetDefaultValues();
}

// PC 0x0062FE00
Particle::Particle(PartEmitter* pEmitter, float fTime)
{
    m_pEmitter = pEmitter;
    ++totalparticles;
}

// PC 0x0062FE70
void RotateForDeadSpace(float fDeadSpace, Quaternion& qOrientation, Vector& vDirection)
{
    float fAngle = acos(vDirection * qOrientation.ydir());
    float fLimit = HALF_PI - fDeadSpace;
    if (fAngle > fLimit)
    {
        qOrientation = Quaternion(cross(vDirection, qOrientation.ydir()), -(fAngle - fLimit + 0.01f)) *
                       qOrientation;
    }
}

// PC 0x00630010
void Particle::SetRandomDirection()
{
    float fSpread = m_pEmitter->m_fSpread;
    float fRotation = (float)rand() * (1.0f / 32768.0f);
    fRotation *= TWO_PI;
    float fCos = cos(fRotation);
    float fSin = sin(fRotation);
    Vector vAxis = fCos * m_pEmitter->m_vXAxis + fSin * m_pEmitter->m_vYAxis;
    float fAngle = (float)rand() * (1.0f / 32768.0f);
    fAngle *= fSpread;
    m_qOrientation = Quaternion(vAxis, fAngle) * m_qOrientation;

    float fDeadSpace = static_cast<MdlNodeEmitter*>(m_pEmitter->m_pNode)->m_fDeadSpace;
    if (fDeadSpace != 0.0f)
    {
        Vector vCameraDirection = normalize(m_vPosition - CurrentCamera->Gob::m_vPosition);
        RotateForDeadSpace(fDeadSpace, m_qOrientation, vCameraDirection);
    }
    m_vHeading = m_qOrientation.zdir();
}

// PC 0x00630260
void Particle::SetRandomPosition(float fWidth, float fHeight)
{
    float fX = ((float)rand() / 32767.0f - 0.5f) * fWidth;
    float fY = ((float)rand() / 32767.0f - 0.5f) * fHeight;
    m_vPosition = fX * 0.01f * m_pEmitter->m_vXAxis + m_pEmitter->m_vOrigin +
                  fY * 0.01f * m_pEmitter->m_vYAxis;
}

// PC 0x00630360
void Particle::inheritVelocity(float fTime)
{
    Quaternion& qOrientation = m_pEmitter->m_qLastOrientation;
    Vector vForward = qOrientation.zdir();
    Vector vTurn = m_pEmitter->m_vDirection - vForward;
    Vector vOffset = m_pEmitter->m_vOrigin - m_vPosition;
    float fScale;

    if (fTime > 0.0f)
    {
        fScale = 1.0f / fTime;
    }
    else
    {
        fScale = 0.01f;
    }

    float fDistance = vOffset * vOffset;
    Vector vSlide = vTurn * fDistance * fScale;
    Vector vStep = (m_pEmitter->m_vOrigin - m_pEmitter->m_vLastOrigin) * fScale;

    m_vDrift = vStep + vSlide;
    m_fSpeed = m_vDrift * m_vDrift;

    if (m_fSpeed != 0.0f)
    {
        m_vDrift *= 1.0f / m_fSpeed;
    }
    else
    {
        m_vDrift = Vector(0.0f, 0.0f, 0.0f);
    }
}

// PC 0x006305A0
ChunkyParticle::ChunkyParticle(PartEmitter* pEmitter, float fTime)
    : Particle(pEmitter, fTime)
{
    if (pEmitter != 0)
    {
        char* sChunkName = static_cast<MdlNodeEmitter*>(pEmitter->m_pNode)->m_sChunkName;
        if (sChunkName != 0)
        {
            m_pGob = static_cast<Gob*>(NewCAurObject(sChunkName, "", 0, 0, 0));
        }
        else
        {
            m_pGob = 0;
            sChunkName = "";
        }

        if (m_pGob == 0)
        {
            char sMessage[256];
            safesprintf(sMessage, sizeof(sMessage),
                        "Chunky particle model %s is missing (used by emitter %s on model %s).",
                        sChunkName, pEmitter->Name(), pEmitter->m_pNode->m_pModel->m_sName);
        }
    }
}

// PC 0x006306D0
ChunkyParticle::~ChunkyParticle()
{
    if (m_pGob != 0)
    {
        delete m_pGob;
        m_pGob = 0;
    }
}

// PC 0x00630730
void PartEmitter::OnStaticPartCreated()
{
    Initialize();
}

// PC 0x00630740
void PartEmitter::OnGobCreated()
{
    char sEvent[64];
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pNode;
    if (pNode->m_nDetonateCode >= 0)
        safesprintf(sEvent, sizeof(sEvent), "Detonate%d", pNode->m_nDetonateCode);
    else
        safesprintf(sEvent, sizeof(sEvent), "Detonate");
    m_pAurObject->RegisterStringCallBack(Detonate, sEvent, this, 10.0f, true);
    Initialize();
}

// PC 0x006307C0
int PartEmitter::GetRenderType(const char* sRender)
{
    if (strcmp(sRender, "Normal") == 0)
        return NORMAL;
    if (strcmp(sRender, "Billboard_to_World_Z") == 0)
        return WorldZ;
    if (strcmp(sRender, "Billboard_to_Local_Z") == 0)
        return LocalZ;
    if (strcmp(sRender, "Linked") == 0)
        return Linked;
    if (strcmp(sRender, "Aligned_to_World_Z") == 0)
        return Aligned;
    if (strcmp(sRender, "Aligned_to_Particle_Dir") == 0)
        return AlignedToParticleDir;
    if (strcmp(sRender, "Motion_Blur") == 0)
        return MotionBlurred;
    return InvalidRenderMode;
}

// PC 0x00630DA0
void PartEmitter::moveParticleInheritPart(Particle* pParticle)
{
    Vector vOffset = m_vInheritPosition - m_vLastInheritPosition;
    pParticle->m_vPosition += vOffset;
    pParticle->m_vOrigin += vOffset;
}

// PC 0x00630E10
void PartEmitter::moveParticleWind(Particle* pParticle, int& nCounter, Vector& vWind, float fTimeStep, bool& bChanged)
{
    nCounter += 10;
    if (nCounter / m_lstActive.m_nCount != 0)
    {
        vWind = currentscene->GetWindVector(pParticle->m_vPosition, fTimeStep);
        nCounter -= m_lstActive.m_nCount;
    }
    vWind *= fTimeStep;
    pParticle->m_vPosition += vWind;
}

// PC 0x00630ED0
int PartEmitter::GetNextParticleFrame(int nFrame)
{
    if (m_fFrameStart != m_fFrameEnd)
    {
        if (m_fFrameEnd < m_fFrameStart)
        {
            int nPrev = nFrame - 1;
            if (nPrev >= m_fFrameEnd)
                return nPrev;
        }
        else
        {
            int nNext = nFrame + 1;
            if (nNext <= m_fFrameEnd)
                return nNext;
        }
    }
    return -1;
}

// PC 0x00630F40
int PartEmitter::GetPreviousParticleFrame(int nFrame)
{
    if (m_fFrameStart != m_fFrameEnd)
    {
        if (m_fFrameEnd < m_fFrameStart)
        {
            int nNext = nFrame + 1;
            if (nNext <= m_fFrameStart)
                return nNext;
        }
        else
        {
            int nPrev = nFrame - 1;
            if (nPrev >= m_fFrameStart)
                return nPrev;
        }
    }
    return -1;
}

// PC 0x00632260
void PartEmitter::StartEmitterLayer()
{
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_COLOR);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_NORMAL);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_EMITTER, true, 0, 0, 0, 0);
}

// PC 0x00632310
void PartEmitter::StopEmitterLayer()
{
    Dx9State::SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_EMITTER, false, 0, 0, 0, 0);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_NORMAL);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_COLOR);
    D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::Enable(Aurora::ENABLE_LIGHTING);
}

// PC 0x00632960
void PartEmitter::chkRandom(Particle* pParticle)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pNode);

    if (pNode->IsRandom())
    {
        int nRange = abs((int)(m_fFrameEnd - m_fFrameStart) + 1);
        if (nRange != 0)
            pParticle->m_nFrame = (int)((float)(rand() % nRange) + m_fFrameStart);
    }
}

// PC 0x00632B20
RenderParticle::RenderParticle()
{
    m_bBoundsValid = false;
}

// PC 0x00632E80
void RenderParticle::ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum)
{
    vMinimum = m_vMinimum;
    vMaximum = m_vMaximum;
}

// PC 0x00632EC0
void RenderParticle::ISRRender(Scene* pScene)
{
    bool bRestore;
    PartEmitter::StartEmitterLayer();
    m_pEmitter->SetupRenderProperties(&bRestore);
    D3DRender::RenderObjectsVTCQuadUP(m_aVertices, 4);
    m_pEmitter->RestoreRenderProperties(bRestore);
    PartEmitter::StopEmitterLayer();
    ++totalrenderedparticles;
    ++countfaces;
}

// PC 0x00632F10
float RenderParticle::ISRGetDistance()
{
    return m_fDistance;
}

// PC 0x00632AB0
int PartEmitter::ISRIsEffect()
{
    return ((Model*)m_pNode->m_pModel)->m_Classification.m_bEmitterBounds;
}

// PC 0x00632AC0
float PartEmitter::ISRGetDistance()
{
    Vector vToEmitter = m_vOrigin - CurrentCamera->Gob::m_vPosition;

    return fabs(vToEmitter * CurrentCamera->GetLookDir());
}

// PC 0x006331B0
void Particle::initialize(PartEmitter* pEmitter, float fTime, float fScale)
{
    m_pEmitter = pEmitter;
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(pEmitter->m_pNode);

    if ((pEmitter->m_fXSize == 0.0f && pEmitter->m_fYSize == 0.0f) ||
        pEmitter->m_nRenderMode == PartEmitter::Linked)
    {
        m_vPosition = pEmitter->m_vOrigin;
    }
    else
    {
        SetRandomPosition(fScale * pEmitter->m_fXSize, fScale * pEmitter->m_fYSize);
    }
    m_vOrigin = m_vPosition;

    m_fRotation = (float)rand() * (1.0f / 32768.0f) * pNode->m_fInitialRandomRotation * DEG_TO_RAD;
    m_fSpeed = 0.0f;
    m_vDrift = Vector(0.0f, 0.0f, 0.0f);
    if (pNode->IsInheritingVelocity())
    {
        inheritVelocity(fTime);
    }

    m_qOrientation = m_pEmitter->m_qOrientation;
    if (m_pEmitter->m_fSpread != 0.0f)
    {
        SetRandomDirection();
    }
    m_vHeading = m_qOrientation.zdir();

    m_nFrame = (int)m_pEmitter->m_fFrameStart;
    m_fFrameStartAge = 0.0f;
    m_fFrameAge = 0.0f;

    float fVelocity = ((float)rand() / 32767.0f - 0.5f) * m_pEmitter->m_fVelocityRandom;
    m_vVelocity = m_vHeading * (fVelocity * 2.0f + m_pEmitter->m_fVelocity);
    m_bSettled = 0;
    m_fAge = 0.0f;
}

// PC 0x00633400
void ChunkyParticle::initialize(PartEmitter* pEmitter, float fTime, float fScale)
{
    Particle::initialize(pEmitter, fTime, 1.0f);

    if (m_pGob != 0)
    {
        m_pGob->AttachToScene(currentscene, 3);
        m_pGob->SetObjectScale(fScale, true);
        m_pGob->PlayAnimation("impact", 1.0f, 1, 0.0f, -1.0f, 0);
        m_pGob->SetPosition(m_vPosition);
        m_pGob->SetOrientation(Quaternion(m_vHeading, m_fRotation) * m_qOrientation);
    }
}

// PC 0x00633580
void PartEmitter::updateParticleFrame(float fTimeStep)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pNode);
    if (fTimeStep != 0.0f)
    {
        int nAdvance;
        int nFirst;
        int nLast;
        roundToInt(nFirst, m_fFrameStart);
        roundToInt(nLast, m_fFrameEnd);
        if (nLast != nFirst)
        {
            int nRange = abs(nLast - nFirst) + 1;
            bool bRandom = pNode->IsRandom() != 0;
            bool bRandomOrder = pNode->IsRandomOrder() != 0;
            for (int i = 0; i < m_lstActive.m_nCount; i++)
            {
                Particle* pParticle = m_lstActive[i];
                float fElapsed = pParticle->m_fAge - pParticle->m_fFrameAge;
                if (fElapsed >= fTimeStep)
                {
                    roundToInt(nAdvance, (float)floor(fElapsed / fTimeStep));
                    if (bRandomOrder)
                    {
                        if (m_fFrameStart < m_fFrameEnd)
                        {
                            pParticle->m_nFrame = nFirst + rand() % nRange;
                        }
                        else
                        {
                            pParticle->m_nFrame = nFirst - rand() % nRange;
                        }
                    }
                    else if (bRandom)
                    {
                        if (m_fFrameStart < m_fFrameEnd)
                        {
                            for (pParticle->m_nFrame += nAdvance; pParticle->m_nFrame > nLast;
                                 pParticle->m_nFrame -= nRange)
                            {
                            }
                        }
                        else
                        {
                            for (pParticle->m_nFrame -= nAdvance; pParticle->m_nFrame < nLast;
                                 pParticle->m_nFrame += nRange)
                            {
                            }
                        }
                    }
                    else if (m_fFrameStart < m_fFrameEnd)
                    {
                        nAdvance %= nLast;
                        pParticle->m_nFrame += nAdvance;
                    }
                    else
                    {
                        if (nAdvance >= pParticle->m_nFrame - nLast)
                        {
                            nAdvance = pParticle->m_nFrame - nLast;
                        }
                        pParticle->m_nFrame -= nAdvance;
                    }
                    float fAdvance = (float)nAdvance;
                    pParticle->m_fFrameStartAge = pParticle->m_fAge;
                    pParticle->m_fFrameAge += fAdvance * fTimeStep;
                }
            }
        }
    }
}

// PC 0x00633770
void LightningEmitter::CalculateRadius()
{
    if (m_pTarget == 0)
    {
        m_fRadius = 0.0f;
    }
    else
    {
        m_fRadius = magnitude(m_pTarget->GetPosition() - m_vOrigin);
        float fSize = m_fXSizeStart > m_fXSizeMid ? m_fXSizeStart : m_fXSizeMid;
        fSize = fSize > m_fXSizeEnd ? fSize : m_fXSizeEnd;
        fSize = fSize > m_fYSizeStart ? fSize : m_fYSizeStart;
        fSize = fSize > m_fYSizeMid ? fSize : m_fYSizeMid;
        fSize = fSize > m_fYSizeEnd ? fSize : m_fYSizeEnd;
        m_fRadius += fSize;
    }
}

// PC 0x00633840
void PartEmitter::CalculateRadius()
{
    if (m_lstActive.m_nCount == 0 && (m_fBirthRate == 0.0f || m_nUpdateMode == UPDATE_EXPLOSION) &&
        (m_nUpdateMode != UPDATE_EXPLOSION || m_bDetonated != 1))
    {
        m_fRadius = 0.0f;
        return;
    }

    float fLifeTime = m_fLifeTime;
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pNode);
    if (!(fLifeTime < 0.0f))
    {
        float fXSize = m_fXSize * 0.01f;
        float fYSize = m_fYSize * 0.01f;
        m_fRadius = fXSize > fYSize ? fXSize : fYSize;

        float fSpeed = m_fVelocity + m_fVelocityRandom;
        if (currentscene != 0)
        {
            fSpeed += magnitude(currentscene->m_pWindManager->GetGlobalWindNoPoint(m_vOrigin, 1.0f, false));
        }
        m_fRadius += (fabs(m_fMass * -9.81f) * fLifeTime * 0.5f + fSpeed) * fLifeTime;

        if (m_pTarget != 0)
        {
            m_fRadius += 2.0f * magnitude(m_pTarget->GetPosition() - m_vOrigin);
        }

        float fSize;
        if (pNode->m_sChunkName[0] != 0)
        {
            if (m_lstActive.m_nCount == 0)
            {
                goto Scale;
            }
            fSize = static_cast<ChunkyParticle*>(m_lstActive[0])->m_pGob->m_fReserved1E8;
        }
        else
        {
            fSize = m_fXSizeStart > m_fXSizeMid * 0.5f ? m_fXSizeStart : m_fXSizeMid * 0.5f;
            fSize = fSize > m_fXSizeEnd * 0.5f ? fSize : m_fXSizeEnd * 0.5f;
            fSize = fSize > m_fYSizeStart * 0.5f ? fSize : m_fYSizeStart * 0.5f;
            fSize = fSize > m_fYSizeMid * 0.5f ? fSize : m_fYSizeMid * 0.5f;
            fSize = fSize > m_fYSizeEnd * 0.5f ? fSize : m_fYSizeEnd * 0.5f;
        }
        m_fRadius += fSize;
Scale:
        m_fRadius *= 1.25;
        if (!(m_fRadius < 0.0f))
        {
            return;
        }
    }
    m_fRadius = 100.0f;
}

// PC 0x00633FB0
Particle* PartEmitter::GetNewParticle(float fTime, float fObjectScale)
{
    Particle* pParticle;
    float fScale = 1.0f;
    if (static_cast<MdlNodeEmitter*>(m_pNode)->m_sChunkName[0] != 0)
    {
        fScale = m_fXSizeStart;
        pParticle = new ChunkyParticle(this, fTime);
    }
    else if (cm_lstDeadParticles.m_nCount > 0)
    {
        pParticle = cm_lstDeadParticles[--cm_lstDeadParticles.m_nCount];
    }
    else
    {
        pParticle = new Particle(this, fTime);
    }

    if (pParticle != 0)
    {
        pParticle->initialize(this, fTime, fScale);
        chkRandom(pParticle);
    }
    return pParticle;
}

// PC 0x00634090
void PartEmitter::UpdateParticleOldPositions(float fTimeStep)
{
    if (m_nRenderMode == MotionBlurred)
    {
        float fBlend = 1.0f - (float)pow(2.0, (double)(m_fBlurLength * -0.5f));
        float fKeep = 1.0f - fBlend;
        for (int i = 0; i < m_lstActive.m_nCount; i++)
        {
            Particle* pParticle = m_lstActive[i];
            pParticle->m_vOrigin = pParticle->m_vOrigin * fBlend + pParticle->m_vPosition * fKeep;
        }
    }
}

// PC 0x006351B0
void PartEmitter::ClearDeadPool()
{
    while (cm_lstToBeDeletedParticles.m_nCount)
    {
        delete cm_lstToBeDeletedParticles[cm_lstToBeDeletedParticles.m_nCount - 1];
        cm_lstToBeDeletedParticles.m_nCount--;
    }
}

// PC 0x006351F0
void PartEmitter::DoPreRendering(Scene* pScene, float fTimeStep)
{
    if (enableemitters)
    {
        Gob* pGob = m_pAurObject;
        if (pScene->IsAnimating())
        {
            fTimeStep = fTimeStep < 0.1f ? fTimeStep : 0.1f;
            float fSpeed;
            if (pGob != 0)
            {
                fSpeed = pGob->GetAnimationSpeed() * pGob->GetBaseAnimationSpeed();
            }
            else
            {
                fSpeed = pScene->GetEnvironmentSpeed();
            }
            AnimateParticles(fTimeStep * fSpeed);
        }
    }
}

// PC 0x00635810
void PartEmitter::AddDeadParticle(Particle* pParticle)
{
    if (pParticle == 0)
        return;

    if (pParticle->AsChunkyParticle())
        cm_lstToBeDeletedParticles.Add(pParticle);
    else
        cm_lstDeadParticles.Add(pParticle);

    int nMaxDead = EMITTER_DEAD_PARTICLES_PER_EMITTER * totalemitters;
    if (nMaxDead < EMITTER_MIN_DEAD_PARTICLES)
        nMaxDead = EMITTER_MIN_DEAD_PARTICLES;
    else if (nMaxDead > EMITTER_MAX_DEAD_PARTICLES)
        nMaxDead = EMITTER_MAX_DEAD_PARTICLES;

    if (nMaxDead < cm_lstDeadParticles.m_nCount)
    {
        for (int i = nMaxDead; i < cm_lstDeadParticles.m_nCount; i++)
            delete cm_lstDeadParticles[i];
        cm_lstDeadParticles.m_nCount = nMaxDead;
    }

    if (cm_lstDeadParticles.m_nAllocated >= EMITTER_DEAD_POOL_SHRINK_SIZE &&
        cm_lstDeadParticles.m_nAllocated >= 4 * cm_lstDeadParticles.m_nCount)
    {
        int nAllocated = 2 * cm_lstDeadParticles.m_nCount;
        if (nAllocated < 0)
            nAllocated = 0;
        if (cm_lstDeadParticles.m_nCount > nAllocated)
            cm_lstDeadParticles.m_nCount = nAllocated;
        cm_lstDeadParticles.allocate(nAllocated);
    }
}

// PC 0x00635950
void PartEmitter::CleanDeadParticles()
{
    int i;
    for (i = 0; i < cm_lstDeadParticles.m_nCount; i++)
        delete cm_lstDeadParticles[i];
    cm_lstDeadParticles.allocate(0);
    cm_lstDeadParticles.m_nCount = 0;
    for (i = 0; i < cm_lstToBeDeletedParticles.m_nCount; i++)
        delete cm_lstToBeDeletedParticles[i];
    cm_lstToBeDeletedParticles.allocate(0);
    cm_lstToBeDeletedParticles.m_nCount = 0;
}

// PC 0x00636C90
void ExplosionEmitter::Update(float fTimeStep)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pNode);
    int nParticles = (int)m_fBirthRate;
    float fScale;
    if (m_pAurObject != 0)
    {
        fScale = m_pAurObject->m_fScale;
    }
    else
    {
        fScale = 1.0f;
    }

    AgeParticles(fTimeStep);

    if (nParticles != 0 && m_bDetonated)
    {
        if (pNode->m_fBlastRadius != 0.0f)
        {
            Vector vPosition;
            Quaternion qOrientation;
            GetWorld(vPosition, qOrientation);
            currentscene->m_pWindManager->AddPointSourceWind(vPosition, pNode->m_fBlastRadius,
                                                             pNode->m_fBlastLength, 1.0f);
        }

        for (int i = 0; i < nParticles; i++)
        {
            Particle* pParticle = GetNewParticle(fTimeStep, fScale);
            if (pParticle != 0)
            {
                m_lstActive.Add(pParticle);
            }
        }
    }
    m_bDetonated = 0;
}

// PC 0x0063A0E0
void SetEmitterTarget(CAurObject* pObject, AuroraEvent nEvent, void* pData, void* pExtra)
{
    PartEmitter* pEmitter = (PartEmitter*)pData;
    for (int i = 0; i < pEmitter->m_lstChildren.m_nCount; i++)
    {
        if (pEmitter->m_lstChildren[i]->AsPartReference() != 0)
        {
            pEmitter->m_pTarget = pEmitter->m_lstChildren[i]->AsPartReference()->m_pReferenceObject;
            pEmitter->CalculateRadius();
            return;
        }
    }
    pEmitter->m_pAurObject->DeregisterIDCallback(pEmitter->m_pEmitterTargetCallback);
}

// PC 0x0063A1C0
PartEmitter::PartEmitter(MdlNode* pNode)
    : Part(pNode)
{
    m_fPercentStart = EMITTER_UNSET_COLOR_KEY_TIME;
    m_fPercentMid = EMITTER_UNSET_COLOR_KEY_TIME;
    m_fPercentEnd = EMITTER_UNSET_COLOR_KEY_TIME;
    m_fAlphaStart = 0.0f;
    m_fAlphaMid = 0.0f;
    m_fAlphaEnd = 0.0f;
    m_fXSizeStart = 0.0f;
    m_fXSizeMid = 0.0f;
    m_fXSizeEnd = 0.0f;
    m_fYSizeStart = 0.0f;
    m_fYSizeMid = 0.0f;
    m_fYSizeEnd = 0.0f;
    m_fFrameStart = 0.0f;
    m_fFrameEnd = 0.0f;
    m_fBirthRate = 0.0f;
    m_fBounceCoefficient = 0.0f;
    m_fCombineTime = 0.0f;
    m_fDrag = 0.0f;
    m_fFramesPerSecond = 0.0f;
    m_fMass = 0.0f;
    m_fGravity = 0.0f;
    m_fLifeTime = 0.0f;
    m_fPointToPointBezier2 = 0.0f;
    m_fPointToPointBezier3 = 0.0f;
    m_fParticleRotation = 0.0f;
    m_fVelocityRandom = 0.0f;
    m_fSpread = 0.0f;
    m_fThreshold = 0.0f;
    m_fVelocity = 0.0f;
    m_fXSize = 0.0f;
    m_fYSize = 0.0f;
    m_fBlurLength = 1.0f;
    m_fLightningDelay = 0.0f;
    m_fLightningRadius = 0.0f;
    m_fLightningScale = 0.0f;
    m_fLightningSubDivisions = 0.0f;
    m_fLightningZigZag = 0.0f;
    m_fBirthRateRandom = 0.0f;
    m_fTargetSize = 0.0f;
    m_fNumControlPoints = 1.0f;
    m_fControlPointRadius = 0.0f;
    m_fControlPointDelay = 0.0f;
    m_fTangentSpread = 0.0f;
    m_fTangentLength = 0.0f;
    m_bDetonated = false;
    m_fLightningElapsed = EMITTER_INITIAL_ELAPSED_TIME;
    m_fControlPointElapsed = EMITTER_INITIAL_ELAPSED_TIME;
    m_fRadius = 1.0f;
    m_pTarget = 0;
    m_pWindManager = 0;
    m_pHitInfo = &g_EmitterHitInfo;
    totalemitters++;
    if (cm_pvParticlePoolBuffer == 0)
        cm_pvParticlePoolBuffer = new ParticlePoolSlot[cm_nPoolSize];
}

// PC 0x0063A510
PartEmitter::~PartEmitter()
{
    for (int i = m_lstActive.m_nCount - 1; i >= 0; i--)
    {
        Particle* pParticle = m_lstActive[i];
        m_lstActive.DelIndex(i);
        delete pParticle;
    }
    if (m_pWindManager != 0)
        m_pWindManager->DeregisterWindyEmitter(this);
    m_EmitterMaterial.ClearTextures();
    if (--totalemitters == 0 && cm_pvParticlePoolBuffer != 0)
    {
        delete[] (ParticlePoolSlot*)cm_pvParticlePoolBuffer;
        cm_pvParticlePoolBuffer = 0;
    }
}

// PC 0x0063A700
void PartEmitter::Initialize()
{
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pNode;
    m_nRenderMode = GetRenderType(pNode->m_sRender);
    m_bStarted = 0;
    if (pNode->m_EmitterFlags.m_bPointToPoint)
    {
        if (m_pAurObject != 0)
            m_pEmitterTargetCallback = m_pAurObject->RegisterIDCallBack(
                SetEmitterTarget, AURORA_EVENT_EMITTER_TARGET, this, 10.0f, true);
    }

    if (stricmp(pNode->m_sBlend, "Normal") == 0)
        m_nBlendMode = BLEND_NORMAL;
    else if (stricmp(pNode->m_sBlend, "PunchThrough") == 0 ||
             stricmp(pNode->m_sBlend, "Punch-Through") == 0)
        m_nBlendMode = BLEND_PUNCH_THROUGH;
    else
        m_nBlendMode = BLEND_OTHER;

    m_EmitterMaterial.InitializeTextures(pNode->m_sTexture, 0, 0, 0);
    m_fLightningElapsed = EMITTER_INITIAL_ELAPSED_TIME;
    m_fControlPointElapsed = EMITTER_INITIAL_ELAPSED_TIME;
    m_vSpawnRemainder = Vector(0.0f, 0.0f, 0.0f);
    m_fBirthElapsed = 0.0f;
    CalculateRadius();
    m_vLastOrigin = m_vOrigin;
    m_qLastOrientation = m_qOrientation;
}

// PC 0x0063CC20
void PartEmitter::RenderFunc()
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pNode);
    if (pNode->m_EmitterFlags.m_bPointToPoint && m_pTarget == 0)
    {
        return;
    }

    if (pNode->m_sChunkName[0] != 0)
    {
        for (int i = 0; i < m_lstActive.m_nCount; i++)
        {
            ChunkyParticle* pParticle = static_cast<ChunkyParticle*>(m_lstActive[i]);
            if (pParticle->m_pGob != 0)
            {
                pParticle->m_pGob->SetPosition(pParticle->m_vPosition);
                if (m_fParticleRotation != 0.0f && pParticle->m_bSettled == 0)
                {
                    pParticle->m_pGob->SetOrientation(Quaternion(pParticle->m_vHeading, pParticle->m_fRotation) *
                                                      pParticle->m_qOrientation);
                }
            }
        }
    }
    else if (m_nRenderMode == Linked)
    {
        LightningEmitter* pLightning = AsLightningEmitter();
        if (pLightning != 0)
        {
            if (m_pTarget == 0)
            {
                return;
            }
            for (int i = 0; i < pLightning->m_nBranches; i++)
            {
                pLightning->m_lstBranches[i]->RenderLinked();
            }
        }
        RenderLinked();
    }
    else if (m_nRenderMode == MotionBlurred)
    {
        RenderMotionBlurred();
    }
    else
    {
        RenderStandard();
    }
}

// PC 0x0063CE90
void PartEmitter::ISRRender(Scene* pScene)
{
    VertexProgram::SetCacheDirty();
    if (enablerender && enableemitters)
    {
        StartEmitterLayer();
        RenderFunc();
        StopEmitterLayer();
    }
}

// PC 0x0063C510
ExplosionEmitter::ExplosionEmitter(MdlNode* pNode)
    : PartEmitter(pNode)
{
    m_nUpdateMode = UPDATE_EXPLOSION;
}

// PC 0x0063C540
SingleEmitter::SingleEmitter(MdlNode* pNode)
    : PartEmitter(pNode)
{
    m_nUpdateMode = UPDATE_SINGLE;
}

// PC 0x0063C570
LightningEmitter::LightningEmitter(MdlNode* pNode)
    : PartEmitter(pNode)
{
    m_fLightningScale = 0.0f;
    m_nBranches = 0;
    m_bBranch = 0;
    m_nUpdateMode = UPDATE_LIGHTNING;
}

// PC 0x0063C6A0
LightningEmitter::~LightningEmitter()
{
    for (int i = 0; i < m_lstBranches.m_nCount; i++)
    {
        delete (CAurObject*)m_lstBranches[i]->m_pTarget;
        delete m_lstBranches[i];
    }
}

// PC 0x0063C7D0
void LightningEmitter::InitializeBranch()
{
    PartEmitter::ResetDefaultValues();
    PartEmitter::Initialize();
    m_lstControlPoints.SetSize(2);
    m_lstNextPoints.SetSize(2);
    m_lstTangents.SetSize(2);
    m_lstPreviousPoints.SetSize(2);
    m_lstBranches.SetSize(0);
    m_lstBranchIndices.SetSize(0);
    m_nBranches = 0;
    m_bBranch = 1;
    m_pTarget = new Gob("_AUR_lightningbranch");
    m_fYSize = 0.0f;
    m_fXSize = 0.0f;
    m_fTargetSize = 0.0f;
    m_fLightningElapsed = m_fLightningDelay;
    m_fControlPointElapsed = m_fControlPointDelay;
}

// PC 0x0063C970
void LightningEmitter::Initialize()
{
    PartEmitter::Initialize();
    m_fLifeTime = 1.0f;
    if (m_pAurObject != 0)
    {
        m_pEmitterTargetCallback = m_pAurObject->RegisterIDCallBack(SetEmitterTarget, AURORA_EVENT_EMITTER_TARGET,
                                                                    this, 10.0f, true);
    }

    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pNode);
    m_lstBranches.SetSize(pNode->m_nNumBranches);
    m_lstBranchIndices.SetSize(pNode->m_nNumBranches);
    m_lstControlPoints.SetSize(0);
    m_lstPreviousPoints.SetSize(0);
    m_lstNextPoints.SetSize(0);
    m_lstTangents.SetSize(0);
    m_fControlPointElapsed = m_fControlPointDelay + 1.0f;
    for (int i = 0; i < pNode->m_nNumBranches; i++)
    {
        m_lstBranches[i] = new LightningEmitter(m_pNode);
        m_lstBranches[i]->InitializeBranch();
    }
}

// PC 0x0063CAC0
Part* MdlNodeEmitter::InternalCreateInstance()
{
    PartEmitter* pEmitter;
    if (strcmp(m_sUpdate, "Fountain") == 0)
        pEmitter = new FountainEmitter(this);
    else if (strcmp(m_sUpdate, "Explosion") == 0)
        pEmitter = new ExplosionEmitter(this);
    else if (strcmp(m_sUpdate, "Single") == 0)
        pEmitter = new SingleEmitter(this);
    else
        pEmitter = new LightningEmitter(this);
    pEmitter->ResetDefaultValues();
    return pEmitter;
}

CHitInfo g_EmitterHitInfo(1, 0);

void PartEmitter::DoPostRendering()
{
}
