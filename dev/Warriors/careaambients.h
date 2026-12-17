#ifndef _CAREAAMBIENTS_H_
#define _CAREAAMBIENTS_H_

class CArea;

///////////////////////////////////////////////////////////////////////////////
//  CAreaAmbients
//
//  The ambient sound cues of the sound environments of an area: the
//  declaration the area needs.
///////////////////////////////////////////////////////////////////////////////

class CAreaAmbients
{
public:
    CAreaAmbients(CArea* pArea);
    ~CAreaAmbients();

    void StartAmbients(unsigned int nEnvironment);
};

#endif
