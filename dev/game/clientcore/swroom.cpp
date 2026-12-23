#include "swroom.h"
#define SWROOM_DEBUG 0
// PC 0x0055B520 GOG 0x0055B650 Xbox 0x000BEBD0
CSWRoom::CSWRoom()
{
    m_nEnvAudio = 0;
    SetNoWalkMesh(FALSE);
    m_fEnvAudioVolume = 1.0f;
}
// PC 0x0055B560 GOG 0x0055B640
CSWRoom::~CSWRoom()
{
    if (SWROOM_DEBUG)
    {
        EXOLOG("CSWRoom::~CSWRoom() no walk mesh %d\n", GetNoWalkMesh());
    }
}
// PC 0x0055B570 GOG 0x0055B6B0 Xbox 0x000BEC40
void CSWRoom::SetRoomInfo(const CResRef& cResRef, const Vector& vPosition)
{
    SetNoWalkMesh(cResRef == "****");
    m_cResRef = cResRef;
    m_vPosition = vPosition;
}
// PC 0x0055B5C0 GOG 0x0055B700 Xbox 0x000BEC90
void CSWRoom::SetRoomEnvAudioProps(int nCount, CExoString* pasEnvAudio,
                                  int* panEnvAudio, float* pafEnvAudioVolume)
{
    int i = 0;
    if (GetNoWalkMesh() == 0)
    {
        CExoString sRoomName;
        m_cResRef.CopyToString(sRoomName);
        for (i = 0; i < nCount; i++)
        {
            if (sRoomName.CompareNoCase(pasEnvAudio[i].CStr()))
            {
                break;
            }
        }
        if (i == nCount)
        {
            return;
        }
        m_nEnvAudio = panEnvAudio[i];
        m_fEnvAudioVolume = pafEnvAudioVolume[i];
    }
}

inline void CSWRoom::SetNoWalkMesh(BOOL bNoWalkMesh)
{
    m_bNoWalkMesh = bNoWalkMesh;
}

inline BOOL CSWRoom::GetNoWalkMesh()
{
    return m_bNoWalkMesh;
}
