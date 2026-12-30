#include "exotlktable.h"
#include "exoresman.h"
#include "exo2da.h"


#include <string.h>

const unsigned long CTlkFile::TLK_FILE_TYPE = 0x204B4C54;
const char* CTlkFile::TLK_FILE_VERSION = "V4.0";

//
//
//
const int CTlkTable::CUSTOMTOKEN_RESERVED_END = 9;
BOOL CTlkTable::STRREF_ON = FALSE;

//
#define TLK_STRREF_EVADE_KEY 95746
#define TLK_STRREF_EVADE_TAP 130677
#define TLK_STRREF_EVADE_HOLD 130678
#define TLK_STRREF_EVADE_OFF 130679

#define STRINGTOKENS_COLUMN_TOKEN 0
#define STRINGTOKENS_COLUMN_ACTIONCODE 1
#define STRINGTOKENS_COLUMN_DEFAULT 2
#define STRINGTOKENS_COLUMN_STRREF1 3
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00659C00
CTlkFile::CTlkFile(const CExoString& sFileName)
    : CExoFile(sFileName, RESTYPE_TLK, ACCESSMODE_READ)
{
    memset(&m_header, 0, sizeof(m_header));
    m_nFileSize = GetSize();
}

// PC 0x00659C80
void CTlkTable::SetEvade(int nEvade)
{
    m_nEvade = nEvade;
}

// PC 0x00403180
void CTlkTable::SetDevice(eInputDevice nDevice)
{
    m_nDevice = nDevice;
}

// Dead code: not in the PC executable
void CTlkTable::ResetCache()
{
    for (int nGender = 0; nGender < TLK_NUM_GENDERS; nGender++)
    {
        if (m_pCache[nGender] != NULL)
        {
            for (int i = 0; i < m_nCacheEntries[nGender]; i++)
            {
                if (m_pCache[nGender][i].nLength != 0 && m_pCache[nGender][i].pText != NULL)
                {
                    delete[] m_pCache[nGender][i].pText;
                }
            }
            delete[] m_pCache[nGender];
        }
        m_pCache[nGender] = NULL;
        m_nCacheEntries[nGender] = 0;
        m_nCacheSize[nGender] = 0;
    }
}

// PC 0x00659C90
BOOL CTlkFile::ReadHeader()
{
    SeekBeginning();
    if (Read(&m_header, 1, sizeof(m_header)) != sizeof(m_header))
    {
        EXOASSERT(FALSE);
        return FALSE;
    }
    if (m_header.fileType != TLK_FILE_TYPE)
    {
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        EXOASSERT(FALSE);
        return FALSE;
    }
    return TRUE;
}

// PC 0x00659D00
CTlkTable::CTlkTable(CIniParser& iniFile)
{
    m_currentGender = GENDER_MALE;
    m_pTlkFile[GENDER_MALE] = NULL;
    m_pTlkFile[GENDER_FEMALE] = NULL;
    m_pTokens = NULL;
    m_nTokens = 0;
    m_pTokensCustom = NULL;
    m_nTokensCustom = 0;
    for (int i = 0; i < TLK_NUM_GENDERS; i++)
    {
        m_pCache[i] = NULL;
        m_nCacheEntries[i] = 0;
        m_nCacheSize[i] = 0;
    }
    m_nLastStrRef = STRREF_INVALID;
    m_nLastSound = -1;
}

// Dead code: not in the PC executable
CTlkTable::~CTlkTable()
{
    for (int i = 0; i < TLK_NUM_GENDERS; i++)
    {
        for (unsigned short nEntry = 0; nEntry < m_nCacheEntries[i]; nEntry++)
        {
            delete[] m_pCache[i][nEntry].pText;
        }
        delete[] m_pCache[i];
        m_pCache[i] = NULL;
    }
    delete[] m_pTokensCustom;
    delete[] m_pTokens;

    if (m_pTlkFile[GENDER_FEMALE] != NULL && m_pTlkFile[GENDER_FEMALE] != m_pTlkFile[GENDER_MALE])
    {
        delete m_pTlkFile[GENDER_FEMALE];
    }
    if (m_pTlkFile[GENDER_MALE] != NULL)
    {
        delete m_pTlkFile[GENDER_MALE];
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0065A180
BOOL CTlkTable::FetchInternal(STRREF strId, STR_RES& strRes, BOOL bParse, BOOL bCache)
{
    CExoString sText;
    BOOL bFound = FALSE;
    CExoString sError;
    sError.Format("Invalid STRREF %d passed to Fetch", strId);
    if (strId == STRREF_INVALID || m_currentGender >= TLK_NUM_GENDERS)
    {
        strRes.m_sString = "";
        strRes.m_nSound = -1;
        EXOWARNING(m_currentGender < TLK_NUM_GENDERS, NULL);
        return TRUE;
    }

    CTlkFile* pTlkFile = m_pTlkFile[m_currentGender];

    if (pTlkFile == NULL)
    {
        strRes.m_sString = "";
        strRes.m_nSound = -1;
        EXOWARNING(FALSE, "No talk table loaded for that gender");
        return FALSE;
    }
    unsigned long nVersion = pTlkFile->GetVersionNum();
    if (nVersion != ((unsigned char)CTlkFile::TLK_FILE_VERSION[0] | ((unsigned char)CTlkFile::TLK_FILE_VERSION[1] << 8) | ((unsigned char)CTlkFile::TLK_FILE_VERSION[2] << 16) | ((unsigned char)CTlkFile::TLK_FILE_VERSION[3] << 24)))
    {
        strRes.m_sString = "";
        strRes.m_nSound = -1;
        EXOWARNING(FALSE, NULL);
        return FALSE;
    }

    if (pTlkFile->GetStrEntriesOffset() + strId * sizeof(STR_RES_HEADER) > pTlkFile->GetFileSize())
    {
        if (m_currentGender == GENDER_FEMALE)
        {
            return Fetch(strId, strRes, GENDER_MALE, bParse, bCache);
        }
        strRes.m_sString = "";
        strRes.m_nSound = -1;
        //
        //
        //
        //
        //
        //
        //
        EXOWARNING(FALSE, (CExoString("Invalid strref passed to talk table fetch: ") + CExoString(strId)).CStr());
        return FALSE;
    }
    if (!bFound)
    {
        if (bCache && m_pCache[m_currentGender] != NULL)
        {
            unsigned short nLow = 0;
            unsigned short nHigh = m_nCacheEntries[m_currentGender];
            while (nHigh > nLow)
            {
                unsigned short nMiddle = (nLow + nHigh) >> 1;
                if (m_pCache[m_currentGender][nMiddle].nStrRef > strId)
                {
                    nHigh = nMiddle;
                }
                else if (m_pCache[m_currentGender][nMiddle].nStrRef < strId)
                {
                    nLow = nMiddle + 1;
                }
                else
                {
                    sText = CExoString(m_pCache[m_currentGender][nMiddle].pText, m_pCache[m_currentGender][nMiddle].nLength);
                    if (bParse)
                    {
                        ParseStrInternal(sText);
                    }
                    if (STRREF_ON && !sText.IsEmpty())
                    {
                        CExoString sNumbered;
                        sNumbered.Format("%ld : %s", strId, sText.CStr());
                        sText = sNumbered;
                    }
                    strRes.m_sString = sText;
                    strRes.m_nSound = m_pCache[m_currentGender][nMiddle].nSound;
                    return TRUE;
                }
            }
        }
    }
    if (strId == m_nLastStrRef)
    {
        strRes.m_nSound = m_nLastSound;
        strRes.m_sString = m_sLastString;
        if (STRREF_ON && !strRes.m_sString.IsEmpty())
        {
            CExoString sNumbered;
            sNumbered.Format("%ld : %s", strId, strRes.m_sString.CStr());
            strRes.m_sString = sNumbered;
        }
        if (bParse)
        {
            ParseStrInternal(strRes.m_sString);
        }
        return TRUE;
    }

    if (!pTlkFile->Seek(pTlkFile->GetStrEntriesOffset() + (unsigned __int64)strId * sizeof(STR_RES_HEADER), FILE_BEGIN))
    {
        if (m_currentGender == GENDER_FEMALE)
        {
            return Fetch(strId, strRes, GENDER_MALE, bParse, bCache);
        }
        strRes.m_sString = "";
        strRes.m_nSound = -1;
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        EXOWARNING(FALSE, "Invalid strref passed to talk table fetch");
        return FALSE;
    }

    STR_RES_HEADER header;
    if (pTlkFile->Read(&header, 1, sizeof(STR_RES_HEADER)) != sizeof(STR_RES_HEADER))
    {
        if (m_currentGender == GENDER_FEMALE)
        {
            return Fetch(strId, strRes, GENDER_MALE, bParse, bCache);
        }
        strRes.m_sString = "";
        strRes.m_nSound = -1;
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        EXOWARNING(FALSE, "Invalid strref passed to talk table fetch");
        return FALSE;
    }

    strRes.m_nSound = header.nSound;
    if (header.strSize > 0)
    {
        if (header.offsetToStr > pTlkFile->GetFileSize())
        {
            strRes.m_sString = "";
            strRes.m_nSound = -1;
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            //
            EXOWARNING(FALSE, sError.CStr());
            return FALSE;
        }
        if (!pTlkFile->Seek(header.offsetToStr, FILE_BEGIN))
        {
            strRes.m_sString = "";
            strRes.m_nSound = -1;
            //
            EXOWARNING(FALSE, sError.CStr());
            return FALSE;
        }
        char* pBuffer = new char[header.strSize];
        unsigned int nRead = pTlkFile->Read(pBuffer, 1, header.strSize);
        sText = CExoString(pBuffer, header.strSize);
        delete[] pBuffer;
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        EXOWARNING(nRead == header.strSize, sError.CStr());
    }

    if (strId == TLK_STRREF_EVADE_KEY)
    {
        STRREF nEvadeStrRef;
        if (m_nEvade == 0)
        {
            nEvadeStrRef = TLK_STRREF_EVADE_OFF;
        }
        else if (m_nEvade == 1)
        {
            nEvadeStrRef = TLK_STRREF_EVADE_TAP;
        }
        else
        {
            nEvadeStrRef = TLK_STRREF_EVADE_HOLD;
        }
        STR_RES strEvade;
        g_pExoBase->GetTlkTable()->Fetch(nEvadeStrRef, strEvade, GENDER_MALE, FALSE);
        sText = strEvade.m_sString.CStr();
    }

    if (bCache && m_pCache[m_currentGender] != NULL)
    {
        unsigned short nLow = 0;
        unsigned short nHigh = m_nCacheEntries[m_currentGender];
        while (nHigh > nLow)
        {
            unsigned short nMiddle = (nLow + nHigh) >> 1;
            if (m_pCache[m_currentGender][nMiddle].nStrRef > strId)
            {
                nHigh = nMiddle;
            }
            else if (m_pCache[m_currentGender][nMiddle].nStrRef < strId)
            {
                nLow = nMiddle + 1;
            }
            else
            {
                return TRUE;
            }
        }

        m_nCacheEntries[m_currentGender]++;
        STR_RES_CACHE* pCache;
        if (m_nCacheSize[m_currentGender] < m_nCacheEntries[m_currentGender])
        {
            m_nCacheSize[m_currentGender] += TLK_CACHE_GROW_SIZE;
            pCache = new STR_RES_CACHE[m_nCacheSize[m_currentGender]];
            memcpy(pCache, m_pCache[m_currentGender], nLow * sizeof(STR_RES_CACHE));
            memcpy(&pCache[nLow + 1], &m_pCache[m_currentGender][nLow],
                   (m_nCacheEntries[m_currentGender] - nLow - 1) * sizeof(STR_RES_CACHE));
        }
        else
        {
            memmove(&m_pCache[m_currentGender][nLow + 1], &m_pCache[m_currentGender][nLow],
                    (m_nCacheEntries[m_currentGender] - nLow - 1) * sizeof(STR_RES_CACHE));
            pCache = m_pCache[m_currentGender];
        }
        pCache[nLow].nStrRef = strId;
        pCache[nLow].nLength = sText.GetLength();
        pCache[nLow].nSound = header.nSound;
        if (pCache[nLow].nLength > 0)
        {
            pCache[nLow].pText = new char[pCache[nLow].nLength];
            memcpy(pCache[nLow].pText, sText.CStr(), pCache[nLow].nLength);
        }
        else
        {
            pCache[nLow].pText = NULL;
        }
        if (pCache != m_pCache[m_currentGender])
        {
            delete[] m_pCache[m_currentGender];
            m_pCache[m_currentGender] = pCache;
        }
    }
    else
    {
        m_nLastStrRef = strId;
        m_nLastSound = strRes.m_nSound;
        m_sLastString = sText;
    }

    if (bParse && !sText.IsEmpty())
    {
        ParseStrInternal(sText);
    }
    if (STRREF_ON && !sText.IsEmpty())
    {
        CExoString sNumbered;
        sNumbered.Format("%ld : %s", strId, sText.CStr());
        sText = sNumbered;
    }
    strRes.m_sString = sText;
    return TRUE;
}

// PC 0x0065B310
CExoString CTlkTable::GetSimpleString(STRREF strId, BOOL bCache, unsigned char nGender)
{
    STR_RES strRes;
    Fetch(strId, strRes, nGender, FALSE, bCache);
    return strRes.m_sString;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0065AC30
BOOL CTlkTable::OpenFile(const CExoString& sFileName)
{
    if (m_pTlkFile[GENDER_FEMALE] == m_pTlkFile[GENDER_MALE])
    {
        m_pTlkFile[GENDER_FEMALE] = NULL;
    }
    if (m_pTlkFile[GENDER_FEMALE] != NULL)
    {
        delete m_pTlkFile[GENDER_FEMALE];
    }
    if (m_pTlkFile[GENDER_MALE] != NULL)
    {
        delete m_pTlkFile[GENDER_MALE];
    }

    m_pTlkFile[GENDER_MALE] = new CTlkFile(sFileName);
    if (!m_pTlkFile[GENDER_MALE]->FileOpened())
    {
        return FALSE;
    }
    if (!m_pTlkFile[GENDER_MALE]->ReadHeader())
    {
        delete m_pTlkFile[GENDER_MALE];
        m_pTlkFile[GENDER_MALE] = NULL;
        return FALSE;
    }

    m_pTlkFile[GENDER_FEMALE] = new CTlkFile(sFileName + "F");
    if (!m_pTlkFile[GENDER_FEMALE]->FileOpened())
    {
        delete m_pTlkFile[GENDER_FEMALE];
        m_pTlkFile[GENDER_FEMALE] = m_pTlkFile[GENDER_MALE];
    }
    else if (!m_pTlkFile[GENDER_FEMALE]->ReadHeader())
    {
        delete m_pTlkFile[GENDER_MALE];
        m_pTlkFile[GENDER_MALE] = NULL;
        delete m_pTlkFile[GENDER_FEMALE];
        m_pTlkFile[GENDER_FEMALE] = NULL;
        return FALSE;
    }

    if (m_pTokens != NULL)
    {
        delete[] m_pTokens;
    }

    int nValue;
    CTlkTableToken token;
    C2DA c2DA("StringTokens", FALSE);

    if (!c2DA.Load2DArray())
    {
        EXOASSERTMSG(FALSE, "CExoApp::Initialize: Can't load StringTokens 2DA file");
    }
    m_nTokens = c2DA.m_nNumRows;
    m_pTokens = new CTlkTableToken[m_nTokens];
    for (unsigned long nRow = 0; nRow < m_nTokens; nRow++)
    {
        c2DA.GetCExoStringEntry(nRow, STRINGTOKENS_COLUMN_TOKEN, &m_pTokens[nRow].m_sToken);
        c2DA.GetINTEntry(nRow, STRINGTOKENS_COLUMN_ACTIONCODE, &nValue);
        m_pTokens[nRow].m_nActionCode = nValue;
        c2DA.GetINTEntry(nRow, STRINGTOKENS_COLUMN_DEFAULT, &nValue);
        m_pTokens[nRow].m_nStrRefDefault = nValue;
        for (unsigned long nCol = 0; nCol < 4; nCol++)
        {
            c2DA.GetINTEntry(nRow, nCol + STRINGTOKENS_COLUMN_STRREF1, &nValue);
            m_pTokens[nRow].m_nStrRef[nCol] = nValue;
        }
        m_pTokens[nRow].m_nHash = CExoHash::Hash(m_pTokens[nRow].m_sToken.CStr(), m_pTokens[nRow].m_sToken.GetLength());
        unsigned long nSortIdx = nRow;
        while (nSortIdx > 0)
        {
            if (m_pTokens[nSortIdx].m_nHash >= m_pTokens[nSortIdx - 1].m_nHash)
            {
                //
                EXOASSERTMSG(m_pTokens[nSortIdx].m_nHash > m_pTokens[nSortIdx - 1].m_nHash, "Token hash value matches another token hash value, lookup will not work");
                break;
            }
            token = m_pTokens[nSortIdx - 1];
            m_pTokens[nSortIdx - 1] = m_pTokens[nSortIdx];
            m_pTokens[nSortIdx] = token;
            nSortIdx--;
        }
    }

    return TRUE;
}

// PC 0x0065B170
void CTlkTable::SetCustomToken(int nCustomTokenNumber, const CExoString& sValue)
{
    if (nCustomTokenNumber < 0)
    {
        return;
    }

    unsigned long nLow = 0;
    unsigned long nHigh = m_nTokensCustom;
    while (nHigh > nLow)
    {
        unsigned long nMiddle = (nLow + nHigh) / 2;
        if (m_pTokensCustom[nMiddle].m_nNumber > nCustomTokenNumber)
        {
            nHigh = nMiddle;
        }
        else if (m_pTokensCustom[nMiddle].m_nNumber < nCustomTokenNumber)
        {
            nLow = nMiddle + 1;
        }
        else
        {
            m_pTokensCustom[nMiddle].m_sValue = sValue;
            return;
        }
    }

    CTlkTableTokenCustom* pTokens = new CTlkTableTokenCustom[m_nTokensCustom + 1];
    unsigned long i;
    for (i = 0; i < nLow; i++)
    {
        pTokens[i] = m_pTokensCustom[i];
    }
    pTokens[i].m_nNumber = nCustomTokenNumber;
    pTokens[i].m_sValue = sValue;
    for (; i < m_nTokensCustom; i++)
    {
        pTokens[i + 1] = m_pTokensCustom[i];
    }

    delete[] m_pTokensCustom;
    m_pTokensCustom = pTokens;
    m_nTokensCustom++;
}

//
void CTlkTable::ClearCustomTokens()
{
    delete[] m_pTokensCustom;
    m_pTokensCustom = NULL;
    m_nTokensCustom = 0;
}

// PC 0x00659D80
void CTlkTable::ParseStrInternal(CExoString& sText)
{
    CExoString sParsed;
    CExoString sValue;
    m_bRemove = FALSE;
    int nStart = 0;
    const char* pText = sText.CStr();
    int nPos = 0;
    while (pText[nPos] != '\0')
    {
        if (pText[nPos] == '<')
        {
            if (pText[nPos + 1] == '<')
            {
                ++nPos;
                BOOL bRemove = m_bRemove;
                if (!bRemove)
                {
                    sParsed = sParsed + CExoString(pText + nStart, nPos - nStart);
                }
                nStart = nPos + 1;
            }
            else
            {
                BOOL bRemove = m_bRemove;
                if (!bRemove)
                {
                    sParsed = sParsed + CExoString(pText + nStart, nPos - nStart);
                }
                sValue = "<UNRECOGNIZED TOKEN>";
                int nTokenStart = nPos + 1;
                for (++nPos; ; ++nPos)
                {
                    if (pText[nPos] == '\0')
                    {
                        goto TokenDone;
                    }
                    if (pText[nPos] == '>')
                    {
                        break;
                    }
                }
                if (nTokenStart < nPos)
                {
                    unsigned int nLength = nPos - nTokenStart;
                    if (nLength >= sizeof(TLK_CUSTOMTOKEN_PREFIX) &&
                        memcmp(&pText[nTokenStart], TLK_CUSTOMTOKEN_PREFIX, TLK_CUSTOMTOKEN_PREFIX_LEN) == 0)
                    {
                        unsigned long nToken = 0;
                        int nMultiplier = 1;
                        for (int nDigit = nPos - 1; nDigit >= nTokenStart + TLK_CUSTOMTOKEN_PREFIX_LEN; --nDigit)
                        {
                            if (pText[nDigit] < '0' || pText[nDigit] > '9')
                            {
                                goto TokenDone;
                            }
                            nToken += (pText[nDigit] - '0') * nMultiplier;
                            nMultiplier *= 10;
                        }
                        if (nToken == TLK_CUSTOMTOKEN_INVALID)
                        {
                            goto TokenDone;
                        }
                        unsigned int nLow = 0;
                        unsigned int nHigh = m_nTokensCustom;
                        while (nHigh > nLow)
                        {
                            unsigned int nMiddle = (nHigh + nLow) / 2;
                            if (m_pTokensCustom[nMiddle].m_nNumber > nToken)
                            {
                                nHigh = nMiddle;
                            }
                            else if (m_pTokensCustom[nMiddle].m_nNumber < nToken)
                            {
                                nLow = nMiddle + 1;
                            }
                            else
                            {
                                sValue = m_pTokensCustom[nMiddle].m_sValue;
                                break;
                            }
                        }
                    }
                    else
                    {
                        const char* pToken = &pText[nTokenStart];
                        unsigned int nHash = CExoHash::Hash(pToken, nLength);
                        unsigned int nLow = 0;
                        unsigned int nHigh = m_nTokens;
                        while (nHigh > nLow)
                        {
                            unsigned int nMiddle = (nHigh + nLow) / 2;
                            if (m_pTokens[nMiddle].m_nHash > nHash)
                            {
                                nHigh = nMiddle;
                            }
                            else if (m_pTokens[nMiddle].m_nHash < nHash)
                            {
                                nLow = nMiddle + 1;
                            }
                            else
                            {
                                if (m_pTokens[nMiddle].m_sToken.GetLength() == nLength &&
                                    strncmp(m_pTokens[nMiddle].m_sToken.CStr(), pToken, nLength) == 0)
                                {
                                    GetTokenValue(m_pTokens[nMiddle], sValue);
                                }
                                break;
                            }
                        }
                    }
                }
TokenDone:
                nStart = nPos + 1;
                sParsed = sParsed + sValue;
            }
        }
        nPos++;
    }
    if (nStart > 0)
    {
        if (nStart < nPos && !m_bRemove)
        {
            pText += nStart;
            sParsed = sParsed + CExoString(pText);
        }
        sText = sParsed;
    }
}
