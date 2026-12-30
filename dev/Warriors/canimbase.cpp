///////////////////////////////////////////////////////////////////////////////
//  canimbase.cpp
//
//  The animated model of an object.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include "exobase.h"
#include "exoresman.h"
#include "resgff.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "canimbase.h"
#include "creplayanimstate.h"
#include "cappbase.h"
#include "crules.h"
#include "fafinterp.h"

#define ANIMBASE_MIN_ORIENTATION    0.0001f
#define ANIMBASE_ATTACH_FLAGS       3
#define ANIMATION_FLAGS_VISEMES     6
#define MATERIAL_PROPERTY_TINT      1

char* CAnimBase::ANIMATION_NAME_DEFAULT = "pause1";

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

// PC 0x004FEDE0
CAnimBase::CAnimBase()
{
    m_pModel = NULL;
    m_nAnimationType = 0;
    m_vLockedHilite = Vector(0.0f, 0.0f, 0.0f);
    m_vHilite = Vector(0.0f, 0.0f, 0.0f);
    m_bHiliteLocked = FALSE;
    m_bHiliteBlocked = FALSE;
    m_fAlpha = 1.0f;
}

// PC 0x004FEE70
void CAnimBase::AttachToScene(CAurScene* pScene)
{
    if (m_pModel)
    {
        m_pModel->AttachToScene(pScene, ANIMBASE_ATTACH_FLAGS);
    }
}

// PC 0x004FEE90
Gob* CAnimBase::GetModel(unsigned char nSlot)
{
    return m_pModel;
}

// PC 0x004FEEA0
BOOL CAnimBase::LoadModel(CResRef cResRef, unsigned char nType)
{
    char szModel[20];

    cResRef.CopyToString(szModel);
    switch (m_nAnimationType)
    {
    case ANIMATION_TYPE_DOOR:
        m_pModel = (Gob*)NewCAurObject(szModel, "door", NULL, NULL, NULL);
        break;
    case ANIMATION_TYPE_VISUALEFFECT:
        m_pModel = (Gob*)NewCAurObject(szModel, "visualeffect", NULL, NULL, NULL);
        break;
    case ANIMATION_TYPE_PLACEABLE:
        m_pModel = (Gob*)NewCAurObject(szModel, "placeable", NULL, NULL, NULL);
        break;
    case ANIMATION_TYPE_PROJECTILE:
        m_pModel = (Gob*)NewCAurObject(szModel, "projectile", NULL, NULL, NULL);
        break;
    case ANIMATION_TYPE_TRIGGER:
        m_pModel = (Gob*)NewCAurObject(szModel, "trigger", NULL, NULL, NULL);
        break;
    case ANIMATION_TYPE_CREATURE:
    default:
        m_pModel = (Gob*)NewCAurObject(szModel, "body", NULL, NULL, NULL);
        break;
    }
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    m_cResRef = cResRef;
    return TRUE;
}

// PC 0x004FEFA0
void CAnimBase::SaveModelAnimState(CResGFF* pRes, CResStruct* pStruct)
{
    CExoString sReserved;
    CResStruct cAnimState;
    CResStruct cAnim;
    CResList cList;
    char* sName;
    float fTime;
    float fLength;
    int nFlags;
    float fSpeed;

    if (pRes->AddStructToStruct(&cAnimState, pStruct, "AnimState", 0) && m_pModel &&
        pRes->AddList(&cList, &cAnimState, "Base"))
    {
        for (int i = 0; i < m_pModel->GetNumberAnimations(); i++)
        {
            if (!pRes->AddListElement(&cAnim, &cList, 0))
            {
                break;
            }
            m_pModel->GetAnimationState(i, &sName, &fTime, &fLength, &nFlags, &fSpeed);
            pRes->WriteFieldCResRef(&cAnim, sName, "Name", "");
            pRes->WriteFieldFLOAT(&cAnim, fTime, "Time", 0.0f);
            pRes->WriteFieldFLOAT(&cAnim, fSpeed, "Speed", 0.0f);
            pRes->WriteFieldINT(&cAnim, nFlags, "Flags", 0);
        }
    }
}

// PC 0x004FF170
void CAnimBase::LoadModelAnimState(CReplayAnimState* pState)
{
    if (pState->m_cBase.m_pAnims)
    {
        for (int i = 0; i < pState->m_cBase.m_nNumAnims; i++)
        {
            m_pModel->PlayAnimation((char*)pState->m_cBase.m_pAnims[i].m_cName.GetResRef(), pState->m_cBase.m_pAnims[i].m_fSpeed,
                                    pState->m_cBase.m_pAnims[i].m_nFlags, pState->m_cBase.m_pAnims[i].m_fTime, -1.0f, NULL);
        }
    }
}

// PC 0x004FF1E0
BOOL CAnimBase::ReplaceTexture(CResRef cOld, CResRef cNew, BOOL bAll, unsigned char nModel)
{
    char sNewName[20];
    char sOldName[20];

    if (m_pModel == NULL || nModel != ANIMBASE_MODEL_BODY)
    {
        return FALSE;
    }
    cOld.CopyToString(sOldName);
    cNew.CopyToString(sNewName);
    strlwr(sNewName);
    strlwr(sOldName);
    m_pModel->ReplaceTexture(sOldName, sNewName);
    if (bAll)
    {
        m_cResRef = cNew;
    }
    return TRUE;
}

// PC 0x004FF290
BOOL CAnimBase::RestoreTexture()
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    ReplaceTexture("", m_cResRef, FALSE, ANIMBASE_MODEL_BODY);
    return TRUE;
}

// PC 0x004FF2F0
float CAnimBase::GetAnimationLength(unsigned short nAnimation)
{
    float fTime;
    float fLength;
    char* sName = GetAnimationName(nAnimation);

    if (m_pModel)
    {
        m_pModel->GetAnimation(sName, &fTime, &fLength);
        if (fLength > 0.0f)
        {
            return fLength * 1000.0f;
        }
    }
    return 0.0f;
}

// PC 0x004FF350
char* CAnimBase::GetAnimationName(unsigned short nAnimation)
{
    return g_pRules->m_cAnimations.GetAnimName(nAnimation, NULL).CStr();
}

// PC 0x004FF370
BOOL CAnimBase::SetAnimation(unsigned short nAnimation, float fSpeed, int nPlayFlags, float fBlend)
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    char* sName = GetAnimationName(nAnimation);
    fSpeed *= g_pRules->m_cAnimations.GetAnimSpeed(nAnimation, NULL);
    return sName && m_pModel->PlayAnimation(sName, fSpeed, nPlayFlags, fBlend, -1.0f, NULL);
}

// PC 0x004FF3F0
BOOL CAnimBase::SetAnimation(unsigned short nAnimation, float fSpeed, int nPlayFlags, unsigned char nBlend)
{
    if (nBlend != 0xFF)
    {
        return FALSE;
    }
    return SetAnimation(nAnimation, fSpeed, nPlayFlags, 0.0f);
}

// PC 0x004FF410
BOOL CAnimBase::SetAnimationVisemes(float* pfWeights, unsigned char* pnVisemes, float* pfTimes, int nCount, float fLength, BOOL bLoop)
{
    CExoString sName = "talk";
    if (bLoop)
    {
        sName = "CStalk";
    }
    if (m_pModel)
    {
        if (pfWeights && pnVisemes)
        {
            m_pModel->PlayWeightedOutOfOrderAnimation(sName.CStr(), pfWeights, pnVisemes, pfTimes, nCount, fLength, ANIMATION_FLAGS_VISEMES);
        }
        else
        {
            m_pModel->StopOutOfOrderAnimation(sName.CStr());
        }
        return TRUE;
    }
    return FALSE;
}

// PC 0x004FF500
BOOL CAnimBase::SetOrientation(Vector vOrientation)
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    float fLength = fastmag(vOrientation);
    if (fLength <= ANIMBASE_MIN_ORIENTATION)
    {
        return FALSE;
    }
    vOrientation /= fLength;
    m_pModel->SetOrientation(YawPitchRoll(Yaw(vOrientation), Pitch(vOrientation), 0.0f));
    return TRUE;
}

// PC 0x004FF5B0
BOOL CAnimBase::SetOrientation(const Quaternion& qOrientation)
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    m_pModel->SetOrientation(qOrientation);
    return TRUE;
}

// PC 0x004FF610
BOOL CAnimBase::SetPosition(Vector vPosition, BOOL bHeightCheck)
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    m_pModel->SetPosition(Vector(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ));
    return TRUE;
}

// PC 0x004FF670
BOOL CAnimBase::SetPositionFar(Vector& vPosition)
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    m_pModel->SetPositionFar(vPosition);
    return TRUE;
}

// PC 0x004FF6C0
BOOL CAnimBase::SetOrientationFar(Vector vOrientation)
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    float fLength = fastmag(vOrientation);
    if (fLength <= ANIMBASE_MIN_ORIENTATION)
    {
        return FALSE;
    }
    vOrientation /= fLength;
    m_pModel->SetOrientationFar(YawPitchRoll(Yaw(vOrientation), Pitch(vOrientation), 0.0f));
    return TRUE;
}

// PC 0x004FF770
Vector CAnimBase::GetPosition()
{
    if (m_pModel == NULL)
    {
        return Vector(0.0f, 0.0f, 0.0f);
    }
    return m_pModel->GetPosition();
}

// PC 0x004FF7A0
Vector CAnimBase::GetOrientation()
{
    if (m_pModel == NULL)
    {
        return Vector(1.0f, 0.0f, 0.0f);
    }
    return m_pModel->GetOrientation().ydir();
}

// PC 0x004FF820
void CAnimBase::UnloadModel(unsigned char nSlot)
{
    if (m_pModel && nSlot == ANIMBASE_MODEL_BODY)
    {
        AttachToScene(NULL);
        delete m_pModel;
        m_pModel = NULL;
    }
}

// PC 0x004FF850
BOOL CAnimBase::Hilite(Vector vColor, BOOL bLock)
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    if (bLock)
    {
        m_vLockedHilite = vColor;
        m_bHiliteLocked = TRUE;
    }
    if (!m_bHiliteBlocked)
    {
        m_vHilite = vColor;
        m_pModel->SetIllumination(vColor, TRUE);
        m_pModel->SetColorShifting(vColor, m_fAlpha, TRUE);
    }
    return TRUE;
}

// PC 0x004FF8E0
BOOL CAnimBase::UnHilite(BOOL bLock)
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    if (bLock)
    {
        m_bHiliteLocked = FALSE;
    }
    if (!m_bHiliteBlocked)
    {
        if (m_bHiliteLocked)
        {
            Hilite(m_vLockedHilite, FALSE);
            return TRUE;
        }
        m_vHilite = Vector(0.0f, 0.0f, 0.0f);
        m_pModel->SetIllumination(Vector(0.0f, 0.0f, 0.0f), TRUE);
        m_pModel->SetColorShifting(Vector(0.0f, 0.0f, 0.0f), m_fAlpha, TRUE);
    }
    return TRUE;
}

// PC 0x004FFA00
void CAnimBase::LockHilite()
{
    m_bHiliteBlocked = TRUE;
}

// PC 0x004FFA10
void CAnimBase::UnlockHilite()
{
    m_bHiliteBlocked = FALSE;
}

// PC 0x004FFA20
BOOL CAnimBase::SetAlpha(float fAlpha)
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    m_fAlpha = fAlpha;
    m_pModel->SetColorShifting(m_vHilite, m_fAlpha, TRUE);
    return TRUE;
}

// PC 0x004FFA70
BOOL CAnimBase::SetEnvMap(int nMap, BOOL bAll, CResRef cResRef, unsigned char nModel)
{
    char szTexture[20];

    if (m_pModel == NULL || nModel != ANIMBASE_MODEL_BODY)
    {
        return FALSE;
    }
    if (nMap)
    {
        cResRef.CopyToString(szTexture);
        m_pModel->SetEnvironmentMap(szTexture);
    }
    else
    {
        m_pModel->SetEnvironmentMap("");
    }
    if (bAll)
    {
        m_cEnvMap.m_cTexture = cResRef;
        m_cEnvMap.m_nEnvMap = nMap;
    }
    return TRUE;
}

// PC 0x004FFB00
BOOL CAnimBase::RestoreEnvMap()
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    if (m_cEnvMap.m_nEnvMap)
    {
        char szTexture[20];
        m_cEnvMap.m_cTexture.CopyToString(szTexture);
        m_pModel->SetEnvironmentMap(szTexture);
    }
    else
    {
        m_pModel->SetEnvironmentMap("");
    }
    return TRUE;
}

// PC 0x004FFB70
void CAnimBase::EnableDistortion()
{
    if (m_pModel)
    {
        m_pModel->EnableDistortion();
    }
}

// PC 0x004FFB90
void CAnimBase::DisableDistortion()
{
    if (m_pModel)
    {
        m_pModel->DisableDistortion();
    }
}

// PC 0x004FFBB0
BOOL CAnimBase::EnableBumpedOutShell(const CResRef& cShell, float fScale)
{
    char szTexture[20];

    if (m_pModel == NULL)
    {
        return FALSE;
    }
    cShell.CopyToString(szTexture);
    strlwr(szTexture);
    m_pModel->EnableRenderBumpedOut(szTexture, fScale);
    return TRUE;
}

// PC 0x004FFC20
BOOL CAnimBase::DisableBumpedOutShell()
{
    if (m_pModel == NULL)
    {
        return FALSE;
    }
    m_pModel->DisableRenderBumpedOut();
    return TRUE;
}

// PC 0x004FFC40
void CAnimBase::SetDecalTint(const Vector& vTint)
{
    if (m_pModel)
    {
        Vector vColor = vTint;
        m_pModel->SetLocalMaterialProperty(MATERIAL_PROPERTY_TINT, vColor);
    }
}

// PC 0x004FFC80
BOOL CAnimBase::IsAnimationPlaying(unsigned short nAnimation)
{
    float fTime;
    float fLength;
    char* sName = GetAnimationName(nAnimation);

    if (m_pModel == NULL)
    {
        return FALSE;
    }
    return m_pModel->GetAnimation(sName, &fTime, &fLength) != NULL;
}

// PC 0x004FFE50
void CAnimBase::FadeAlpha(float fAlpha, float fTime)
{
    if (m_pModel)
    {
        g_pAppBase->m_cInterpManager.AddOrReplace(
            new CSafeInterpNode<float, CAurObject>(m_pModel->GetModAlpha(), fAlpha, fTime, FadeCAurObjectAlpha, m_pModel, NULL));
    }
}
