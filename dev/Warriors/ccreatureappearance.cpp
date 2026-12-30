///////////////////////////////////////////////////////////////////////////////
//  ccreatureappearance.cpp
//
//  The appearance of a creature: models, skeleton and shadows.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "ccreatureappearance.h"
#include "canimbase.h"
#include "canimbasehead.h"
#include "cappbase.h"
#include "ccrusteffect.h"
#include "cgameobject.h"
#include "crules.h"

// The row of an appearance that was not set yet

// The models of a creature
#define MODEL_BODY                  255
#define MODEL_HEAD                  254

// The speeds of an appearance without its own
#define DEFAULT_ACCELERATION        25.0f
#define DEFAULT_MAX_SPEED           6.0f
#define DEFAULT_SNEAK_SPEED         0.7f
#define DEFAULT_WALK_SPEED          2.0f
#define DEFAULT_JOG_SPEED           3.0f
#define DEFAULT_RUN_SPEED           4.0f

// The heights of a creature: a model without a head bone counts as this tall
const unsigned char CCreatureAppearance::CREATURE_APPEARANCE_INVALID_BYTE = 15;
const unsigned short CCreatureAppearance::CREATURE_APPEARANCE_INVALID_WORD = 0xFFFF;
#define DEFAULT_CREATURE_HEIGHT     1.5f

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00450250
CCreatureAppearance::CCreatureAppearance(CAnimBaseHead* pAnimBase)
{
    EXOWARNING(pAnimBase != NULL, "CCreatureAppearance(): pAnimBase is NULL!");
    m_nAppearance = CREATURE_APPEARANCE_INVALID_WORD;
    m_nHeadAppearance = CREATURE_APPEARANCE_INVALID_WORD;
    m_fAnimationScale = 1.0f;
    m_fVisualEffectScale = 1.0f;
    m_bBodyChanged = 0;
    m_fDriveAcceleration = 0.0f;
    m_fDriveMaxSpeed = 0.0f;
    m_fBaseDriveMaxSpeed = 0.0f;
    m_fRunSpeed = 0.0f;
    m_nSpinRate = 0;
    m_nAnimModFlags = 0;
    m_nAnimGroupsBlocked = 0;
    m_nSkeletonRow = 0;
    m_bEvadeAI = FALSE;
    m_bFullShadows = TRUE;
    m_bPlayDamageAnimations = TRUE;
    m_pAnimBase = pAnimBase;
    m_nSpawnCrust = -1;
}

// PC 0x00450740
BOOL CCreatureAppearance::CreateSpawnCrust(int nAppearance)
{
    int nSpawnCrust = -1;
    C2DA* pAppearanceTable = g_pRules->Get2DArrays()->GetAppearanceTable();
    if (pAppearanceTable && m_pAnimBase)
    {
        if (!pAppearanceTable->GetINTEntry(nAppearance, "SpawnCrust", &nSpawnCrust))
        {
            return FALSE;
        }
        if (m_nSpawnCrust == nSpawnCrust)
        {
            return TRUE;
        }
        CCrustEffect::Finish(m_pAnimBase->GetOwner(), m_nSpawnCrust, FALSE);
        m_nSpawnCrust = nSpawnCrust;
        if (CCrustEffect::Create(m_nSpawnCrust, m_pAnimBase->GetOwner(), EFFECT_LOD_NEVER, CRUST_DURATION_PERMANENT, TRUE, TRUE, TRUE))
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00450880
BOOL CCreatureAppearance::InitShadowSets(int nAppearance)
{
    Gob* pModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
    if (!pModel)
    {
        return FALSE;
    }
    CExoString sShadowModel;
    C2DA* pAppearanceTable = g_pRules->Get2DArrays()->GetAppearanceTable();
    if (!pAppearanceTable)
    {
        return FALSE;
    }
    if (!pAppearanceTable->GetFLOATEntry(nAppearance, "ShadowScale", &m_fVisualEffectScale))
    {
        m_fVisualEffectScale = 1.0f;
    }
    pAppearanceTable->GetCExoStringEntry(nAppearance, "ShadowModel", &sShadowModel);
    m_cSkeleton = sShadowModel;
    if (m_cSkeleton.IsValid())
    {
        pModel->GraftShadowModel(sShadowModel.CStr());
    }
    return EnableFullShadows();
}

// PC 0x00450310
BOOL CCreatureAppearance::EnableHalfShadows()
{
    if (m_bFullShadows)
    {
        m_bFullShadows = FALSE;
        Gob* pModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
        if (!pModel)
        {
            return FALSE;
        }
        pModel->TurnOnHalfShadows();
    }
    return TRUE;
}

// PC 0x00450340
BOOL CCreatureAppearance::EnableFullShadows()
{
    if (m_bFullShadows != TRUE)
    {
        m_bFullShadows = TRUE;
        Gob* pModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
        if (!pModel)
        {
            return FALSE;
        }
        pModel->TurnOnFullShadows();
    }
    return TRUE;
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

// PC 0x00450A40
BOOL CCreatureAppearance::CreateBodyAppearance(int nAppearance)
{
    CExoString sSkeleton;
    CResRef cModel;
    CExoString sModel;
    C2DA* pTable = g_pRules->Get2DArrays()->GetAppearanceTable();
    pTable->GetFLOATEntry(nAppearance, "DRIVEACCL", &m_fDriveAcceleration);
    pTable->GetFLOATEntry(nAppearance, "DriveMaxSpeed", &m_fDriveMaxSpeed);
    pTable->GetFLOATEntry(nAppearance, "DriveAnimSneak", &m_fDriveAnimSneak);
    pTable->GetFLOATEntry(nAppearance, "DriveAnimWalk", &m_fDriveAnimWalk);
    pTable->GetFLOATEntry(nAppearance, "DriveAnimJog", &m_fDriveAnimJog);
    pTable->GetFLOATEntry(nAppearance, "DriveAnimRun", &m_fDriveAnimRun);
    pTable->GetINTEntry(nAppearance, "SpinRate", &m_nSpinRate);
    pTable->GetINTEntry(nAppearance, "AnimModBase", (int*)&m_nAnimModFlags);
    pTable->GetINTEntry(nAppearance, "AnimGroupsBlocked", (int*)&m_nAnimGroupsBlocked);
    pTable->GetFLOATEntry(nAppearance, "AnimMoveScale", &m_fAnimationScale);
    m_fBaseDriveMaxSpeed = m_fDriveMaxSpeed;
    m_fRunSpeed = m_fDriveMaxSpeed;
    if (m_fDriveAcceleration == 0.0f)
    {
        m_fDriveAcceleration = DEFAULT_ACCELERATION;
    }
    if (m_fDriveMaxSpeed == 0.0f)
    {
        m_fRunSpeed = m_fBaseDriveMaxSpeed = m_fDriveMaxSpeed = DEFAULT_MAX_SPEED;
    }
    if (m_fDriveAnimSneak == 0.0f)
    {
        m_fDriveAnimSneak = DEFAULT_SNEAK_SPEED;
    }
    if (m_fDriveAnimWalk == 0.0f)
    {
        m_fDriveAnimWalk = DEFAULT_WALK_SPEED;
    }
    if (m_fDriveAnimJog == 0.0f)
    {
        m_fDriveAnimJog = DEFAULT_JOG_SPEED;
    }
    if (m_fDriveAnimRun == 0.0f)
    {
        m_fDriveAnimRun = DEFAULT_RUN_SPEED;
    }
    if (m_nAppearance == nAppearance)
    {
        return TRUE;
    }
    pTable->GetCExoStringEntry(nAppearance, "MODELA", &sModel);
    cModel = sModel;
    EXOASSERTMSG(cModel.IsValid(), (CExoString("CCreatureAppearance::CreateBodyAppearance(): Bad appearance index ") + nAppearance).CStr());

    m_pAnimBase->UnloadModel(MODEL_BODY);
    BOOL bLoaded = m_pAnimBase->LoadModel(cModel, MODEL_BODY);
    EXOASSERTMSG(bLoaded, (CExoString("CCreatureAppearance::CreateBodyAppearance(): Model not found ") + sModel).CStr());
    m_pAnimBase->SetEnvMap(0, TRUE, "", MODEL_HEAD);
    m_nAppearance = nAppearance;
    m_bBodyChanged = TRUE;
    pTable->GetCExoStringEntry(nAppearance, "SKELETON", &sSkeleton);
    SetSkeletonType(sSkeleton);
    pTable->GetINTEntry(nAppearance, "CrustSkeleton", &m_nSkeletonRow);
    float fPersonalSpace;
    pTable->GetFLOATEntry(nAppearance, "PERSPACE", &fPersonalSpace);
    GetAnimBase()->m_pModel->SetPersonalSpace(fPersonalSpace);
    BOOL bPlayDamageAnimations = TRUE;
    pTable->GetINTEntry(nAppearance, "PlayDamageAnimations", &bPlayDamageAnimations);
    m_bPlayDamageAnimations = bPlayDamageAnimations;
    pTable->GetCExoStringEntry(nAppearance, "FloatyHook", &m_sFloatyHook);
    int nEvadeAI = 0;
    pTable->GetINTEntry(nAppearance, "EvadeAI", &nEvadeAI);
    m_bEvadeAI = nEvadeAI == 1;
    return TRUE;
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

// PC 0x00451120
BOOL CCreatureAppearance::CreateHeadAppearance(int nHead, BOOL bRandom)
{
    CResRef cModel;
    char szMessage[512];
    int nNeckSocket;
    int nSocket;
    CExoString sModel;

    if (nHead < 0)
    {
        // The head comes from the neck of the body: the first that fits, or any of them
        g_pRules->Get2DArrays()->GetAppearanceTable()->GetINTEntry(m_nAppearance, "NeckSocketType", &nNeckSocket);
        if (nNeckSocket > 0)
        {
            int nCount = 0;
            int nPick = 0;
            if (bRandom)
            {
                for (int i = 0; i < g_pRules->Get2DArrays()->GetHeadsTable()->GetNumRows(); i++)
                {
                    g_pRules->Get2DArrays()->GetHeadsTable()->GetINTEntry(i, "SocketType", &nSocket);
                    if (nNeckSocket == nSocket)
                    {
                        nCount++;
                    }
                }
                if (nCount > 0)
                {
                    nPick = rand() % nCount;
                }
                else
                {
                    nPick = -1;
                }
            }
            nCount = 0;
            for (nHead = 0; nHead < g_pRules->Get2DArrays()->GetHeadsTable()->GetNumRows(); nHead++)
            {
                g_pRules->Get2DArrays()->GetHeadsTable()->GetINTEntry(nHead, "SocketType", &nSocket);
                if (nNeckSocket == nSocket)
                {
                    if (!bRandom || nCount == nPick)
                    {
                        break;
                    }
                    nCount++;
                }
            }
            if (nHead == g_pRules->Get2DArrays()->GetHeadsTable()->GetNumRows())
            {
                nHead = -1;
            }
        }
    }
    if (nHead < 0 || (!m_bBodyChanged && GetHeadAppearance() == nHead))
    {
        m_pAnimBase->SetEnvMap(0, TRUE, "", MODEL_HEAD);
        return TRUE;
    }

    m_bBodyChanged = FALSE;
    g_pRules->Get2DArrays()->GetHeadsTable()->GetCExoStringEntry(nHead, "MODEL", &sModel);
    cModel = sModel;
    m_pAnimBase->UnloadModel(MODEL_HEAD);
    if (cModel.IsValid() && m_pAnimBase->LoadModel(cModel, MODEL_HEAD))
    {
        m_pAnimBase->SetEnvMap(0, TRUE, "", MODEL_HEAD);
        m_nHeadAppearance = nHead;
        if (nHead >= 0)
        {
            int nAnimGroupsBlocked = 0;
            g_pRules->Get2DArrays()->GetHeadsTable()->GetINTEntry(m_nHeadAppearance, "AnimGroupsBlocked", &nAnimGroupsBlocked);
            m_nAnimGroupsBlocked |= nAnimGroupsBlocked;
        }
    }
    else
    {
        if (cModel.IsValid() && stricmp(cModel.GetResRefStr(), "INVALID") != 0)
        {
            _snprintf(szMessage, sizeof(szMessage), "CCreatureAppearance::CreateHeadAppearance(): Failed to load head model.  Missing resource: %s.mdl", cModel.GetResRefStr());
        }
        else
        {
            _snprintf(szMessage, sizeof(szMessage), "CCreatureAppearance::CreateHeadAppearance(): Failed to load head model.  Heads 2da claims there is no head for appearance type %d.", nHead);
            szMessage[sizeof(szMessage) - 1] = '\0';
        }
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, szMessage);
        return FALSE;
    }
    return TRUE;
}

// PC 0x00450370
CAurObject* CCreatureAppearance::GetCameraFollowPart()
{
    CAurObject* pModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
    CAurPart* pPart = pModel->GetPart("CAMERAHOOK");
    if (pPart)
    {
        return pPart->GetAurObject();
    }
    return pModel;
}

// PC 0x00451670
float CCreatureAppearance::GetHeadHeightOffset()
{
    Gob* pModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
    if (pModel)
    {
        if (pModel->GetPart("CAMERAHOOK"))
        {
            Vector vPosition(0.0f, 0.0f, 0.0f);
            Quaternion qOrientation;
            pModel->GetPartLocalPosition("CAMERAHOOK", &vPosition, &qOrientation);
            return vPosition.m_fZ;
        }
        return GetHeight();
    }
    return 0.0f;
}

// PC 0x004503A0
float CCreatureAppearance::GetHeight()
{
    if (m_pAnimBase)
    {
        Vector vPosition(0.0f, 0.0f, 0.0f);
        Quaternion qOrientation;
        Gob* pModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
        if (pModel)
        {
            pModel->GetPartPosition("HeadBone", &vPosition, &qOrientation);
            if (vPosition.m_fZ == 0.0f)
            {
                return DEFAULT_CREATURE_HEIGHT;
            }
            return vPosition.m_fZ - m_pAnimBase->GetPosition().m_fZ;
        }
    }
    return 0.0f;
}

// PC 0x00450450
void CCreatureAppearance::SetSkeletonType(const CExoString& sSkeleton)
{
    if (sSkeleton.LowerCase() == "human")
    {
        m_nSkeletonType = SKELETON_TYPE_HUMAN;
        return;
    }
    if (sSkeleton.LowerCase() == "golem")
    {
        m_nSkeletonType = SKELETON_TYPE_GOLEM;
        return;
    }
    if (sSkeleton.LowerCase() == "rat")
    {
        m_nSkeletonType = SKELETON_TYPE_RAT;
        return;
    }
    if (sSkeleton.LowerCase() == "toad")
    {
        m_nSkeletonType = SKELETON_TYPE_TOAD;
        return;
    }
    if (sSkeleton.LowerCase() == "elephant")
    {
        m_nSkeletonType = SKELETON_TYPE_ELEPHANT;
        return;
    }
    if (sSkeleton.LowerCase() == "bull")
    {
        m_nSkeletonType = SKELETON_TYPE_BULL;
        return;
    }
    if (sSkeleton.LowerCase() == "horse")
    {
        m_nSkeletonType = SKELETON_TYPE_HORSE;
        return;
    }
    if (sSkeleton.LowerCase() == "fox")
    {
        m_nSkeletonType = SKELETON_TYPE_FOX;
        return;
    }
    BOOL bDweller = sSkeleton.LowerCase() == "dweller";
    m_nSkeletonType = bDweller ? SKELETON_TYPE_DWELLER : SKELETON_TYPE_NONE;
}
