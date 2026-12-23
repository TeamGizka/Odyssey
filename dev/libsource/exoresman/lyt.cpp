#include "exoresman.h"

#include <string.h>
#include <stdio.h>

#include "math3d.h"
// PC 0x005ED200 GOG 0x005ED1E0 Xbox 0x0015C390
int CLYT::GetRoomCount()
{
    return m_nRoomCount;
}
// PC 0x00622290 GOG 0x00622260 Xbox 0x0015B800
int CLYT::GetTrackCount()
{
    return m_nTrackCount;
}
// PC 0x007846A0 GOG 0x00784450 Xbox 0x0015B870
int CLYT::GetObstacleCount()
{
    return m_nObstacleCount;
}

// Dead code: not in the PC executable
int CLYT::GetDoorHookCount()
{
    return m_nDoorHookCount;
}

// Dead code: not in the PC executable
void CLYT::GetDoorHookRoomName(int nDoorHook, CExoString& sRoomName)
{
    sRoomName = m_pDoorHookRoomNames[nDoorHook];
}

// Dead code: not in the PC executable
void CLYT::GetDoorHookName(int nDoorHook, CExoString& sName)
{
    sName = m_pDoorHookNames[nDoorHook];
}

// Dead code: not in the PC executable
int CLYT::GetDoorHookUniqueType(int nDoorHook)
{
    return m_pDoorHookIds[nDoorHook];
}

// Dead code: not in the PC executable
Vector CLYT::GetDoorHookPosition(int nDoorHook)
{
    return m_pDoorHookPositions[nDoorHook];
}

// Dead code: not in the PC executable
Quaternion CLYT::GetDoorHookOrientation(int nDoorHook)
{
    return m_pDoorHookOrientations[nDoorHook];
}
// PC 0x0077FA00 GOG 0x00628FE0 Xbox 0x0015C370
int CLYT::UnloadLayout()
{
    int nResult = m_bLayoutLoaded;
    if (nResult != 0)
    {
        nResult = m_pRes->Release();
        m_bLayoutLoaded = FALSE;
    }
    return nResult;
}
// PC 0x00629130 GOG 0x00629000 Xbox 0x0015B740
CResRef CLYT::GetRoomName(int nRoom)
{
    return m_pRoomNames[nRoom];
}
// PC 0x00629160 GOG 0x00629030 Xbox 0x0015B770
Vector CLYT::GetRoomPosition(int nRoom)
{
    return m_pRoomPositions[nRoom];
}
// PC 0x00629190 GOG 0x00629060 Xbox 0x0015B7A0
CResRef CLYT::GetTrackName(int nTrack)
{
    return m_pTrackNames[nTrack];
}
// PC 0x006291C0 GOG 0x00629090 Xbox 0x0015B7D0
Vector CLYT::GetTrackPosition(int nTrack)
{
    return m_pTrackPositions[nTrack];
}
// PC 0x006291F0 GOG 0x006290C0 Xbox 0x0015B810
CResRef CLYT::GetObstacleName(int nObstacle)
{
    return m_pObstacleNames[nObstacle];
}
// PC 0x00629220 GOG 0x006290F0 Xbox 0x0015B840
Vector CLYT::GetObstaclePosition(int nObstacle)
{
    return m_pObstaclePositions[nObstacle];
}
// PC 0x00629430 GOG 0x00629300 Xbox 0x0015BA20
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
}
// PC 0x006294A0 GOG 0x00629370 Xbox 0x0015C1F0
CLYT::~CLYT()
{
    UnloadLayout();
    delete[] m_pRoomNames;
    m_pRoomNames = 0;
    delete[] m_pRoomPositions;
    m_pRoomPositions = 0;
    delete[] m_pTrackNames;
    m_pTrackNames = 0;
    delete[] m_pTrackPositions;
    m_pTrackPositions = 0;
    delete[] m_pObstacleNames;
    m_pObstacleNames = 0;
    delete[] m_pObstaclePositions;
    m_pObstaclePositions = 0;
    delete[] m_pDoorHookRoomNames;
    m_pDoorHookRoomNames = 0;
    delete[] m_pDoorHookNames;
    m_pDoorHookNames = 0;
    delete[] m_pDoorHookPositions;
    m_pDoorHookPositions = 0;
    delete[] m_pDoorHookOrientations;
    m_pDoorHookOrientations = 0;
    delete[] m_pDoorHookIds;
    m_pDoorHookIds = 0;
}
// PC 0x00629E00 GOG 0x00629CD0 Xbox 0x0015C310
BOOL CLYT::LoadLayout(const CResRef& cResRef)
{
    CExoString sLayout;
    cResRef.CopyToString(sLayout);
    return LoadLayout(sLayout);
}
// PC 0x006295C0 GOG 0x00629490 Xbox 0x0015BA90
BOOL CLYT::LoadLayout(const CExoString& sLayout)
{
    char* pBuffer;
    char* pLine;
    char szRoomName[20];
    int i;
    {
        CResRef cResRef(sLayout);
        SetResRef(cResRef, FALSE);
    }

    if (m_pRes->Demand() == 0)
    {
        return FALSE;
    }

    unsigned char* pData = m_pRes->GetLYTDataPtr();
    unsigned int nSize = m_pRes->GetLYTSize();
    pBuffer = new char[nSize + 4];
    pLine = new char[nSize + 4];
    memset(pBuffer, 0, nSize + 4);
    memcpy(pBuffer, pData, nSize);

    char* pCurrent = pBuffer;
    BOOL bFoundLayout = FALSE;
    sscanf(pBuffer, "%[^\r\n]", pLine);
    do
    {
        if (strcmp("beginlayout", pLine) == 0)
        {
            bFoundLayout = TRUE;
        }
        pCurrent += strlen(pLine) + 2;
        sscanf(pCurrent, "%[^\r\n]", pLine);
    } while (!bFoundLayout);

    sscanf(pLine, "%*s%d", &m_nRoomCount);
    pCurrent += strlen(pLine) + 2;
    if (m_nRoomCount > 0)
    {
        m_pRoomNames = new CResRef[m_nRoomCount];
        m_pRoomPositions = new Vector[m_nRoomCount];
        for (i = 0; i < m_nRoomCount; i++)
        {
            sscanf(pCurrent, "%[^\r\n]", pLine);
            sscanf(pLine, "%s%f%f%f", szRoomName, &m_pRoomPositions[i].m_fX,
                   &m_pRoomPositions[i].m_fY, &m_pRoomPositions[i].m_fZ);
            m_pRoomNames[i] = szRoomName;
            pCurrent += strlen(pLine) + 2;
        }
    }

    sscanf(pCurrent, "%[^\r\n]", pLine);
    if (strcmp(pLine, "donelayout") == 0)
    {
        m_bLayoutLoaded = TRUE;
        delete[] pLine;
        delete[] pBuffer;
        return m_bLayoutLoaded;
    }
    sscanf(pLine, "%*s%d", &m_nTrackCount);
    pCurrent += strlen(pLine) + 2;
    if (m_nTrackCount > 0)
    {
        m_pTrackNames = new CResRef[m_nTrackCount];
        m_pTrackPositions = new Vector[m_nTrackCount];
        for (i = 0; i < m_nTrackCount; i++)
        {
            sscanf(pCurrent, "%[^\r\n]", pLine);
            sscanf(pLine, "%s%f%f%f", szRoomName,
                   &m_pTrackPositions[i].m_fX, &m_pTrackPositions[i].m_fY,
                   &m_pTrackPositions[i].m_fZ);
            m_pTrackNames[i] = szRoomName;
            pCurrent += strlen(pLine) + 2;
        }
    }

    sscanf(pCurrent, "%[^\r\n]", pLine);
    if (strcmp(pLine, "donelayout") == 0)
    {
        m_bLayoutLoaded = TRUE;
        delete[] pLine;
        delete[] pBuffer;
        return m_bLayoutLoaded;
    }
    sscanf(pLine, "%*s%d", &m_nObstacleCount);
    pCurrent += strlen(pLine) + 2;
    if (m_nObstacleCount > 0)
    {
        m_pObstacleNames = new CResRef[m_nObstacleCount];
        m_pObstaclePositions = new Vector[m_nObstacleCount];
        for (i = 0; i < m_nObstacleCount; i++)
        {
            sscanf(pCurrent, "%[^\r\n]", pLine);
            sscanf(pLine, "%s%f%f%f", szRoomName,
                   &m_pObstaclePositions[i].m_fX,
                   &m_pObstaclePositions[i].m_fY,
                   &m_pObstaclePositions[i].m_fZ);
            m_pObstacleNames[i] = szRoomName;
            pCurrent += strlen(pLine) + 2;
        }
    }

    sscanf(pCurrent, "%[^\r\n]", pLine);
    if (strcmp(pLine, "donelayout") == 0)
    {
        m_bLayoutLoaded = TRUE;
        delete[] pLine;
        delete[] pBuffer;
        return m_bLayoutLoaded;
    }
    sscanf(pLine, "%*s%d", &m_nDoorHookCount);
    pCurrent += strlen(pLine) + 2;
    if (m_nDoorHookCount > 0)
    {
        char szDoorHookRoomName[20];
        char szDoorHookName[20];
        m_pDoorHookRoomNames = new CExoString[m_nDoorHookCount];
        m_pDoorHookNames = new CExoString[m_nDoorHookCount];
        m_pDoorHookPositions = new Vector[m_nDoorHookCount];
        m_pDoorHookOrientations = new Quaternion[m_nDoorHookCount];
        m_pDoorHookIds = new int[m_nDoorHookCount];
        for (i = 0; i < m_nDoorHookCount; i++)
        {
            sscanf(pCurrent, "%[^\r\n]", pLine);
            sscanf(pLine, "%s%s%d%f%f%f%f%f%f%f", szDoorHookRoomName,
                   szDoorHookName, &m_pDoorHookIds[i],
                   &m_pDoorHookPositions[i].m_fX,
                   &m_pDoorHookPositions[i].m_fY,
                   &m_pDoorHookPositions[i].m_fZ,
                   &m_pDoorHookOrientations[i].m_fW,
                   &m_pDoorHookOrientations[i].m_fX,
                   &m_pDoorHookOrientations[i].m_fY,
                   &m_pDoorHookOrientations[i].m_fZ);
            m_pDoorHookRoomNames[i] = szDoorHookRoomName;
            m_pDoorHookNames[i] = szDoorHookName;
            pCurrent += strlen(pLine) + 2;
        }
    }
    m_bLayoutLoaded = TRUE;
    delete[] pLine;
    delete[] pBuffer;
    return m_bLayoutLoaded;
}
