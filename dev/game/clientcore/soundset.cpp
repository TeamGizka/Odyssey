#include "exobase.h"
#include "exoresman.h"
#include "exotlktable.h"
#include "clientexoappinternal.h"
#include "twodimarray.h"
#include "soundset.h"
// PC 0x00678820  Xbox 0x00092990
BOOL CSoundSet::GetStrres(unsigned short nSound, STR_RES& strRes)
{
    unsigned long nStrRef;

    SSFFileHeader* pHeader = (SSFFileHeader*)m_pRes->GetData();
    if (nSound <= 0)
    {
        return FALSE;
    }
    if (nSound >= 29)
    {
        return FALSE;
    }
    nStrRef = *(unsigned long*)((char*)pHeader + pHeader->m_nStrRefTableOffset +
                                4 * nSound - 4);
    if (nStrRef != 0xFFFFFFFF)
    {
        g_pTlkTable->Fetch(nStrRef, strRes, CTlkTable::GENDER_MALE);
        return TRUE;
    }
    return FALSE;
}
// PC 0x00678880  Xbox 0x000929F0
CSoundSetList::~CSoundSetList()
{
    if (m_pResRefs != NULL)
    {
        delete[] m_pResRefs;
        m_pResRefs = NULL;
    }
    if (m_pGenders != NULL)
    {
        delete[] m_pGenders;
        m_pGenders = NULL;
    }
    if (m_pStrRefs != NULL)
    {
        delete[] m_pStrRefs;
        m_pStrRefs = NULL;
    }
}
// PC 0x006788D0  Xbox 0x00092A40
CResRef CSoundSetList::GetSoundSet(unsigned short nSoundSet)
{
    if (nSoundSet >= m_nCount)
    {
        CResRef cResRef;
        return cResRef;
    }

    return m_pResRefs[nSoundSet];
}

// Dead code: not in the PC executable
unsigned char CSoundSetList::GetGender(unsigned short nSoundSet)
{
    if (nSoundSet >= m_nCount)
    {
        return 0;
    }
    return m_pGenders[nSoundSet];
}

// Dead code: not in the PC executable
CExoString CSoundSetList::GetName(unsigned short nSoundSet)
{
    if (nSoundSet >= m_nCount)
    {
        CExoString sName;
        return sName;
    }

    STR_RES strRes;
    g_pTlkTable->Fetch(m_pStrRefs[nSoundSet], strRes, CTlkTable::GENDER_MALE);
    return strRes.m_sString;
}

// PC 0x00678B20  Xbox 0x00092CB0
CSoundSet::CSoundSet(const CResRef& cResRef)
{
    SetResRef(cResRef, FALSE);
}
// PC 0x00678BA0  Xbox 0x00092D30
CSoundSet::~CSoundSet()
{
    if (m_pRes != NULL && m_pRes->GetDemands() != 0)
    {
        m_pRes->Release();
    }
}
// PC 0x00678C10  Xbox 0x00092DA0
CSoundSetList::CSoundSetList()
{
    int nCount;

    m_pResRefs = NULL;
    m_pGenders = NULL;
    m_pStrRefs = NULL;
    m_nCount = 0;

    C2DA* pSoundSet = new C2DA("SoundSet", FALSE);
    if (pSoundSet != NULL && pSoundSet->Load2DArray())
    {
        C2DA* pSoundSetType = new C2DA("SoundSetType", FALSE);
        if (pSoundSetType == NULL)
        {
            delete pSoundSet;
        }
        else if (!pSoundSetType->Load2DArray())
        {
            delete pSoundSet;
        }
        else
        {
            nCount = pSoundSet->m_nNumRows;
            m_nCount = nCount;
            m_pResRefs = new CResRef[m_nCount];
            m_pGenders = new unsigned char[m_nCount];
            m_pStrRefs = new unsigned long[m_nCount];

            for (unsigned short i = 0; i < m_nCount; i++)
            {
                CExoString sResRef;
                int nValue;

                pSoundSet->GetCExoStringEntry(i, "RESREF", &sResRef);
                m_pResRefs[i] = sResRef;

                pSoundSet->GetINTEntry(i, "STRREF", &nValue);
                m_pStrRefs[i] = nValue;

                pSoundSet->GetINTEntry(i, "GENDER", &nValue);
                m_pGenders[i] = (unsigned char)nValue;
            }

            delete pSoundSet;
            delete pSoundSetType;
        }
    }
}
