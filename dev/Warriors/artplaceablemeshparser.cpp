///////////////////////////////////////////////////////////////////////////////
//  artplaceablemeshparser.cpp
//
//  Reads the walk meshes of the states of a placeable (PWK).
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "artplaceablemeshparser.h"
#include "artplaceablemesh.h"

#define PWK_VERSION                 "PWK v1.0"
#define PWK_VERSION_LENGTH          8
#define PWK_STATES                  "States"
#define PWK_STATES_LENGTH           6
#define PWK_STATE                   "State"
#define PWK_STATE_LENGTH            5
#define PWK_WALKMESH                "WalkMesh"
#define PWK_WALKMESH_LENGTH         8
#define PWK_VERTS                   "Verts"
#define PWK_VERTS_LENGTH            5
#define PWK_FACES                   "Faces"
#define PWK_FACES_LENGTH            5
#define PWK_WALKTOPOINTS            "WalkToPoints"
#define PWK_WALKTOPOINTS_LENGTH     12
#define PWK_WALKTO                  "WalkTo"
#define PWK_WALKTO_LENGTH           6
#define PWK_POSITION                "Position"
#define PWK_POSITION_LENGTH         8
#define PWK_ORIENTATION             "Orientation"
#define PWK_ORIENTATION_LENGTH      11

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
// PC 0x00404500
int CArtPlaceableMeshParser::LoadMeshText(CArtPlaceableMesh* pMesh, unsigned char* pData, unsigned long nDataSize)
{
    int nLength;
    BOOL bSuccess = TRUE;
    const char* pEnd = (const char*)pData + nDataSize;
    const char* pLine = GetLine((const char*)pData, pEnd, nLength);
    if (!pLine || strncmp(pLine, PWK_VERSION, PWK_VERSION_LENGTH) != 0)
    {
        EXOWARNING(FALSE, "The PWK version does not match the expected one or this is not a PWK file.");
        bSuccess = FALSE;
    }
    else
    {
        m_pMesh = pMesh;
        pLine = GetLine(pLine + nLength, pEnd, nLength);
        if (pLine && strncmp(pLine, PWK_STATES, PWK_STATES_LENGTH) == 0)
        {
            if (atoi(pLine + PWK_STATES_LENGTH) == m_pMesh->m_nMeshes)
                bSuccess = LoadStates(pLine + nLength, pEnd);
            else
                bSuccess = FALSE;
        }
    }
    return bSuccess;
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
// PC 0x00404140
BOOL CArtPlaceableMeshParser::LoadStates(const char* pStart, const char* pEnd)
{
    int nLength;
    BOOL bSuccess = TRUE;
    int nState = 0;
    const char* pLine = GetLine(pStart, pEnd, nLength);
    int nCount;
    int i;
    do
    {
        if (!pLine || nState >= m_pMesh->m_nMeshes)
        {
            break;
        }
        if (strncmp(pLine, PWK_STATE, PWK_STATE_LENGTH) == 0)
        {
            pLine = GetLine(pLine + nLength, pEnd, nLength);
            if (pLine && strncmp(pLine, PWK_WALKMESH, PWK_WALKMESH_LENGTH) == 0)
            {
                if (atoi(pLine + PWK_WALKMESH_LENGTH))
                {
                    pLine = GetLine(pLine + nLength, pEnd, nLength);
                    if (pLine && strncmp(pLine, PWK_VERTS, PWK_VERTS_LENGTH) == 0)
                    {
                        nCount = atoi(pLine + PWK_VERTS_LENGTH);
                        m_pMesh->m_pMeshes[nState].SetVertexCount(nCount);
                        i = 0;
                        pLine = GetLine(pLine + nLength, pEnd, nLength);
                        while (i < nCount && pLine)
                        {
                            Vector* pVertex = &m_pMesh->m_pMeshes[nState].m_pVertices[i];
                            if (sscanf(pLine, "%f %f %f", &pVertex->m_fX, &pVertex->m_fY, &pVertex->m_fZ) == 3)
                            {
                                pLine = GetLine(pLine + nLength, pEnd, nLength);
                                i++;
                            }
                            else
                            {
                                pLine = NULL;
                            }
                        }
                        if (i == nCount)
                        {
                            if (pLine && strncmp(pLine, PWK_FACES, PWK_FACES_LENGTH) == 0)
                            {
                                nCount = atoi(pLine + PWK_FACES_LENGTH);
                                m_pMesh->m_pMeshes[nState].SetTriangleCount(nCount);
                                i = 0;
                                pLine = GetLine(pLine + nLength, pEnd, nLength);
                                while (i < nCount && pLine)
                                {

                                    if (sscanf(pLine, "%d %d %d %d", &m_pMesh->m_pMeshes[nState].m_pFaces[i * 3], &m_pMesh->m_pMeshes[nState].m_pFaces[i * 3 + 1],
                                               &m_pMesh->m_pMeshes[nState].m_pFaces[i * 3 + 2], &m_pMesh->m_pMeshes[nState].m_pFaceMaterials[i]) == 4)
                                    {
                                        pLine = GetLine(pLine + nLength, pEnd, nLength);
                                        i++;
                                    }
                                    else
                                    {
                                        pLine = NULL;
                                    }
                                }
                                if (i == nCount)
                                {
                                    m_pMesh->m_pMeshes[nState].ComputeMeshNormals();
                                    pLine = LoadWalkToPoints(pLine, pEnd, nLength, nState);
                                    if (!pLine && nState != m_pMesh->m_nMeshes - 1)
                                        bSuccess = FALSE;
                                    else
                                        bSuccess = TRUE;
                                }
                                else
                                {
                                    EXOWARNING(FALSE, "PWK parser did not find expected number of faces.");
                                    bSuccess = FALSE;
                                }
                            }
                            else
                            {
                                EXOWARNING(FALSE, "PWK parser did not find expected tag \"Faces\".");
                                bSuccess = FALSE;
                            }

                        }
                        else
                        {
                            EXOWARNING(FALSE, "PWK parser did not find expected number of verts.");
                            bSuccess = FALSE;
                        }
                    }
                    else
                    {
                        EXOWARNING(FALSE, "PWK parser did not find expected tag \"Verts\".");
                        bSuccess = FALSE;
                    }
                }
                else
                {
                    // A state without a walk mesh has only its walk-to points
                    pLine = GetLine(pLine + nLength, pEnd, nLength);

                    pLine = LoadWalkToPoints(pLine, pEnd, nLength, nState);
                }
            }
            else
            {
                EXOWARNING(FALSE, "PWK parser did not find expected tag \"WalkMesh\".");
                bSuccess = FALSE;
            }
            m_pMesh->m_pMeshes[nState].CreateNewMaterialIDs();

            nState++;
        }
        else
        {

            EXOWARNING(FALSE, "PWK parser did not find expected tag \"State\".");
            return FALSE;
        }
    } while (bSuccess);
    return bSuccess;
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
// PC 0x00403EB0
const char* CArtPlaceableMeshParser::LoadWalkToPoints(const char* pLine, const char* pEnd, int& nLength, int nState)
{
    if (pLine && strncmp(pLine, PWK_WALKTOPOINTS, PWK_WALKTOPOINTS_LENGTH) == 0)
    {
        int nWalkTos = atoi(pLine + PWK_WALKTOPOINTS_LENGTH);
        if (nWalkTos > 0)
        {
            if (m_pMesh->m_pMeshes[nState].InitWalkTos(nWalkTos))
            {
                int i = 0;
                pLine = GetLine(pLine + nLength, pEnd, nLength);
                while (pLine && i < nWalkTos)
                {
                    if (strncmp(pLine, PWK_WALKTO, PWK_WALKTO_LENGTH) == 0)
                    {
                        pLine = GetLine(pLine + nLength, pEnd, nLength);
                        if (pLine && strncmp(pLine, PWK_POSITION, PWK_POSITION_LENGTH) == 0)
                        {

                            sscanf(pLine + PWK_POSITION_LENGTH, "%f %f %f", &m_pMesh->m_pMeshes[nState].m_pWalkTos[i].m_vPosition.m_fX, &m_pMesh->m_pMeshes[nState].m_pWalkTos[i].m_vPosition.m_fY, &m_pMesh->m_pMeshes[nState].m_pWalkTos[i].m_vPosition.m_fZ);
                            pLine = GetLine(pLine + nLength, pEnd, nLength);
                            if (pLine && strncmp(pLine, PWK_ORIENTATION, PWK_ORIENTATION_LENGTH) == 0)
                            {
                                sscanf(pLine + PWK_ORIENTATION_LENGTH, "%f", &m_pMesh->m_pMeshes[nState].m_pWalkTos[i].m_fOrientation);
                                i++;
                            }
                            else
                            {
                                EXOWARNING(FALSE, "PWK parser did not find expected tag \"Orientation\".");
                                pLine = NULL;
                            }
                        }
                        else
                        {
                            EXOWARNING(FALSE, "PWK parser did not find expected tag \"Position\".");
                            pLine = NULL;
                        }
                    }
                    else
                    {
                        EXOWARNING(FALSE, "PWK parser did not find expected tag \"WalkTo\".");
                        pLine = NULL;
                    }
                    pLine = GetLine(pLine + nLength, pEnd, nLength);
                }

                if (nWalkTos != i)
                {
                    EXOWARNING(FALSE, "PWK parser did not find expected number of walk-to points.");
                    pLine = NULL;
                }
            }
            else
            {
                EXOWARNING(FALSE, "Could not allocate memory for walk-to points.");
                pLine = NULL;
            }
        }
        else
        {
            pLine = GetLine(pLine + nLength, pEnd, nLength);
        }
    }
    else
    {
        EXOWARNING(FALSE, "PWK parser did not find expected tag \"WalkToPoints\".");
        pLine = NULL;
    }
    return pLine;
}
