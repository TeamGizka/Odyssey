#include "aurora.h"
#include "aurmodel.h"

#include "aurscene.h"
#include "aurparse.h"
#include "aurconsole.h"
#include "aurbehavior.h"
#include "aurwindmanager.h"
#include "partcollision.h"

#include <string.h>
#include <stdlib.h>
#include <math.h>

#define AURANIM_DEBUG 0

#pragma inline_recursion(on)
#pragma inline_depth(10)

int AnimRun::m_AnimFlags = 0;
AnimRun* AnimRun::m_pTraceRun = 0;
float AnimRun::m_AnimLength = 0;

float position_scale_factor = 1.0f;
float animatehierarchylodfar = 48.0f;
float danglybonelodfar = 24.0f;
float windupdatelodfar = 24.0f;

// PC 0x005FF970
bool LookAtAnimation::IsActive()
{
    return m_pOutOfOrderRun != 0 && m_pOutOfOrderRun->m_nState != AnimRun::STATE_DONE;
}

// PC 0x005FF990
void LookAtAnimation::Deactivate()
{
    m_bDeactivated = 1;
}

// PC 0x005FF9A0
void Gob::EndLookAtAnimate()
{
    if (m_pLookAtAnimation != 0)
    {
        m_pLookAtAnimation->Deactivate();
    }
}

// PC 0x005FF9C0
int AnimationParseField(void* pAnimation, char* sField)
{
    return ((Animation*)pAnimation)->InternalParseField(sField);
}

// PC 0x005FFA00
void GenericController::GetKeyIndexAndAlpha(float fTime, MdlNodeAnim* pNode, int& nKey, float& fAlpha)
{
    unsigned short* pKeys = &pNode->m_lControllerKeys.m_pList[m_nKeyIndex];
    unsigned short nTime = (unsigned short)((fTime - 0.00001f) * 256.0f);
    unsigned short nRows = m_nRows;

    if (nRows != 0 && pKeys[0] < nTime)
    {
        if (pKeys[nRows - 1] < nTime)
        {
            nKey = nRows;
            fAlpha = 1.0f;
        }
        else
        {
            int nLow = 1;
            int nHigh = nRows - 1;
            while (nLow < nHigh)
            {
                int nMiddle = (nHigh + nLow) >> 1;
                if (pKeys[nMiddle] < nTime)
                {
                    nLow = nMiddle + 1;
                }
                else
                {
                    if (pKeys[nMiddle - 1] < nTime)
                    {
                        nLow = nMiddle;
                        break;
                    }
                    nHigh = nMiddle;
                }
            }

            nKey = nLow;
            float fInterval = (pKeys[nLow] - pKeys[nLow - 1]) * (1.0f / 256.0f);
            if (fInterval >= 1.0e-10f)
            {
                fAlpha = (nTime - pKeys[nLow - 1]) / (fInterval * 256.0f);
            }
            else
            {
                fAlpha = 0.0f;
            }
        }
    }
    else
    {
        nKey = 0;
        fAlpha = 1.0f;
    }
}

// PC 0x005FFB10
void GenericController::GetQuaternionFromIndexLocation(int nIndex, MdlNodeAnim* pNode, Quaternion& qValue)
{
    float* pData = pNode->m_lControllerData.m_pList;
    int nType = m_nValueFormat & VALUE_TYPE_MASK;
    if (nIndex < 0)
    {
        nIndex = 0;
    }
    else if (nIndex > m_nRows - 1)
    {
        nIndex = m_nRows - 1;
    }

    int nValues = (m_nValueFormat & INTERPOLATION_MASK) == INTERPOLATION_BEZIER ? 3 : 1;
    if (nType == VALUE_TYPE_COMPRESSED_QUATERNION_64)
    {
        int nLocation = m_nColumnIndex + 2 * nIndex * nValues;
        qValue = UncompressQuaternion64Bit(pData[nLocation], pData[nLocation + 1]);
    }
    else if (nType == VALUE_TYPE_COMPRESSED_QUATERNION)
    {
        qValue = UncompressQuaternion32Bit(pData[m_nColumnIndex + nIndex * nValues]);
    }
    else if (nType == VALUE_TYPE_QUATERNION)
    {
        int nLocation = m_nColumnIndex + 4 * nIndex * nValues;
        qValue.m_fX = pData[nLocation++];
        qValue.m_fY = pData[nLocation++];
        qValue.m_fZ = pData[nLocation++];
        qValue.m_fW = pData[nLocation];
    }
}

// TODO 0x005FFC00 PartWeaponTrail::Animate

// PC 0x00600280
void PartWeaponTrail::ClearPoses()
{
    m_nSegments = 0;
    m_nFirstSegment = 0;
    m_nNextSegment = 0;
}

// TODO 0x006002A0 PartCloth::SetNewAnimationSpeed

// PC 0x00600780
void normalizedcross(Vector& vResult, const Vector& vFirst, const Vector& vSecond)
{
    vResult = cross(vFirst, vSecond);
    float fLength = magnitude(vResult);
    if (fLength >= 0.00001f)
    {
        vResult /= fLength;
    }
    else
    {
        vResult = Orth(vFirst);
    }
}

// TODO 0x00600800 PartDanglyBone::CalculateForce
// TODO 0x00600B00 PartDanglyBone::ConeConstraint
// TODO 0x00600EF0 DCTestLozengeCollide
// TODO 0x00601090 PartDanglyBone::RotateOutOfCollisionSphere
// TODO 0x00601950 PartDanglyBone::RotateOutOfCollisionCapsule
// TODO 0x00601EF0 PartDanglyBone::RotateOutOfCollisionLozenge

// PC 0x00602780
void CAurRenderOptions::SetAnimateHierarchyLODFar(float fDistance)
{
    animatehierarchylodfar = fDistance;
}

// PC 0x00602790
bool Gob::NeedToAnimate(float fTimeStep, bool& bAnimateRuns, bool& bAnimatePhysics, bool& bBehavior, bool& bAnimateHierarchy)
{
    if (m_pScene != 0)
    {
        if (m_nAnimationFrame == m_pScene->m_nFrameCount)
        {
            return false;
        }
        CAurCamera* pCamera = AsCAurCamera();
        if (!m_pScene->IsAnimating() && pCamera == 0)
        {
            return false;
        }
    }

    if (m_pModel == 0)
    {
        bAnimateRuns = true;
        bAnimatePhysics = true;
        bAnimateHierarchy = true;
        bBehavior = m_pBehavior != 0;
        return true;
    }

    bBehavior = m_pBehavior != 0;
    if (IsForceAnimated() || GetObjectFlags(GOB_FLAG_ALWAYS_RENDER | GOB_FLAG_ANIMATE_ALWAYS) || m_bHasLights ||
        (char)m_pModel->m_Classification.m_bEmitterBounds || (char)m_pModel->m_Classification.m_bSelector ||
        (char)m_pModel->m_Classification.m_bSkipVisibilityCheck || (char)m_pModel->m_Classification.m_bDoor)
    {
        bAnimateRuns = true;
        bAnimatePhysics = true;
        bAnimateHierarchy = true;
        return true;
    }

    if (GetObjectFlags(GOB_FLAG_IN_VIEW_VOLUME))
    {
        bool bNear = m_fLODDistance <= animatehierarchylodfar && m_fLODAlpha > 0.000001f;
        bAnimateHierarchy = bNear;
        bAnimateRuns = bNear;
        bAnimatePhysics = bNear || GetLODFadingEnabled();
        return true;
    }

    bAnimateRuns = false;
    bAnimateHierarchy = false;
    bAnimatePhysics = GetLODFadingEnabled();
    return true;
}

// PC 0x00602930
void Gob::UpdateWind()
{
    if (GetObjectFlags(GOB_FLAG_WIND) && m_pScene != 0 && m_pScene->m_pWindManager != 0)
    {
        float fRadius = m_fWindX == 0.0f ? 1.2f : m_fWindX;
        float fSpeed;
        if (m_fWindZ == 0.0f)
        {
            fSpeed = magnitude(m_vPosition - m_vPreviousPosition);
        }
        else
        {
            fSpeed = m_fWindZ;
        }
        if (fSpeed > 1.0f / 30.0f)
        {
            m_pScene->m_pWindManager->AddPointSourceWind(m_vPosition, fRadius, fSpeed, m_fWindY);
        }
    }
}

// PC 0x00602A20
void Gob::StartAnimRun(AnimRun* pRun)
{
    if ((pRun->m_nFlags & ANIMATION_FLAG_OUT_OF_PLACE) || pRun->m_fTransitionTime == 0.0f)
    {
        SetObjectFlags(GOB_FLAG_SPECIAL_ANIM_RESET);
    }
    if (pRun->m_nFlags & AnimRun::FLAG_NO_PART_GOB_RESET)
    {
        pRun->m_nFlags -= AnimRun::FLAG_NO_PART_GOB_RESET;
    }
    else
    {
        ResetPartGob();
    }
    char sEvent[64];
    safesprintf(sEvent, 64, "start%s", pRun->m_pAnimation->m_sName);
    DoStringEvent(sEvent, 0);
}

// PC 0x00602AB0
void CAurRenderOptions::SetDanglyBoneLODFar(float fDistance)
{
    danglybonelodfar = fDistance;
}

// PC 0x00602AC0
float CAurRenderOptions::GetWindUpdateLODFarDefault()
{
    return 24.0f;
}

// PC 0x00602AD0
void CAurRenderOptions::SetWindUpdateLODFar(float fDistance)
{
    windupdatelodfar = fDistance;
}

// PC 0x00602AE0
void Gob::SetNeedsSpecialAnimReset()
{
    SetObjectFlags(GOB_FLAG_SPECIAL_ANIM_RESET);
}

// PC 0x00602AF0
int Gob::GetNumberAnimations()
{
    return m_lstAnimRuns.m_nCount;
}

// PC 0x00602B30
CustomAnimation::~CustomAnimation()
{
    if (m_pTree != 0)
    {
        delete m_pTree;
    }
}
// TODO 0x00602B50 LookAtAnimation::Control

// PC 0x00603200
int Gob::StopOutOfOrderAnimation(char* sName)
{
    int nCount = m_lstAnimRuns.m_nCount;
    int nIndex;

    if (nCount <= 0)
    {
        return 0;
    }

    for (nIndex = 0; nIndex < nCount; ++nIndex)
    {
        AnimRun* pRun = m_lstAnimRuns[nIndex];
        if (pRun->m_nFlags & AnimRun::FLAG_OUT_OF_ORDER)
        {
            return PlayAnimation(sName, 1.0f, ANIMATION_FLAG_STOP_OUT_OF_ORDER, 0.0f, -1.0f, 0);
        }
    }

    return nIndex;
}

// PC 0x00603250
Animation* FindRegularAnimation(Model* pModel, char* sName, bool bSearchSupermodels)
{
    int nAnimation;
    for (nAnimation = 0; nAnimation < pModel->m_lAnimations.m_nCount; ++nAnimation)
    {
        if (_stricmp(pModel->m_lAnimations[nAnimation]->m_sName, sName) == 0)
        {
            return pModel->m_lAnimations[nAnimation];
        }
    }

    if (pModel->m_pSupermodel != 0 && bSearchSupermodels)
    {
        Animation* pAnimation = FindRegularAnimation(pModel->m_pSupermodel, sName, true);
        if (pAnimation != 0)
        {
            return pAnimation;
        }
    }

    char sDefault[] = "default";
    for (nAnimation = 0; nAnimation < pModel->m_lAnimations.m_nCount; ++nAnimation)
    {
        if (_stricmp(pModel->m_lAnimations[nAnimation]->m_sName, sDefault) == 0)
        {
            return pModel->m_lAnimations[nAnimation];
        }
    }
    return 0;
}

// PC 0x00603470
Animation* FindAnimation(Gob* pGob, char* sName, Model** ppModel)
{
    if (ppModel != 0)
    {
        *ppModel = 0;
    }
    if (sName == 0)
    {
        return 0;
    }

    int nAnimation;
    for (nAnimation = 0; nAnimation < pGob->m_pModel->m_lAnimations.m_nCount; ++nAnimation)
    {
        if (_stricmp(pGob->m_pModel->m_lAnimations[nAnimation]->m_sName, sName) == 0)
        {
            return pGob->m_pModel->m_lAnimations[nAnimation];
        }
    }

    for (int nAddIn = 0; nAddIn < pGob->m_lstAddInAnimations.m_nCount; ++nAddIn)
    {
        Animation* pAnimation = FindRegularAnimation(pGob->m_lstAddInAnimations[nAddIn].m_pModel, sName, false);
        if (pAnimation != 0)
        {
            if (ppModel != 0)
            {
                *ppModel = pGob->m_lstAddInAnimations[nAddIn].m_pModel;
            }
            return pAnimation;
        }
    }

    if (pGob->m_pModel->m_pSupermodel != 0)
    {
        Animation* pAnimation = FindRegularAnimation(pGob->m_pModel->m_pSupermodel, sName, true);
        if (pAnimation != 0)
        {
            return pAnimation;
        }
    }

    char sDefault[] = "default";
    for (nAnimation = 0; nAnimation < pGob->m_pModel->m_lAnimations.m_nCount; ++nAnimation)
    {
        if (_stricmp(pGob->m_pModel->m_lAnimations[nAnimation]->m_sName, sDefault) == 0)
        {
            return pGob->m_pModel->m_lAnimations[nAnimation];
        }
    }
    return 0;
}

// PC 0x006035D0
void Gob::DeregisterStringCallback(StringCallBack* pCallBack)
{
    for (int nIndex = 0; nIndex < m_lStringCallBacks.m_nCount; ++nIndex)
    {
        if (pCallBack == m_lStringCallBacks[nIndex])
        {
            m_lStringCallBacks.DelIndex(nIndex);
            delete pCallBack;
            return;
        }
    }
}

// PC 0x00603640
void Gob::DeregisterIDCallback(IDCallBack* pCallBack)
{
    for (int nIndex = 0; nIndex < m_lIDCallBacks.m_nCount; ++nIndex)
    {
        if (pCallBack == m_lIDCallBacks[nIndex])
        {
            m_lIDCallBacks.DelIndex(nIndex);
            delete pCallBack;
            return;
        }
    }
}

// PC 0x006036B0
void Gob::DoIDEvent(AuroraEvent nEvent, void* pData)
{
    for (int nIndex = m_lIDCallBacks.m_nCount - 1; nIndex >= 0; --nIndex)
    {
        IDCallBack* pCallBack = m_lIDCallBacks[nIndex];
        if (pCallBack->m_nEvent == AURORA_EVENT_ALL || pCallBack->m_nEvent == nEvent)
        {
            pCallBack->m_pCallBack(this, nEvent, pCallBack->m_pData, pData);
        }
    }
}

// TODO 0x00603700 AnimateEvents

// PC 0x00603C40
int GenericController::GetFloatValue(float fTime, MdlNodeAnim* pNode, float& fValue)
{
    unsigned char nFormat = m_nValueFormat;
    if ((nFormat & VALUE_TYPE_MASK) != VALUE_TYPE_FLOAT)
    {
        return 0;
    }

    int nKey;
    float fAlpha;
    GetKeyIndexAndAlpha(fTime, pNode, nKey, fAlpha);
    bool bBezier = (nFormat & INTERPOLATION_MASK) == INTERPOLATION_BEZIER;
    int nValues = bBezier ? 3 : 1;

    if (nKey == 0)
    {
        fValue = pNode->m_lControllerData.m_pList[m_nColumnIndex];
    }
    else if (nKey == m_nRows)
    {
        fValue = pNode->m_lControllerData.m_pList[m_nColumnIndex + nValues * (nKey - 1)];
    }
    else
    {
        int nIndex = nValues * (nKey - 1);
        if (bBezier)
        {
            nIndex += m_nColumnIndex;
            float* pData = pNode->m_lControllerData.m_pList;
            fValue = InterpolateBezier(pData[nIndex], pData[nIndex + 2], pData[nIndex + 3] + pData[nIndex],
                                       pData[nIndex + 4] + pData[nIndex + 2], fAlpha);
        }
        else
        {
            float* pfKey = &pNode->m_lControllerData.m_pList[m_nColumnIndex + nIndex];
            fValue = (1.0f - fAlpha) * pfKey[0] + fAlpha * pfKey[1];
        }
    }
    return 1;
}

// PC 0x00603D60
int GenericController::GetWeightedFloatValue(unsigned char* pnWeights, MdlNodeAnim* pNode, int nCount, int nFrame, int nBlendFrame, float& fValue, float fBlend)
{
    if ((m_nValueFormat & VALUE_TYPE_MASK) != VALUE_TYPE_FLOAT)
    {
        return 0;
    }

    int nKey;
    float fAlpha;
    float fTotal = 0.0f;
    float fTotalWeight = 0.0f;
    for (int nIndex = 0; nIndex < nCount / 2; ++nIndex)
    {
        float fWeight = pnWeights[2 * nIndex + 1] / 255.0f;
        GetKeyIndexAndAlpha(pnWeights[2 * nIndex] / 255.0f, pNode, nKey, fAlpha);
        fTotal = fWeight * pNode->m_lControllerData.m_pList[m_nColumnIndex + nKey] + fTotal;
        fTotalWeight = fWeight + fTotalWeight;
    }
    float fRemainingWeight = 1.0f - fTotalWeight;

    GetKeyIndexAndAlpha(nFrame / 24.0f, pNode, nKey, fAlpha);
    int nColumn = m_nColumnIndex;
    int nFrameIndex = nColumn + nKey;
    GetKeyIndexAndAlpha(nBlendFrame / 24.0f, pNode, nKey, fAlpha);

    float fFrameValue;
    if (fBlend >= 1.0f)
    {
        fFrameValue = pNode->m_lControllerData.m_pList[nFrameIndex];
    }
    else
    {
        fFrameValue = (1.0f - fBlend) * pNode->m_lControllerData.m_pList[nKey + nColumn] +
                      fBlend * pNode->m_lControllerData.m_pList[nFrameIndex];
    }
    fValue = fFrameValue * fRemainingWeight + fTotal;
    return 1;
}

// PC 0x00603ED0
int GenericController::GetVectorValue(float fTime, MdlNodeAnim* pNode, Vector& vValue)
{
    if ((m_nValueFormat & VALUE_TYPE_MASK) != VALUE_TYPE_VECTOR)
    {
        return 0;
    }

    int nKey;
    float fAlpha;
    GetKeyIndexAndAlpha(fTime, pNode, nKey, fAlpha);

    static Vector valuea;
    static Vector valueb;

    float fScale = 1.0f;
    if (m_nOffset == OFFSET_POSITION)
    {
        fScale = position_scale_factor;
    }

    int nValues = (m_nValueFormat & INTERPOLATION_MASK) == INTERPOLATION_BEZIER ? 9 : 3;
    int nIndex;
    if (nKey == 0)
    {
        nIndex = m_nColumnIndex;
        vValue.m_fX = pNode->m_lControllerData.m_pList[nIndex++];
        vValue.m_fY = pNode->m_lControllerData.m_pList[nIndex++];
        vValue.m_fZ = pNode->m_lControllerData.m_pList[nIndex];
        vValue = vValue * fScale;
    }
    else if (nKey == m_nRows)
    {
        nIndex = m_nColumnIndex + nValues * (nKey - 1);
        vValue.m_fX = pNode->m_lControllerData.m_pList[nIndex++];
        vValue.m_fY = pNode->m_lControllerData.m_pList[nIndex++];
        vValue.m_fZ = pNode->m_lControllerData.m_pList[nIndex];
        vValue = vValue * fScale;
    }
    else
    {
        nIndex = nValues * (nKey - 1);
        if ((m_nValueFormat & INTERPOLATION_MASK) == INTERPOLATION_BEZIER)
        {
            nIndex += m_nColumnIndex;
            valuea.m_fX = pNode->m_lControllerData.m_pList[nIndex];
            valuea.m_fY = pNode->m_lControllerData.m_pList[nIndex + 1];
            valuea.m_fZ = pNode->m_lControllerData.m_pList[nIndex + 2];
            valueb.m_fX = pNode->m_lControllerData.m_pList[nIndex + 9];
            valueb.m_fY = pNode->m_lControllerData.m_pList[nIndex + 10];
            valueb.m_fZ = pNode->m_lControllerData.m_pList[nIndex + 11];

            Vector vTangentA;
            vTangentA.m_fX = pNode->m_lControllerData.m_pList[nIndex + 6];
            vTangentA.m_fY = pNode->m_lControllerData.m_pList[nIndex + 7];
            vTangentA.m_fZ = pNode->m_lControllerData.m_pList[nIndex + 8];
            Vector vTangentB;
            vTangentB.m_fX = pNode->m_lControllerData.m_pList[nIndex + 12];
            vTangentB.m_fY = pNode->m_lControllerData.m_pList[nIndex + 13];
            vTangentB.m_fZ = pNode->m_lControllerData.m_pList[nIndex + 14];
            vValue = InterpolateBezier(valuea, valueb, valuea + vTangentA, valueb + vTangentB, fAlpha) * fScale;
        }
        else
        {
            nIndex += m_nColumnIndex;
            valuea.m_fX = pNode->m_lControllerData.m_pList[nIndex++];
            valuea.m_fY = pNode->m_lControllerData.m_pList[nIndex++];
            valuea.m_fZ = pNode->m_lControllerData.m_pList[nIndex++];
            valueb.m_fX = pNode->m_lControllerData.m_pList[nIndex++];
            valueb.m_fY = pNode->m_lControllerData.m_pList[nIndex++];
            valueb.m_fZ = pNode->m_lControllerData.m_pList[nIndex];
            vValue = Interpolate(valuea, valueb, fAlpha) * fScale;
        }
    }
    return 1;
}

// PC 0x00604280
int GenericController::GetWeightedVectorValue(unsigned char* pnWeights, MdlNodeAnim* pNode, int nCount, int nFrame, int nBlendFrame, Vector& vValue, float fBlend)
{
    if ((m_nValueFormat & VALUE_TYPE_MASK) != VALUE_TYPE_VECTOR)
    {
        return 0;
    }

    int nKey;
    float fAlpha;
    Vector vOffset(0.0f, 0.0f, 0.0f);
    GetKeyIndexAndAlpha(0.0f, pNode, nKey, fAlpha);
    int nColumn = m_nColumnIndex;
    float* pData = pNode->m_lControllerData.m_pList;
    int nIndex = nKey + nColumn + 2 * nKey;
    Vector vRest(pData[nIndex], pData[nIndex + 1], pData[nIndex + 2]);

    GetKeyIndexAndAlpha(nFrame / 24.0f, pNode, nKey, fAlpha);
    nIndex = nKey + nColumn + 2 * nKey;
    Vector vFrame(pData[nIndex], pData[nIndex + 1], pData[nIndex + 2]);

    GetKeyIndexAndAlpha(nBlendFrame / 24.0f, pNode, nKey, fAlpha);
    nIndex = nKey + nColumn + 2 * nKey;
    Vector vBlendFrame(pData[nIndex], pData[nIndex + 1], pData[nIndex + 2]);

    nCount /= 2;
    for (int nWeight = 0; nWeight < nCount; ++nWeight)
    {
        float fWeight = pnWeights[2 * nWeight + 1] / 255.0f;
        GetKeyIndexAndAlpha(pnWeights[2 * nWeight] / 255.0f, pNode, nKey, fAlpha);
        nIndex = nKey + m_nColumnIndex + 2 * nKey;
        Vector vKey(pData[nIndex], pData[nIndex + 1], pData[nIndex + 2]);
        vOffset += (vKey - vRest) * fWeight;
    }

    if (fBlend < 1.0f)
    {
        vFrame = vBlendFrame * (1.0f - fBlend) + vFrame * fBlend;
    }
    vValue = vFrame - vRest + vOffset;
    return 1;
}

// TODO 0x00604550 PartCloth::AccumulateForces
// TODO 0x00604B50 PartCloth::MoveVerts
// TODO 0x00604FA0 PartCloth::SatisfyConstraints
// TODO 0x00605560 PartCloth::DoCollisions

// PC 0x00605D20
void PartCloth::CalculateNormals()
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pNode;
    int nIndex;
    for (nIndex = 0; nIndex < pNode->m_lFaces.m_nCount; ++nIndex)
    {
        MaxFace& cFace = pNode->m_lFaces[nIndex];
        cFace.m_vNormal = GetFaceNormal(m_pPositions[cFace.m_anVertexIndices[1]], m_pPositions[cFace.m_anVertexIndices[2]],
                                         m_pPositions[cFace.m_anVertexIndices[0]]);
    }

    for (nIndex = 0; nIndex < pNode->m_nVertexCount; ++nIndex)
    {
        List<int>& lFaces = pNode->m_lVertexFaces[nIndex];
        Vector vNormal(0.0f, 0.0f, 0.0f);
        for (int nFace = 0; nFace < lFaces.m_nCount; ++nFace)
        {
            vNormal += pNode->m_lFaces[lFaces[nFace]].m_vNormal;
        }
        vNormal = normalize(vNormal);
        m_pNormals[nIndex] = vNormal;
    }
}

// PC 0x005FF8C0
Vector PartCloth::GetFaceNormal(const Vector& vSecond, const Vector& vThird, const Vector& vFirst)
{
    return cross(vSecond - vFirst, vThird - vFirst);
}

// PC 0x00605E80
void PartCloth::CalculateBounds()
{
    List<int>& lVertices = ((MdlNodeCloth*)m_pNode)->m_lBoundsVertices;
    Vector& vFirst = m_pPositions[lVertices[0]];
    m_vMinimum = vFirst;
    m_vMaximum = vFirst;
    for (int nIndex = 1; nIndex < lVertices.m_nCount; ++nIndex)
    {
        Vector& vPosition = m_pPositions[lVertices[nIndex]];
        if (vPosition.m_fX < m_vMinimum.m_fX)
        {
            m_vMinimum.m_fX = vPosition.m_fX;
        }
        else if (vPosition.m_fX > m_vMaximum.m_fX)
        {
            m_vMaximum.m_fX = vPosition.m_fX;
        }
        if (vPosition.m_fY < m_vMinimum.m_fY)
        {
            m_vMinimum.m_fY = vPosition.m_fY;
        }
        else if (vPosition.m_fY > m_vMaximum.m_fY)
        {
            m_vMaximum.m_fY = vPosition.m_fY;
        }
        if (vPosition.m_fZ < m_vMinimum.m_fZ)
        {
            m_vMinimum.m_fZ = vPosition.m_fZ;
        }
        else if (vPosition.m_fZ > m_vMaximum.m_fZ)
        {
            m_vMaximum.m_fZ = vPosition.m_fZ;
        }
    }
}

// TODO 0x00605F80 PartDanglyBone::SetupAnimationState
// TODO 0x00606C00 PartDanglyBone::AnimateDanglyBoneInterpolateToNormal
// TODO 0x00607190 PartDanglyBone::Integrate

// PC 0x00607B40
PartCollision* PartDanglyBone::GetTopCollider(const List<PartCollision*>& lstColliders, const Vector& vPosition)
{
    if (lstColliders.m_nCount == 0)
    {
        return 0;
    }

    int nTop = 0;
    float fTopDistance = lstColliders[0]->DistanceToPoint(vPosition, lstColliders[0]->GetClothRadius());
    for (int nIndex = 1; nIndex < lstColliders.m_nCount; ++nIndex)
    {
        PartCollision* pCollider = lstColliders[nIndex];
        float fDistance = pCollider->DistanceToPoint(vPosition, pCollider->GetClothRadius());
        if (fDistance < fTopDistance)
        {
            fTopDistance = fDistance;
            nTop = nIndex;
        }
    }
    return lstColliders[nTop];
}

// PC 0x00607BE0
int PartDanglyBone::RotateOutOfCollisionVolume(PartCollision* pCollision, const Vector& vPosition, const Vector& vStart, const Vector& vEnd, float fLength, float* pfAngle)
{
    int nType = pCollision->m_pNode->AsMdlNodeCollision()->m_nNodeType;
    if (nType == MdlNode::MDLNODE_COLLISIONSPHERE_ID)
    {
        return RotateOutOfCollisionSphere(pCollision, vPosition, vStart, vEnd, fLength, pfAngle);
    }
    else if (nType == MdlNode::MDLNODE_COLLISIONCAPSULE_ID)
    {
        return RotateOutOfCollisionCapsule(pCollision->AsPartCollisionCapsule(), vPosition, vStart, vEnd, fLength, pfAngle);
    }
    else if (nType == MdlNode::MDLNODE_COLLISIONLOZENGE_ID)
    {
        return RotateOutOfCollisionLozenge(pCollision->AsPartCollisionLozenge(), vPosition, vStart, vEnd, fLength, pfAngle);
    }
    return 100;
}

// PC 0x00607CA0
void Gob::ResetPhysicalStates()
{
    Vector vPosition;
    Quaternion qOrientation;
    for (int nIndex = 0; nIndex < m_lstDanglyBones.m_nCount; ++nIndex)
    {
        PartDanglyBone* pDanglyBone = m_lstDanglyBones[nIndex];
        if (pDanglyBone->m_pParent != 0)
        {
            pDanglyBone->m_pParent->GetWorld(vPosition, qOrientation);
        }
        else
        {
            vPosition = m_vPosition;
            qOrientation = m_qOrientation;
        }
        pDanglyBone->SetToDefaultPosition(vPosition, qOrientation);
    }
}

// PC 0x00607D70
int Gob::GetAddInAnimationIndex(char* sName) const
{
    for (int nIndex = 0; nIndex < m_lstAddInAnimations.m_nCount; ++nIndex)
    {
        if (_stricmp(sName, m_lstAddInAnimations[nIndex].m_pModel->m_sName) == 0)
        {
            return nIndex;
        }
    }
    return -1;
}

// PC 0x00607DB0
int Gob::IsAddInAnimationLoaded(char* sName) const
{
    return GetAddInAnimationIndex(sName) != -1;
}

// PC 0x00607DD0
bool Gob::IsForceAnimated()
{
    if (GetObjectFlags(GOB_FLAG_FORCE_ANIMATE) || GetObjectFlags(GOB_FLAG_ANIMATE_ALWAYS) ||
        GetObjectFlags(GOB_FLAG_SINGLE_FRAME_ANIMATE) || IsInCutscene())
    {
        return true;
    }
    for (int nIndex = 0; nIndex < m_lstAnimRuns.m_nCount; ++nIndex)
    {
        if (m_lstAnimRuns[nIndex]->m_nFlags & ANIMATION_FLAG_FORCE_ANIMATE)
        {
            return true;
        }
    }
    return false;
}

// PC 0x00607E40
void Gob::AddAnimationFlag(int nFlag)
{
    int nIndex = m_lstAnimRuns.m_nCount - 1;
    if (nIndex >= 0)
    {
        m_lstAnimRuns[nIndex]->m_nFlags |= nFlag;
    }
}

// PC 0x00607E60
void Gob::RemoveAnimationFlag(int nFlag)
{
    int nIndex = m_lstAnimRuns.m_nCount - 1;
    if (nIndex >= 0)
    {
        AnimRun* pRun = m_lstAnimRuns[nIndex];
        if (pRun->m_nFlags != 0 && nFlag != 0)
        {
            pRun->m_nFlags -= nFlag;
        }
    }
}

// PC 0x00607E90
AnimRun* CurrentAnimation(Gob* pGob)
{
    for (int nIndex = 0; nIndex < pGob->m_lstAnimRuns.m_nCount; ++nIndex)
    {
        if (!(pGob->m_lstAnimRuns[nIndex]->m_nFlags &
              (AnimRun::FLAG_CURRENT_ANIMATION_PENDING | AnimRun::FLAG_CURRENT_ANIMATION_SUPPRESSED)))
        {
            return pGob->m_lstAnimRuns[nIndex];
        }
    }
    return 0;
}

// PC 0x00607ED0
float FindAnimScale(Gob* pGob, Model* pModel, Animation* pAnimation, Model* pAnimationModel)
{
    if (pGob->m_fOverrideAnimScale >= 0.000001f)
    {
        return pGob->m_fOverrideAnimScale;
    }

    Model* pCurrent = pAnimationModel;
    float fScale = 1.0f;
    if (pAnimationModel != 0)
    {
        fScale = pModel->m_fAnimationScale;
    }
    else
    {
        pCurrent = pModel;
    }

    while (pCurrent != 0)
    {
        if (pCurrent->m_lAnimations.Contains(pAnimation))
        {
            return fScale;
        }
        fScale *= pCurrent->m_fAnimationScale;
        pCurrent = pCurrent->m_pSupermodel;
    }
    return 1.0f;
}

// PC 0x00607F60
void Gob::SetAnimationFlag(const char* sName, int nFlag, bool bSet)
{
    if (sName != 0)
    {
        int nMask = nFlag & (ANIMATION_FLAG_NO_LOOP | ANIMATION_FLAG_OUT_OF_PLACE | ANIMATION_FLAG_FORCE_ANIMATE | ANIMATION_FLAG_SETTABLE);
        for (int nIndex = 0; nIndex < m_lstAnimRuns.m_nCount; ++nIndex)
        {
            if (_stricmp(sName, m_lstAnimRuns[nIndex]->m_pAnimation->m_sName) == 0)
            {
                if (bSet)
                {
                    m_lstAnimRuns[nIndex]->m_nFlags |= nMask;
                }
                else
                {
                    m_lstAnimRuns[nIndex]->m_nFlags &= ~nMask;
                }
            }
        }
    }
}

// PC 0x00607FE0
bool Gob::GetAnimationInfo(char* sName, float* pfLength, const char** psModelName)
{
    Model* pModel;
    Animation* pAnimation = FindAnimation(this, sName, &pModel);
    if (pAnimation == 0)
    {
        if (pfLength != 0)
        {
            *pfLength = 0.0f;
        }
        if (psModelName != 0)
        {
            *psModelName = "";
        }
        return false;
    }

    if (pfLength != 0)
    {
        *pfLength = pAnimation->m_fLength;
    }
    if (psModelName != 0)
    {
        *psModelName = ((Model*)pAnimation->m_pBinaryData)->m_sName;
    }
    return true;
}
