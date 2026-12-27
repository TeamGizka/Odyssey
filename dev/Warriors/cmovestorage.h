#ifndef _CMOVESTORAGE_H_
#define _CMOVESTORAGE_H_

///////////////////////////////////////////////////////////////////////////////
//  CMoveStorage
//
//  A move kept until it is carried out (48 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMoveStorage
{
public:
    CMoveStorage();
    int CalculateDescCombo();

    int m_nReserved0;                       // +0, not named yet
    int m_nReserved4;                       // +4, not named yet
    int m_nReserved8;                       // +8, not named yet, 200 to begin with
    int m_nReserved12;                      // +12, not named yet
    int m_nReserved16;                      // +16, not named yet
    int m_nReserved20;                      // +20, not named yet
    int m_nReserved24;                      // +24, not named yet
    int m_nReserved28;                      // +28, not named yet
    int m_nReserved32;                      // +32, not named yet
    int m_nReserved36;                      // +36, not named yet
    int m_nReserved40;                      // +40, not named yet
    int m_nReserved44;                      // +44, not named yet
};

#endif
