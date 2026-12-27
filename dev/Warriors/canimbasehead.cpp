///////////////////////////////////////////////////////////////////////////////
//  canimbasehead.cpp
//
//  The animated models of a creature with a separate head.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include "exobase.h"
#include "exoresman.h"
#include "resgff.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "canimbasehead.h"
#include "creplayanimstate.h"
#include "cappbase.h"
#include "fafinterp.h"

#define ANIMBASE_ATTACH_FLAGS       3
#define ANIMBASE_HEAD_NODE          "SPINBONE3"
#define ANIMATION_FLAGS_VISEMES     6
#define ANIMATION_FLAG_RESERVED20   0x0020
#define ANIMATION_FLAG_RESERVED4000 0x4000
#define MATERIAL_PROPERTY_TINT      1

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

// PC 0x00500020
Gob* CAnimBaseHead::GetModel(unsigned char nSlot)
{
    switch (nSlot)
    {
    case ANIMBASE_MODEL_HEAD:
        return m_pHeadModel;
    case ANIMBASE_MODEL_BODY:
        return CAnimBase::GetModel(ANIMBASE_MODEL_BODY);
    }
    return NULL;
}

// PC 0x00500050
void CAnimBaseHead::AttachToScene(CAurScene* pScene)
{
    CAnimBase::AttachToScene(pScene);
}

// PC 0x00500060
BOOL CAnimBaseHead::LoadModel(CResRef cResRef, unsigned char nType)
{
    char szModel[20];

    switch (nType)
    {
    case ANIMBASE_MODEL_BODY:
        if (!CAnimBase::LoadModel(cResRef, ANIMBASE_MODEL_BODY))
        {
            return FALSE;
        }
        if (m_pHeadModel)
        {
            m_pHeadModel->AttachToObject(m_pModel, ANIMBASE_HEAD_NODE, 0, ANIMBASE_ATTACH_FLAGS);
        }
        cResRef.CopyToString(szModel);
        return TRUE;
    case ANIMBASE_MODEL_HEAD:
        cResRef.CopyToString(szModel);
        m_pHeadModel = (Gob*)NewCAurObject(szModel, "head", NULL, NULL, NULL);
        if (m_pHeadModel == NULL)
        {
            return FALSE;
        }
        m_cHeadResRef = cResRef;
        m_pHeadModel->AttachToObject(m_pModel, ANIMBASE_HEAD_NODE, 0, ANIMBASE_ATTACH_FLAGS);
        return TRUE;
    }
    return FALSE;
}

// PC 0x00500180
void CAnimBaseHead::SaveModelAnimState(CResGFF* pRes, CResStruct* pStruct)
{
    CExoString sReserved;
    CResStruct cAnimState;
    CResStruct cAnim;
    CResList cHeadList;
    CResList cWeaponList;
    CResList cBaseList;
    Vector vPosition;
    Quaternion qOrientation;
    char* sName;
    float fTime;
    float fLength;
    int nFlags;
    float fSpeed;
    int i;

    if (!pRes->AddStructToStruct(&cAnimState, pStruct, "AnimState", 0))
    {
        return;
    }
    if (m_pHeadModel && m_pHeadModel->GetNumberAnimations() > 0)
    {
        if (!pRes->AddList(&cHeadList, &cAnimState, "Head"))
        {
            return;
        }
        m_pHeadModel->GetAnimatedGobPositionOffset(&vPosition);
        pRes->WriteFieldVector(&cAnimState, vPosition, "HeadPos", Vector(0.0f, 0.0f, 0.0f));
        m_pHeadModel->GetAnimatedGobOrientationOffset(&qOrientation);
        pRes->WriteFieldQuaternion(&cAnimState, qOrientation, "HeadOrient", Quaternion());
        for (i = 0; i < m_pHeadModel->GetNumberAnimations(); i++)
        {
            if (!pRes->AddListElement(&cAnim, &cHeadList, 0))
            {
                return;
            }
            m_pHeadModel->GetAnimationState(i, &sName, &fTime, &fLength, &nFlags, &fSpeed);
            if (!(nFlags & ANIMATION_FLAG_RESERVED20))
            {
                nFlags |= ANIMATION_FLAG_RESERVED4000;
            }
            pRes->WriteFieldCResRef(&cAnim, sName, "Name", "");
            pRes->WriteFieldFLOAT(&cAnim, fTime, "Time", 0.0f);
            pRes->WriteFieldFLOAT(&cAnim, fSpeed, "Speed", 0.0f);
            pRes->WriteFieldINT(&cAnim, nFlags, "Flags", 0);
        }
    }
    if (m_pWeaponModel && m_pWeaponModel->GetNumberAnimations() > 0)
    {
        if (!pRes->AddList(&cWeaponList, &cAnimState, "Weapon"))
        {
            return;
        }
        m_pWeaponModel->GetAnimatedGobPositionOffset(&vPosition);
        pRes->WriteFieldVector(&cAnimState, vPosition, "WeaponPos", Vector(0.0f, 0.0f, 0.0f));
        m_pWeaponModel->GetAnimatedGobOrientationOffset(&qOrientation);
        pRes->WriteFieldQuaternion(&cAnimState, qOrientation, "WeaponOrient", Quaternion());
        for (i = 0; i < m_pWeaponModel->GetNumberAnimations(); i++)
        {
            if (!pRes->AddListElement(&cAnim, &cWeaponList, 0))
            {
                return;
            }
            m_pWeaponModel->GetAnimationState(i, &sName, &fTime, &fLength, &nFlags, &fSpeed);
            if (!(nFlags & ANIMATION_FLAG_RESERVED20))
            {
                nFlags |= ANIMATION_FLAG_RESERVED4000;
            }
            pRes->WriteFieldCResRef(&cAnim, sName, "Name", "");
            pRes->WriteFieldFLOAT(&cAnim, fTime, "Time", 0.0f);
            pRes->WriteFieldFLOAT(&cAnim, fSpeed, "Speed", 0.0f);
            pRes->WriteFieldINT(&cAnim, nFlags, "Flags", 0);
        }
    }
    if (m_pModel && m_pModel->GetNumberAnimations() > 0)
    {
        if (!pRes->AddList(&cBaseList, &cAnimState, "Base"))
        {
            return;
        }
        m_pModel->GetAnimatedGobPositionOffset(&vPosition);
        pRes->WriteFieldVector(&cAnimState, vPosition, "BasePos", Vector(0.0f, 0.0f, 0.0f));
        m_pModel->GetAnimatedGobOrientationOffset(&qOrientation);
        pRes->WriteFieldQuaternion(&cAnimState, qOrientation, "BaseOrient", Quaternion());
        for (i = 0; i < m_pModel->GetNumberAnimations(); i++)
        {
            if (!pRes->AddListElement(&cAnim, &cBaseList, 0))
            {
                return;
            }
            m_pModel->GetAnimationState(i, &sName, &fTime, &fLength, &nFlags, &fSpeed);
            if (!(nFlags & ANIMATION_FLAG_RESERVED20))
            {
                nFlags |= ANIMATION_FLAG_RESERVED4000;
            }
            pRes->WriteFieldCResRef(&cAnim, sName, "Name", "");
            pRes->WriteFieldFLOAT(&cAnim, fTime, "Time", 0.0f);
            pRes->WriteFieldFLOAT(&cAnim, fSpeed, "Speed", 0.0f);
            pRes->WriteFieldINT(&cAnim, nFlags, "Flags", 0);
        }
    }
}

// PC 0x00500820
void CAnimBaseHead::LoadModelAnimState(CReplayAnimState* pState)
{
    int i;
    if (m_pModel && pState->m_cBase.m_pAnims)
    {
        m_pModel->SetAnimatedGobPositionOffset(pState->m_cBase.m_vPosition);
        m_pModel->SetAnimatedGobOrientationOffset(pState->m_cBase.m_qOrientation);
        for (i = 0; i < pState->m_cBase.m_nNumAnims; i++)
        {
            m_pModel->PlayAnimation((char*)pState->m_cBase.m_pAnims[i].m_cName.GetResRef(), pState->m_cBase.m_pAnims[i].m_fSpeed,
                pState->m_cBase.m_pAnims[i].m_nFlags, pState->m_cBase.m_pAnims[i].m_fTime, -1.0f, NULL);
        }
    }
    if (m_pHeadModel && pState->m_cHead.m_pAnims)
    {
        m_pHeadModel->SetAnimatedGobPositionOffset(pState->m_cHead.m_vPosition);
        m_pHeadModel->SetAnimatedGobOrientationOffset(pState->m_cHead.m_qOrientation);
        for (i = 0; i < pState->m_cHead.m_nNumAnims; i++)
        {
            m_pHeadModel->PlayAnimation((char*)pState->m_cHead.m_pAnims[i].m_cName.GetResRef(), pState->m_cHead.m_pAnims[i].m_fSpeed,
                pState->m_cHead.m_pAnims[i].m_nFlags, pState->m_cHead.m_pAnims[i].m_fTime, -1.0f, NULL);
        }
    }
    if (m_pWeaponModel && pState->m_cWeapon.m_pAnims)
    {
        m_pWeaponModel->SetAnimatedGobPositionOffset(pState->m_cWeapon.m_vPosition);
        m_pWeaponModel->SetAnimatedGobOrientationOffset(pState->m_cWeapon.m_qOrientation);
        for (i = 0; i < pState->m_cWeapon.m_nNumAnims; i++)
        {
            m_pWeaponModel->PlayAnimation((char*)pState->m_cWeapon.m_pAnims[i].m_cName.GetResRef(), pState->m_cWeapon.m_pAnims[i].m_fSpeed,
                pState->m_cWeapon.m_pAnims[i].m_nFlags, pState->m_cWeapon.m_pAnims[i].m_fTime, -1.0f, NULL);
        }
    }
}

// PC 0x005009B0
BOOL CAnimBaseHead::ReplaceTexture(CResRef cOld, CResRef cNew, BOOL bAll, unsigned char nModel)
{
    char sOldName[20];
    char sNewName[20];

    if (nModel == ANIMBASE_MODEL_HEAD)
    {
        if (m_pHeadModel == NULL)
        {
            return FALSE;
        }
        cOld.CopyToString(sOldName);
        cNew.CopyToString(sNewName);
        strlwr(sOldName);
        strlwr(sNewName);
        m_pHeadModel->ReplaceTexture(sOldName, sNewName);
        if (bAll)
        {
            m_cHeadResRef = cNew;
        }
        return TRUE;
    }
    return CAnimBaseCreature::ReplaceTexture(cOld, cNew, bAll, nModel);
}

// PC 0x00500AC0
BOOL CAnimBaseHead::RestoreTexture()
{
    if (m_pHeadModel == NULL)
    {
        return FALSE;
    }
    ReplaceTexture("", m_cHeadResRef, FALSE, ANIMBASE_MODEL_HEAD);
    return CAnimBaseCreature::RestoreTexture();
}

// PC 0x00500B20
void CAnimBaseHead::UnloadModel(unsigned char nSlot)
{
    if (m_pHeadModel && nSlot == ANIMBASE_MODEL_HEAD)
    {
        m_pHeadModel->AttachToObject(NULL, NULL, 0, ANIMBASE_ATTACH_FLAGS);
        delete m_pHeadModel;
        m_pHeadModel = NULL;
    }
    else
    {
        CAnimBaseCreature::UnloadModel(nSlot);
    }
}

// PC 0x00500B70
BOOL CAnimBaseHead::SetEnvMap(int nMap, BOOL bAll, CResRef cResRef, unsigned char nModel)
{
    char szTexture[20];

    if (nModel == ANIMBASE_MODEL_HEAD)
    {
        if (m_pHeadModel == NULL)
        {
            return FALSE;
        }
        if (nMap)
        {
            cResRef.CopyToString(szTexture);
            m_pHeadModel->SetEnvironmentMap(szTexture);
        }
        else
        {
            m_pHeadModel->SetEnvironmentMap("");
        }
        if (bAll)
        {
            m_cHeadEnvMap.m_cTexture = cResRef;
            m_cHeadEnvMap.m_nEnvMap = nMap;
        }
        return TRUE;
    }
    return CAnimBaseCreature::SetEnvMap(nMap, bAll, cResRef, nModel);
}

// PC 0x00500C60
BOOL CAnimBaseHead::RestoreEnvMap()
{
    if (m_pHeadModel == NULL)
    {
        return FALSE;
    }
    if (m_cHeadEnvMap.m_nEnvMap)
    {
        char szTexture[20];
        m_cHeadEnvMap.m_cTexture.CopyToString(szTexture);
        m_pHeadModel->SetEnvironmentMap(szTexture);
    }
    else
    {
        m_pHeadModel->SetEnvironmentMap("");
    }
    return CAnimBaseCreature::RestoreEnvMap();
}

// PC 0x00500CD0
BOOL CAnimBaseHead::SetAnimationVisemes(float* pfWeights, unsigned char* pnVisemes, float* pfTimes, int nCount, float fLength, BOOL bLoop)
{
    CExoString sName = "talk";
    if (bLoop)
    {
        sName = "CStalk";
    }
    if (pfWeights && pnVisemes)
    {
        if (m_pModel)
        {
            m_pModel->PlayWeightedOutOfOrderAnimation(sName.CStr(), pfWeights, pnVisemes, pfTimes, nCount, fLength, ANIMATION_FLAGS_VISEMES);
        }
        if (m_pHeadModel)
        {
            m_pHeadModel->PlayWeightedOutOfOrderAnimation(sName.CStr(), pfWeights, pnVisemes, pfTimes, nCount, fLength, ANIMATION_FLAGS_VISEMES);
        }
    }
    else
    {
        if (m_pModel)
        {
            m_pModel->StopOutOfOrderAnimation(sName.CStr());
        }
        if (m_pHeadModel)
        {
            m_pHeadModel->StopOutOfOrderAnimation(sName.CStr());
        }
    }
    return TRUE;
}

// PC 0x00500E10
void CAnimBaseHead::EnableDistortion()
{
    if (m_pHeadModel)
    {
        m_pHeadModel->EnableDistortion();
    }
    CAnimBaseCreature::EnableDistortion();
}

// PC 0x00500E40
void CAnimBaseHead::DisableDistortion()
{
    if (m_pHeadModel)
    {
        m_pHeadModel->DisableDistortion();
    }
    CAnimBaseCreature::DisableDistortion();
}

// PC 0x00500E70
BOOL CAnimBaseHead::EnableBumpedOutShell(const CResRef& cShell, float fScale)
{
    char szTexture[20];

    cShell.CopyToString(szTexture);
    strlwr(szTexture);
    if (m_pHeadModel)
    {
        m_pHeadModel->EnableRenderBumpedOut(szTexture, fScale);
    }
    return CAnimBaseCreature::EnableBumpedOutShell(cShell, fScale);
}

// PC 0x00500EE0
BOOL CAnimBaseHead::DisableBumpedOutShell()
{
    if (m_pHeadModel == NULL)
    {
        return FALSE;
    }
    m_pHeadModel->DisableRenderBumpedOut();
    return CAnimBaseCreature::DisableBumpedOutShell();
}

// PC 0x00500F10
void CAnimBaseHead::SetDecalTint(const Vector& vTint)
{
    if (m_pHeadModel)
    {
        Vector vColor = vTint;
        m_pHeadModel->SetLocalMaterialProperty(MATERIAL_PROPERTY_TINT, vColor);
    }
}

// PC 0x00500F50
CAnimBaseHead::CAnimBaseHead()
{
    m_pHeadModel = NULL;
    m_nAnimationType = ANIMATION_TYPE_CREATURE_HEAD;
    m_cHeadResRef = "";
    m_cHeadEnvMap.m_cTexture = "";
    m_cHeadEnvMap.m_nEnvMap = 0;
    m_pWeaponModel = NULL;
}

// PC 0x00500FF0
char* CAnimBaseHead::GetAnimationName(unsigned short nAnimation)
{
    return CAnimBase::GetAnimationName(nAnimation);
}

// PC 0x00501000
CAnimBaseHead::~CAnimBaseHead()
{
    if (m_pHeadModel)
    {
        m_pHeadModel->AttachToObject(NULL, NULL, 0, ANIMBASE_ATTACH_FLAGS);
        delete m_pHeadModel;
        m_pHeadModel = NULL;
    }
    else
    {
        CAnimBase::UnloadModel(ANIMBASE_MODEL_HEAD);
    }
}

// PC 0x005010C0
void CAnimBaseHead::FadeAlpha(float fAlpha, float fTime)
{
    if (m_pModel)
    {
        g_pAppBase->m_cInterpManager.AddOrReplace(
            new CSafeInterpNode<float, CAurObject>(m_pModel->GetModAlpha(), fAlpha, fTime, FadeCAurObjectAlpha, m_pModel, NULL));
    }
    if (m_pHeadModel)
    {
        g_pAppBase->m_cInterpManager.AddOrReplace(
            new CSafeInterpNode<float, CAurObject>(m_pHeadModel->GetModAlpha(), fAlpha, fTime, FadeCAurObjectAlpha, m_pHeadModel, NULL));
    }
}
