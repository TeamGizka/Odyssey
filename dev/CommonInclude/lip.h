#ifndef _LIP_H_
#define _LIP_H_

#include "exobase.h"
#include "exoresman.h"

class CLIP : public CResHelper<CResLIP, RESTYPE_LIP>
{
public:
    CLIP();
    virtual ~CLIP();
    BOOL LoadLip(const CExoString& sLip);
    void UnloadLip();
    int GetNumVisemes();
    unsigned char* GetVisemeIndex(unsigned long nIndex);
    float GetAnimLength();
    float* GetTimeIndex(unsigned long nIndex);

    char* m_pLipData;
    BOOL m_bLipLoaded;
    int m_nNumVisemes;
    float m_AnimLength;
    unsigned char* m_pVisemes;
    float* m_pHeadMoves;
};

// The packed form of the same lip data.
class CBIP : public CResHelper<CResBIP, RESTYPE_BIP>
{
public:
    CBIP();
    virtual ~CBIP();
    BOOL LoadLip(CExoString sLip);
    void UnloadLip();
    int GetNumVisemes();
    unsigned char* GetVisemeIndex(unsigned long nIndex);
    float GetAnimLength();
    float* GetTimeIndex(unsigned long nIndex);

    char* m_pLipData;
    BOOL m_bLipLoaded;
    int m_nEntryCount;
    float m_AnimLength;
    unsigned char* m_pVisemes;
    float* m_pHeadMoves;
};

#endif
