#include "exoresman.h"

#include <string.h>
#include <stdio.h>

#include "../Math3D/math3d.h"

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

// PC 0x0065EA50
CLYT::CLYT()
{
    m_nRoomCount = 0;
    m_pRoomNames = NULL;
    m_pRoomPositions = NULL;
    m_nTrackCount = 0;
    m_pTrackNames = NULL;
    m_pTrackPositions = NULL;
    m_nObstacleCount = 0;
    m_pObstacleNames = NULL;
    m_pObstaclePositions = NULL;
    m_nDoorHookCount = 0;
    m_pDoorHookRoomNames = NULL;
    m_pDoorHookNames = NULL;
    m_pDoorHookPositions = NULL;
    m_pDoorHookOrientations = NULL;
    m_pDoorHookIds = NULL;
    m_nAPLCount = 0;
    m_pAPLModelNames = NULL;
    m_pAPLPositions = NULL;
    m_pAPLOrientations = NULL;
    m_bLayoutLoaded = FALSE;
}

// Dead code: not in the PC executable
int CLYT::GetTrackCount()
{
    return m_nTrackCount;
}

// PC 0x0065F300
CLYT::~CLYT()
{
    UnloadLayout();
    ClearParsedData();
}

// Dead code: not in the PC executable
int CLYT::GetObstacleCount()
{
    return m_nObstacleCount;
}

// PC 0x0065EAD0
void CLYT::ClearParsedData()
{
    delete[] m_pAPLModelNames;
    m_pAPLModelNames = NULL;
    delete[] m_pAPLPositions;
    m_pAPLPositions = NULL;
    delete[] m_pAPLOrientations;
    m_pAPLOrientations = NULL;
    m_nAPLCount = 0;

    delete[] m_pDoorHookRoomNames;
    m_pDoorHookRoomNames = NULL;
    delete[] m_pDoorHookNames;
    m_pDoorHookNames = NULL;
    delete[] m_pDoorHookPositions;
    m_pDoorHookPositions = NULL;
    delete[] m_pDoorHookOrientations;
    m_pDoorHookOrientations = NULL;
    delete[] m_pDoorHookIds;
    m_pDoorHookIds = NULL;
    m_nDoorHookCount = 0;

    delete[] m_pObstacleNames;
    m_pObstacleNames = NULL;
    delete[] m_pObstaclePositions;
    m_pObstaclePositions = NULL;
    m_nObstacleCount = 0;

    delete[] m_pTrackNames;
    m_pTrackNames = NULL;
    delete[] m_pTrackPositions;
    m_pTrackPositions = NULL;
    m_nTrackCount = 0;

    delete[] m_pRoomNames;
    m_pRoomNames = NULL;
    delete[] m_pRoomPositions;
    m_pRoomPositions = NULL;
    m_nRoomCount = 0;
}

// PC 0x0065E750
static BOOL LoadLayoutReadLine(char** ppText, char* szLine, int nMaxLength)
{
    char* pText = *ppText;
    int nLength;
    for (nLength = 0; nLength < nMaxLength - 1; nLength++)
    {
        if (pText[nLength] == 0 || pText[nLength] == '\r' || pText[nLength] == '\n')
        {
            break;
        }
        szLine[nLength] = pText[nLength];
    }
    szLine[nLength] = 0;

    if (nLength != 0)
    {
        pText += nLength;
        while (*pText == '\r' || *pText == '\n')
        {
            pText++;
        }
        *ppText = pText;
        return TRUE;
    }
    return FALSE;
}

#define LAYOUT_LINE_LENGTH              512

// Dead code: not in the PC executable
BOOL CLYT::LoadLayout(const CExoString& sLayout, char** ppData, int* pnSize)
{
    SetResRef(CResRef(sLayout), FALSE);
    if (!m_pRes->Demand())
    {
        return FALSE;
    }
    *ppData = (char*)m_pRes->GetLYTDataPtr();
    *pnSize = m_pRes->GetLYTSize();
    m_bLayoutLoaded = TRUE;
    return TRUE;
}

// PC 0x0065EBF0
BOOL CLYT::LoadLayout(const CExoString& sLayout)
{
    SetResRef(sLayout, FALSE);
    //
    //
    //
    if (m_pRes == NULL || !m_pRes->Demand())
    {
        return FALSE;
    }
    ClearParsedData();

    char* pText = (char*)m_pRes->GetLYTDataPtr();
    char szLine[LAYOUT_LINE_LENGTH];
    char szName[LAYOUT_LINE_LENGTH];
    int nRead;
    int nFields;
    int i;

    do
    {
        do
        {
            if (!LoadLayoutReadLine(&pText, szLine, LAYOUT_LINE_LENGTH))
            {
                goto Error;
            }
        } while (strcmp("beginlayout", szLine) != 0);

        nRead = 0;
        if (LoadLayoutReadLine(&pText, szLine, LAYOUT_LINE_LENGTH))
        {
            nRead = sscanf(szLine, " roomcount %d", &m_nRoomCount);
        }
        if (nRead != 1)
        {
            goto Error;
        }
        m_nRoomCount = max(m_nRoomCount, 0);
        if (m_nRoomCount > 0)
        {
            m_pRoomNames = new CResRef[m_nRoomCount];
            m_pRoomPositions = new Vector[m_nRoomCount];
            for (i = 0; i < m_nRoomCount; i++)
            {
                if (!LoadLayoutReadLine(&pText, szLine, LAYOUT_LINE_LENGTH))
                {
                    goto Error;
                }
                nFields = sscanf(szLine, "%s%f%f%f", szName, &m_pRoomPositions[i].m_fX, &m_pRoomPositions[i].m_fY, &m_pRoomPositions[i].m_fZ);
                if (nFields != 4)
                {
                    goto Error;
                }
                m_pRoomNames[i] = szName;
            }
        }

        nRead = 0;
        if (LoadLayoutReadLine(&pText, szLine, LAYOUT_LINE_LENGTH))
        {
            nRead = sscanf(szLine, " trackcount %d", &m_nTrackCount);
        }
        if (nRead != 1)
        {
            goto Error;
        }
        m_nTrackCount = max(m_nTrackCount, 0);
        if (m_nTrackCount > 0)
        {
            m_pTrackNames = new CResRef[m_nTrackCount];
            m_pTrackPositions = new Vector[m_nTrackCount];
            for (i = 0; i < m_nTrackCount; i++)
            {
                if (!LoadLayoutReadLine(&pText, szLine, LAYOUT_LINE_LENGTH))
                {
                    goto Error;
                }
                nFields = sscanf(szLine, "%s%f%f%f", szName, &m_pTrackPositions[i].m_fX, &m_pTrackPositions[i].m_fY, &m_pTrackPositions[i].m_fZ);
                if (nFields != 4)
                {
                    goto Error;
                }
                m_pTrackNames[i] = szName;
            }
        }

        nRead = 0;
        if (LoadLayoutReadLine(&pText, szLine, LAYOUT_LINE_LENGTH))
        {
            nRead = sscanf(szLine, " obstaclecount %d", &m_nObstacleCount);
        }
        if (nRead != 1)
        {
            goto Error;
        }
        m_nObstacleCount = max(m_nObstacleCount, 0);
        if (m_nObstacleCount > 0)
        {
            m_pObstacleNames = new CResRef[m_nObstacleCount];
            m_pObstaclePositions = new Vector[m_nObstacleCount];
            for (i = 0; i < m_nObstacleCount; i++)
            {
                if (!LoadLayoutReadLine(&pText, szLine, LAYOUT_LINE_LENGTH))
                {
                    goto Error;
                }
                nFields = sscanf(szLine, "%s%f%f%f", szName, &m_pObstaclePositions[i].m_fX, &m_pObstaclePositions[i].m_fY, &m_pObstaclePositions[i].m_fZ);
                if (nFields != 4)
                {
                    goto Error;
                }
                m_pObstacleNames[i] = szName;
            }
        }

        nRead = 0;
        if (LoadLayoutReadLine(&pText, szLine, LAYOUT_LINE_LENGTH))
        {
            nRead = sscanf(szLine, " artplaceablecount %d", &m_nAPLCount);
        }
        if (nRead != 1)
        {
            goto Error;
        }
        m_nAPLCount = max(m_nAPLCount, 0);
        if (m_nAPLCount > 0)
        {
            m_pAPLModelNames = new CExoString[m_nAPLCount];
            m_pAPLPositions = new Vector[m_nAPLCount];
            m_pAPLOrientations = new Quaternion[m_nAPLCount];
            for (i = 0; i < m_nAPLCount; i++)
            {
                if (!LoadLayoutReadLine(&pText, szLine, LAYOUT_LINE_LENGTH))
                {
                    goto Error;
                }
                nFields = sscanf(szLine, "%s%f%f%f", szName, &m_pAPLPositions[i].m_fX, &m_pAPLPositions[i].m_fY, &m_pAPLPositions[i].m_fZ);
                if (nFields != 4)
                {
                    goto Error;
                }
                m_pAPLModelNames[i] = szName;
            }
        }
    } while (0);
    m_bLayoutLoaded = TRUE;
    return TRUE;

Error:
    ClearParsedData();
    m_pRes->Release();
    {
        char szMessage[256];
        _snprintf(szMessage, sizeof(szMessage), "Error reading layout file %s.", sLayout.CStr());
        szMessage[sizeof(szMessage) - 1] = 0;
        EXOWARNING(FALSE, szMessage);
    }
    m_bLayoutLoaded = FALSE;
    return FALSE;
}

int CLYT::GetDoorHookCount()
{
    return m_nDoorHookCount;
}

void CLYT::GetDoorHookRoomName(int nDoorHook, CExoString& sRoomName)
{
    sRoomName = m_pDoorHookRoomNames[nDoorHook];
}

void CLYT::GetDoorHookName(int nDoorHook, CExoString& sName)
{
    sName = m_pDoorHookNames[nDoorHook];
}

int CLYT::GetDoorHookUniqueType(int nDoorHook)
{
    return m_pDoorHookIds[nDoorHook];
}

Vector CLYT::GetDoorHookPosition(int nDoorHook)
{
    return m_pDoorHookPositions[nDoorHook];
}

Quaternion CLYT::GetDoorHookOrientation(int nDoorHook)
{
    return m_pDoorHookOrientations[nDoorHook];
}

Vector CLYT::GetAPLPosition(int nAPL)
{
    return m_pAPLPositions[nAPL];
}

Quaternion CLYT::GetAPLOrientation(int nAPL)
{
    return m_pAPLOrientations[nAPL];
}

void CLYT::GetAPLModelName(int nAPL, CExoString& sModelName)
{
    sModelName = m_pAPLModelNames[nAPL];
}

// PC 0x0065E7C0
void CLYT::UnloadLayout()
{
    if (m_bLayoutLoaded)
    {
        m_pRes->Release();
        m_bLayoutLoaded = FALSE;
    }
}

// PC 0x0065E7E0
CResRef CLYT::GetRoomName(int nRoom)
{
    return m_pRoomNames[nRoom];
}

// PC 0x0065E810
Vector CLYT::GetRoomPosition(int nRoom)
{
    return m_pRoomPositions[nRoom];
}

CResRef CLYT::GetTrackName(int nTrack)
{
    return m_pTrackNames[nTrack];
}

// PC 0x0065F3C0
int CLYT::GetRoomCount()
{
    return m_nRoomCount;
}

Vector CLYT::GetTrackPosition(int nTrack)
{
    return m_pTrackPositions[nTrack];
}

CResRef CLYT::GetObstacleName(int nObstacle)
{
    return m_pObstacleNames[nObstacle];
}

Vector CLYT::GetObstaclePosition(int nObstacle)
{
    return m_pObstaclePositions[nObstacle];
}

BOOL CLYT::LoadLayout(const CResRef& cResRef)
{
    CExoString sLayout;
    cResRef.CopyToString(sLayout);
    return LoadLayout(sLayout);
}
