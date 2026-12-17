#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "auremitter.h"
#include "aurmodel.h"
#include "aurscene.h"
#include "aurmaterial.h"
#include "aurwindmanager.h"
#include "aurvertexprog.h"

int totalparticles = 0;
int totalemitters = 0;
int enableemitters = 1;
int renderemitters = 1;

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

// PC 0x006351B0
void PartEmitter::ClearDeadPool()
{
    while (cm_lstToBeDeletedParticles.m_nCount)
    {
        delete cm_lstToBeDeletedParticles[cm_lstToBeDeletedParticles.m_nCount - 1];
        cm_lstToBeDeletedParticles.m_nCount--;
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

// PC 0x0063CE90
void PartEmitter::ISRRender(Scene* pScene)
{
    VertexProgram::SetCacheDirty();
    if (renderemitters && enableemitters)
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
