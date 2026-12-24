#include "exobase.h"
#include "swsareamap.h"
// PC 0x00578BE0  Xbox 0x0020F280
CSWSAreaMap::CSWSAreaMap()
{
    m_pnExplored = NULL;
    m_fScaleX = 0.0f;
    m_fScaleY = 0.0f;
    m_fOffsetX = 0.0f;
    m_fOffsetY = 0.0f;
    m_nExploredSize = 0;
    m_nWidth = 0;
    m_nHeight = 0;
    for (int i = 0; i < 3; i++)
    {
        m_nPartyMapX[i] = -1;
        m_nPartyMapY[i] = -1;
        m_fPartyOrientation[i] = 0.0f;
    }
}
// PC 0x00578C30  Xbox 0x0020F2D0
CSWSAreaMap::~CSWSAreaMap()
{
    if (m_pnExplored != NULL)
    {
        delete[] m_pnExplored;
        m_pnExplored = NULL;
        m_nExploredSize = 0;
    }
}
// PC 0x00578C60  Xbox 0x0020F300
void CSWSAreaMap::Initialize(BOOL bEnabled, int nMapWidth, unsigned long nNorthAxis,
                             float fWorldX1, float fWorldY1, float fWorldX2,
                             float fWorldY2, int nMapX1, int nMapY1,
                             int nMapX2, int nMapY2, int nZoom)
{
    if (bEnabled)
    {
        if (nMapWidth > 88 || nMapWidth == 0)
        {
            nMapWidth = 88;
        }
        m_nWidth = nMapWidth;
        int nMapHeight = (int)(nMapWidth * 0.58181816f);
        m_nHeight = nMapHeight;
        if (nMapHeight < 1)
        {
            nMapHeight = 1;
        }
        m_nOrientation = nNorthAxis;
        m_nHeight = nMapHeight;
        m_fInverseZoom = 1.0f / nZoom;
        if (m_pnExplored == NULL)
        {
            m_nExploredSize = ((nMapWidth + 1) * (nMapHeight + 1)) / 32 + 1;
            m_pnExplored = new unsigned long[m_nExploredSize];
            memset(m_pnExplored, 0, m_nExploredSize * 4);
            if (m_nOrientation == ORIENTATION_COUNTERCLOCKWISE)
            {
                float fTemp = fWorldX1;
                fWorldX1 = fWorldY1;
                fWorldY1 = fTemp;
                fWorldX1 *= -1.0f;
                fTemp = fWorldX2;
                fWorldX2 = fWorldY2;
                fWorldY2 = fTemp;
                fWorldX2 *= -1.0f;
            }
            if (m_nOrientation == ORIENTATION_HALF_TURN)
            {
                fWorldX1 = fWorldX1 * -1.0f;
                fWorldY1 = fWorldY1 * -1.0f;
                fWorldX2 = fWorldX2 * -1.0f;
                fWorldY2 = fWorldY2 * -1.0f;
            }
            if (m_nOrientation == ORIENTATION_CLOCKWISE)
            {
                float fTemp = fWorldX1;
                fWorldX1 = fWorldY1;
                fWorldY1 = fTemp * -1.0f;
                fTemp = fWorldX2;
                fWorldX2 = fWorldY2;
                fWorldY2 = fTemp * -1.0f;
            }
            m_fScaleX = (fWorldX2 - fWorldX1) / (nMapX2 - nMapX1);
            m_fScaleY = (fWorldY2 - fWorldY1) / (nMapY2 - nMapY1);
            m_fOffsetX = fWorldX1 - nMapX1 * m_fScaleX;
            m_fOffsetY = fWorldY1 - nMapY1 * m_fScaleY;
        }
#ifdef _XBOX
        else
        {
            EXOXBOXASSERT(0);
        }
#endif
    }
}
// PC 0x00578E00  Xbox 0x0020F490
BOOL CSWSAreaMap::GetMapPixelFromWorldCoord(Vector vPosition, int& nMapX,
                                            int& nMapY)
{
    float fX = vPosition.m_fX;
    float fY = vPosition.m_fY;
    if (m_nOrientation == ORIENTATION_COUNTERCLOCKWISE)
    {
        fY = vPosition.m_fX;
        fX = vPosition.m_fY * -1.0f;
    }
    if (m_nOrientation == ORIENTATION_HALF_TURN)
    {
        fX = fX * -1.0f;
        fY = fY * -1.0f;
    }
    if (m_nOrientation == ORIENTATION_CLOCKWISE)
    {
        float fTemp = fX;
        fX = fY;
        fY = fTemp * -1.0f;
    }
    nMapX = (int)((fX - m_fOffsetX) / m_fScaleX + 0.5f);
    nMapY = (int)((fY - m_fOffsetY) / m_fScaleY + 0.5f);
    if (nMapX >= 0 && nMapX <= 440 && nMapY >= 0 && nMapY <= 256)
    {
        return TRUE;
    }
    nMapX = -1;
    nMapY = -1;
    return FALSE;
}
// PC 0x00578ED0  Xbox 0x0020F550
float CSWSAreaMap::GetMapRotateCCWFromWorldOrientation(Vector vOrientation)
{
    float fAngle = Yaw(vOrientation);
    switch (m_nOrientation)
    {
    case ORIENTATION_HALF_TURN:
        fAngle += 180.0f; break;
    case ORIENTATION_CLOCKWISE:
        fAngle += 90.0f; break;
    case ORIENTATION_COUNTERCLOCKWISE:
        fAngle += 270.0f; break;
    }
    return fAngle;
}
// PC 0x00578F10  Xbox 0x0020F5D0
BOOL CSWSAreaMap::GetGridPixelFromMapPixel(int nMapX, int nMapY, int& nGridX,
                                           int& nGridY)
{
    if (nMapX <= 440 && nMapX >= 0 && nMapY <= 256 && nMapY >= 0)
    {
        float fPixelsPerRow = 256.0f / m_nHeight;
        nGridX = (int)(nMapX / (440.0f / m_nWidth) + 0.5f);
        nGridY = (int)(nMapY / fPixelsPerRow + 0.5f);
        return TRUE;
    }
    nGridX = -1;
    nGridY = -1;
    return FALSE;
}
// PC 0x00578FA0  Xbox 0x0020F670
void CSWSAreaMap::SetEntireMapExplored()
{
    if (m_pnExplored != NULL)
    {
        memset(m_pnExplored, 0xFF, m_nExploredSize * 4);
    }
}
// PC 0x00578FC0  Xbox 0x0020F690
void CSWSAreaMap::LoadSavedAreaMapData(unsigned long* pData,
                                       unsigned long nSize, int nWidth,
                                       int nHeight)
{
    if (m_nExploredSize > 0 && nWidth == m_nWidth && nHeight == m_nHeight &&
        nSize == m_nExploredSize)
    {
        memcpy(m_pnExplored, pData, nSize * 4);
    }
}
// PC 0x00579000  Xbox 0x0020F6D0
void CSWSAreaMap::SetMapPointExplored(int nMapX, int nMapY)
{
    if (nMapX <= 440 && nMapX >= 0 && nMapY <= 256 && nMapY >= 0)
    {
        int nGridX = 0;
        int nGridY = 0;
        if (GetGridPixelFromMapPixel(nMapX, nMapY, nGridX, nGridY))
        {
            int nIndex = nGridX + nGridY * (m_nWidth + 1);
            if (nIndex / 32 <= (int)m_nExploredSize)
            {
                m_pnExplored[nIndex / 32] |= 1 << (nIndex % 32);
            }
        }
    }
}
// PC 0x00579090  Xbox 0x0020F760
unsigned long* CSWSAreaMap::GetMapData(unsigned long& nSize, int& nWidth,
                                       int& nHeight)
{
    if (m_nExploredSize <= 0)
    {
        return NULL;
    }
    nSize = m_nExploredSize;
    nWidth = m_nWidth;
    nHeight = m_nHeight;
    return m_pnExplored;
}
// PC 0x005790C0  Xbox 0x0020F790
void CSWSAreaMap::SetPartyMemberWorldLocation(int nMember, Vector vPosition)
{
    if (m_nExploredSize > 0 && nMember < 3)
    {
        int nMapX = 0;
        int nMapY = 0;
        if (GetMapPixelFromWorldCoord(vPosition, nMapX, nMapY))
        {
            m_nPartyMapX[nMember] = nMapX;
            m_nPartyMapY[nMember] = nMapY;
        }
    }
}
// PC 0x00579130  Xbox 0x0020F800
void CSWSAreaMap::SetPartyMemberWorldOrientation(int nMember,
                                                 Vector vOrientation)
{
    if (m_nExploredSize > 0 && nMember < 3)
    {
        m_fPartyOrientation[nMember] =
            GetMapRotateCCWFromWorldOrientation(vOrientation);
    }
}
// PC 0x005791B0  Xbox 0x0020F840
BOOL CSWSAreaMap::GetPartyMemberMapLocation(int nMember, int& nMapX, int& nMapY)
{
    if (m_nExploredSize <= 0)
    {
        return FALSE;
    }
    if (nMember >= 3)
    {
        return FALSE;
    }
    int nX = m_nPartyMapX[nMember];
    if (nX == -1)
    {
        return FALSE;
    }
    nMapX = nX;
    nMapY = m_nPartyMapY[nMember];
    return TRUE;
}
// PC 0x005791F0  Xbox 0x0020F880
float CSWSAreaMap::GetPartyMemberMapOrientation(int nMember)
{
    if (m_nExploredSize <= 0)
    {
        return 0.0f;
    }
    if (nMember >= 3)
    {
        return 0.0f;
    }
    return m_fPartyOrientation[nMember];
}
// PC 0x00579210  Xbox 0x0020F8A0
BOOL CSWSAreaMap::IsWorldPointExplored(Vector vPosition)
{
    unsigned long nSize = m_nExploredSize;
    if (!(nSize > 0))
    {
        return FALSE;
    }
    int nMapX;
    int nMapY;
    int nGridX;
    int nGridY = 0;
    if (!GetMapPixelFromWorldCoord(vPosition, nMapX, nMapY))
    {
        return FALSE;
    }
    if (!GetGridPixelFromMapPixel(nMapX, nMapY, nGridX, nGridY))
    {
        return FALSE;
    }
    int nIndex = nGridX + nGridY * (m_nWidth + 1);
    if (nIndex / 32 > (int)nSize)
    {
        return FALSE;
    }
    if (!(m_pnExplored[nIndex / 32] & (1 << (nIndex % 32))))
    {
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}
// PC 0x005792D0  Xbox 0x0020F960
void CSWSAreaMap::SetWorldPointExplored(Vector vPosition, int nRadius)
{
    if (m_nExploredSize > 0)
    {
        int nMapX = 0;
        int nMapY = 0;
        if (GetMapPixelFromWorldCoord(vPosition, nMapX, nMapY))
        {
            for (int i = -nRadius; i <= nRadius; i++)
            {
                int nSpan = nRadius - abs(i);
                for (int j = -nSpan; j <= nSpan; j++)
                {
                    int nX = nMapX + i * (440 / m_nWidth);
                    int nY = nMapY + j * (256 / m_nHeight);
                    if (nX < 0)
                    {
                        nX = 0;
                    }
                    if (nY < 0)
                    {
                        nY = 0;
                    }
                    if (nX > 440)
                    {
                        nX = 440;
                    }
                    if (nY > 256)
                    {
                        nY = 256;
                    }
                    SetMapPointExplored(nX, nY);
                }
            }
        }
    }
}
