#ifndef _CAREAAMBIENTS_H_
#define _CAREAAMBIENTS_H_

class CArea;
class CSoundCue;
class CSoundCueBank;

///////////////////////////////////////////////////////////////////////////////
//  CAreaAmbients
//
//  The ambient sound cues of the sound environments of an area (28 bytes):
//  those of the area's own environment play from the start, those of a
//  room's environment while the listener is in the room.
///////////////////////////////////////////////////////////////////////////////

class CAreaAmbients
{
public:
    CAreaAmbients(CArea* pArea);
    ~CAreaAmbients();

    void StartAmbients(unsigned long nEnvironment);

    CArea* m_pArea;                         // +0
    CSoundCue* m_pAreaCues;                 // +4
    CSoundCue* m_pRoomCues;                 // +8
    unsigned int m_nRoomCues;               // +12, the most cues of a room's environment
    unsigned int m_nAreaCues;               // +16
    CSoundCueBank** m_ppRoomCueBanks;       // +20, the cue banks of the new environment's cues
    int* m_pbRoomCueKept;                   // +24, a cue of the new environment already playing
};

#endif
