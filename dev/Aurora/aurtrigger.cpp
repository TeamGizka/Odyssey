#include <string.h>

#include "aurtrigger.h"
#include "aurscene.h"
#include "aurrenderdx.h"
#include "aurdraw.h"
#include "partcollision.h"

MdlNodeTrigger global_nodetrigger("trigger");
extern const float parttriggeralpha = 0.0f;

// PC 0x00617980
PartTrigger::PartTrigger(MdlNode* pNode)
    : Part(pNode), m_lstVertices(0), m_lstHighlightTop(0),
      m_lstHighlightBottom(0), m_lstHighlightSide(0),
      m_lstTriangles(0)
{
    m_bHighlighted = false;
    m_bHighlightReverse = false;
    m_fHighlightColorRed = 1.0f;
    m_fHighlightColorGreen = 1.0f;
    m_fHighlightColorBlue = 1.0f;
    m_fHighlightAlpha = 0.5f;
    m_bHighlightColor = false;
    m_fHighlightBlend = 1.0f;
    m_bAdditiveBlend = false;
}

// PC 0x00617870
PartTrigger::~PartTrigger()
{
}

// PC 0x00617480
MdlNodeTrigger::MdlNodeTrigger(char* sName)
    : MdlNode(sName)
{
    m_nNodeType = (short)MDLNODE_TRIGGER_ID;
}

Part* MdlNodeTrigger::InternalCreateInstance()
{
    return NULL;
}

// PC 0x00618420
PartTrigger* AurPartTriggerCreate(CAurScene* pScene, Vector* pVertices,
                                  int nVertices, BOOL bHitCheck, float* pfColor,
                                  void* pHitData)
{
    // [INFERRED] A debug line. The image keeps bHitCheck in memory and reads it there at each use; this compiler
    // does that only when the address of the parameter goes to a call, and no call is left: the line was one
    // that the release build compiles out. Its words are not recoverable.
    AurPrintf("AurPartTriggerCreate() hit check %d (%p)\n", bHitCheck, &bHitCheck);
    PartTrigger* pTrigger = new PartTrigger(&global_nodetrigger);
    CHitInfo hitInfo(0, 0);
    hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
    hitInfo.SetMaterialRequirement(AURORA_FACE_MATERIAL_CAMERA, false);
    int i;
    for (i = 0; i < nVertices; i++)
    {
        if (bHitCheck == FALSE)
        {
            Vector vStart = pVertices[i];
            vStart.m_fZ = TRIGGER_PROJECT_TOP;
            Vector vEnd = vStart;
            vEnd.m_fZ = TRIGGER_PROJECT_BOTTOM;
            hitInfo.ClearOutput();
            Vector vOffset(TRIGGER_PROJECT_OFFSET, TRIGGER_PROJECT_OFFSET, 0.0f);
            int bHit = pScene->HitCheck(vStart, vEnd, &pVertices[i], &hitInfo);
            if (bHit ||
                pScene->HitCheck(vStart + vOffset, vEnd + vOffset, &pVertices[i], &hitInfo))
            {
                pVertices[i].m_fZ += TRIGGER_PROJECT_OFFSET;
            }
        }
        pTrigger->m_lstVertices.Add(pVertices[i]);
    }
    pTrigger->m_vMaximum = Vector(-TRIGGER_BOUNDS_LIMIT, -TRIGGER_BOUNDS_LIMIT,
                                 -TRIGGER_BOUNDS_LIMIT);
    pTrigger->m_vMinimum = Vector(TRIGGER_BOUNDS_LIMIT, TRIGGER_BOUNDS_LIMIT,
                                 TRIGGER_BOUNDS_LIMIT);
    List<Vector>& lstVertices = pTrigger->m_lstVertices;
    for (i = 0; i < lstVertices.m_nCount; i++)
    {
        pTrigger->m_vMinimum = VectorMin(pTrigger->m_vMinimum, lstVertices[i]);
        pTrigger->m_vMaximum = VectorMax(pTrigger->m_vMaximum, lstVertices[i]);
    }
    memcpy(&pTrigger->m_fColorRed, pfColor, 4 * sizeof(float));
    pTrigger->m_pHitData = pHitData;

    List<int> lstIndices;
    for (i = 0; i < nVertices; i++)
    {
        lstIndices.Add(i);
    }
    pTrigger->Decompose(lstIndices);
    ((Scene*)pScene)->m_pSceneManager->AddStaticPart(pTrigger);
    return pTrigger;
}

void AurPartTriggerSetColor(PartTrigger* pTrigger, float* pfColor)
{
    memcpy(&pTrigger->m_fColorRed, pfColor, 4 * sizeof(float));
}

// PC 0x006174A0
void AurPartTriggerDelete(CAurScene* pScene, PartTrigger* pTrigger)
{
    ((Scene*)pScene)->m_pSceneManager->RemoveStaticPart(pTrigger);
}

// PC 0x00617E00
void AurPartTriggerSetHighlight(PartTrigger* pTrigger, bool bHighlighted,
                               float fOffset, bool bReverse)
{
    pTrigger->SetHighlighted(bHighlighted, fOffset, bReverse);
}

// PC 0x00617930
PartTrigger* AurPartTriggerSetHighlightParams(PartTrigger* pTrigger,
                                              const Vector& vColor,
                                              float fAlpha, bool bColor,
                                              float fBlend, bool bAdditive)
{
    pTrigger->SetHighlightColor(vColor, fAlpha);
    pTrigger->m_bHighlightColor = bColor;
    pTrigger->m_fHighlightBlend = fBlend;
    pTrigger->m_bAdditiveBlend = bAdditive;
    return pTrigger;
}

void PartTrigger::SetHighlightColor(const Vector& vColor, float fAlpha)
{
    m_fHighlightColorRed = vColor.m_fX;
    m_fHighlightColorGreen = vColor.m_fY;
    m_fHighlightColorBlue = vColor.m_fZ;
    m_fHighlightAlpha = fAlpha;
}

// PC 0x006174C0
int PartTrigger::HitCheckGeom(const Vector& vStart, Vector& vEnd,
                              Vector* pHit, CHitInfo* pHitInfo, float fRadius)
{
    if (!pHitInfo->MatchesMaterialRequirements(AUR_FACEMATERIAL_TRIGGER))
    {
        return 0;
    }

    if (!BoxIntersect(vStart, vEnd, m_vMinimum, m_vMaximum))
    {
        return 0;
    }

    for (int i = 0; i < m_lstTriangles.m_nCount; i += 3)
    {
        int nHit = polyhit(&m_lstTriangles.m_pList[i], 3, vStart, vEnd, &vEnd,
                           &pHitInfo->m_vOutputNormal);
        if (nHit)
        {
            if (pHit)
            {
                *pHit = vEnd;
                pHitInfo->m_pOutputHitData = m_pHitData;
                pHitInfo->m_nOutputMaterial = AUR_FACEMATERIAL_TRIGGER;
            }
            return nHit;
        }
    }

    return 0;
}
// PC 0x006175A0
void PartTrigger::DrawVolume()
{
    D3DRender::DrawFromVerts(Aurora::PRIMITIVE_TRIANGLE_STRIP, m_lstHighlightTop);
    D3DRender::DrawFromVerts(Aurora::PRIMITIVE_POLYGON, m_lstHighlightBottom);
    D3DRender::DrawFromVerts(Aurora::PRIMITIVE_POLYGON, m_lstHighlightSide);
}

// PC 0x006175D0
void PartTrigger::Draw(bool bRenderLast)
{
    float afColor[4];
    afColor[0] = m_fColorRed;
    afColor[1] = m_fColorGreen;
    afColor[2] = m_fColorBlue;
    afColor[3] = m_fAlpha;

    if (afColor[3] == 0.0f)
    {
        return;
    }

    D3DRender::Disable(Aurora::ENABLE_BLEND);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    D3DRender::SetColorv(afColor);
    D3DRender::DrawFromVerts(Aurora::PRIMITIVE_LINE_LOOP, m_lstVertices);
    D3DRender::Enable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Enable(Aurora::ENABLE_BLEND);
    if (m_bAdditiveBlend)
    {
        D3DRender::SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ONE);
    }
    else
    {
        D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    }
    D3DRender::DrawFromVerts(Aurora::PRIMITIVE_TRIANGLES, m_lstTriangles);
    D3DRender::Enable(Aurora::ENABLE_LIGHTING);
    D3DRender::Enable(Aurora::ENABLE_TEXTURE_2D);
}

// PC 0x00617AB0
void PartTrigger::SetHighlighted(bool bHighlighted, float fOffset, bool bReverse)
{
    m_bHighlighted = bHighlighted;
    m_bHighlightReverse = bReverse;
    m_fHighlightOffset = fOffset < 0.0f ? -fOffset : fOffset;

    if (m_lstVertices.m_nCount >= 2 && bHighlighted)
    {
        m_lstHighlightTop.m_nCount = 0;
        m_lstHighlightBottom.m_nCount = 0;
        m_lstHighlightSide.m_nCount = 0;

        for (int i = 0; i < m_lstVertices.m_nCount; i++)
        {
            Vector vVertex = m_lstVertices[i];
            vVertex.m_fZ += m_fHighlightOffset;
            m_lstHighlightTop.Add(vVertex);
            m_lstHighlightBottom.Add(vVertex);
            vVertex.m_fZ -= 2.0f * m_fHighlightOffset;
            m_lstHighlightTop.Add(vVertex);
        }

        int nVertices = m_lstVertices.m_nCount;
        while (nVertices--)
        {
            m_lstHighlightSide.Add(m_lstVertices[nVertices] +
                                   Vector(0.0f, 0.0f, -m_fHighlightOffset));
        }

        m_lstHighlightTop.Add(m_lstHighlightTop[0]);
        m_lstHighlightTop.Add(m_lstHighlightTop[1]);
        m_vMinimum = VectorMin(m_lstHighlightTop);
        m_vMaximum = VectorMax(m_lstHighlightTop);
    }
}

// PC 0x00617E20
void PartTrigger::Decompose(List<int> lstIndices)
{
    while (lstIndices.m_nCount > 2)
    {
        float fLeftmost = TRIGGER_DECOMPOSE_LIMIT;
        int nLeftmost = -1;
        for (int i = 0; i < lstIndices.m_nCount; i++)
        {
            if (fLeftmost > m_lstVertices[lstIndices[i]].m_fX)
            {
                nLeftmost = i;
                fLeftmost = m_lstVertices[lstIndices[i]].m_fX;
            }
        }

        int nPrevious = (nLeftmost + lstIndices.m_nCount - 1) % lstIndices.m_nCount;
        int nNext = (nLeftmost + lstIndices.m_nCount + 1) % lstIndices.m_nCount;
        int nFirst = lstIndices[nPrevious];
        int nCorner = lstIndices[nLeftmost];
        int nLast = lstIndices[nNext];
        List<Vector> lstTriangle;
        lstTriangle.Add(m_lstVertices[nFirst]);
        lstTriangle.Add(m_lstVertices[nCorner]);
        lstTriangle.Add(m_lstVertices[nLast]);
        for (int i = 0; i < lstTriangle.m_nCount; i++)
        {
            lstTriangle[i].m_fZ = 0.0f;
        }

        float fInside = TRIGGER_DECOMPOSE_LIMIT;
        int nInside = -1;
        for (int i = 0; i < lstIndices.m_nCount; i++)
        {
            int nVertex = lstIndices[i];
            if (nVertex != nFirst && nVertex != nCorner && nVertex != nLast)
            {
                Vector vStart = m_lstVertices[nVertex];
                Vector vEnd = m_lstVertices[nVertex];
                vStart.m_fZ = TRIGGER_PROJECT_TOP;
                vEnd.m_fZ = TRIGGER_DECOMPOSE_BOTTOM;
                Vector vNormal(0.0f, 0.0f, 0.0f);
                int nHit = polyhit(lstTriangle.m_pList, 3, vStart, vEnd, &vEnd, &vNormal);
                if (nHit && vStart.m_fX < fInside)
                {
                    nInside = i;
                    fInside = vStart.m_fX;
                }
            }
        }

        int nSplitVertex = -1;
        if (nInside >= 0)
        {
            nFirst = lstIndices[nInside];
            if (nLeftmost == lstIndices.m_nCount - 1)
            {
                lstIndices.Add(nFirst);
            }
            else
            {
                lstIndices.Insert(nFirst, nLeftmost + 1);
                nSplitVertex = nFirst;
            }
        }
        else
        {
            lstIndices.DelIndex(nLeftmost);
        }

        m_lstTriangles.Add(m_lstVertices[nFirst]);
        m_lstTriangles.Add(m_lstVertices[nCorner]);
        m_lstTriangles.Add(m_lstVertices[nLast]);

        if (nSplitVertex >= 0)
        {
            for (int nSplit = 0; nSplit < lstIndices.m_nCount; nSplit++)
            {
                if (lstIndices[nSplit] == nSplitVertex)
                {
                    List<int> lstSplit;
                    int nRemove = nSplit + 1;
                    bool bDone = false;
                    while (!bDone)
                    {
                        int nVertex = lstIndices[nRemove];
                        lstSplit.Add(nVertex);
                        lstIndices.DelIndex(nRemove);
                        if (nVertex == nSplitVertex)
                        {
                            bDone = true;
                        }
                    }
                    Decompose(lstSplit);
                    break;
                }
            }
        }
    }
}
