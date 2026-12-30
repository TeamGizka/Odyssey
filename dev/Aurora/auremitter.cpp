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
#include "aurdraw.h"
#include "aurrenderdx.h"
#include "aurvertexprog.h"
#include "Lti\Dx9_State.h"
#pragma inline_recursion(on)
#pragma inline_depth(10)
extern bool g_LogRenderPaths;
extern bool g_bNeedDistortion;

int totalparticles = 0;
int totalanimatedparticles = 0;
int totalrenderedparticles = 0;
int totalemitters = 0;
int totaldeferedparticles = 0;
int totalfountainemitters = 0;
int totalexplosionemitters = 0;
int totalsingleemitters = 0;
int totallightningemitters = 0;

void* PartEmitter::cm_pvParticlePoolBuffer = NULL;
unsigned int PartEmitter::cm_nPoolSize = 1000;
List<Particle*> PartEmitter::cm_lstToBeDeletedParticles;
List<Particle*> PartEmitter::cm_lstDeadParticles;

#define EMITTER_UNSET_COLOR_KEY_TIME 255.0f
#define EMITTER_INITIAL_ELAPSED_TIME 10000.0f
#define EMITTER_DEAD_PARTICLES_PER_EMITTER 50
#define EMITTER_MIN_DEAD_PARTICLES 100
#define EMITTER_MAX_DEAD_PARTICLES 1000
#define EMITTER_DEAD_POOL_SHRINK_SIZE 500
const float EMITTER_BOUNCE_FRICTION = 0.75f;
const float EMITTER_SETTLED_SPEED_SQUARED = 0.5f;
#define EMITTER_SETTLED_OFFSET 0.02f
#define EMITTER_MAX_RENDERED_PARTICLES 2000
#define LINKED_PLANE_TOLERANCE 0.001f
#define LINKED_SIDE_OFFSET 0.01f
#define LINKED_MIN_LENGTH 0.001f
#define BLURRED_MIN_LENGTH 0.0000001f
#define EMITTER_FULL_TURN 6.2831855f

// A branch leaves the bolt at up to 45 degrees
#define LIGHTNING_BRANCH_TILT 0.7853982f
#define LIGHTNING_POSITION_TOLERANCE 0.001f
#define LIGHTNING_MOVE_TOLERANCE 0.1
extern int countfaces;
extern int enableshadows;
#define MIN_BIRTH_DISTANCE_SQUARED 2.25f

// Packs four floats from 0 to 1 into a vertex color
static DWORD RGBAFloatToIntSSE(float fRed, float fGreen, float fBlue, float fAlpha)
{
    static const float fTwoFiveFive = 255.0f;
    DWORD nColor;
    __asm
    {
        movss xmm0, fRed
        mulss xmm0, fTwoFiveFive
        movss xmm1, fGreen
        mulss xmm1, fTwoFiveFive
        movss xmm2, fBlue
        mulss xmm2, fTwoFiveFive
        movss xmm3, fAlpha
        mulss xmm3, fTwoFiveFive
        cvttss2si eax, xmm0
        cvttss2si ebx, xmm1
        cvttss2si ecx, xmm2
        cvttss2si edx, xmm3
        shl ebx, 8
        shl eax, 16
        shl edx, 24
        or eax, ebx
        or ecx, edx
        or eax, ecx
        mov nColor, eax
    }
    return nColor;
}

// The alpha of the object the emitter hangs on, or 1 when it has none
static float GetObjectAlpha(CAurObject* pObject)
{
    float fAlpha = 1.0f;
    if (pObject)
        fAlpha = ((Gob*)pObject)->GetTotalAlpha();
    return fAlpha;
}

float GetAdjustedBirthRate(float fBirthRate, float fCameraDistanceSquared)
{
    if (fCameraDistanceSquared < MIN_BIRTH_DISTANCE_SQUARED)
    {
        return 0.0f;
    }

    if (enableshadows == 0)
    {
        fBirthRate *= 0.5f;
    }

    return fBirthRate;
}

bool PartEmitter::IsRenderable()
{
    return true;
}

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

// PC 0x0063A0E0
void SetEmitterTarget(CAurObject* pObject, AuroraEvent nEvent, void* pData, void* pExtra)
{
    PartEmitter* pEmitter = (PartEmitter*)pData;
    for (int i = 0; i < pEmitter->m_lstChildren.m_nCount; i++)
    {
        if (pEmitter->m_lstChildren[i]->AsPartReference() != NULL)
        {
            pEmitter->m_pTarget = pEmitter->m_lstChildren[i]->AsPartReference()->m_pReferenceObject;
            pEmitter->CalculateRadius();
            return;
        }
    }
    pEmitter->m_pAurObject->DeregisterIDCallback(pEmitter->m_pEmitterTargetCallback);
}

// PC 0x0062FA40
void Detonate(CAurObject* pObject, char* sEvent, void* pData, void* pUserData)
{
    static_cast<PartEmitter*>(pData)->m_bDetonated = true;
}

unsigned char MdlNodeEmitter::IsPointToPoint()
{
    unsigned char bbPointToPoint = (unsigned char)m_EmitterFlags.m_bPointToPoint;
    return bbPointToPoint;
}

unsigned char MdlNodeEmitter::IsPointToPointSel()
{
    unsigned char bbPointToPointSel = (unsigned char)m_EmitterFlags.m_bPointToPointSel;
    return bbPointToPointSel;
}

unsigned char MdlNodeEmitter::IsAffectedByWind()
{
    unsigned char bbAffectedByWind = (unsigned char)m_EmitterFlags.m_bAffectedByWind;
    return bbAffectedByWind;
}

unsigned char MdlNodeEmitter::IsTinted()
{
    unsigned char bbTinted = (unsigned char)m_EmitterFlags.m_bTinted;
    return bbTinted;
}

unsigned char MdlNodeEmitter::IsBouncing()
{
    unsigned char bbBouncing = (unsigned char)m_EmitterFlags.m_bBouncing;
    return bbBouncing;
}

unsigned char MdlNodeEmitter::IsInheriting()
{
    unsigned char bbInheriting = (unsigned char)m_EmitterFlags.m_bInheriting;
    return bbInheriting;
}

bool PartEmitter::IsInheritingLocal()
{
    return m_pAurObject != NULL && static_cast<MdlNodeEmitter*>(m_pMdlNode)->IsNodeInheritingLocal();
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
void MdlNodeEmitter::EnableRandomStart()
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

// PC 0x0062FBA0
void PartEmitter::ResetDefaultValues()
{
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pMdlNode;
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
    totalparticles++;
}

// PC 0x0062FE60
Particle::~Particle()
{
    --totalparticles;
}

// PC 0x006331B0
void Particle::initialize(PartEmitter* pEmitter, float fTime, float fScale)
{
    m_pEmitter = pEmitter;
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(pEmitter->m_pMdlNode);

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

    m_fRotation = pNode->m_fInitialRandomRotation * DEG_TO_RAD * (((float)rand()) / 32768.0f);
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

    m_vVelocity = m_vHeading * ((((float)rand() / 32767.0f - 0.5f) * m_pEmitter->m_fVelocityRandom) * 2.0f + m_pEmitter->m_fVelocity);
    m_bSettled = false;
    m_fAge = 0.0f;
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
    Vector vAxis = m_pEmitter->m_vXAxis * fCos + m_pEmitter->m_vYAxis * fSin;
    float fAngle = (float)rand() * (1.0f / 32768.0f);
    fAngle *= fSpread;
    Quaternion qNewOrientation;
    qNewOrientation = Quaternion(vAxis, fAngle) * m_qOrientation;
    m_qOrientation = qNewOrientation;

    Quaternion& qOrientation = m_qOrientation;
    float fDeadSpace = static_cast<MdlNodeEmitter*>(m_pEmitter->m_pMdlNode)->m_fDeadSpace;
    if (fDeadSpace != 0.0f)
    {
        Vector vCameraDirection = normalize(m_vPosition - CurrentCamera->Gob::m_vPosition);
        RotateForDeadSpace(fDeadSpace, qOrientation, vCameraDirection);
    }
    m_vHeading = qOrientation.zdir();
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
    Vector vForward = m_pEmitter->m_qLastOrientation.zdir();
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

    vTurn = vTurn * fDistance * fScale;
    Vector vStep = (m_pEmitter->m_vOrigin - m_pEmitter->m_vLastOrigin) * fScale;

    m_vDrift = vStep + vTurn;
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
    if (pEmitter != NULL)
    {
        char* sChunkName = static_cast<MdlNodeEmitter*>(pEmitter->m_pMdlNode)->m_sChunkName;
        if (sChunkName != NULL)
        {
            m_pGob = static_cast<Gob*>(NewCAurObject(sChunkName, "", NULL, NULL, NULL));
        }
        else
        {
            m_pGob = NULL;
            sChunkName = "";
        }

        if (m_pGob == NULL)
        {
            char sMessage[256];
            safesprintf(sMessage, sizeof(sMessage),
                        "Chunky particle model %s is missing (used by emitter %s on model %s).",
                        sChunkName, pEmitter->Name(), pEmitter->m_pMdlNode->m_pModel->m_sName);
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

// PC 0x00633400
void ChunkyParticle::initialize(PartEmitter* pEmitter, float fTime, float fScale)
{
    Particle::initialize(pEmitter, fTime, 1.0f);

    if (m_pGob != NULL)
    {
        m_pGob->AttachToScene(currentscene, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
        m_pGob->SetObjectScale(fScale, true);
        m_pGob->PlayAnimation("impact", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
        m_pGob->SetPosition(m_vPosition);
        m_pGob->SetOrientation(Quaternion(m_vHeading, m_fRotation) * m_qOrientation);
    }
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
    if (cm_pvParticlePoolBuffer == NULL)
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

// PC 0x00630730
void PartEmitter::OnStaticPartCreated()
{
    Initialize();
}
// PC 0x00630740
void PartEmitter::OnGobCreated()
{
    char sEvent[64];
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pMdlNode;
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

// PC 0x0063A700
void PartEmitter::Initialize()
{
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pMdlNode;
    m_nRenderMode = GetRenderType(pNode->m_sRender);
    m_bStarted = false;
    if (pNode->m_EmitterFlags.m_bPointToPoint)
    {
        if (m_pAurObject != NULL)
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

    m_EmitterMaterial.InitializeTextures(pNode->m_sTexture, NULL, NULL, NULL);
    m_fLightningElapsed = EMITTER_INITIAL_ELAPSED_TIME;
    m_fControlPointElapsed = EMITTER_INITIAL_ELAPSED_TIME;
    m_vSpawnRemainder = Vector(0.0f, 0.0f, 0.0f);
    m_fBirthElapsed = 0.0f;
    CalculateRadius();
    m_vLastOrigin = m_vOrigin;
    m_qLastOrientation = m_qOrientation;
}

// PC 0x00630880
void PartEmitter::moveParticleInherit(Particle* pParticle)
{
    Quaternion qRotation = m_qOrientation * -m_qLastOrientation;
    pParticle->m_vOrigin = qRotation * (pParticle->m_vOrigin - m_vLastOrigin) + m_vOrigin;
    pParticle->m_vPosition = qRotation * (pParticle->m_vPosition - m_vLastOrigin) + m_vOrigin;
    pParticle->m_vVelocity = qRotation * pParticle->m_vVelocity;
}

void PartEmitter::moveParticleInheritLocal(Particle* pParticle)
{
    Vector vOffset = m_vInheritPosition - m_vLastInheritPosition;
    pParticle->m_vPosition += vOffset;
    pParticle->m_vOrigin += vOffset;
}
// PC 0x00630DA0
void PartEmitter::moveParticleInheritPart(Particle* pParticle)
{
    Vector vOffset = m_vInheritPosition - m_vLastInheritPosition;
    pParticle->m_vPosition += vOffset;
    pParticle->m_vOrigin += vOffset;
}

void PartEmitter::moveParticleInheritNone(Particle* pParticle)
{
}
extern const int oldwind;
// PC 0x00630E10
void PartEmitter::moveParticleWind(Particle* pParticle, int& nCounter, Vector& vWind, float fTimeStep, bool& bChanged)
{
    nCounter += 10;
    if (nCounter / m_lstActive.m_nCount != 0)
    {
        vWind = currentscene->GetWindVector(pParticle->m_vPosition, fTimeStep);
        nCounter -= m_lstActive.m_nCount;
    }
    if (!oldwind)
    {
        vWind *= fTimeStep;
    }
    pParticle->m_vPosition += vWind;
}

// PC 0x00635390
void PartEmitter::moveParticleBounce(Particle* pParticle, const Vector& vStart, float fTimeStep, bool& bHidden)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    Vector vHit;
    m_pHitInfo->ClearOutput();
    m_pHitInfo->m_lIgnoreObjects.m_nCount = 0;
    m_pHitInfo->ClearMaterialRequirements();
    m_pHitInfo->SetMaterialRequirement(AURORA_FACE_MATERIAL_CAMERA, false);
    if (pNode->m_sChunkName[0] != 0)
    {
        Gob* pGob = static_cast<ChunkyParticle*>(pParticle)->m_pGob;
        if (pGob != NULL)
        {
            m_pHitInfo->m_lIgnoreObjects.Add(pGob);
        }
    }

    if (currentscene->HitCheck(vStart, pParticle->m_vPosition, &vHit, m_pHitInfo))
    {
        float fDistance = magnitude(pParticle->m_vPosition - vStart);
        float fHitDistance = magnitude(vHit - vStart);
        if (fDistance > 0.0f && fTimeStep > 0.0f)
        {
            float fFraction = fHitDistance / fDistance;
            Vector vVelocity = (pParticle->m_vPosition - vStart) / fTimeStep;
            pParticle->m_vVelocity = (pParticle->m_vVelocity - vVelocity) * fFraction + vVelocity;
        }
        pParticle->m_vPosition = vHit;
        bool bSettle = true;
        if (m_fBounceCoefficient != 0.0f)
        {
            Vector vNormal = (m_pHitInfo->m_vOutputNormal * pParticle->m_vVelocity) * m_pHitInfo->m_vOutputNormal;
            Vector vBounce = vNormal * -m_fBounceCoefficient;
            Vector vTangent = pParticle->m_vVelocity - vNormal;
            pParticle->m_vVelocity = vTangent * EMITTER_BOUNCE_FRICTION + vBounce;
            bSettle = pParticle->m_vVelocity * pParticle->m_vVelocity < EMITTER_SETTLED_SPEED_SQUARED;
        }
        if (bSettle)
        {
            pParticle->m_bSettled = true;
            pParticle->m_vVelocity = Vector(0.0f, 0.0f, 0.0f);
            pParticle->m_qOrientation = RotationArc(Vector(0.0f, 0.0f, 1.0f), m_pHitInfo->m_vOutputNormal);
            pParticle->m_vHeading = m_pHitInfo->m_vOutputNormal;
            pParticle->m_vPosition += m_pHitInfo->m_vOutputNormal * EMITTER_SETTLED_OFFSET;
            if (!AurGetFaceMaterialFlag(m_pHitInfo->m_nOutputMaterial, AURORA_FACE_MATERIAL_WALKABLE))
            {
                bHidden = true;
            }
        }
    }
}

void PartEmitter::MoveFunc(float fTimeStep)
{
    List<int> lstDead;
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    if (pNode->IsPointToPoint())
    {
        if (m_pTarget == 0)
        {
            return;
        }
        if (pNode->IsPointToPointSel())
        {
            moveParticlesP2PBezier(fTimeStep, lstDead);
        }
        else
        {
            moveParticlesP2PGrav(fTimeStep, lstDead);
        }
    }
    else
    {
        moveParticlesStandard(fTimeStep, lstDead);
    }
    for (int i = lstDead.GetSize() - 1; i >= 0; i--)
    {
        int nParticle = lstDead[i];
        AddDeadParticle(m_lstActive[nParticle]);
        m_lstActive.DelIndex(nParticle);
    }
}

void PartEmitter::moveParticlesP2PBezier(float fTimeStep, List<int>& lstDead)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    Vector vPrevious;
    Vector vWind(0.0f, 0.0f, 0.0f);
    unsigned char bBouncing = pNode->IsBouncing();
    unsigned char bAffectedByWind = pNode->IsAffectedByWind();
    int nWindCounter = m_lstActive.GetSize();

    void (PartEmitter::*pfnInherit)(Particle*);
    if (pNode->IsInheriting())
    {
        pfnInherit = &PartEmitter::moveParticleInherit;
    }
    else if (pNode->IsNodeInheritingLocal() && m_pAurObject != NULL)
    {
        pfnInherit = &PartEmitter::moveParticleInheritLocal;
    }
    else if (pNode->IsInheritingPart())
    {
        pfnInherit = &PartEmitter::moveParticleInheritPart;
    }
    else
    {
        pfnInherit = &PartEmitter::moveParticleInheritNone;
    }

    Vector vTarget = m_pTarget->GetPosition();
    if (m_fTargetSize != 0.0f)
    {
        Vector vRandom;
        vRandom.m_fX = ((float)rand() / 32767.0f - 0.5f) * m_fTargetSize;
        vRandom.m_fY = ((float)rand() / 32767.0f - 0.5f) * m_fTargetSize;
        vRandom.m_fZ = ((float)rand() / 32767.0f - 0.5f) * m_fTargetSize;
        vTarget += vRandom;
    }
    Vector vTargetDirection = m_pTarget->GetOrientation().zdir();

    for (int i = 0; i < m_lstActive.GetSize(); i++)
    {
        Particle* pParticle = m_lstActive[i];
        bool bHidden = false;
        vPrevious = pParticle->m_vPosition;
        if (m_fCombineTime != 0.0f)
        {
            (this->*pfnInherit)(pParticle);
            if (bAffectedByWind)
            {
                moveParticleWind(pParticle, nWindCounter, vWind, fTimeStep, bHidden);
            }
            pParticle->m_vPosition += pParticle->m_vVelocity * fTimeStep;
            pParticle->m_vVelocity.m_fZ -= fTimeStep * m_fMass * 9.81f;
            pParticle->m_vPosition += pParticle->m_vDrift * pParticle->m_fSpeed * fTimeStep;
            pParticle->m_fSpeed *= 1.0f - fTimeStep;
            pParticle->m_fSpeed = max(0.0f, pParticle->m_fSpeed);
        }
        float fTime = pParticle->m_fAge / m_fLifeTime;
        fTime = min(fTime, 1.0f);
        float fInverse = 1.0f - fTime;
        float fInverseSquared = fInverse * fInverse;
        float fTimeSquared = fTime * fTime;
        float fStartWeight = fInverseSquared * fInverse;
        float fStartControlWeight = fInverseSquared * fTime * 3.0f;
        float fEndControlWeight = fTimeSquared * fInverse * 3.0f;
        float fEndWeight = fTimeSquared * fTime;
        Vector vCurve = m_vOrigin * fStartWeight +
                        (m_vDirection * m_fPointToPointBezier2 + m_vOrigin) * fStartControlWeight +
                        (vTargetDirection * m_fPointToPointBezier3 + vTarget) * fEndControlWeight +
                        vTarget * fEndWeight;
        float fCombine = (float)pow(fEndWeight, m_fCombineTime);
        pParticle->m_vPosition = vCurve * fCombine + pParticle->m_vPosition * (1.0f - fCombine);
        if (bBouncing)
        {
            moveParticleBounce(pParticle, vPrevious, fTimeStep, bHidden);
            if (bHidden)
            {
                lstDead.Add(i);
            }
        }
    }
}

void PartEmitter::moveParticlesP2PGrav(float fTimeStep, List<int>& lstDead)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    Vector vTarget;
    Vector vPrevious;
    Vector vDelta;
    Vector vWind(0.0f, 0.0f, 0.0f);
    unsigned char bBouncing = pNode->IsBouncing();
    unsigned char bAffectedByWind = pNode->IsAffectedByWind();
    int nWindCounter = m_lstActive.GetSize();

    void (PartEmitter::*pfnInherit)(Particle*);
    if (pNode->IsInheriting())
    {
        pfnInherit = &PartEmitter::moveParticleInherit;
    }
    else if (pNode->IsNodeInheritingLocal() && m_pAurObject != NULL)
    {
        pfnInherit = &PartEmitter::moveParticleInheritLocal;
    }
    else if (pNode->IsInheritingPart())
    {
        pfnInherit = &PartEmitter::moveParticleInheritPart;
    }
    else
    {
        pfnInherit = &PartEmitter::moveParticleInheritNone;
    }

    vTarget = m_pTarget->GetPosition();
    if (m_fTargetSize != 0.0f)
    {
        Vector vRandom;
        vRandom.m_fX = ((float)rand() / 32767.0f - 0.5f) * m_fTargetSize;
        vRandom.m_fY = ((float)rand() / 32767.0f - 0.5f) * m_fTargetSize;
        vRandom.m_fZ = ((float)rand() / 32767.0f - 0.5f) * m_fTargetSize;
        vTarget += vRandom;
    }

    for (int i = 0; i < m_lstActive.GetSize(); i++)
    {
        Particle* pParticle = m_lstActive[i];
        bool bHidden = false;
        vPrevious = pParticle->m_vPosition;
        (this->*pfnInherit)(pParticle);
        if (bAffectedByWind)
        {
            moveParticleWind(pParticle, nWindCounter, vWind, fTimeStep, bHidden);
        }
        pParticle->m_vPosition += pParticle->m_vDrift * pParticle->m_fSpeed * fTimeStep;
        pParticle->m_fSpeed *= 1.0f - fTimeStep;
        pParticle->m_fSpeed = max(0.0f, pParticle->m_fSpeed);
        vDelta = vTarget - pParticle->m_vPosition;
        float fDistance = magnitude(vDelta);
        if (fDistance <= m_fThreshold)
        {
            lstDead.Add(i);
            continue;
        }
        pParticle->m_vVelocity *= (float)pow(m_fDrag, fTimeStep);
        Vector vAcceleration = vDelta / fDistance * m_fGravity * fTimeStep;
        pParticle->m_vPosition += vAcceleration * fTimeStep;
        pParticle->m_vVelocity += vAcceleration;
        vDelta = pParticle->m_vPosition - vPrevious;
        if (!vDelta.IsZero())
        {
            pParticle->m_vHeading = normalize(vDelta);
        }
        vDelta = vTarget - segmentproject(vPrevious, pParticle->m_vPosition, vTarget);
        if (vDelta * vDelta <= m_fThreshold * m_fThreshold)
        {
            lstDead.Add(i);
            continue;
        }
        pParticle->m_vPosition += pParticle->m_vVelocity * fTimeStep;
        pParticle->m_vVelocity.m_fZ -= fTimeStep * m_fMass * 9.81f;
        if (bBouncing)
        {
            moveParticleBounce(pParticle, vPrevious, fTimeStep, bHidden);
            if (bHidden)
            {
                lstDead.Add(i);
            }
        }
    }
}

void PartEmitter::moveParticlesStandard(float fTimeStep, List<int>& lstDead)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    Vector vPrevious;
    Vector vWind(0.0f, 0.0f, 0.0f);
    unsigned char bBouncing = pNode->IsBouncing();
    unsigned char bAffectedByWind = pNode->IsAffectedByWind();
    int nWindCounter = m_lstActive.GetSize();

    void (PartEmitter::*pfnInherit)(Particle*);
    if (pNode->IsInheriting())
    {
        pfnInherit = &PartEmitter::moveParticleInherit;
    }
    else if (pNode->IsNodeInheritingLocal() && m_pAurObject != NULL)
    {
        pfnInherit = &PartEmitter::moveParticleInheritLocal;
    }
    else if (pNode->IsInheritingPart())
    {
        pfnInherit = &PartEmitter::moveParticleInheritPart;
    }
    else
    {
        pfnInherit = &PartEmitter::moveParticleInheritNone;
    }

    float fSlowDown = 1.0f - fTimeStep;
    fSlowDown = max(0.0f, fSlowDown);

    if (bBouncing || bAffectedByWind)
    {
        for (int i = 0; i < m_lstActive.GetSize(); i++)
        {
            bool bHidden = false;
            Particle* pParticle = m_lstActive[i];
            if (!pParticle->m_bSettled)
            {
                vPrevious = pParticle->m_vPosition;
                (this->*pfnInherit)(pParticle);
                if (bAffectedByWind)
                {
                    moveParticleWind(pParticle, nWindCounter, vWind, fTimeStep, bHidden);
                }
                pParticle->m_vPosition.m_fX +=
                    (pParticle->m_vDrift.m_fX * pParticle->m_fSpeed + pParticle->m_vVelocity.m_fX) * fTimeStep;
                pParticle->m_vPosition.m_fY +=
                    (pParticle->m_vDrift.m_fY * pParticle->m_fSpeed + pParticle->m_vVelocity.m_fY) * fTimeStep;
                pParticle->m_vPosition.m_fZ +=
                    (pParticle->m_vDrift.m_fZ * pParticle->m_fSpeed + pParticle->m_vVelocity.m_fZ) * fTimeStep;
                pParticle->m_vVelocity.m_fZ -= fTimeStep * m_fMass * 9.81f;
                pParticle->m_fSpeed *= fSlowDown;
                if (bBouncing)
                {
                    moveParticleBounce(pParticle, vPrevious, fTimeStep, bHidden);
                    if (bHidden)
                    {
                        lstDead.Add(i);
                    }
                }
            }
        }
    }
    else
    {
        for (int i = 0; i < m_lstActive.GetSize(); i++)
        {
            Particle* pParticle = m_lstActive[i];
            if (!pParticle->m_bSettled)
            {
                vPrevious = pParticle->m_vPosition;
                (this->*pfnInherit)(pParticle);
                pParticle->m_vPosition.m_fX +=
                    (pParticle->m_vDrift.m_fX * pParticle->m_fSpeed + pParticle->m_vVelocity.m_fX) * fTimeStep;
                pParticle->m_vPosition.m_fY +=
                    (pParticle->m_vDrift.m_fY * pParticle->m_fSpeed + pParticle->m_vVelocity.m_fY) * fTimeStep;
                pParticle->m_vPosition.m_fZ +=
                    (pParticle->m_vDrift.m_fZ * pParticle->m_fSpeed + pParticle->m_vVelocity.m_fZ) * fTimeStep;
                pParticle->m_vVelocity.m_fZ -= fTimeStep * m_fMass * 9.81f;
                pParticle->m_fSpeed *= fSlowDown;
            }
        }
    }
}
// PC 0x00635810
void PartEmitter::AddDeadParticle(Particle* pParticle)
{
    if (pParticle == NULL)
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
    cm_lstDeadParticles.SetSize(0);
    for (i = 0; i < cm_lstToBeDeletedParticles.m_nCount; i++)
        delete cm_lstToBeDeletedParticles[i];
    cm_lstToBeDeletedParticles.SetSize(0);
}

float PartEmitter::GetGobAlpha()
{
    float fAlpha = 1.0f;
    if (m_pAurObject)
        fAlpha = m_pAurObject->GetTotalAlpha();
    return fAlpha;
}

// PC 0x0063CC20
void PartEmitter::RenderFunc()
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    if (pNode->m_EmitterFlags.m_bPointToPoint && m_pTarget == 0)
    {
        return;
    }

    if (pNode->m_sChunkName[0] != 0)
    {
        for (int i = 0; i < m_lstActive.m_nCount; i++)
        {
            ChunkyParticle* pParticle = static_cast<ChunkyParticle*>(m_lstActive[i]);
            if (pParticle->m_pGob != NULL)
            {
                pParticle->m_pGob->SetPosition(pParticle->m_vPosition);
                if (m_fParticleRotation != 0.0f && pParticle->m_bSettled == false)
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
        if (pLightning != NULL)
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

// PC 0x0063A860
void PartEmitter::RenderStandard()
{
    if (m_lstActive.m_nCount == 0)
        return;
    if (m_lstActive.m_nCount < 0 || m_lstActive.m_nCount > EMITTER_MAX_RENDERED_PARTICLES)
        return;
    if (4 * m_lstActive.m_nCount > cm_nPoolSize)
    {
        cm_nPoolSize = 8 * m_lstActive.m_nCount;
        delete[] (ParticlePoolSlot*)cm_pvParticlePoolBuffer;
        cm_pvParticlePoolBuffer = new ParticlePoolSlot[cm_nPoolSize];
    }
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pMdlNode;
    Vector vNormal(0.0f, 0.0f, 0.0f);
    Quaternion qOrientation;
    Vector vUp(0.0f, 0.0f, 0.0f);
    int nPasses = pNode->m_bFrameBlending ? 5 : 1;
    float fScale = m_pAurObject ? ((Gob*)m_pAurObject)->m_fScale : 1.0f;
    float fFrameTime = m_fFramesPerSecond != 0.0f ? 1.0f / m_fFramesPerSecond : 0.0f;
    int nXGrid = pNode->m_nXGrid ? pNode->m_nXGrid : 1;
    int nYGrid = pNode->m_nYGrid ? pNode->m_nYGrid : 1;
    float fUScale = 1.0f / (float)nXGrid;
    float fVScale = 1.0f / (float)nYGrid;
    float fObjectAlpha = GetObjectAlpha(m_pAurObject);
    GetRenderTypeNormal(vNormal, qOrientation, vUp);
    unsigned char bSorted = (unsigned char)pNode->m_EmitterFlags.m_bSortedAsParticle;
    bool bRestore;
    if (!bSorted)
        SetupRenderProperties(&bRestore);
    updateParticleFrame(fFrameTime);
    Vector vYAxis(0.0f, 0.0f, 0.0f);
    Vector vColor(0.0f, 0.0f, 0.0f);
    Vector vXAxis(0.0f, 0.0f, 0.0f);
    bool bSplat = pNode->m_EmitterFlags.m_bSplat != 0;
    RenderVertexVTC* pBuffer = (RenderVertexVTC*)cm_pvParticlePoolBuffer;
    for (int nPass = 0; nPass < nPasses; nPass++)
    {
        float fPassAlpha;
        if (nPass == 0)
        {
            fPassAlpha = pNode->m_bFrameBlending ? 0.5f : 1.0f;
        }
        else
        {
            D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE);
            D3DRender::Disable(Aurora::ENABLE_FOG);
            fPassAlpha = 0.5f;
            if (nPass >= 3)
                fPassAlpha = 0.25f;
        }
        int i;
        for (i = 0; i < m_lstActive.m_nCount; i++)
        {
            Particle* pParticle = m_lstActive.m_pList[i];
            float fAlpha;
            float fXSize;
            float fYSize;
            InterpolateRenderedVariables(pParticle, i, fScale, vColor, fAlpha, fXSize, fYSize, bSplat);
            GetParticleAxes(vXAxis, vYAxis, pParticle, vUp, vNormal, qOrientation);
            float fHalfX = fXSize * 0.5f;
            float fHalfY = fYSize * 0.5f;
            vXAxis.m_fX *= fHalfX;
            vXAxis.m_fY *= fHalfX;
            vXAxis.m_fZ *= fHalfX;
            vYAxis.m_fX *= fHalfY;
            vYAxis.m_fY *= fHalfY;
            vYAxis.m_fZ *= fHalfY;
            float fFrameAlpha;
            int nFrame;
            int nRow;
            int nColumn;
            if (nPass == 0)
            {
                fFrameAlpha = fPassAlpha;
                nFrame = pParticle->m_nFrame;
                nRow = nFrame / nXGrid;
                nColumn = nFrame - nXGrid * nRow;
            }
            else
            {
                switch (nPass)
                {
                    case 2:
                        nFrame = GetPreviousParticleFrame(pParticle->m_nFrame);
                        fFrameAlpha = (1.0f - (pParticle->m_fAge - pParticle->m_fFrameAge) / fFrameTime) * fPassAlpha;
                        break;
                    case 3:
                        nFrame = GetNextParticleFrame(GetNextParticleFrame(pParticle->m_nFrame));
                        fFrameAlpha = (pParticle->m_fAge - pParticle->m_fFrameAge) / fFrameTime * fPassAlpha;
                        break;
                    case 4:
                        nFrame = GetPreviousParticleFrame(GetPreviousParticleFrame(pParticle->m_nFrame));
                        fFrameAlpha = (1.0f - (pParticle->m_fAge - pParticle->m_fFrameAge) / fFrameTime) * fPassAlpha;
                        break;
                    default:
                        nFrame = GetNextParticleFrame(pParticle->m_nFrame);
                        fFrameAlpha = (pParticle->m_fAge - pParticle->m_fFrameAge) / fFrameTime * fPassAlpha;
                        break;
                }
                if (nFrame >= 0)
                {
                    nRow = nFrame / nXGrid;
                    nColumn = nFrame - nXGrid * nRow;
                }
                else
                {
                    nRow = 0;
                    nColumn = 0;
                    fFrameAlpha = 0.0f;
                }
            }
            DWORD nColor = RGBAFloatToIntSSE(vColor.m_fX, vColor.m_fY, vColor.m_fZ, fFrameAlpha * fAlpha * fObjectAlpha);
            RenderVertexVTC* pVertices = &pBuffer[4 * i];
            for (int j = 0; j < 4; j++)
                pVertices[j].color = nColor;
            Vector& vPosition = pParticle->m_vPosition;
            pVertices->position[0] = vPosition.m_fX - vXAxis.m_fX - vYAxis.m_fX;
            pVertices->position[1] = vPosition.m_fY - vXAxis.m_fY - vYAxis.m_fY;
            pVertices->position[2] = vPosition.m_fZ - vXAxis.m_fZ - vYAxis.m_fZ;
            pVertices->u = (float)nColumn * fUScale;
            pVertices->v = 1.0f - (float)(nRow + 1) * fVScale;
            RenderVertexVTC* pVertex = pVertices + 1;
            pVertex->position[0] = vPosition.m_fX + vXAxis.m_fX - vYAxis.m_fX;
            pVertex->position[1] = vPosition.m_fY + vXAxis.m_fY - vYAxis.m_fY;
            pVertex->position[2] = vPosition.m_fZ + vXAxis.m_fZ - vYAxis.m_fZ;
            pVertex->u = (float)(nColumn + 1) * fUScale;
            pVertex->v = 1.0f - (float)(nRow + 1) * fVScale;
            pVertex++;
            pVertex->position[0] = vPosition.m_fX + vXAxis.m_fX + vYAxis.m_fX;
            pVertex->position[1] = vPosition.m_fY + vXAxis.m_fY + vYAxis.m_fY;
            pVertex->position[2] = vPosition.m_fZ + vXAxis.m_fZ + vYAxis.m_fZ;
            pVertex->u = (float)(nColumn + 1) * fUScale;
            pVertex->v = 1.0f - (float)nRow * fVScale;
            pVertex++;
            pVertex->position[0] = vPosition.m_fX - vXAxis.m_fX + vYAxis.m_fX;
            pVertex->position[1] = vPosition.m_fY - vXAxis.m_fY + vYAxis.m_fY;
            pVertex->position[2] = vPosition.m_fZ - vXAxis.m_fZ + vYAxis.m_fZ;
            pVertex->u = (float)nColumn * fUScale;
            pVertex->v = 1.0f - (float)nRow * fVScale;
        }
        if (bSorted)
        {
            m_lstRenderParticles.EnsureCapacity(m_lstActive.m_nCount);
            m_lstRenderParticles.m_nCount = m_lstActive.m_nCount;
            for (i = 0; i < m_lstActive.m_nCount; i++)
            {
                RenderParticle& particle = m_lstRenderParticles.m_pList[i];
                particle.m_pEmitter = this;
                memcpy(particle.m_aVertices, &pBuffer[4 * i], 4 * sizeof(RenderVertexVTC));
            }
        }
        else
        {
            D3DRender::RenderObjectsVTCQuadUP(pBuffer, 4 * m_lstActive.m_nCount);
        }
    }
    if (!bSorted)
    {
        RestoreRenderProperties(bRestore);
        totalrenderedparticles += m_lstActive.m_nCount;
        countfaces += nPasses * m_lstActive.m_nCount;
    }
    else
    {
        totaldeferedparticles += m_lstActive.m_nCount;
    }
}
// PC 0x0063B010
void PartEmitter::RenderLinked()
{
    if (m_lstActive.m_nCount < 2)
        return;
    if (m_lstActive.m_nCount < 0 || m_lstActive.m_nCount > EMITTER_MAX_RENDERED_PARTICLES)
        return;
    if (4 * m_lstActive.m_nCount > cm_nPoolSize)
    {
        cm_nPoolSize = 8 * m_lstActive.m_nCount;
        delete[] (ParticlePoolSlot*)cm_pvParticlePoolBuffer;
        cm_pvParticlePoolBuffer = new ParticlePoolSlot[cm_nPoolSize];
    }
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pMdlNode;
    Vector vCameraX(0.0f, 0.0f, 0.0f);
    Vector vCameraY(0.0f, 0.0f, 0.0f);
    Vector vCameraZ;
    bool bSplat = pNode->m_EmitterFlags.m_bSplat != 0;
    int nPasses = pNode->m_bFrameBlending ? 5 : 1;
    float fScale = m_pAurObject ? ((Gob*)m_pAurObject)->m_fScale : 1.0f;
    float fFrameTime = m_fFramesPerSecond != 0.0f ? 1.0f / m_fFramesPerSecond : 0.0f;
    int nXGrid = pNode->m_nXGrid ? pNode->m_nXGrid : 1;
    int nYGrid = pNode->m_nYGrid ? pNode->m_nYGrid : 1;
    float fUScale = 1.0f / (float)nXGrid;
    float fVScale = 1.0f / (float)nYGrid;
    float fObjectAlpha = GetObjectAlpha(m_pAurObject);
    vCameraX = CurrentCamera->m_qOrientation.xdir();
    vCameraY = CurrentCamera->m_qOrientation.ydir();
    vCameraZ = cross(vCameraX, vCameraY);
    float fNearClip = CurrentCamera->m_fNearClip;
    Vector vCameraPosition = CurrentCamera->m_vPosition;
    unsigned char bSorted = (unsigned char)pNode->m_EmitterFlags.m_bSortedAsParticle;
    bool bRestore;
    if (!bSorted)
        SetupRenderProperties(&bRestore);
    updateParticleFrame(fFrameTime);
    Vector vColor(0.0f, 0.0f, 0.0f);
    Vector vTravel(0.0f, 0.0f, 0.0f);
    Vector vXAxis(0.0f, 0.0f, 0.0f);
    Vector vYAxis(0.0f, 0.0f, 0.0f);
    RenderVertexVTC* pBuffer = (RenderVertexVTC*)cm_pvParticlePoolBuffer;
    bool bJoined = false;
    int i;
    for (i = 0; i < m_lstActive.m_nCount; i++)
    {
        Particle* pParticle = m_lstActive.m_pList[i];
        float fAlpha;
        float fXSize;
        float fYSize;
        InterpolateRenderedVariables(pParticle, i, fScale, vColor, fAlpha, fXSize, fYSize, bSplat);

        float fLength;
        if (i < m_lstActive.m_nCount - 1)
            fLength = GetLinkedParticleAxes(vXAxis, vYAxis, pParticle->m_vPosition, m_lstActive.m_pList[i + 1]->m_vPosition, vCameraX, vCameraY,
                                            vCameraZ, fNearClip, vCameraPosition);
        else
            fLength = GetLinkedParticleAxes(vXAxis, vYAxis, m_lstActive.m_pList[i - 1]->m_vPosition, pParticle->m_vPosition, vCameraX, vCameraY,
                                            vCameraZ, fNearClip, vCameraPosition);
        vXAxis *= fXSize * 0.5f;
        vYAxis *= fLength * 0.5f;
        int nFrame = pParticle->m_nFrame;
        int nRow = nFrame / nXGrid;
        int nColumn = nFrame - nXGrid * nRow;
        DWORD nColor = ((((((DWORD)((fObjectAlpha * fAlpha) * 255.0f) << 8) | (DWORD)(vColor.m_fX * 255.0f)) << 8) |
                         (DWORD)(vColor.m_fY * 255.0f)) << 8) | (DWORD)(vColor.m_fZ * 255.0f);
        // A quad starts where the one ahead of it ended
        RenderVertexVTC* pVertex = &pBuffer[4 * i];
        RenderVertexVTC* pLast = pVertex - 1;
        int j;
        for (j = 0; j < 4; j++)
            pLast[j + 1].color = nColor;
        Vector vCorner;
        if (bJoined)
        {
            vCorner.m_fX = pLast[0].position[0];
            vCorner.m_fY = pLast[0].position[1];
            vCorner.m_fZ = pLast[0].position[2];
        }
        else if (i > 0)
        {
            if (i < m_lstActive.m_nCount - 1)
                vTravel = m_lstActive.m_pList[i]->m_vPosition - m_lstActive.m_pList[i + 1]->m_vPosition;
            else
                vTravel = m_lstActive.m_pList[i - 1]->m_vPosition - m_lstActive.m_pList[i]->m_vPosition;
            vCorner = pParticle->m_vPosition - vXAxis + vYAxis + (vTravel * vCameraZ) * vCameraZ;
        }
        else
        {
            vCorner = pParticle->m_vPosition - vXAxis;
        }
        pVertex->position[0] = vCorner.m_fX;
        pVertex->position[1] = vCorner.m_fY;
        pVertex->position[2] = vCorner.m_fZ;
        pVertex->u = (float)nColumn * fUScale;
        pVertex->v = 1.0f - (float)(nRow + 1) * fVScale;
        pVertex++;
        if (bJoined)
        {
            vCorner.m_fX = pLast[-1].position[0];
            vCorner.m_fY = pLast[-1].position[1];
            vCorner.m_fZ = pLast[-1].position[2];
        }
        else if (i > 0)
            vCorner = pParticle->m_vPosition + vXAxis + vYAxis + (vTravel * vCameraZ) * vCameraZ;
        else
            vCorner = pParticle->m_vPosition + vXAxis;
        pVertex->position[0] = vCorner.m_fX;
        pVertex->position[1] = vCorner.m_fY;
        pVertex->position[2] = vCorner.m_fZ;
        pVertex->u = (float)(nColumn + 1) * fUScale;
        pVertex->v = 1.0f - (float)(nRow + 1) * fVScale;
        pVertex++;
        if (i != m_lstActive.m_nCount - 1)
            vCorner = pParticle->m_vPosition + vXAxis - vYAxis;
        else
            vCorner = pParticle->m_vPosition + vXAxis;
        pVertex->position[0] = vCorner.m_fX;
        pVertex->position[1] = vCorner.m_fY;
        pVertex->position[2] = vCorner.m_fZ;
        pVertex->u = (float)(nColumn + 1) * fUScale;
        pVertex->v = 1.0f - (float)nRow * fVScale;
        pVertex++;
        if (i != m_lstActive.m_nCount - 1)
            vCorner = pParticle->m_vPosition - vXAxis - vYAxis;
        else
            vCorner = pParticle->m_vPosition - vXAxis;
        pVertex->position[0] = vCorner.m_fX;
        pVertex->position[1] = vCorner.m_fY;
        pVertex->position[2] = vCorner.m_fZ;
        pVertex->u = (float)nColumn * fUScale;
        pVertex->v = 1.0f - (float)nRow * fVScale;
        bJoined = true;
        if (fLength == 0.0f)
            bJoined = false;
    }
    if (bSorted)
    {
        m_lstRenderParticles.EnsureCapacity(m_lstActive.m_nCount);
        m_lstRenderParticles.m_nCount = m_lstActive.m_nCount;
        for (i = 0; i < m_lstActive.m_nCount; i++)
        {
            RenderParticle& particle = m_lstRenderParticles.m_pList[i];
            particle.m_pEmitter = this;
            memcpy(particle.m_aVertices, &pBuffer[4 * i], 4 * sizeof(RenderVertexVTC));
        }
    }
    else
    {
        D3DRender::RenderObjectsVTCQuadUP(pBuffer, 4 * m_lstActive.m_nCount);
    }
    if (!bSorted)
    {
        RestoreRenderProperties(bRestore);
        totalrenderedparticles += m_lstActive.m_nCount;
        countfaces += nPasses * m_lstActive.m_nCount;
    }
    else
    {
        totaldeferedparticles += m_lstActive.m_nCount;
    }
}
// PC 0x0063BC10
void PartEmitter::RenderMotionBlurred()
{
    if (m_lstActive.m_nCount == 0)
        return;
    if (m_lstActive.m_nCount < 0 || m_lstActive.m_nCount > EMITTER_MAX_RENDERED_PARTICLES)
        return;
    if (4 * m_lstActive.m_nCount > cm_nPoolSize)
    {
        cm_nPoolSize = 8 * m_lstActive.m_nCount;
        delete[] (ParticlePoolSlot*)cm_pvParticlePoolBuffer;
        cm_pvParticlePoolBuffer = new ParticlePoolSlot[cm_nPoolSize];
    }
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pMdlNode;
    bool bSplat = pNode->m_EmitterFlags.m_bSplat != 0;
    int nPasses = pNode->m_bFrameBlending ? 5 : 1;
    float fScale = m_pAurObject ? ((Gob*)m_pAurObject)->m_fScale : 1.0f;
    float fFrameTime = m_fFramesPerSecond != 0.0f ? 1.0f / m_fFramesPerSecond : 0.0f;
    int nXGrid = pNode->m_nXGrid ? pNode->m_nXGrid : 1;
    int nYGrid = pNode->m_nYGrid ? pNode->m_nYGrid : 1;
    float fUScale = 1.0f / (float)nXGrid;
    float fVScale = 1.0f / (float)nYGrid;
    float fObjectAlpha = GetObjectAlpha(m_pAurObject);
    Vector vCameraX;
    Vector vCameraY;
    Vector vCameraZ;
    vCameraX = CurrentCamera->m_qOrientation.xdir();
    vCameraY = CurrentCamera->m_qOrientation.ydir();
    vCameraZ = CurrentCamera->m_qOrientation.zdir();
    Vector vCameraPosition = CurrentCamera->m_vPosition;
    float fNearClip = CurrentCamera->m_fNearClip;
    unsigned char bSorted = (unsigned char)pNode->m_EmitterFlags.m_bSortedAsParticle;
    bool bRestore;
    if (!bSorted)
        SetupRenderProperties(&bRestore);
    updateParticleFrame(fFrameTime);
    RenderVertexVTC* pBuffer = (RenderVertexVTC*)cm_pvParticlePoolBuffer;
    Vector vColor(0.0f, 0.0f, 0.0f);
    Vector vXAxis(0.0f, 0.0f, 0.0f);
    Vector vYAxis(0.0f, 0.0f, 0.0f);
    D3DRender::SetUpMatrixConstantsForShaders();
    int i;
    for (i = 0; i < m_lstActive.m_nCount; i++)
    {
        Particle* pParticle = m_lstActive.m_pList[i];
        float fAlpha;
        float fXSize;
        float fYSize;
        InterpolateRenderedVariables(pParticle, i, fScale, vColor, fAlpha, fXSize, fYSize, bSplat);
        Vector& vTail = pParticle->m_vOrigin;
        Vector& vPosition = pParticle->m_vPosition;
        Vector vTravel;
        vTravel = vPosition - vTail;
        GetLinkedParticleAxes(vXAxis, vYAxis, vPosition, vTail, vCameraX, vCameraY, vCameraZ, fNearClip, vCameraPosition);
        float fLength = GetMotionBlurredParticleAxes(vXAxis, vYAxis, vTravel, vCameraX, vCameraY);
        fLength = __max(BLURRED_MIN_LENGTH, fLength);
        float fTailAlpha = __min(fXSize / fLength, 1.0f);
        vXAxis *= fXSize * 0.5f;
        vYAxis *= fYSize * 0.5f;
        int nFrame = pParticle->m_nFrame;
        int nRow = nFrame / nXGrid;
        int nColumn = nFrame - nXGrid * nRow;
        int nVertex = 4 * i;
        DWORD nColor = (((((((DWORD)((fObjectAlpha * fAlpha) * 255.0f)) << 8) | (DWORD)(vColor.m_fX * 255.0f)) << 8) | (DWORD)(vColor.m_fY * 255.0f)) << 8) | (DWORD)(vColor.m_fZ * 255.0f);
        DWORD nTailColor = (((((((DWORD)((fObjectAlpha * fAlpha * fTailAlpha) * 255.0f)) << 8) | (DWORD)(vColor.m_fX * 255.0f)) << 8) | (DWORD)(vColor.m_fY * 255.0f)) << 8) | (DWORD)(vColor.m_fZ * 255.0f);
        int j;
        for (j = 0; j < 2; j++)
            pBuffer[4 * i + j].color = nColor;
        for (j = 2; j < 4; j++)
            pBuffer[4 * i + j].color = nTailColor;
        Vector vCorner;
        vCorner = vPosition + vXAxis + vYAxis;
        pBuffer[nVertex].position[0] = vCorner.m_fX;
        pBuffer[nVertex].position[1] = vCorner.m_fY;
        pBuffer[nVertex].position[2] = vCorner.m_fZ;
        pBuffer[nVertex].u = (float)(nColumn + 1) * fUScale;
        pBuffer[nVertex].v = 1.0f - (float)nRow * fVScale;
        vCorner = vPosition - vXAxis + vYAxis;
        pBuffer[nVertex + 1].position[0] = vCorner.m_fX;
        pBuffer[nVertex + 1].position[1] = vCorner.m_fY;
        pBuffer[nVertex + 1].position[2] = vCorner.m_fZ;
        pBuffer[nVertex + 1].u = (float)nColumn * fUScale;
        pBuffer[nVertex + 1].v = 1.0f - (float)nRow * fVScale;
        vCorner = vTail - vXAxis - vYAxis;
        pBuffer[nVertex + 2].position[0] = vCorner.m_fX;
        pBuffer[nVertex + 2].position[1] = vCorner.m_fY;
        pBuffer[nVertex + 2].position[2] = vCorner.m_fZ;
        pBuffer[nVertex + 2].u = (float)nColumn * fUScale;
        pBuffer[nVertex + 2].v = 1.0f - (float)(nRow + 1) * fVScale;
        vCorner = vTail + vXAxis - vYAxis;
        pBuffer[nVertex + 3].position[0] = vCorner.m_fX;
        pBuffer[nVertex + 3].position[1] = vCorner.m_fY;
        pBuffer[nVertex + 3].position[2] = vCorner.m_fZ;
        pBuffer[nVertex + 3].u = (float)(nColumn + 1) * fUScale;
        pBuffer[nVertex + 3].v = 1.0f - (float)(nRow + 1) * fVScale;
    }
    if (bSorted)
    {
        m_lstRenderParticles.EnsureCapacity(m_lstActive.m_nCount - 1);
        m_lstRenderParticles.m_nCount = m_lstActive.m_nCount;
        for (i = 0; i < m_lstActive.m_nCount - 1; i++)
        {
            RenderParticle& particle = m_lstRenderParticles.m_pList[i];
            particle.m_pEmitter = this;
            memcpy(particle.m_aVertices, &pBuffer[4 * i], 4 * sizeof(RenderVertexVTC));
        }
    }
    else
    {
        D3DRender::RenderObjectsVTCQuadUP(pBuffer, 4 * m_lstActive.m_nCount - 4);
    }
    if (!bSorted)
    {
        RestoreRenderProperties(bRestore);
        totalrenderedparticles += m_lstActive.m_nCount;
        countfaces += nPasses * m_lstActive.m_nCount;
    }
    else
    {
        totaldeferedparticles += m_lstActive.m_nCount;
    }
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

void PartEmitter::RenderBoundingSphere()
{
    Vector vPosition;
    Quaternion qOrientation;

    GetWorld(vPosition, qOrientation);

    Vector vColor(1.0f, 0.5f, 1.0f);

    D3DRender::DrawSphereBound(m_fRadius, vPosition, vColor, 1.0f, true);
}
// PC 0x00630FB0
void PartEmitter::InterpolateRenderedVariables(Particle* pParticle, int nIndex, float fObjectScale, Vector& vColor,
                                               float& fAlpha, float& fXSize, float& fYSize, bool bSplat)
{
    if (m_fLifeTime > 0.0f)
    {
        float fAge;
        if (m_nUpdateMode == UPDATE_LIGHTNING)
        {
            float fCount = (float)m_lstActive.m_nCount;
            fAge = (float)nIndex / fCount;
        }
        else
        {
            fAge = pParticle->m_fAge / m_fLifeTime;
        }

        if (fAge < m_fPercentStart)
        {
            vColor = m_vColorStart;
            fAlpha = m_fAlphaStart;
            fXSize = m_fXSizeStart;
            if (m_fYSizeStart != 0.0f)
            {
                fYSize = m_fYSizeStart;
            }
            else
            {
                fYSize = fXSize;
            }
        }
        else if (fAge < m_fPercentMid)
        {
            float fT = (fAge - m_fPercentStart) / (m_fPercentMid - m_fPercentStart);
            vColor.m_fX = (1.0f - fT) * m_vColorStart.m_fX + fT * m_vColorMid.m_fX;
            vColor.m_fY = (1.0f - fT) * m_vColorStart.m_fY + fT * m_vColorMid.m_fY;
            vColor.m_fZ = (1.0f - fT) * m_vColorStart.m_fZ + fT * m_vColorMid.m_fZ;
            fAlpha = (1.0f - fT) * m_fAlphaStart + fT * m_fAlphaMid;
            fXSize = (1.0f - fT) * m_fXSizeStart + fT * m_fXSizeMid;
            if (m_fYSizeStart == 0.0f && m_fYSizeMid == 0.0f)
            {
                fYSize = fXSize;
            }
            else
            {
                fYSize = fT * m_fYSizeMid + (1.0f - fT) * m_fYSizeStart;
            }
        }
        else if (fAge < m_fPercentEnd)
        {
            float fT = (fAge - m_fPercentMid) / (m_fPercentEnd - m_fPercentMid);
            vColor.m_fX = (1.0f - fT) * m_vColorMid.m_fX + fT * m_vColorEnd.m_fX;
            vColor.m_fY = (1.0f - fT) * m_vColorMid.m_fY + fT * m_vColorEnd.m_fY;
            vColor.m_fZ = (1.0f - fT) * m_vColorMid.m_fZ + fT * m_vColorEnd.m_fZ;
            fAlpha = (1.0f - fT) * m_fAlphaMid + fT * m_fAlphaEnd;
            fXSize = (1.0f - fT) * m_fXSizeMid + fT * m_fXSizeEnd;
            if (m_fYSizeMid == 0.0f && m_fYSizeEnd == 0.0f)
            {
                fYSize = fXSize;
            }
            else
            {
                fYSize = fT * m_fYSizeEnd + (1.0f - fT) * m_fYSizeMid;
            }
        }
        else
        {
            vColor = m_vColorEnd;
            fAlpha = m_fAlphaEnd;
            fXSize = m_fXSizeEnd;
            if (m_fYSizeEnd != 0.0f)
            {
                fYSize = m_fYSizeEnd;
            }
            else
            {
                fYSize = fXSize;
            }
        }
    }
    else
    {
        vColor = m_vColorStart;
        fAlpha = m_fAlphaStart;
        fXSize = m_fXSizeStart;
        if (m_fYSizeStart == 0.0f && m_fYSizeMid == 0.0f && m_fYSizeEnd == 0.0f)
        {
            fYSize = fXSize;
        }
        else
        {
            fYSize = m_fYSizeStart;
        }
    }

    vColor.m_fX = vColor.m_fX < 0.0f ? 0.0f : (vColor.m_fX > 1.0f ? 1.0f : vColor.m_fX);
    vColor.m_fY = vColor.m_fY < 0.0f ? 0.0f : (vColor.m_fY > 1.0f ? 1.0f : vColor.m_fY);
    vColor.m_fZ = vColor.m_fZ < 0.0f ? 0.0f : (vColor.m_fZ > 1.0f ? 1.0f : vColor.m_fZ);
    fAlpha = fAlpha < 0.0f ? 0.0f : (fAlpha > 1.0f ? 1.0f : fAlpha);

    if (bSplat)
    {
        if (pParticle->m_bSettled)
        {
            fXSize = m_fXSizeEnd;
            if (m_fYSizeEnd != 0.0f)
            {
                fYSize = m_fYSizeEnd;
            }
            else
            {
                fYSize = fXSize;
            }
        }
        else
        {
            fXSize = m_fXSizeStart;
            if (m_fYSizeStart != 0.0f)
            {
                fYSize = m_fYSizeStart;
            }
            else
            {
                fYSize = fXSize;
            }
        }
    }
}
// PC 0x00631400
void PartEmitter::GetRenderTypeNormal(Vector& vNormal, Quaternion& qOrientation, Vector& vUp)
{
    if (m_nRenderMode == NORMAL)
    {
        vNormal = CurrentCamera->Gob::m_qOrientation.zdir();
        qOrientation = CurrentCamera->Gob::m_qOrientation;
    }
    else if (m_nRenderMode == WorldZ)
    {
        vNormal = zaxis;
        qOrientation = Quaternion(1.0f, 0.0f, 0.0f, 0.0f);
    }
    else if (m_nRenderMode == LocalZ)
    {
        vNormal = m_qOrientation.zdir();
        qOrientation = m_qOrientation;
    }
    else if (m_nRenderMode == Aligned)
    {
        vNormal = CurrentCamera->Gob::m_qOrientation.zdir();
        qOrientation = CurrentCamera->Gob::m_qOrientation;
        if (qOrientation.ydir() * zaxis >= 0.0f)
        {
            vUp = zaxis;
        }
        else
        {
            vUp = -zaxis;
        }
    }
}
// PC 0x00631670
void PartEmitter::GetParticleAxes(Vector& vXAxis, Vector& vYAxis, const Particle* pParticle, const Vector& vUp,
                                  const Vector& vNormal, const Quaternion& qOrientation)
{
    if (m_nRenderMode == AlignedToParticleDir)
    {
        vXAxis = pParticle->m_qOrientation.xdir();
        vYAxis = pParticle->m_qOrientation.zdir();
    }
    else if (m_nRenderMode == Aligned)
    {
        vYAxis = vUp;
        vXAxis = normalize(cross(vYAxis, vNormal));
        if (vXAxis.IsZero())
        {
            vXAxis = xaxis;
        }
    }
    else
    {
        const Vector* pAxis;
        float fX;
        float fY;
        float fZ;
        if (pParticle->m_bSettled && static_cast<MdlNodeEmitter*>(m_pMdlNode)->IsSplat())
        {
            fX = 1.0f - 2.0f * (pParticle->m_qOrientation.m_fY * pParticle->m_qOrientation.m_fY +
                                pParticle->m_qOrientation.m_fZ * pParticle->m_qOrientation.m_fZ);
            fY = 2.0f * (pParticle->m_qOrientation.m_fX * pParticle->m_qOrientation.m_fY +
                         pParticle->m_qOrientation.m_fW * pParticle->m_qOrientation.m_fZ);
            fZ = 2.0f * (pParticle->m_qOrientation.m_fX * pParticle->m_qOrientation.m_fZ -
                         pParticle->m_qOrientation.m_fW * pParticle->m_qOrientation.m_fY);
            pAxis = &pParticle->m_vHeading;
        }
        else
        {
            fX = 1.0f - 2.0f * (qOrientation.m_fY * qOrientation.m_fY + qOrientation.m_fZ * qOrientation.m_fZ);
            fY = 2.0f * (qOrientation.m_fX * qOrientation.m_fY + qOrientation.m_fW * qOrientation.m_fZ);
            fZ = 2.0f * (qOrientation.m_fX * qOrientation.m_fZ - qOrientation.m_fW * qOrientation.m_fY);
            pAxis = &vNormal;
        }

        float fSin = sinf(pParticle->m_fRotation);
        float fOneMinusCos = 1.0f - cosf(pParticle->m_fRotation);
        float fXY = pAxis->m_fX * pAxis->m_fY * fOneMinusCos;
        float fXZ = pAxis->m_fX * pAxis->m_fZ * fOneMinusCos;
        float fYZ = pAxis->m_fY * pAxis->m_fZ * fOneMinusCos;
        float fSinX = fSin * pAxis->m_fX;
        float fSinY = fSin * pAxis->m_fY;
        float fSinZ = fSin * pAxis->m_fZ;
        vXAxis.m_fX = ((pAxis->m_fX * pAxis->m_fX - 1.0f) * fOneMinusCos + 1.0f) * fX + (fXY - fSinZ) * fY +
                      (fSinY + fXZ) * fZ;
        vXAxis.m_fY = ((pAxis->m_fY * pAxis->m_fY - 1.0f) * fOneMinusCos + 1.0f) * fY + (fYZ - fSinX) * fZ +
                      (fSinZ + fXY) * fX;
        vXAxis.m_fZ = ((pAxis->m_fZ * pAxis->m_fZ - 1.0f) * fOneMinusCos + 1.0f) * fZ + (fXZ - fSinY) * fX +
                      (fSinX + fYZ) * fY;
        vYAxis.m_fX = vXAxis.m_fZ * pAxis->m_fY - vXAxis.m_fY * pAxis->m_fZ;
        vYAxis.m_fY = vXAxis.m_fX * pAxis->m_fZ - pAxis->m_fX * vXAxis.m_fZ;
        vYAxis.m_fZ = pAxis->m_fX * vXAxis.m_fY - vXAxis.m_fX * pAxis->m_fY;
    }
}

// PC 0x006319A0
float PartEmitter::GetLinkedParticleAxes(Vector& vXAxis, Vector& vYAxis, const Vector& vPosition, const Vector& vNext,
                                         const Vector& vCameraX, const Vector& vCameraY, const Vector& vCameraZ, float fNearClip,
                                         const Vector& vCameraPosition)
{
    Vector vRight(0.0f, 0.0f, 0.0f);
    Vector vUp(0.0f, 0.0f, 0.0f);
    Vector vFirst;
    Vector vSecond;
    vFirst = vPosition;
    vSecond = vPosition - vNext + vPosition;
    Vector vStart;
    Vector vEnd;
    vStart = vFirst - vCameraPosition;
    vStart = Vector(vStart * vCameraX, vStart * vCameraY, vStart * vCameraZ);
    vEnd = vSecond - vCameraPosition;
    vEnd = Vector(vEnd * vCameraX, vEnd * vCameraY, vEnd * vCameraZ);

    // Both ends are projected onto the near plane
    Vector vProjectedStart;
    Vector vProjectedEnd;
    float fDepth = fabsf(vStart.m_fZ);
    if (fDepth >= fNearClip)
        vProjectedStart = vStart * (fNearClip / fDepth);
    else
    {
        vProjectedStart = vStart;
        vProjectedStart.m_fZ = vStart.m_fZ <= 0.0f ? -fNearClip : fNearClip;
    }
    fDepth = fabsf(vEnd.m_fZ);
    if (fDepth >= fNearClip)
        vProjectedEnd = vEnd * (fNearClip / fDepth);
    else
    {
        vProjectedEnd = vEnd;
        vProjectedEnd.m_fZ = vEnd.m_fZ <= 0.0f ? -fNearClip : fNearClip;
    }

    Vector vTravel;
    vTravel = vProjectedEnd - vProjectedStart;
    float fTravel = sqrt(vTravel.m_fX * vTravel.m_fX + vTravel.m_fY * vTravel.m_fY);
    float fTolerance = fNearClip * LINKED_PLANE_TOLERANCE;
    float fLength;
    if (fTravel < fTolerance)
    {
        fLength = 0.0f;
        vYAxis = Vector(0.0f, 0.0f, 0.0f);
        vXAxis = Vector(0.0f, 0.0f, 0.0f);
        return fLength;
    }
    float fInverse = 1.0f / fTravel;
    Vector vDirection = vTravel * fInverse;
    Vector vSide = Vector(vDirection.m_fY, -vDirection.m_fX, 0.0f) * (fNearClip * LINKED_SIDE_OFFSET);
    vSide = vSide + vProjectedStart;
    fDepth = (vEnd.m_fZ + vStart.m_fZ) * 0.5f;
    if (fabsf(fDepth) < fTolerance)
        fDepth = fTolerance;
    Vector vCenter;
    vCenter = vProjectedStart * fabsf(fDepth) / fNearClip;
    Vector vCorner;
    vCorner = vSide * fabsf(fDepth) / fNearClip;
    vRight = vCorner - vCenter;
    vUp = vEnd - vStart;
    fLength = sqrt(vUp.m_fX * vUp.m_fX + vUp.m_fY * vUp.m_fY);
    float fSide = sqrt(vRight.m_fX * vRight.m_fX + vRight.m_fY * vRight.m_fY);
    if (fLength < LINKED_MIN_LENGTH || fSide < LINKED_MIN_LENGTH)
    {
        fLength = 0.0f;
        vUp = Vector(0.0f, 0.0f, 0.0f);
        vRight = Vector(0.0f, 0.0f, 0.0f);
    }
    else
    {
        vUp /= fLength;
        vRight /= fSide;
    }
    vXAxis = vRight.m_fX * vCameraX + vRight.m_fY * vCameraY;
    vYAxis = vUp.m_fX * vCameraX + vUp.m_fY * vCameraY;
    return fLength;
}
// PC 0x006320E0
float PartEmitter::GetMotionBlurredParticleAxes(Vector& vXAxis, Vector& vYAxis, const Vector& vTravel,
                                                const Vector& vCameraX, const Vector& vCameraY)
{
    float fTravelX = vTravel * vCameraX;
    float fTravelY = vCameraY * vTravel;
    float fLength = sqrt(fTravelY * fTravelY + fTravelX * fTravelX);
    if (fLength > 0.00001)
    {
        fTravelX *= 1.0f / fLength;
        fTravelY *= 1.0f / fLength;
        vYAxis = fTravelX * vCameraX + fTravelY * vCameraY;
        vXAxis = fTravelY * vCameraX - fTravelX * vCameraY;
    }
    else
    {
        vYAxis = vCameraY;
        vXAxis = vCameraX;
    }
    return fLength;
}

// PC 0x00632260
void PartEmitter::StartEmitterLayer()
{
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_COLOR);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_NORMAL);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_NONE, true, NULL, NULL, NULL, NULL);
}
// PC 0x00632310
void PartEmitter::StopEmitterLayer()
{
    D3DRender::SetDepthMask(TRUE);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_NONE, false, NULL, NULL, NULL, NULL);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_NORMAL);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_COLOR);
    D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::Enable(Aurora::ENABLE_LIGHTING);
}

// PC 0x00633580
void PartEmitter::updateParticleFrame(float fTimeStep)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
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
            bool bRandom = pNode->IsRandomStart() != 0;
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
        (m_nUpdateMode != UPDATE_EXPLOSION || m_bDetonated != true))
    {
        m_fRadius = 0.0f;
        return;
    }

    float fLifeTime = m_fLifeTime;
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    if (!(fLifeTime < 0.0f))
    {
        float fXSize = m_fXSize * 0.01f;
        float fYSize = m_fYSize * 0.01f;
        m_fRadius = fXSize > fYSize ? fXSize : fYSize;

        float fSpeed = m_fVelocity + m_fVelocityRandom;
        if (currentscene != NULL)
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
            fSize = static_cast<ChunkyParticle*>(m_lstActive[0])->m_pGob->m_fMinimumBoundingSphereRadius;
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
// PC 0x00633AB0
void PartEmitter::AnimateParticles(float fTimeStep)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    if (!m_bStarted)
    {
        GetWorld(m_vOrigin, m_qOrientation);
        m_vXAxis = m_qOrientation.xdir();
        m_vYAxis = m_qOrientation.ydir();
        m_vDirection = m_qOrientation.zdir();
        if (m_pAurObject != NULL && static_cast<MdlNodeEmitter*>(m_pMdlNode)->IsNodeInheritingLocal())
        {
            m_vInheritPosition = m_pAurObject->m_vPosition;
        }
        else if (pNode->IsInheritingPart())
        {
            Quaternion qOrientation;
            m_pParent->GetWorld(m_vInheritPosition, qOrientation);
        }
        LightningEmitter* pLightning = AsLightningEmitter();
        if (pLightning != NULL && m_pTarget != 0)
        {
            Vector vDirection = m_pTarget->GetPosition() - m_vOrigin;
            pLightning->m_vTargetDirection = vDirection;
            pLightning->m_vStart = m_vOrigin;
        }
        m_bStarted = true;
    }

    if (m_pAurObject != NULL && static_cast<MdlNodeEmitter*>(m_pMdlNode)->IsNodeInheritingLocal())
    {
        m_vLastInheritPosition = m_vInheritPosition;
        m_vInheritPosition = m_pAurObject->m_vPosition;
    }
    else if (pNode->IsInheritingPart())
    {
        m_vLastInheritPosition = m_vInheritPosition;
        Quaternion qOrientation;
        m_pParent->GetWorld(m_vInheritPosition, qOrientation);
    }

    if ((m_pAurObject == NULL || !static_cast<MdlNodeEmitter*>(m_pMdlNode)->IsNodeInheritingLocal()) &&
        !pNode->IsInheritingPart())
    {
        m_vLastOrigin = m_vOrigin;
    }
    else
    {
        Vector vLastOrigin = m_vOrigin + m_vInheritPosition - m_vLastInheritPosition;
        m_vLastOrigin = vLastOrigin;
    }
    m_qLastOrientation = m_qOrientation;

    GetWorld(m_vOrigin, m_qOrientation);
    m_vXAxis = m_qOrientation.xdir();
    m_vYAxis = m_qOrientation.ydir();
    m_vDirection = m_qOrientation.zdir();
    totalanimatedparticles += m_lstActive.m_nCount;
    Update(fTimeStep);
    CalculateRadius();
}

bool PartEmitter::IsTwoSided(MdlNodeEmitter* pNode)
{
    switch (m_nRenderMode)
    {
        case NORMAL:
        case Linked:
        case Aligned:
        case AlignedToParticleDir:
        case MotionBlurred:
            return true;
        default:
            return pNode->m_nTwoSidedTex != 0;
    }
}
// PC 0x006323F0
void PartEmitter::SetupRenderProperties(bool* pbRestore)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    *pbRestore = false;
    bool bDisableFog = !((Model*)m_pMdlNode->m_pModel)->m_bModelOptionEnabled;
    if (g_LogRenderPaths)
    {
        D3DRender::SaveTextureToFile(m_EmitterMaterial.m_pTexture0);
    }
    m_EmitterMaterial.BindTexture0();
    m_EmitterMaterial.SetBlendingMode();
    D3DRender::SetDepthMask(FALSE);
    if (IsTwoSided(pNode))
    {
        D3DRender::SetPolygonRenderMode(0, Aurora::FILL_SOLID);
        D3DRender::Disable(Aurora::ENABLE_CULL_FACE);
    }
    if (m_nBlendMode == BLEND_NORMAL)
    {
        D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    }
    else if (m_nBlendMode == BLEND_PUNCH_THROUGH)
    {
        D3DRender::Disable(Aurora::ENABLE_BLEND);
        D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
    }
    else if (m_nBlendMode == BLEND_OTHER)
    {
        D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE);
        bDisableFog = true;
    }
    D3DRender::PushCurrentMatrix();
    D3DRender::SetTextureParameteri(Aurora::TEXPARAM_TARGET_2D, Aurora::TEXPARAM_WRAP_S,
                                    Aurora::TEXPARAM_CLAMP_TO_EDGE);
    D3DRender::SetTextureParameteri(Aurora::TEXPARAM_TARGET_2D, Aurora::TEXPARAM_WRAP_T,
                                    Aurora::TEXPARAM_CLAMP_TO_EDGE);
    if (pNode->IsDistortion())
    {
        D3DRender::SetColorMask(FALSE, FALSE, FALSE, FALSE);
        D3DRender::SetStencilFunc(Aurora::CMP_GREATER, 1, 1);
        D3DRender::SetStencilOp(Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP, Aurora::STENCIL_REPLACE);
        D3DRender::SetStencilMask(1);
        D3DRender::Enable(Aurora::ENABLE_STENCIL_TEST);
        g_bNeedDistortion = true;
    }
    if (bDisableFog)
    {
        *pbRestore = D3DRender::IsEnabled(Aurora::ENABLE_FOG) != false;
        D3DRender::Disable(Aurora::ENABLE_FOG);
    }
}
// PC 0x00632740
void PartEmitter::RestoreRenderProperties(bool bRestore)
{
    D3DRender::PopCurrentMatrix();
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    m_EmitterMaterial.UnSetBlendingMode();
    D3DRender::SetPolygonRenderMode(0, Aurora::FILL_SOLID);
    D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
    if (m_nBlendMode == BLEND_PUNCH_THROUGH)
    {
        D3DRender::Enable(Aurora::ENABLE_BLEND);
        D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
    }
    if (bRestore)
    {
        D3DRender::Enable(Aurora::ENABLE_FOG);
    }
    if (pNode->IsDistortion())
    {
        D3DRender::SetColorMask(TRUE, TRUE, TRUE, TRUE);
        D3DRender::SetStencilMask(0);
        D3DRender::Disable(Aurora::ENABLE_STENCIL_TEST);
    }
}
void PartEmitter::chkParticleLife(float fTimeStep)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    if (m_fLifeTime < 0.0f || (m_nUpdateMode == UPDATE_SINGLE && pNode->m_nLoop == 0))
    {
        for (int i = m_lstActive.GetSize() - 1; i >= 0; i--)
        {
            Particle* pParticle = m_lstActive[i];
            pParticle->m_fAge += fTimeStep;
            if (pParticle->m_fAge < 0.0f)
            {
                pParticle->m_fAge = 0.0f;
                pParticle->m_fFrameStartAge = 0.0f;
            }
        }
    }
    else
    {
        bool bChunky = pNode->m_sChunkName[0] != 0;
        for (int i = m_lstActive.GetSize() - 1; i >= 0; i--)
        {
            Particle* pParticle = m_lstActive[i];
            pParticle->m_fAge += fTimeStep;
            if (pParticle->m_fAge >= m_fLifeTime)
            {
                if (pNode->m_nLoop == 0)
                {
                    if (bChunky)
                    {
                        Gob* pGob = ((ChunkyParticle*)pParticle)->m_pGob;
                        if (pGob != NULL)
                        {
                            pGob->AttachToScene(NULL, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
                        }
                    }
                    m_lstActive.m_nCount--;
                    memmove(&m_lstActive[i], &m_lstActive[i + 1], (m_lstActive.GetSize() - i) * sizeof(Particle*));
                    AddDeadParticle(pParticle);
                }
                else
                {
                    pParticle->m_fAge = 0.0f;
                }
            }
        }
    }
}

// PC 0x00632960
void PartEmitter::chkRandom(Particle* pParticle)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);

    if (pNode->IsRandomStart())
    {
        int nRange = abs((int)(m_fFrameEnd - m_fFrameStart) + 1);
        if (nRange != 0)
            pParticle->m_nFrame = (int)((float)(rand() % nRange) + m_fFrameStart);
    }
}

// PC 0x00633FB0
Particle* PartEmitter::GetNewParticle(float fTime, float fObjectScale)
{
    Particle* pParticle;
    float fScale = 1.0f;
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    if (pNode->m_sChunkName[0] != 0)
    {
        fScale = m_fXSizeStart;
        pParticle = new ChunkyParticle(this, fTime);
    }
    else if (cm_lstDeadParticles.m_nCount > 0)
    {
        pParticle = cm_lstDeadParticles[cm_lstDeadParticles.m_nCount - 1];
        cm_lstDeadParticles.m_nCount--;
    }
    else
    {
        pParticle = new Particle(this, fTime);
    }
    if (pParticle != NULL)
    {
        pParticle->initialize(this, fTime, fScale);
        chkRandom(pParticle);
    }
    return pParticle;
}

// PC 0x00635A50
void PartEmitter::AgeParticles(float fTimeStep)
{
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pMdlNode;
    float fRotationStep = fTimeStep * m_fParticleRotation;
    Vector vTarget(0.0f, 0.0f, 0.0f);
    Vector vPrevious;
    Vector vWind(0.0f, 0.0f, 0.0f);
    bool bChunky = pNode->m_sChunkName[0] != 0;
    unsigned char bBouncing = (unsigned char)pNode->m_EmitterFlags.m_bBouncing;
    unsigned char bAffectedByWind = (unsigned char)pNode->m_EmitterFlags.m_bAffectedByWind;
    int nWindCounter = m_lstActive.GetSize();

    // How a particle follows the emitter is the same for all of them
    void (PartEmitter::*pfnInherit)(Particle*);
    if ((unsigned char)static_cast<MdlNodeEmitter*>(m_pMdlNode)->m_EmitterFlags.m_bInheriting)
    {
        pfnInherit = &PartEmitter::moveParticleInherit;
    }
    else if (m_pAurObject != NULL && pNode->IsNodeInheritingLocal())
    {
        pfnInherit = &PartEmitter::moveParticleInheritLocal;
    }
    else if (static_cast<MdlNodeEmitter*>(m_pMdlNode)->IsInheritingPart())
    {
        pfnInherit = &PartEmitter::moveParticleInheritPart;
    }
    else
    {
        pfnInherit = &PartEmitter::moveParticleInheritNone;
    }

    float fBlur;
    float fBlurRest;
    if (m_nRenderMode == MotionBlurred)
    {
        fBlur = 1.0f - (float)pow(2.0f, m_fBlurLength * -0.5f);
        fBlurRest = 1.0f - fBlur;
    }
    if (pNode->m_EmitterFlags.m_bPointToPoint && m_pTarget)
    {
        vTarget = m_pTarget->GetPosition();
        if (m_fTargetSize != 0.0f)
        {
            Vector vRandom;
            vRandom.m_fX = ((float)rand() / 32767.0f - 0.5f) * m_fTargetSize;
            vRandom.m_fY = ((float)rand() / 32767.0f - 0.5f) * m_fTargetSize;
            vRandom.m_fZ = ((float)rand() / 32767.0f - 0.5f) * m_fTargetSize;
            vTarget += vRandom;
        }
    }

    for (int i = m_lstActive.GetSize() - 1; i >= 0; --i)
    {
        Particle* pParticle = m_lstActive[i];
        bool bHidden = false;
        pParticle->m_fAge += fTimeStep;
        if (m_fLifeTime < 0.0f || (m_nUpdateMode == UPDATE_SINGLE && pNode->m_nLoop == 0))
        {
            float fAge = m_lstActive[i]->m_fAge;
            if (fAge < 0.0f)
            {
                m_lstActive[i]->m_fAge = 0.0f;
                m_lstActive[i]->m_fFrameStartAge = 0.0f;
            }
        }
        else
        {
            float fAge = pParticle->m_fAge;
            if (fAge >= m_fLifeTime)
            {
                if (pNode->m_nLoop == 0)
                {
                    if (bChunky)
                    {
                        Gob* pGob = ((ChunkyParticle*)pParticle)->m_pGob;
                        if (pGob != NULL)
                        {
                            pGob->AttachToScene(NULL, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
                        }
                    }
                    m_lstActive.m_nCount--;
                    memmove(&m_lstActive[i], &m_lstActive[i + 1], (m_lstActive.GetSize() - i) * sizeof(Particle*));
                    AddDeadParticle(pParticle);
                    continue;
                }
                pParticle->m_fAge = 0.0f;
            }
        }

        pParticle->m_fRotation += fRotationStep;
        if (pParticle->m_fRotation > EMITTER_FULL_TURN)
        {
            pParticle->m_fRotation -= EMITTER_FULL_TURN;
        }
        else if (pParticle->m_fRotation < -EMITTER_FULL_TURN)
        {
            pParticle->m_fRotation += EMITTER_FULL_TURN;
        }
        if (m_nRenderMode == MotionBlurred)
        {
            pParticle->m_vOrigin = pParticle->m_vOrigin * fBlur + pParticle->m_vPosition * fBlurRest;
        }
        vPrevious = pParticle->m_vPosition;
        AurDrawLine(pParticle->m_vPosition, pParticle->m_vPosition + pParticle->m_vVelocity * fTimeStep);

        if ((unsigned char)pNode->m_EmitterFlags.m_bPointToPoint && m_pTarget)
        {
            if ((unsigned char)pNode->m_EmitterFlags.m_bPointToPointSel)
            {
                Vector vTargetDirection;
                vTargetDirection = m_pTarget->GetOrientation().zdir();
                if (m_fCombineTime != 0.0f)
                {
                    (this->*pfnInherit)(pParticle);
                    if (bAffectedByWind)
                    {
                        moveParticleWind(pParticle, nWindCounter, vWind, fTimeStep, bHidden);
                    }
                    pParticle->m_vPosition += pParticle->m_vVelocity * fTimeStep;
                    pParticle->m_vVelocity.m_fZ -= fTimeStep * m_fMass * 9.81f;
                    pParticle->m_vPosition += pParticle->m_vDrift * pParticle->m_fSpeed * fTimeStep;
                    pParticle->m_fSpeed *= 1.0f - fTimeStep;
                    pParticle->m_fSpeed = 0.0f > pParticle->m_fSpeed ? 0.0f : pParticle->m_fSpeed;
                }
                float fTime = pParticle->m_fAge / m_fLifeTime;
                fTime = min(fTime, 1.0f);
                float fInverse = 1.0f - fTime;
                float fInverseSquared = fInverse * fInverse;
                float fTimeSquared = fTime * fTime;
                float fStartWeight = fInverseSquared * fInverse;
                float fStartControlWeight = fInverseSquared * fTime * 3.0f;
                float fEndControlWeight = fTimeSquared * fInverse * 3.0f;
                float fEndWeight = fTimeSquared * fTime;
                Vector vCurve;
                vCurve = m_vOrigin * fStartWeight +
                         (m_vDirection * m_fPointToPointBezier2 + m_vOrigin) * fStartControlWeight +
                         (vTargetDirection * m_fPointToPointBezier3 + vTarget) * fEndControlWeight +
                         vTarget * fEndWeight;
                float fCombine = (float)pow(fEndWeight, m_fCombineTime);
                pParticle->m_vPosition = vCurve * fCombine + pParticle->m_vPosition * (1.0f - fCombine);
                if (bBouncing)
                {
                    moveParticleBounce(pParticle, vPrevious, fTimeStep, bHidden);
                }
            }
            else
            {
                Vector vDelta;
                (this->*pfnInherit)(pParticle);
                if (bAffectedByWind)
                {
                    moveParticleWind(pParticle, nWindCounter, vWind, fTimeStep, bHidden);
                }
                pParticle->m_vPosition += pParticle->m_vDrift * pParticle->m_fSpeed * fTimeStep;
                pParticle->m_fSpeed *= 1.0f - fTimeStep;
                pParticle->m_fSpeed = 0.0f > pParticle->m_fSpeed ? 0.0f : pParticle->m_fSpeed;
                vDelta = vTarget - pParticle->m_vPosition;
                float fDistance = magnitude(vDelta);
                if (fDistance <= m_fThreshold)
                {
                    bHidden = true;
                }
                else
                {
                    pParticle->m_vVelocity *= (float)pow(m_fDrag, fTimeStep);
                    Vector vAcceleration;
                    vAcceleration = vDelta / fDistance * m_fGravity * fTimeStep;
                    pParticle->m_vPosition += vAcceleration * fTimeStep;
                    pParticle->m_vVelocity += vAcceleration;
                    vDelta = pParticle->m_vPosition - vPrevious;
                    if (!vDelta.IsZero())
                    {
                        pParticle->m_vHeading = normalize(vDelta);
                    }
                    vDelta = vTarget - segmentproject(vPrevious, pParticle->m_vPosition, vTarget);
                    if (vDelta * vDelta <= m_fThreshold * m_fThreshold)
                    {
                        bHidden = true;
                    }
                    else
                    {
                        pParticle->m_vPosition += pParticle->m_vVelocity * fTimeStep;
                        pParticle->m_vVelocity.m_fZ -= fTimeStep * m_fMass * 9.81f;
                        if (bBouncing)
                        {
                            moveParticleBounce(pParticle, vPrevious, fTimeStep, bHidden);
                        }
                    }
                }
            }
        }
        else
        {
            float fSlowDown = 1.0f - fTimeStep;
            fSlowDown = max(0.0f, fSlowDown);

            if (!pParticle->m_bSettled)
            {
                (this->*pfnInherit)(pParticle);
                if (bAffectedByWind)
                {
                    moveParticleWind(pParticle, nWindCounter, vWind, fTimeStep, bHidden);
                }
                pParticle->m_vPosition.m_fX +=
                    (pParticle->m_vDrift.m_fX * pParticle->m_fSpeed + pParticle->m_vVelocity.m_fX) * fTimeStep;
                pParticle->m_vPosition.m_fY +=
                    (pParticle->m_vDrift.m_fY * pParticle->m_fSpeed + pParticle->m_vVelocity.m_fY) * fTimeStep;
                pParticle->m_vPosition.m_fZ +=
                    (pParticle->m_vDrift.m_fZ * pParticle->m_fSpeed + pParticle->m_vVelocity.m_fZ) * fTimeStep;
                pParticle->m_vVelocity.m_fZ -= fTimeStep * m_fMass * 9.81f;
                pParticle->m_fSpeed *= fSlowDown;
                if (bBouncing)
                {
                    moveParticleBounce(pParticle, vPrevious, fTimeStep, bHidden);
                }
            }
        }

        if (bHidden)
        {
            AddDeadParticle(pParticle);
            m_lstActive.DelIndex(i);
        }
    }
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

FountainEmitter::FountainEmitter(MdlNode* pNode)
    : PartEmitter(pNode)
{
    m_nUpdateMode = UPDATE_FOUNTAIN;
}

// PC 0x006368A0
void FountainEmitter::Update(float fTimeStep)
{
    float fBirthRate = m_fBirthRate;
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    float fScale;
    if (m_pAurObject != NULL)
    {
        fScale = m_pAurObject->m_fScale;
    }
    else
    {
        fScale = 1.0f;
    }

    AgeParticles(fTimeStep);

    int nVariation;
    roundToInt(nVariation, m_fBirthRateRandom);
    if (nVariation > 0)
    {
        fBirthRate += rand() % (2 * nVariation) - nVariation;
        fBirthRate = max(fBirthRate, 0.0f);
    }

    if ((int)fBirthRate > 0)
    {
        float fInterval = 1.0f / fBirthRate;
        if (pNode->m_nSpawnType != 0)
        {
            Vector vDistance = m_vOrigin - (m_vLastOrigin - m_vSpawnRemainder);
            float fDistance = magnitude(vDistance);
            Vector vDirection = vDistance;
            if (fDistance != 0.0f)
            {
                vDirection /= fDistance;
            }
            int nParticles = (int)(fDistance * fBirthRate);
            for (int i = 0; i < nParticles; i++)
            {
                Particle* pParticle = GetNewParticle(fTimeStep, fScale);
                if (pParticle != NULL)
                {
                    m_lstActive.Add(pParticle);
                    if (m_fXSize == 0.0f && m_fYSize == 0.0f)
                    {
                        pParticle->m_vPosition = m_vLastOrigin - m_vSpawnRemainder + ((i + 1) * fInterval) * vDirection;
                    }
                }
            }
            m_vSpawnRemainder = vDistance - (nParticles * fInterval) * vDirection;
        }
        else
        {
            m_fBirthElapsed += fTimeStep;
            if (m_fBirthElapsed >= fInterval)
            {
                int nParticles = (int)(fBirthRate * m_fBirthElapsed) % ((int)fBirthRate + 1);
                for (int i = 0; i < nParticles; i++)
                {
                    Particle* pParticle = GetNewParticle(fTimeStep, fScale);
                    if (pParticle != NULL)
                    {
                        m_lstActive.Add(pParticle);
                    }
                }
                m_fBirthElapsed = 0.0f;
            }
        }
    }
}

// PC 0x0063C510
ExplosionEmitter::ExplosionEmitter(MdlNode* pNode)
    : PartEmitter(pNode)
{
    m_nUpdateMode = UPDATE_EXPLOSION;
}

// PC 0x00636C90
void ExplosionEmitter::Update(float fTimeStep)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    int nParticles = (int)m_fBirthRate;
    float fScale;
    if (m_pAurObject != NULL)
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
            if (pParticle != NULL)
            {
                m_lstActive.Add(pParticle);
            }
        }
    }
    m_bDetonated = false;
}

// PC 0x0063C540
SingleEmitter::SingleEmitter(MdlNode* pNode)
    : PartEmitter(pNode)
{
    m_nUpdateMode = UPDATE_SINGLE;
}

// PC 0x00636DF0
void SingleEmitter::Update(float fTimeStep)
{
    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    int nParticles = (int)m_fBirthRate;
    int nActive = m_lstActive.m_nCount;
    Particle* pParticle;
    if (nParticles != 0)
    {
        int nPositions = pNode->m_lstBatchPositions.m_nCount;
        if (nActive == 0)
        {
            if (nPositions != 0)
            {
                int nCount = nPositions;
                if (nParticles < nCount)
                {
                    nCount = nParticles;
                }
                for (int i = 0; i < nCount; i++)
                {
                    pParticle = GetNewParticle(fTimeStep, 1.0f);
                    if (pParticle != NULL)
                    {
                        pParticle->m_vPosition = m_qOrientation * pNode->m_lstBatchPositions[i] + m_vOrigin;
                        m_lstActive.Add(pParticle);
                    }
                }
            }
            else
            {
                pParticle = GetNewParticle(fTimeStep, 1.0f);
                if (pParticle != NULL)
                {
                    m_lstActive.Add(pParticle);
                }
            }
        }
        else
        {
            if (nPositions != 0)
            {
                int nCount = min(nParticles, nPositions);
                if (nActive < nCount)
                {
                    for (int i = nActive; i < nCount; i++)
                    {
                        pParticle = GetNewParticle(fTimeStep, 1.0f);
                        if (pParticle != NULL)
                        {
                            pParticle->m_vPosition = m_qOrientation * pNode->m_lstBatchPositions[i] + m_vOrigin;
                            m_lstActive.Add(pParticle);
                        }
                    }
                }
                else
                {
                    while (nActive > nCount)
                    {
                        Particle* pParticle = m_lstActive[nActive - 1];
                        m_lstActive.DelIndex(nActive - 1);
                        AddDeadParticle(pParticle);
                        nActive--;
                    }
                }
            }
            AgeParticles(fTimeStep);
        }
    }
    else
    {
        while (nActive > 0)
        {
            Particle* pParticle = m_lstActive[nActive - 1];
            m_lstActive.DelIndex(nActive - 1);
            AddDeadParticle(pParticle);
            nActive--;
        }
    }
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
    m_lstTangents.SetSize(2);
    m_lstPreviousTangents.SetSize(2);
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
    if (m_pAurObject != NULL)
    {
        m_pEmitterTargetCallback = m_pAurObject->RegisterIDCallBack(SetEmitterTarget, AURORA_EVENT_EMITTER_TARGET,
                                                                    this, 10.0f, true);
    }

    MdlNodeEmitter* pNode = static_cast<MdlNodeEmitter*>(m_pMdlNode);
    m_lstBranches.SetSize(pNode->m_nNumBranches);
    m_lstBranchIndices.SetSize(pNode->m_nNumBranches);
    m_lstControlPoints.SetSize(0);
    m_lstPreviousPoints.SetSize(0);
    m_lstTangents.SetSize(0);
    m_lstPreviousTangents.SetSize(0);
    m_fControlPointElapsed = m_fControlPointDelay + 1.0f;
    for (int i = 0; i < pNode->m_nNumBranches; i++)
    {
        m_lstBranches[i] = new LightningEmitter(m_pMdlNode);
        m_lstBranches[i]->InitializeBranch();
    }
}

// PC 0x00634170
void LightningEmitter::UpdateBranches()
{
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pMdlNode;
    m_nBranches = 0;
    Vector vSpan;
    Vector vDirection;
    if (pNode->m_nNumBranches == 0 || m_bBranch)
    {
        return;
    }

    vSpan = m_lstActive[m_lstActive.GetSize() - 1]->m_vPosition - m_lstActive[0]->m_vPosition;
    float fLength = magnitude(vSpan);
    vDirection = vSpan / fLength;
    Vector vPerpendicular;
    vPerpendicular = Orth(vDirection);
    if (fLength < 1.0f)
    {
        return;
    }

    m_nBranches = rand() % (pNode->m_nNumBranches + 1);
    for (int i = 0; i < m_nBranches; i++)
    {
        LightningEmitter* pBranch = m_lstBranches[i];
        float fPosition = 0.8f * ((float)rand() / 32768.0f) + 0.1f;
        pBranch->m_fXSizeStart = m_fXSizeStart * (1.0f - fPosition);
        pBranch->m_fXSizeMid = m_fXSizeMid * (1.0f - fPosition);
        pBranch->m_fXSizeEnd = m_fXSizeEnd * (1.0f - fPosition);
        pBranch->m_fYSizeStart = m_fYSizeStart * (1.0f - fPosition);
        pBranch->m_fYSizeMid = m_fYSizeMid * (1.0f - fPosition);
        pBranch->m_fYSizeEnd = m_fYSizeEnd * (1.0f - fPosition);
        m_lstBranchIndices[i] = (int)((m_lstActive.GetSize() - 1) * fPosition + 0.5f);
        pBranch->m_lstControlPoints[0] = pBranch->m_vOrigin =
            m_lstActive[m_lstBranchIndices[i]]->m_vPosition;
        Quaternion qTilt;
        Quaternion qTurn;
        if (fPosition > 0.5f)
        {
            // The branch ends where the bolt ends.
            pBranch->m_fTargetSize = m_fTargetSize;
            pBranch->m_lstControlPoints[1] = m_pTarget->GetPosition();
            qTilt = Quaternion(vPerpendicular, LIGHTNING_BRANCH_TILT * ((float)rand() / 32768.0f));
            qTurn = Quaternion(vDirection, EMITTER_FULL_TURN * ((float)rand() / 32768.0f));
            pBranch->m_lstTangents[0] = qTurn * (qTilt * vDirection) * m_fTangentLength;
            pBranch->m_lstTangents[1] = m_lstTangents[m_lstTangents.GetSize() - 1];
        }
        else
        {
            float fReach = fLength * 0.5f;
            float fAlong = (0.5f * ((float)rand() / 32768.0f + 1.0f)) * fReach;
            float fAside = (0.75f * ((float)rand() / 32768.0f) + 0.25f) * fReach;
            qTurn = Quaternion(vDirection, EMITTER_FULL_TURN * ((float)rand() / 32768.0f));
            Vector vAside = qTurn * vPerpendicular;
            pBranch->m_lstControlPoints[1] = pBranch->m_lstControlPoints[0] + vDirection * fAlong +
                                                     vAside * fAside;
            pBranch->m_fTargetSize = 0.0f;
            Vector vBranchDirection = normalize(pBranch->m_lstControlPoints[1] - pBranch->m_lstControlPoints[0]);
            Vector vBranchPerpendicular = Orth(vBranchDirection);
            qTilt = Quaternion(vBranchPerpendicular, LIGHTNING_BRANCH_TILT * (((float)rand()) / 32768.0f));
            qTurn = Quaternion(vBranchDirection, EMITTER_FULL_TURN * ((float)rand() / 32768.0f));
            pBranch->m_lstTangents[0] = qTurn * (qTilt * vBranchDirection) * m_fTangentLength;
            pBranch->m_lstTangents[1] = -pBranch->m_lstTangents[0];
        }
        pBranch->m_pTarget->SetPosition(pBranch->m_lstControlPoints[1]);
        pBranch->m_fControlPointElapsed = m_fControlPointDelay;
        pBranch->m_fLightningElapsed = m_fLightningDelay;
    }
}

// A random value from -0.5 to 0.5.
static float RandomOffset()
{
    return (((float)rand()) / (float)RAND_MAX) - 0.5f;
}

// PC 0x00634F00
void LightningEmitter::UpdateEndControlPoints()
{
    char bBranch = m_bBranch;
    if (!bBranch)
    {
        Particle particle(this, 0.0f);
        Vector vJitter(RandomOffset() * m_fTargetSize, RandomOffset() * m_fTargetSize, RandomOffset() * m_fTargetSize);
        particle.SetRandomPosition(m_fXSize, m_fYSize);
        m_lstControlPoints[0] = particle.m_vPosition;
        List<Vector>& lstControlPoints = m_lstControlPoints;
        lstControlPoints[lstControlPoints.m_nCount - 1] = vJitter + m_pTarget->GetPosition();
        m_lstTangents[0] = m_qOrientation.zdir() * m_fTangentLength;
        m_lstTangents[m_lstTangents.GetSize() - 1] = -m_pTarget->GetOrientation().zdir() * m_fTangentLength;
    }
}

// PC 0x00637320
void LightningEmitter::UpdateControlPoints()
{
    if (m_bBranch)
        return;

    int i;
    Vector vTargetForward;
    Vector vForward;
    vTargetForward = m_pTarget->GetOrientation().zdir();
    vForward = m_qOrientation.zdir();
    float fDistance = magnitude(m_pTarget->GetPosition() - m_vOrigin);
    int nPrevious = m_lstControlPoints.m_nCount;
    int nControlPoints = (int)(fDistance * m_fNumControlPoints + 0.5f) + 2;
    for (i = 0; i < nPrevious; i++)
    {
        m_lstPreviousPoints.m_pList[i] = m_lstControlPoints.m_pList[i];
        m_lstPreviousTangents.m_pList[i] = m_lstTangents.m_pList[i];
    }
    m_lstControlPoints.SetSize(nControlPoints);
    m_lstPreviousPoints.SetSize(nControlPoints);
    m_lstTangents.SetSize(nControlPoints);
    m_lstPreviousTangents.SetSize(nControlPoints);
    UpdateEndControlPoints();

    // The points between the ends lie on the curve that leaves the emitter and enters the target
    Vector& vFirst = m_lstControlPoints.m_pList[0];
    Vector vTangent(0.0f, 0.0f, 0.0f);
    Vector& vLast = m_lstControlPoints.m_pList[m_lstControlPoints.m_nCount - 1];
    int nLast;
    for (i = 1, nLast = nControlPoints - 1; i < nLast; i++)
    {
        float fTime = (float)i / (float)nLast;
        float fOther = 1.0f - fTime;
        float fStartWeight = fOther * fOther * fOther;
        float fStartControlWeight = fOther * fOther * fTime * 3.0f;
        float fEndControlWeight = fOther * fTime * fTime * 3.0f;
        float fEndWeight = fTime * fTime * fTime;
        Vector& vPoint = m_lstControlPoints.m_pList[i];
        vPoint = vFirst * fStartWeight + (vFirst + vForward * m_fTangentLength) * fStartControlWeight +
                                        (vLast + vTargetForward * m_fTangentLength) * fEndControlWeight + vLast * fEndWeight;
        fStartWeight = fOther * fOther * -3.0f;
        fStartControlWeight = fOther * (1.0f - 3.0f * fTime) * 3.0f;
        fEndControlWeight = (2.0f - 3.0f * fTime) * fTime * 3.0f;
        fEndWeight = fTime * fTime * 3.0f;
        vTangent = vFirst * fStartWeight + (vFirst + vForward * m_fTangentLength) * fStartControlWeight +
                   (vLast + vTargetForward * m_fTangentLength) * fEndControlWeight + vLast * fEndWeight;
        vTangent.Normalize();
        m_lstTangents.m_pList[i] = vTangent * m_fTangentLength;
    }
    for (i = 0; i < nControlPoints; i++)
    {
        if (i != 0 && i != nLast)
        {
            if (m_fControlPointRadius != 0.0f)
            {
                float fRandom = (float)rand() / 32767.0f;
                float fRadius = (fRandom - 0.5f) * m_fControlPointRadius;
                float fOffset = 2.0f * fRadius;
                float fYaw = (float)rand() / 32768.0f;
                const Vector& vOffset = YawPitchRoll(360.0f * fYaw, 180.0f * ((float)rand() / 32768.0f), 0.0f).zdir();
                m_lstControlPoints.m_pList[i] += vOffset * fOffset;
            }
            if (m_fTangentSpread != 0.0f)
            {
                Vector vAxis = Orth(m_lstTangents.m_pList[i]);
                Quaternion qSwing(vAxis, (m_fTangentSpread * ((float)rand() / 32768.0f)) * DEG_TO_RAD);
                Quaternion qSpin(m_lstTangents[i], (m_fTangentSpread * ((float)rand() / 32768.0f)) * DEG_TO_RAD);
                const Quaternion& qTurn = qSwing * qSpin;
                m_lstTangents.m_pList[i] = qTurn * m_lstTangents.m_pList[i];
            }
        }
    }
    for (int nPoint = nPrevious; nPoint < nControlPoints; nPoint++)
    {
        m_lstPreviousPoints.m_pList[nPoint] = m_lstControlPoints.m_pList[nPoint];
        m_lstPreviousTangents.m_pList[nPoint] = m_lstTangents.m_pList[nPoint];
    }
}
// PC 0x00637EB0
void LightningEmitter::UpdateParticlePositions(float fBlend, float fTimeStep)
{
    int i;
    int nPoints = m_lstControlPoints.m_nCount;
    float fStart = 0.0f;
    int nPoint = 0;
    float fEnd = fStart + 1.0f / (float)(nPoints - 1);
    float fPrevious = 1.0f - fBlend;
    int nParticles = (int)(magnitude(m_pTarget->GetPosition() - m_vOrigin) * m_fLightningSubDivisions);
    if (nParticles < 2)
    {
        nParticles = 2;
    }
    while (m_lstActive.m_nCount < nParticles)
    {
        Particle* pParticle = GetNewParticle(fTimeStep, 1.0f);
        if (pParticle == NULL)
        {
            break;
        }
        m_lstActive.Add(pParticle);
    }
    while (m_lstActive.m_nCount > nParticles)
    {
        AddDeadParticle(m_lstActive[m_lstActive.m_nCount - 1]);
        m_lstActive.m_nCount--;
    }
    if (m_lstActive.m_nCount == nParticles)
    {
        Vector vFirst = m_lstPreviousPoints[0] * (1.0f - fBlend) + m_lstControlPoints[0] * fBlend;
        m_lstActive[0]->m_vPosition = vFirst;
        Vector vLast = m_lstPreviousPoints[m_lstControlPoints.m_nCount - 1] * (1.0f - fBlend) +
                       m_lstControlPoints[m_lstControlPoints.m_nCount - 1] * fBlend;
        m_lstActive[m_lstActive.m_nCount - 1]->m_vPosition = vLast;
        for (i = 1; i < nParticles - 1; ++i)
        {
            float fPosition = (float)i / (float)(m_lstActive.m_nCount - 1);
            while (fPosition > fEnd + LIGHTNING_POSITION_TOLERANCE)
            {
                ++nPoint;
                fStart = fEnd;
                fEnd = fStart + 1.0f / (float)(nPoints - 1);
            }
            float fTime = (fPosition - fStart) / (fEnd - fStart);
            if (fTime > 1.0f)
            {
                fTime = 1.0f;
            }
            float fInverse = 1.0f - fTime;

            float fStartWeight = fInverse * fInverse * fInverse;
            float fStartControlWeight = fInverse * fInverse * fTime * 3.0f;
            float fEndControlWeight = fInverse * fTime * fTime * 3.0f;
            float fEndWeight = fTime * fTime * fTime;
            Vector& vStartPoint = m_lstControlPoints[nPoint];
            Vector& vStartTangent = m_lstTangents[nPoint];
            Vector& vPreviousStartPoint = m_lstPreviousPoints[nPoint];
            Vector& vPreviousStartTangent = m_lstPreviousTangents[nPoint];
            Vector& vEndPoint = m_lstControlPoints[nPoint + 1];
            Vector& vEndTangent = m_lstTangents[nPoint + 1];
            Vector& vPreviousEndPoint = m_lstPreviousPoints[nPoint + 1];
            Vector& vPreviousEndTangent = m_lstPreviousTangents[nPoint + 1];
            Vector vPosition =
                (vPreviousStartPoint * fPrevious + vStartPoint * fBlend) * fStartWeight +
                ((vPreviousStartPoint * fPrevious + vStartPoint * fBlend) +
                 (vPreviousStartTangent * fPrevious + vStartTangent * fBlend)) * fStartControlWeight +
                ((vPreviousEndPoint * fPrevious + vEndPoint * fBlend) -
                 (vPreviousEndTangent * fPrevious + vEndTangent * fBlend)) * fEndControlWeight +
                (vPreviousEndPoint * fPrevious + vEndPoint * fBlend) * fEndWeight;
            m_lstActive[i]->m_vPosition = vPosition;
        }

        Vector vDistance;
        vDistance = m_lstActive[0]->m_vPosition - m_lstActive[m_lstActive.m_nCount - 1]->m_vPosition;
        if (!vDistance.IsZero())
        {
            float fRange = magnitude(vDistance) * 0.5f / (float)m_lstActive.m_nCount;
            fRange *= m_fLightningScale * m_fScale;
            Vector vLongitudinal;
            vLongitudinal = normalize(vDistance) * fRange;
            Vector vDirection;
            Vector vJitterDirection;
            vJitterDirection = m_qOrientation * Orth(vDistance);
            float fZigZag = m_fLightningZigZag;
            for (i = 1; i < m_lstActive.m_nCount - 1; ++i)
            {
                if (fZigZag != 0.0f)
                {
                    vJitterDirection = Quaternion(vDistance, (((float)rand() / 32767.0f - 0.5f) * 2.0f) * fZigZag * 0.017453292f) *
                                       vJitterDirection;
                }
                float fPosition = (float)i / (float)m_lstActive.m_nCount;
                if (fPosition > 0.5f)
                {
                    fPosition = 1.0f - fPosition;
                }
                float fRandom = (float)rand() / 32768.0f;
                float fOffset = fRandom * (m_fLightningRadius * (fPosition * 2.0f));
                float fAlong = ((float)rand() / 32767.0f - 0.5f) * 2.0f;
                Vector vOffset;
                vOffset = vLongitudinal * fAlong;
                m_lstActive[i]->m_vPosition += vJitterDirection * fOffset + vOffset;
            }
            // Each branch starts at the particle nearest to its first control point.
            float fLength = magnitude(vDistance);
            vDirection = vDistance / fLength;
            for (int nBranch = 0; nBranch < m_nBranches; ++nBranch)
            {
                LightningEmitter* pBranch = m_lstBranches[nBranch];
                Vector vPoint = pBranch->m_lstControlPoints[0];
                float fPosition = (vPoint - m_lstActive[0]->m_vPosition) * vDirection / fLength;
                if (fPosition < 0.0f)
                {
                    fPosition = 0.0f;
                }
                else if (fPosition > 1.0f)
                {
                    fPosition = 1.0f;
                }
                m_lstBranchIndices[nBranch] = (int)((float)(m_lstActive.m_nCount - 1) * fPosition + 0.5f);
                pBranch->m_vOrigin = pBranch->m_lstControlPoints[0];
                pBranch->m_lstPreviousPoints[0] = m_lstActive[m_lstBranchIndices[nBranch]]->m_vPosition;
                pBranch->m_fLightningElapsed = m_fLightningDelay;
            }
        }
        m_vTargetDirection = m_pTarget->GetPosition() - m_vOrigin;
        m_vStart = m_vOrigin;
    }
}

// PC 0x00638DC0
void LightningEmitter::Update(float fTimeStep)
{
    MdlNodeEmitter* pNode = (MdlNodeEmitter*)m_pMdlNode;
    if (!m_pTarget)
    {
        for (int i = 0; i < m_lstActive.m_nCount; ++i)
        {
            AddDeadParticle(m_lstActive[i]);
        }
        m_lstActive.m_nCount = 0;
        return;
    }

    for (int i = 0; i < m_lstActive.m_nCount; ++i)
    {
        Particle* pParticle = m_lstActive[i];
        if (pParticle->m_fAge == pParticle->m_fFrameStartAge)
        {
            pParticle->m_fAge = 0.0f;
            pParticle->m_fFrameStartAge = 0.0f;
            pParticle->m_fFrameAge = 0.0f;
        }
        pParticle->m_fAge += fTimeStep;
    }
    UpdateParticleOldPositions(fTimeStep);

    bool bUpdateBranches = false;
    m_fLightningElapsed += fTimeStep;
    m_fControlPointElapsed += fTimeStep;
    bool bUpdateParticles = true;
    if (m_fControlPointElapsed > m_fControlPointDelay)
    {
        m_fControlPointElapsed = 0.0f;
        m_fLightningElapsed = 0.0f;
        bUpdateBranches = true;
        UpdateControlPoints();
    }
    else if (m_fLightningElapsed > m_fLightningDelay)
    {
        m_fLightningElapsed = 0.0f;
        UpdateEndControlPoints();
    }
    else
    {
        bUpdateParticles = false;
    }
    if (bUpdateParticles)
    {
        float fBlend;
        if (pNode->m_nControlPointSmoothing != 0 && !m_bBranch)
        {
            fBlend = m_fControlPointElapsed / m_fControlPointDelay;
        }
        else
        {
            fBlend = 1.0f;
        }
        UpdateParticlePositions(fBlend, fTimeStep);
    }
    else if (!m_bBranch)
    {
        // Between two strokes the bolt only turns and moves with its ends.
        Vector vNewDirection = m_pTarget->GetPosition() - m_vOrigin;
        Quaternion qRotation = RotationArc(m_vTargetDirection, vNewDirection);
        if (magnitude(m_vOrigin - m_vStart) >= LIGHTNING_MOVE_TOLERANCE ||
            magnitude(m_pTarget->GetPosition() - m_vStart - m_vTargetDirection) >= LIGHTNING_MOVE_TOLERANCE)
        {
            for (int i = 0; i < m_lstControlPoints.m_nCount; ++i)
            {
                Vector vPoint = qRotation * (m_lstControlPoints[i] - m_vStart) + m_vOrigin;
                m_lstControlPoints[i] = vPoint;
                m_lstTangents[i] = qRotation * m_lstTangents[i];
                Vector vPreviousPoint = qRotation * (m_lstPreviousPoints[i] - m_vStart) + m_vOrigin;
                m_lstPreviousPoints[i] = vPreviousPoint;
                m_lstPreviousTangents[i] = qRotation * m_lstPreviousTangents[i];
            }
            for (int i = 0; i < m_lstActive.m_nCount; ++i)
            {
                m_lstActive[i]->m_vPosition = qRotation * (m_lstActive[i]->m_vPosition - m_vStart) + m_vOrigin;
            }
            for (int nBranch = 0; nBranch < m_nBranches; ++nBranch)
            {
                LightningEmitter* pBranch = m_lstBranches[nBranch];
                for (int i = 0; i < pBranch->m_lstControlPoints.m_nCount; ++i)
                {
                    pBranch->m_lstControlPoints[i] = qRotation * (pBranch->m_lstControlPoints[i] - m_vStart) + m_vOrigin;
                    pBranch->m_lstTangents[i] = qRotation * pBranch->m_lstTangents[i];
                }
                pBranch->m_vOrigin = qRotation * (pBranch->m_vOrigin - m_vStart) + m_vOrigin;
                Vector vPosition;
                vPosition = pBranch->m_pTarget->GetPosition();
                vPosition = qRotation * (vPosition - m_vStart) + m_vOrigin;
                pBranch->m_pTarget->SetPosition(vPosition);
            }
            m_vTargetDirection = vNewDirection;
            m_vStart = m_vOrigin;
        }
    }
    if (bUpdateBranches)
    {
        UpdateBranches();
    }
    for (int i = 0; i < m_nBranches; ++i)
    {
        m_lstBranches[i]->Update(fTimeStep);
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
            float fTime = min(fTimeStep, 0.1f);
            if (pGob != NULL)
            {
                fTime *= pGob->GetAnimationSpeed() * pGob->GetBaseAnimationSpeed();
            }
            else
            {
                fTime *= pScene->GetEnvironmentSpeed();
            }
            AnimateParticles(fTime);
        }
    }
}

void PartEmitter::DoPostRendering()
{
}

// PC 0x00635280
void PartEmitter::ISRDoPreRendering(Scene* pScene, float fDistance)
{
    DoPreRendering(pScene, fDistance);
}

bool PartEmitter::ISRShouldTestVisibility()
{
    return false;
}

// PC 0x006329F0
void PartEmitter::ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum)
{
    vMinimum = m_vOrigin - m_fRadius * Vector(1.0f, 1.0f, 1.0f);
    vMaximum = m_vOrigin - m_fRadius * Vector(1.0f, 1.0f, 1.0f);
}

CHitInfo g_EmitterHitInfo(1, 0);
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

void PartEmitter::ISRDoPostRendering()
{
}

// PC 0x00632AB0
bool PartEmitter::ISRIsEffect()
{
    return ((Model*)m_pMdlNode->m_pModel)->m_Classification.m_bEmitterBounds != 0;
}

bool PartEmitter::ISRIsTransparent()
{
    return true;
}
// PC 0x00632AC0
float PartEmitter::ISRGetDistance()
{
    Vector vToEmitter = m_vOrigin - CurrentCamera->Gob::m_vPosition;

    return fabs(vToEmitter * CurrentCamera->GetLookDir());
}

// PC 0x00632B20
RenderParticle::RenderParticle()
{
    m_bBoundsValid = false;
}

RenderParticle::~RenderParticle()
{
}
// PC 0x00632B50
void RenderParticle::ISRDoPreRendering(Scene* pScene, float fDistance)
{
    if (!m_bBoundsValid)
    {
        Vector vCorner0(m_aVertices[0].position[0], m_aVertices[0].position[1], m_aVertices[0].position[2]);
        Vector vCorner1(m_aVertices[1].position[0], m_aVertices[1].position[1], m_aVertices[1].position[2]);
        Vector vCorner2(m_aVertices[2].position[0], m_aVertices[2].position[1], m_aVertices[2].position[2]);
        Vector vCorner3(m_aVertices[3].position[0], m_aVertices[3].position[1], m_aVertices[3].position[2]);
        m_vMinimum = vCorner0;
        m_vMaximum = vCorner1;
        m_vMinimum = VectorMin(m_vMinimum, vCorner1);
        m_vMaximum = VectorMax(m_vMaximum, vCorner1);
        m_vMinimum = VectorMin(m_vMinimum, vCorner2);
        m_vMaximum = VectorMax(m_vMaximum, vCorner2);
        m_vMinimum = VectorMin(m_vMinimum, vCorner3);
        m_vMaximum = VectorMax(m_vMaximum, vCorner3);
        if (CurrentCamera == NULL)
        {
            m_fDistance = 0.0f;
        }
        else
        {
            Vector vLookDir = CurrentCamera->GetLookDir();
            float fCorner0 = (vCorner0 - CurrentCamera->Gob::m_vPosition) * vLookDir;
            float fCorner1 = (vCorner1 - CurrentCamera->Gob::m_vPosition) * vLookDir;
            float fCorner2 = (vCorner2 - CurrentCamera->Gob::m_vPosition) * vLookDir;
            float fCorner3 = (vCorner3 - CurrentCamera->Gob::m_vPosition) * vLookDir;
            bool bSameSide = fCorner0 * fCorner1 > 0.0f && fCorner1 * fCorner2 > 0.0f && fCorner2 * fCorner3 > 0.0f;
            if (!bSameSide)
            {
                m_fDistance = 0.0f;
            }
            else
            {
                m_fDistance = fabs(fCorner0);
                float fDistance1 = fabs(fCorner1);
                m_fDistance = __min(m_fDistance, fDistance1);
                float fDistance2 = fabs(fCorner2);
                m_fDistance = __min(m_fDistance, fDistance2);
                float fDistance3 = fabs(fCorner3);
                m_fDistance = __min(m_fDistance, fDistance3);
            }
        }
        m_bBoundsValid = true;
    }
}

bool RenderParticle::ISRShouldTestVisibility()
{
    return false;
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

void RenderParticle::ISRDoPostRendering()
{
}

bool RenderParticle::ISRIsEffect()
{
    return false;
}

bool RenderParticle::ISRIsTransparent()
{
    return true;
}
// PC 0x00632F10
float RenderParticle::ISRGetDistance()
{
    return m_fDistance;
}
// PC 0x00632F20
void RenderParticle::GetSphere(Vector& vCenter, float& fRadius) const
{
    Vector vCorner0(m_aVertices[0].position[0], m_aVertices[0].position[1], m_aVertices[0].position[2]);
    Vector vCorner1(m_aVertices[1].position[0], m_aVertices[1].position[1], m_aVertices[1].position[2]);
    Vector vCorner2(m_aVertices[2].position[0], m_aVertices[2].position[1], m_aVertices[2].position[2]);
    Vector vCorner3(m_aVertices[3].position[0], m_aVertices[3].position[1], m_aVertices[3].position[2]);
    vCenter = (vCorner0 + vCorner1 + vCorner2 + vCorner3) / 4.0f;
    fRadius = 0.0f;
    float fDistance = magnitude(vCorner0 - vCenter);
    fRadius = __max(fRadius, fDistance);
    fDistance = magnitude(vCorner1 - vCenter);
    fRadius = __max(fRadius, fDistance);
    fDistance = magnitude(vCorner2 - vCenter);
    fRadius = __max(fRadius, fDistance);
    fDistance = magnitude(vCorner3 - vCenter);
    fRadius = __max(fRadius, fDistance);
}
