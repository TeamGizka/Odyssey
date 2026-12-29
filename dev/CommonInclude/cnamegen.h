#ifndef _CNAMEGEN_H_
#define _CNAMEGEN_H_

#include "exoresman.h"
#include "resltr.h"

// Name tables: <race><gender>.ltr; the animal and familiar tables have no gender.
#define NAMEGEN_RACE_CHINA     0
#define NAMEGEN_RACE_JAPAN     1
#define NAMEGEN_RACE_FAMILIAR  0xFFFE
#define NAMEGEN_RACE_ANIMAL    0xFFFF

#define NAMEGEN_GENDER_MALE    0
#define NAMEGEN_GENDER_FEMALE  1
#define NAMEGEN_GENDER_LAST    2

#define NAMEGEN_LETTER_APOSTROPHE 26
#define NAMEGEN_LETTER_HYPHEN     27

class CNameGen : public CResHelper<CResLTR, RESTYPE_LTR>
{
public:
    CNameGen();
    virtual ~CNameGen();

    void UnloadNameTable()
    {
        if (m_bNameTableLoaded)
        {
            m_bNameTableLoaded = FALSE;
            m_pRes->Release();
        }
    }
    BOOL LoadNameTable(CExoString sNameTable);
    CExoString GetRandomName();
    CExoString GetRandomName(unsigned short nRace, unsigned char nGender);

    BOOL m_bNameTableLoaded;
    unsigned short m_nRace;
    unsigned char m_nGender;
};

#endif
