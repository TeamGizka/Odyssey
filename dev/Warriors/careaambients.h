#ifndef _CAREAAMBIENTS_H_
#define _CAREAAMBIENTS_H_

class CArea;
class CSoundCue;
class CSoundCueBank;

//
//
//
//
//
//
//

class CAreaAmbients
{
public:
    CAreaAmbients(CArea* pArea);
    ~CAreaAmbients();

    void StartAmbients(unsigned long nEnvironment);

    CArea* m_pArea;                         // +0
    CSoundCue* m_pAreaCues;                 // +4
    CSoundCue* m_pRoomCues;                 // +8
    unsigned int m_nRoomCues;               // +12
    unsigned int m_nAreaCues;               // +16
    CSoundCueBank** m_ppRoomCueBanks;       // +20
    int* m_pbRoomCueKept;                   // +24
};

#endif
