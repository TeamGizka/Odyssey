#include "exobase.h"
#include "exoresman.h"
#include "resgff.h"
#include <windows.h>
#include <ctype.h>
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>


char CResRef::RETURN_BUFFER[17];

FILE* g_fpNRL = NULL;

BOOL CExoResMan::m_sbSupressMissingResources = FALSE;
// Unread in the executable; the Android build has it at this place.
int g_nTotalContiguousMemory = 0;
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
char* RIMStartTracking(char* sFileName)
{
    g_fpNRL = fopen(sFileName, "w");
    if (g_fpNRL == NULL)
    {
        return "could not open file";
    }
    return "tracking begun";
}

// Dead code: not in the PC executable
char* RIMStopTracking(char* sArguments)
{
    if (g_fpNRL == NULL)
    {
        return "wasn't tracking";
    }
    fclose(g_fpNRL);
    return "tracking stopped";
}

// PC 0x00654D20
CResRef::CResRef()
{
    for (unsigned int i = 0; i < RESREF_LENGTH; ++i)
    {
        m_resRef[i] = 0;
    }
}

// PC 0x00656BE0
CResRef::CResRef(const CExoString& sString)
{
    *this = sString;
}

// PC 0x00656C00
CResRef::CResRef(char* pString)
{
    *this = pString;
}

// PC 0x00654D40
CResRef::CResRef(unsigned char* pResRef, unsigned char nLength)
{
    if (pResRef)
    {
        EXOWARNING(nLength <= RESREF_LENGTH, "String passed into CResRef is being truncated");
        unsigned char nRemaining = RESREF_LENGTH - (nLength < RESREF_LENGTH ? nLength : RESREF_LENGTH);
        memset(m_resRef + RESREF_LENGTH - nRemaining, 0, nRemaining);
        memcpy(m_resRef, pResRef, RESREF_LENGTH - nRemaining);
        for (unsigned int i = 0; i < RESREF_LENGTH; ++i)
        {
            if (!m_resRef[i])
            {
                memset(m_resRef + i + 1, 0, 15 - i);
                break;
            }
            if (m_resRef[i] > 'a' - 1 && m_resRef[i] < 'z' + 1)
            {
                m_resRef[i] -= 'a' - 'A';
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < RESREF_LENGTH; ++i)
        {
            m_resRef[i] = 0;
        }
    }
}

// PC 0x00654E20
void CResRef::CopyToString(CExoString& sString) const
{
    char szResRef[17];

    memcpy(szResRef, m_resRef, RESREF_LENGTH);
    szResRef[RESREF_LENGTH] = 0;
    sString = szResRef;
}

// Dead code: not in the PC executable
CResRef::CResRef(unsigned char* pResRef)
{
    *this = pResRef;
}

// PC 0x00654E70
void CResRef::CopyToString(char* pString) const
{
    memcpy(pString, m_resRef, RESREF_LENGTH);
    pString[RESREF_LENGTH] = 0;
}

// PC 0x0043F350
unsigned char* CResRef::GetResRef() const
{
    return (unsigned char*)m_resRef;
}

// PC 0x00654EA0
char* CResRef::GetResRefStr() const
{
    memcpy(RETURN_BUFFER, m_resRef, RESREF_LENGTH);
    RETURN_BUFFER[RESREF_LENGTH] = 0;
    return RETURN_BUFFER;
}

// PC 0x00657860
void CExoResMan::AddRimToBeRemoved(const CExoString& sFileName)
{
    m_aRimsToBeRemoved.AddUnique(sFileName);
}

// PC 0x00654ED0
BOOL CResRef::IsValid() const
{
    return m_resRef[0] != 0;
}

// PC 0x00654EE0
unsigned char CResRef::GetLength() const
{
    unsigned char nLength = 0;
    while (nLength < RESREF_LENGTH && m_resRef[nLength])
    {
        nLength++;
    }
    return nLength;
}

// PC 0x00656C20
int CResRef::operator!=(const CResRef& other) const
{
    return !(*this == other);
}

// Dead code: not in the PC executable
int CResRef::operator!=(const CExoString& sString) const
{
    const char* pString = sString.CStr();
    unsigned int nLength = sString.GetLength() + 1;

    if (nLength > RESREF_LENGTH)
    {
        nLength = RESREF_LENGTH;
    }

    return memcmp(pString, m_resRef, nLength) != 0;
}

// PC 0x00654F00
int CResRef::operator!=(char* pString) const
{
    for (unsigned int i = 0; i < RESREF_LENGTH; ++i)
    {
        int nChar = (pString[i] >= 'a' && pString[i] <= 'z') ? pString[i] - 32 : pString[i];
        int nOther = (m_resRef[i] >= 'a' && m_resRef[i] <= 'z') ? m_resRef[i] - 32 : m_resRef[i];

        if (nChar != nOther)
        {
            return 1;
        }

        if (!nChar)
        {
            break;
        }
    }

    return 0;
}

// PC 0x00654F60
int CResRef::operator==(const CResRef& other) const
{
    return memcmp(other.m_resRef, m_resRef, RESREF_LENGTH) == 0;
}

// PC 0x00654F80
int CResRef::operator==(const CExoString& sString) const
{
    const char* pString = sString.CStr();
    unsigned int nLength = sString.GetLength() + 1;

    if (nLength > RESREF_LENGTH)
    {
        nLength = RESREF_LENGTH;
    }

    return memcmp(pString, m_resRef, nLength) == 0;
}

// PC 0x00654FC0
int CResRef::operator==(char* pString) const
{
    for (unsigned int i = 0; i < RESREF_LENGTH; ++i)
    {
        int nChar = (pString[i] >= 'a' && pString[i] <= 'z') ? pString[i] - 32 : pString[i];
        int nOther = (m_resRef[i] >= 'a' && m_resRef[i] <= 'z') ? m_resRef[i] - 32 : m_resRef[i];

        if (nChar != nOther)
        {
            return 0;
        }

        if (!nChar)
        {
            break;
        }
    }

    return 1;
}

// Dead code: not in the PC executable
int CResRef::operator!()
{
    return m_resRef[0] == 0;
}

// PC 0x00655020
CResRef CResRef::operator=(const CResRef& other)
{
    memcpy(m_resRef, other.m_resRef, RESREF_LENGTH);
    return *this;
}

// PC 0x00655060
CResRef CResRef::operator=(unsigned char* pResRef)
{
    memcpy(m_resRef, pResRef, RESREF_LENGTH);
    for (unsigned int i = 0; i < RESREF_LENGTH; ++i)
    {
        if (!m_resRef[i])
        {
            memset(m_resRef + i + 1, 0, 15 - i);
            break;
        }
        if (m_resRef[i] > 'a' - 1 && m_resRef[i] < 'z' + 1)
        {
            m_resRef[i] -= 'a' - 'A';
        }
    }
    return *this;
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

// PC 0x006550E0
CResRef CResRef::operator=(const CExoString& sString)
{
    unsigned int nLength = sString.GetLength();
    for (unsigned int i = 0; i < RESREF_LENGTH; ++i)
    {
        m_resRef[i] = 0;
    }

    if (nLength > 0)
    {
        if (nLength > RESREF_LENGTH)
        {
            CExoString sMessage;
            sMessage.Format("String (%s) passed into CResRef is being truncated", sString.CStr());
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sMessage.CStr());
        }
        char* pString = sString.CStr();
        memcpy(m_resRef, pString, min(RESREF_LENGTH, nLength));
        for (unsigned int i = 0; i < min(RESREF_LENGTH, nLength); ++i)
        {
            if (m_resRef[i] > 'a' - 1 && m_resRef[i] < 'z' + 1)
                m_resRef[i] -= 'a' - 'A';
        }
    }
    return *this;
}

// PC 0x00655210
CResRef CResRef::operator=(char* pString)
{
    for (unsigned int i = 0; i < RESREF_LENGTH; ++i)
    {
        m_resRef[i] = 0;
    }
    if (pString != NULL)
    {
        for (unsigned int i = 0; pString[i] != '\0'; ++i)
        {
            if (i >= RESREF_LENGTH)
            {
                CExoString sMessage;
                sMessage.Format("String (%s) passed into CResRef is being truncated", pString);
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sMessage.CStr());
                break;
            }
            m_resRef[i] = pString[i];
            if (m_resRef[i] > 'a' - 1 && m_resRef[i] < 'z' + 1)
            {
                m_resRef[i] -= 'a' - 'A';
            }
        }
    }
    return *this;
}

// PC 0x00655310
CResRef CResRef::operator+=(const CExoString& sString)
{
    CExoString sTemp;
    {
        char szResRef[17];
        memcpy(szResRef, m_resRef, RESREF_LENGTH);
        szResRef[RESREF_LENGTH] = 0;
        sTemp = szResRef;
    }
    sTemp = sTemp + sString;
    sTemp = sTemp.UpperCase();

    for (unsigned int i = 0; i < RESREF_LENGTH; ++i)
    {
        m_resRef[i] = 0;
    }
    if (sTemp.GetLength() > 0)
    {
        EXOWARNING(sTemp.GetLength() <= sizeof(m_resRef), "String passed into CResRef is being truncated");
        memcpy(m_resRef, sTemp.CStr(),
               sTemp.GetLength() > sizeof(m_resRef) ? sizeof(m_resRef)
                                                    : sTemp.GetLength());
    }
    return *this;
}

// Dead code: not in the PC executable
void CResRef::GetResRef(unsigned char* pResRef) const
{
    memcpy(pResRef, m_resRef, RESREF_LENGTH);
}

// PC 0x006554A0
CRes::CRes()
{
    m_nDemands = 0;
    m_nResId = 0xFFFFFFFF;
    m_nRequestCount = 0;
    m_nSize = 0;
    m_pResource = NULL;
    m_pKeyEntry = NULL;
    m_nRefCount = 0;
    m_bAllocPrefix = FALSE;
    m_bAllocSuffix = FALSE;
    m_nFlags = 0;
}

// Dead code: not in the PC executable
CRes::CRes(unsigned long nResId)
{
    m_nDemands = 0;
    m_nResId = nResId;
    m_nRequestCount = 0;
    m_nSize = 0;
    m_pResource = NULL;
    m_pKeyEntry = NULL;
    m_nFlags = 0;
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

// PC 0x00657E60
CRes::~CRes()
{
    if (m_nDemands > 0)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("ExoResMan.cpp CRes::~CRes(): CRes destroyed while still in demand. RESID: %ld\n", m_nResId);
        g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString, CExoDebug::WARNING_LOG);
        g_pExoBase->GetExoDebug()->FlushLogFile(CExoDebug::WARNING_LOG);
    }
    Dump(TRUE);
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

// PC 0x00657890
void CRes::CancelRequest()
{
    if (g_pExoResMan == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
    }
    g_pExoResMan->CancelRequest(this);
}

//
//
//
//
//

// PC 0x006578D0
void* CRes::Demand()
{
    if (g_pExoResMan == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
    }
    return g_pExoResMan->Demand(this);
}

//
//
//
//

// PC 0x00657CD0
BOOL CRes::ReadRaw(int nSize, char* pBuffer)
{
    if (g_pExoResMan == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
    }
    return g_pExoResMan->ReadRaw(this, nSize, pBuffer);
}

//
//
//

// PC 0x00657D10
void CRes::Dump(BOOL bFlag)
{
    if (g_pExoResMan == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
    }
    g_pExoResMan->Dump(this, bFlag);
}

// PC 0x005268A0
void* CRes::GetData()
{
    return m_pResource;
}

// PC 0x006554D0
int CRes::GetDemands()
{
    return m_nDemands;
}

// Dead code: not in the PC executable
int CRes::GetRequests()
{
    return m_nRequestCount;
}

// Dead code: not in the PC executable
unsigned long CRes::GetID()
{
    return m_nResId;
}

// PC 0x006554E0
void CRes::GetResRef(CResRef& cResRef, unsigned short& nType)
{
    cResRef = m_pKeyEntry->m_resRef;
    nType = m_pKeyEntry->m_nType;
}

// PC 0x00660630
unsigned int CRes::GetSize()
{
    return m_nSize;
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

// PC 0x00657D90
int CRes::Release()
{
    if (g_pExoResMan == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
    }
    return g_pExoResMan->Release(this);
}

//
//
//

// PC 0x00656C40
BOOL CRes::Request()
{
    if (g_pExoResMan == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
    }
    return g_pExoResMan->Request(this);
}

//
//
//

// Dead code: not in the PC executable
void CRes::SetID(unsigned long nResId)
{
    if (g_pExoResMan == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
    }
    g_pExoResMan->Dump(this, TRUE);
    m_nResId = nResId;
}

// PC 0x00657910
CExoResMan::CExoResMan()
{
    MEMORYSTATUS msStatus;

    m_pCurrentAsyncRes = NULL;
    m_bUpdateDisabled = FALSE;
    m_pCurrentAsyncFile = NULL;

    GlobalMemoryStatus(&msStatus);

    m_nTotalPhysicalMemory = msStatus.dwTotalPhys;

    unsigned int nLimit = m_nTotalPhysicalMemory >> 1;

    if (nLimit > 0x1000000)
    {
        m_nMemoryLimit = nLimit;
        m_nAvailableMemory = nLimit;
    }
    else
    {
        m_nMemoryLimit = 0x1000000;
        m_nAvailableMemory = 0x1000000;
    }

    m_nFakeReferences = 0;
    m_sResourceImagePath = "HD0:\\Data\\";
}

// Dead code: not in the PC executable
CExoResMan::~CExoResMan()
{
}

// PC 0x006579E0
BOOL CExoResMan::AddEncapsulatedResourceFile(const CExoString& sFileName,
                                             unsigned long nId)
{
    return AddKeyTable(sFileName, TABLE_ENCAPSULATED, FALSE, nId, FALSE, TRUE);
}

// PC 0x00657A00
BOOL CExoResMan::AddResourceImageFile(const CExoString& sFileName,
                                      BOOL bBackgroundLoad, BOOL bAutoRemove,
                                      BOOL bDetectChanges)
{
    if (GetResourceImageFileState(sFileName) != RESOURCE_IMAGE_FILE_LOADED)
    {
        return AddKeyTable(sFileName, TABLE_RESOURCE_IMAGE, bBackgroundLoad, 0,
                           bAutoRemove, bDetectChanges);
    }

    if (!bBackgroundLoad)
    {
        CExoKeyTable* pTable = GetRimKeyTable(sFileName);

        if (pTable != NULL)
        {
            pTable->m_nReferenceCount++;
        }
    }

    return TRUE;
}

// Dead code: not in the PC executable
void CExoResMan::AddRefCount(const CExoString& sName)
{
    CExoKeyTable* pTable = GetRimKeyTable(sName);

    if (pTable != NULL)
    {
        pTable->m_nReferenceCount++;
    }
}

// PC 0x00657A60
void CExoResMan::AddFixedKeyTableFile(const CExoString& sFileName)
{
    AddKeyTable(sFileName, TABLE_KEY, FALSE, 0, FALSE, TRUE);
}

// PC 0x00657A80
void CExoResMan::AddResourceDirectory(const CExoString& sFileName)
{
    AddKeyTable(sFileName, TABLE_DIRECTORY, FALSE, 0, FALSE, TRUE);
}

// Dead code: not in the PC executable
BOOL CExoResMan::RemoveEncapsulatedResourceFile(const CExoString& sFileName)
{
    return RemoveKeyTable(sFileName, TABLE_ENCAPSULATED);
}

// Dead code: not in the PC executable
BOOL CExoResMan::RemoveFixedKeyTableFile(const CExoString& sFileName)
{
    return RemoveKeyTable(sFileName, TABLE_KEY);
}

// PC 0x00656C80
BOOL CExoResMan::RemoveResourceImageFile(const CExoString& sFileName)
{
    CExoKeyTable* pTable = GetRimKeyTable(sFileName);

    if (pTable == NULL)
    {
        return -1;
    }

    pTable->m_nReferenceCount--;
    int nReferences = pTable->m_nReferenceCount;
    if (nReferences < 0)
    {
        pTable->m_nReferenceCount = 0;
        nReferences = 0;
    }
    if (nReferences <= 0)
    {
        if (!pTable->m_bAutoRemove || (nReferences = pTable->m_pExoPackedFile[0]->m_nRefCount) <= 0)
        {
            if (RemoveKeyTable(sFileName, TABLE_RESOURCE_IMAGE))
            {
                return FALSE;
            }
            return -1;
        }
    }
    return nReferences;
}

// PC 0x00656CF0
BOOL CExoResMan::RemoveResourceDirectory(const CExoString& sFileName)
{
    return RemoveKeyTable(sFileName, TABLE_DIRECTORY);
}

// Dead code: not in the PC executable
BOOL CExoResMan::UpdateEncapsulatedResourceFile(const CExoString& sFileName)
{
    return UpdateKeyTable(sFileName, TABLE_ENCAPSULATED);
}

// Dead code: not in the PC executable
BOOL CExoResMan::UpdateResourceImageFile(const CExoString& sFileName)
{
    return UpdateKeyTable(sFileName, TABLE_RESOURCE_IMAGE);
}

// Dead code: not in the PC executable
BOOL CExoResMan::UpdateFixedKeyTableFile(const CExoString& sFileName)
{
    return UpdateKeyTable(sFileName, TABLE_KEY);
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00656D00
BOOL CExoResMan::AddKeyTable(const CExoString& sFileName, unsigned long nType,
                             BOOL bBackgroundLoad, unsigned long nPriority,
                             BOOL bAutoRemove, BOOL bDetectChanges)
{
    CExoLinkedList* pList;
    unsigned long nIdBase;
    unsigned long nTableId = 0;
    BOOL bDirectory = FALSE;
    unsigned long anUsedIds[2];
    unsigned int nUsedCount;
    CExoKeyTable* pTable = NULL;

    switch (nType)
    {
    case TABLE_KEY:
        pList = &m_lstKeyTables;
        nIdBase = 0;
        break;
    case TABLE_DIRECTORY:
        pList = &m_lstDirectories;
        nIdBase = 0x80000000;
        bDirectory = TRUE;
        break;
    case TABLE_ENCAPSULATED:
        pList = &m_lstEncapsulated;
        nIdBase = 0x40000000;
        break;
    case TABLE_RESOURCE_IMAGE:
        pList = &m_lstResourceImages;
        nIdBase = 0x20000000;
        break;
    default:
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        return FALSE;
    }

    nUsedCount = 0;
    anUsedIds[0] = 0;
    anUsedIds[1] = 0;

    CExoLinkedListNode* pPos = pList->GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)pList->GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL)
        {
            if (pTable->m_sName == sFileName)
            {
                pTable->RebuildTable(bBackgroundLoad, bAutoRemove);

                if (nIdBase == 0x20000000 && pTable->m_pExoPackedFile == NULL)
                {
                    pList->Remove(pPos);
                    delete pTable;
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Tried to load Empty Rim or Other RIM error occured");
                    return FALSE;
                }

                return TRUE;
            }

            unsigned long nUsedId = pTable->m_nTableID & CExoKeyTable::TABLE_ID_MASK;
            nUsedCount++;
            anUsedIds[nUsedId >> 5] |= 1 << (nUsedId & 0x1F);
        }

        pTable = (CExoKeyTable*)pList->GetNext(pPos);
    }

    if (nUsedCount >= 63)
    {
        char szMessage[256];
        sprintf(szMessage, "ASSERT CExoResMan::AddKeyTable MaxID:64 CurrID:%i", nUsedCount);
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        g_pExoBase->GetExoDebug()->Assert(__LINE__, __FILE__, szMessage);
        return FALSE;
    }

    for (int i = 0; i < 64; i++)
    {
        if (!(anUsedIds[i >> 5] & (1 << (i & 0x1F))))
        {
            nTableId = i;
            break;
        }
    }

    nTableId |= nIdBase;

    CExoKeyTable* pNewTable = new CExoKeyTable;
    CExoLinkedListNode* pNode;

    if (nType == TABLE_RESOURCE_IMAGE)
    {
        pNode = pList->AddTail(pNewTable);
    }
    else
    {
        pNode = pList->AddHead(pNewTable);
    }

    BOOL bResult = pNewTable->BuildNewTable(nType, sFileName, nTableId, bDirectory,
                                           bBackgroundLoad, bAutoRemove, bDetectChanges);
    pNewTable->m_nPriority = nPriority;

    if (!bResult)
    {
        pList->Remove(pNode);
        delete pNewTable;
    }

    return bResult;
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

// PC 0x00656FE0
int CExoResMan::CancelRequest(CRes* pRes)
{
    if (pRes == NULL)
    {
        return 0;
    }

    if (!(pRes->m_nFlags & (CRes::FLAG_SERVICED | RES_STATUS_PINNED)))
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResManInternal::CancelRequest(): The resource is neither in demand or request.");
        return 0;
    }

    if (pRes->m_nRequestCount <= 0)
    {
        pRes->m_nRequestCount = 0;
        return 0;
    }
    else
    {
        pRes->m_nRequestCount--;
        CExoKeyTable* pTable = GetTable(pRes);

        if (pTable == NULL)
        {
            return 0;
        }

        switch (pRes->m_nResId >> 30)
        {
        case RESID_SOURCE_BIF:
            pTable->m_pExoPackedFile[(pRes->m_nResId >> 20) & 0x3FF]->DeleteRefCount();
            break;
        case RESID_SOURCE_DIRECTORY:
            if (m_pCurrentAsyncFile != NULL && pRes->m_nRequestCount == 0)
            {
                delete m_pCurrentAsyncFile;
            }
            break;
        }

        CExoLinkedListNode* pPos = m_lstRequests.GetHeadPos();
        CRes* pCurrent = (CRes*)m_lstRequests.GetHead();

        while (pCurrent != NULL)
        {
            if (pCurrent == pRes)
            {
                if (--pRes->m_nRequestCount <= 0)
                {
                    pRes->m_nRequestCount = 0;
                    m_lstRequests.Remove(pPos);
                }
                break;
            }

            pCurrent = (CRes*)m_lstRequests.GetNext(pPos);
        }
        return pRes->m_nRequestCount;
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

// PC 0x006570F0
void* CExoResMan::Demand(CRes* pRes)
{
    if (pRes == NULL)
    {
        return NULL;
    }
    if (pRes->m_nResId == 0xFFFFFFFF)
    {
        return NULL;
    }

    if (pRes->m_nFlags & CRes::FLAG_SERVICED)
    {
        if (pRes->m_pResource != NULL)
        {
            if ((pRes->m_nResId & 0xC0000000) == 0x40000000 && pRes->m_nDemands == 0)
            {
                GetTable(pRes)->m_pExoPackedFile[0]->AddRefCount();
            }

            pRes->m_nDemands++;
            return pRes->m_pResource;
        }

        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
    }

    if (pRes->m_nFlags & RES_STATUS_PINNED)
    {
        //
        //
        EXOASSERTMSG(FALSE, "Asynch resource loads not supported.");
        if (m_pCurrentAsyncFile == NULL)
        {
            return pRes->m_pResource;
        }
        if (pRes != m_pCurrentAsyncRes)
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::Demand(): Async res doesn't match res in servicing state.");
        }

        while (!m_pCurrentAsyncFile->ReadAsyncComplete(FALSE))
        {
            Sleep(5);
        }

        m_pCurrentAsyncRes->m_nFlags &= ~RES_STATUS_PINNED;
        m_pCurrentAsyncRes->m_nFlags |= CRes::FLAG_SERVICED;

        CExoKeyTable* pTable = GetTable(m_pCurrentAsyncRes);

        if (pTable == NULL)
        {
            return NULL;
        }

        switch (m_pCurrentAsyncRes->m_nResId >> 30)
        {
        case RESID_SOURCE_DIRECTORY:
            delete m_pCurrentAsyncFile;
            break;
        case RESID_SOURCE_RESOURCE_IMAGE:
        case RESID_SOURCE_ENCAPSULATED:
            pTable->m_pExoPackedFile[0]->DeleteRefCount();
            break;
        case RESID_SOURCE_BIF:
            pTable->m_pExoPackedFile[(m_pCurrentAsyncRes->m_nResId >> 20) & 0x3FF]->DeleteRefCount();
            break;
        }

        if (m_pCurrentAsyncRes->m_pResource != NULL)
        {
            m_pCurrentAsyncRes->m_nDemands = m_pCurrentAsyncRes->m_nRequestCount;
            m_pCurrentAsyncRes->m_nRequestCount = 0;

            BOOL bServiced = m_pCurrentAsyncRes->OnResourceServiced();

            m_lstRequests.RemoveHead();

            if (m_lstRequests.GetHeadPos() == NULL)
            {
                m_pCurrentAsyncRes = NULL;
                m_pCurrentAsyncFile = NULL;
            }

            m_pCurrentAsyncRes = (CRes*)m_lstRequests.GetHead();

            if (bServiced)
            {
                return m_pCurrentAsyncRes->m_pResource;
            }

            return NULL;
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
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
    }

    BOOL bServiced;

    switch (pRes->m_nResId >> 30)
    {
    case RESID_SOURCE_DIRECTORY:
        bServiced = ServiceFromDirectory(pRes, FALSE);
        break;
    case RESID_SOURCE_ENCAPSULATED:
        bServiced = ServiceFromEncapsulated(pRes, FALSE);
        break;
    case RESID_SOURCE_RESOURCE_IMAGE:
        bServiced = ServiceFromImage(pRes, FALSE);
        break;
    case RESID_SOURCE_BIF:
        bServiced = ServiceFromResFile(pRes, FALSE);
        break;
    default:
        return NULL;
    }

    if (!bServiced)
    {
        return NULL;
    }

    if (g_fpNRL != NULL)
    {
        CResRef cResRef;
        RESTYPE nType;
        char szResRef[17];

        pRes->GetResRef(cResRef, nType);
        cResRef.CopyToString(szResRef);
        fprintf(g_fpNRL, "%s.%s\n", szResRef,
                g_pExoBase->GetResourceExtension(nType).CStr());
    }
    else
    {
        CResRef cResRef;
        RESTYPE nType;

        pRes->GetResRef(cResRef, nType);

        if (nType == RESTYPE_2DA)
        {
            g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat(
                (CExoString("2DA file loaded from disk ") +
                 cResRef.GetResRefStr() + ".2da").CStr());
        }
    }

    if ((pRes->m_nResId & 0xC0000000) == 0x40000000 && pRes->m_nDemands == 0)
    {
        GetTable(pRes)->m_pExoPackedFile[0]->AddRefCount();
    }

    pRes->m_nDemands++;
    return pRes->m_pResource;
}

// PC 0x00657AA0
void CExoResMan::Dump(CRes* pRes, BOOL bFlag)
{
    if (pRes != NULL)
    {
        if (pRes->m_nDemands > 0)
        {
            pRes->m_nFlags |= RES_STATUS_DEMANDED_IN_OLD_TABLE;
        }
        else if ((pRes->m_nResId & 0xC0000000) == 0x40000000)
        {
            Free(pRes, FALSE);
        }
        else if (pRes->m_nFlags & (CRes::FLAG_SERVICED | RES_STATUS_PINNED))
        {
            if (pRes->m_pResource != NULL)
            {
                Free(pRes, TRUE);
            }
            else
            {
                Free(pRes, FALSE);
            }
        }
    }
}

// PC 0x00655510
CExoKeyTable* CExoResMan::GetRimKeyTable(const CExoString& sFileName)
{
    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstResourceImages.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)m_lstResourceImages.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL && pTable->m_sName.CompareNoCase(sFileName))
        {
            return pTable;
        }

        pTable = (CExoKeyTable*)m_lstResourceImages.GetNext(pPos);
    }

    return NULL;
}

// PC 0x00655570
BOOL CExoResMan::AddFakeResourceReference(const CExoString& sFileName)
{
    CExoKeyTable* pTable = GetRimKeyTable(sFileName);

    if (pTable != NULL)
    {
        pTable->m_pExoPackedFile[0]->AddRefCount();

        CExoResourceImageFile* pFile = (CExoResourceImageFile*)pTable->m_pExoPackedFile[0];
        if (++pFile->m_nFakeReferences == 1)
        {
            m_nFakeReferences++;
        }
        return TRUE;
    }

    return FALSE;
}

// PC 0x00657AF0
BOOL CExoResMan::RemoveFakeResourceReference(const CExoString& sFileName)
{
    CExoKeyTable* pTable = GetRimKeyTable(sFileName);

    if (pTable != NULL)
    {

    pTable->m_pExoPackedFile[0]->DeleteRefCount();

    CExoResourceImageFile* pImageFile = (CExoResourceImageFile*)pTable->m_pExoPackedFile[0];
    if (--pImageFile->m_nFakeReferences == 0)
    {
        m_nFakeReferences--;
    }

    if (pTable->m_bAutoRemove && pTable->m_nReferenceCount <= 0 &&
        pTable->m_pExoPackedFile[0]->m_nRefCount <= 0)
    {
        AddRimToBeRemoved(sFileName);
    }
    return TRUE;
}
return FALSE;
}

// PC 0x00657520
BOOL CExoResMan::ResourceImageFileExists(CExoString& sFileName)
{
    return GetResourceImageFileState(sFileName) == RESOURCE_IMAGE_FILE_LOADED;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x006555B0
int CExoResMan::GetResourceImageFileState(const CExoString& sFileName)
{
    CExoKeyTable* pTable = GetRimKeyTable(sFileName);

    if (pTable == NULL)
    {
        return RESOURCE_IMAGE_FILE_NOT_FOUND;
    }

    if (pTable->m_bLoaded)
    {
        return RESOURCE_IMAGE_FILE_LOADED;
    }

    if (pTable->IsBackgroundLoadComplete())
    {
        return RESOURCE_IMAGE_FILE_READY;
    }

    if (pTable->m_bBackgroundLoad)
    {
        return RESOURCE_IMAGE_FILE_LOADING;
    }

    CExoString sMessage;
    sMessage.Format("Mystery Rim State for rim: %s", sFileName.CStr());
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sMessage.CStr());

    return -1;
}

// PC 0x006556D0
unsigned int CExoResMan::GetResourceImageFileSize(const CExoString& sFileName)
{
    CExoKeyTable* pTable = GetRimKeyTable(sFileName);

    if (pTable != NULL &&
        (pTable->m_bLoaded || pTable->IsBackgroundLoadComplete()))
    {
        return pTable->m_pExoPackedFile[0]->m_nFileSize;
    }

    return 0;
}

BOOL CExoResMan::GetNewResRef(const CResRef& cResRef, RESTYPE nType, CResRef& cNewResRef)
{
    char szResRef[17];
    char szPrefix[17];
    int nNumber = 1;

    cResRef.CopyToString(szResRef);
    int nLength = strlen(szResRef);
    int nSplit = nLength;

    while (nSplit > 0 && szResRef[nSplit - 1] >= '0' && szResRef[nSplit - 1] <= '9')
    {
        nSplit--;
    }

    int nPrefixLength = nSplit <= 13 ? nSplit : 13;
    memcpy(szPrefix, szResRef, nPrefixLength);
    szPrefix[nPrefixLength] = '\0';

    if (nSplit <= 13 && nSplit != nLength)
    {
        nNumber = atoi(&szResRef[nSplit]) + 1;
    }

    int nDigits = RESREF_LENGTH - nPrefixLength;
    int nMaxNumber = (int)pow(10.0f, (float)(nDigits < 8 ? nDigits : 8));
    for (; nNumber < nMaxNumber; nNumber++)
    {
        sprintf(szResRef, "%s%03d", szPrefix, nNumber);
        cNewResRef = szResRef;
        CExoKeyTable* pTable = NULL;
        CKeyTableEntry* pEntry = NULL;
        if (!GetKeyEntry(cNewResRef, nType, &pTable, &pEntry))
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00657540
BOOL CExoResMan::Exists(const CResRef& cResRef, RESTYPE nType,
                        unsigned long* pnTableType)
{
    CExoKeyTable* pTable = NULL;
    CKeyTableEntry* pEntry;

    BOOL bExists = GetKeyEntry(cResRef, nType, &pTable, &pEntry);

    if (bExists && pnTableType != NULL)
    {
        *pnTableType = pTable->m_nTableType;
    }

    return bExists;
}

//

// PC 0x00657580
BOOL CExoResMan::Free(CRes* pRes, BOOL bFreeData)
{
    if (pRes == NULL || pRes->m_pResource == NULL)
    {
        return FALSE;
    }

    if (pRes->m_nDemands > 0)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResManInternal::Free(): An object is demanding this resource.");
    }

    CExoLinkedListNode* pPos = m_lstToBeFreed.GetHeadPos();
    CRes* pCurrent = (CRes*)m_lstToBeFreed.GetHead();

    while (pCurrent != NULL)
    {
        if (pCurrent == pRes)
        {
            pRes->OnResourceFreed();

            if (pRes->m_nFlags & RES_STATUS_PINNED)
            {
                return FALSE;
            }

            m_lstToBeFreed.Remove(pPos);

            if (bFreeData)
            {
                FreeResourceData(pRes);
            }

            pRes->m_nFlags &= ~(CRes::FLAG_SERVICED | RES_STATUS_PINNED | RES_STATUS_DEMANDED_IN_OLD_TABLE);

            return TRUE;
        }

        pCurrent = (CRes*)m_lstToBeFreed.GetNext(pPos);
    }

    return FALSE;
}

void CExoResMan::DumpAll()
{
    DumpTable(m_lstEncapsulated);
    DumpTable(m_lstResourceImages);
    DumpTable(m_lstDirectories);
    DumpTable(m_lstKeyTables);
}

void CExoResMan::DumpTable(CExoLinkedList& lstTables)
{
    CExoLinkedListNode* pPosition = lstTables.GetHeadPos();
    if (pPosition != NULL)
    {
        CExoKeyTable* pTable = (CExoKeyTable*)lstTables.GetAtPos(pPosition);
        while (pPosition != NULL)
        {
            if (pTable != NULL)
            {
                for (unsigned int nEntry = 0; nEntry < pTable->m_nTableEntries; ++nEntry)
                {
                    CKeyTableEntry* pEntry = &pTable->m_pEntries[nEntry];
                    if (pEntry != NULL)
                    {
                        Dump(pEntry->m_pRes, TRUE);
                    }
                }
            }
            lstTables.GetNext(pPosition);
        }
    }

    pPosition = lstTables.GetHeadPos();
    while (pPosition != NULL)
    {
        CExoKeyTable* pTable = (CExoKeyTable*)lstTables.Remove(pPosition);
        if (pTable != NULL)
        {
            delete pTable;
        }
        pPosition = lstTables.GetHeadPos();
    }
}

// PC 0x00655710
void CExoResMan::FreeResourceData(CRes* pRes)
{
    if (pRes != NULL)
    {
        if (pRes->m_pResource != NULL)
        {
            if ((pRes->m_nResId & 0xC0000000) != 0x40000000)
            {
                if (pRes->m_bAllocPrefix)
                {
                    delete[] ((char*)pRes->m_pResource - 6);
                }
                else
                {
                    delete[] (char*)pRes->m_pResource;
                }
                m_nAvailableMemory += pRes->m_nSize;
            }

            pRes->m_nSize = 0;
            pRes->m_pResource = NULL;
        }
    }
}

//

// PC 0x00655760
BOOL CExoResMan::FreeChunk()
{
    unsigned long nFreed = 0;
    CExoLinkedListNode* pPos = m_lstToBeFreed.GetHeadPos();
    CRes* pRes = (CRes*)m_lstToBeFreed.GetHead();

    while (pRes != NULL)
    {
        if (m_lstToBeFreed.GetHeadPos() == NULL || nFreed >= RES_FREE_CHUNK_SIZE)
        {
            break;
        }

        if (pRes->m_nFlags & RES_STATUS_PINNED)
        {
            pRes = (CRes*)m_lstToBeFreed.GetNext(pPos);
        }
        else if (pRes->m_nDemands > 0)
        {
            pRes->m_nFlags &= ~RES_STATUS_DEMANDED_IN_OLD_TABLE;
            CExoLinkedListNode* pRemove = pPos;
            pRes = (CRes*)m_lstToBeFreed.GetNext(pPos);
            m_lstToBeFreed.Remove(pRemove);
        }
        else
        {
            pRes->OnResourceFreed();
            nFreed -= m_nAvailableMemory;
            FreeResourceData(pRes);
            nFreed += m_nAvailableMemory;
            pRes->m_nFlags &= ~(CRes::FLAG_SERVICED | RES_STATUS_PINNED | RES_STATUS_DEMANDED_IN_OLD_TABLE);
            CExoLinkedListNode* pRemove = pPos;
            pRes = (CRes*)m_lstToBeFreed.GetNext(pPos);
            m_lstToBeFreed.Remove(pRemove);
        }
    }

    if (m_nAvailableMemory > m_nMemoryLimit)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::FreeChunk(): Whoops!  We somehow now have moreavailable memory than total available memory.");
    }

    return nFreed > 0;
}

// PC 0x00655880
BOOL CExoResMan::GetKeyEntryFromTable(CExoLinkedList& lstTables,
                                      const CResRef& cResRef, RESTYPE nType,
                                      CExoKeyTable** ppTable, CKeyTableEntry** ppEntry,
                                      unsigned long nPriority)
{
    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = lstTables.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)lstTables.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if ((nPriority == 0 || pTable->m_nPriority == nPriority) &&
            pTable != NULL && !pTable->m_bExcludeFromSearches)
        {
            CKeyTableEntry* pEntry = pTable->FindKey(cResRef, nType);

            if (pEntry != NULL)
            {
                if (ppTable != NULL)
                {
                    *ppTable = pTable;
                    *ppEntry = pEntry;
                }

                return TRUE;
            }
        }

        pTable = (CExoKeyTable*)lstTables.GetNext(pPos);
    }

    return FALSE;
}

// PC 0x00655910
BOOL CExoResMan::GetKeyEntry(const CResRef& cResRef, RESTYPE nType,
                             CExoKeyTable** ppTable, CKeyTableEntry** ppEntry)
{
    if (GetKeyEntryFromTable(m_lstDirectories, cResRef, nType, ppTable, ppEntry, 0))
    {
        return TRUE;
    }
    if (GetKeyEntryFromTable(m_lstEncapsulated, cResRef, nType, ppTable, ppEntry, 1))
    {
        return TRUE;
    }
    if (GetKeyEntryFromTable(m_lstResourceImages, cResRef, nType, ppTable, ppEntry, 0))
    {
        return TRUE;
    }
    if (GetKeyEntryFromTable(m_lstEncapsulated, cResRef, nType, ppTable, ppEntry, 2))
    {
        return TRUE;
    }
    if (GetKeyEntryFromTable(m_lstKeyTables, cResRef, nType, ppTable, ppEntry, 0))
    {
        return TRUE;
    }

    *ppTable = NULL;
    *ppEntry = NULL;

    return FALSE;
}

// Dead code: not in the PC executable
CExoStringList* CExoResMan::GetResOfTypeFromTable(
    CExoLinkedList& lstTables, RESTYPE nType)
{
    CExoStringList* pList = NULL;

    CExoLinkedListNode* pPos = lstTables.GetHeadPos();

    if (pPos != NULL)
    {
        CExoKeyTable* pTable = (CExoKeyTable*)lstTables.GetAtPos(pPos);

        while (pPos != NULL)
        {
            if (pTable != NULL && !pTable->m_bExcludeFromSearches)
            {
                if (pList != NULL)
                {
                    CExoStringList* pTableList = pTable->GetKeysOfType(nType);
                    CExoStringList* pMerged = pList->Merge(pTableList, FALSE, TRUE);

                    delete pList;
                    delete pTableList;

                    pList = pMerged;
                }
                else
                {
                    pList = pTable->GetKeysOfType(nType);
                }
            }

            pTable = (CExoKeyTable*)lstTables.GetNext(pPos);
        }
    }

    return pList;
}

// Dead code: not in the PC executable
CExoStringList* CExoResMan::GetResOfType(RESTYPE nType)
{
    CExoStringList* pTableList;
    CExoStringList* pMerged;
    CExoStringList* pList = GetResOfTypeFromTable(m_lstEncapsulated, nType);

    pTableList = GetResOfTypeFromTable(m_lstResourceImages, nType);

    if (pList != NULL)
    {
        pMerged = pList->Merge(pTableList, FALSE, TRUE);

        delete pList;
        delete pTableList;

        pList = pMerged;
    }
    else
    {
        pList = pTableList;
    }

    pTableList = GetResOfTypeFromTable(m_lstDirectories, nType);

    if (pList != NULL)
    {
        pMerged = pList->Merge(pTableList, FALSE, TRUE);

        delete pList;
        delete pTableList;

        pList = pMerged;
    }
    else
    {
        pList = pTableList;
    }

    pTableList = GetResOfTypeFromTable(m_lstKeyTables, nType);

    if (pList != NULL)
    {
        pMerged = pList->Merge(pTableList, FALSE, TRUE);

        delete pList;
        delete pTableList;

        pList = pMerged;
    }
    else
    {
        pList = pTableList;
    }

    return pList;
}

// Dead code: not in the PC executable
CExoStringList* CExoResMan::GetResOfType(RESTYPE nType, BOOL bEncapsulatedOnly)
{
    CExoLinkedListNode* pPos;
    CExoKeyTable* pTable;
    CExoStringList* pTableList;
    CExoStringList* pMerged;
    CExoStringList* pList = NULL;

    pPos = m_lstEncapsulated.GetHeadPos();
    pTable = pPos != NULL ? (CExoKeyTable*)m_lstEncapsulated.GetAtPos(pPos) : NULL;

    while (pPos != NULL)
    {
        if (pTable != NULL && !pTable->m_bExcludeFromSearches)
        {
            pTableList = pTable->GetKeysOfType(nType);

            if (pList != NULL)
            {
                pMerged = pList->Merge(pTableList, FALSE, TRUE);

                delete pList;
                delete pTableList;

                pList = pMerged;
            }
            else
            {
                pList = pTableList;
            }
        }

        pTable = (CExoKeyTable*)m_lstEncapsulated.GetNext(pPos);
    }

    if (bEncapsulatedOnly)
    {
        return pList;
    }

    pTableList = GetResOfTypeFromTable(m_lstResourceImages, nType);

    if (pList != NULL)
    {
        pMerged = pList->Merge(pTableList, FALSE, TRUE);

        delete pList;
        delete pTableList;

        pList = pMerged;
    }
    else
    {
        pList = pTableList;
    }

    pPos = m_lstDirectories.GetHeadPos();
    pTable = pPos != NULL ? (CExoKeyTable*)m_lstDirectories.GetAtPos(pPos) : NULL;

    while (pPos != NULL)
    {
        if (pTable != NULL && !pTable->m_bExcludeFromSearches)
        {
            pTableList = pTable->GetKeysOfType(nType);

            if (pList != NULL)
            {
                pMerged = pList->Merge(pTableList, FALSE, TRUE);

                delete pList;
                delete pTableList;

                pList = pMerged;
            }
            else
            {
                pList = pTableList;
            }
        }

        pTable = (CExoKeyTable*)m_lstDirectories.GetNext(pPos);
    }

    pPos = m_lstKeyTables.GetHeadPos();
    pTable = pPos != NULL ? (CExoKeyTable*)m_lstKeyTables.GetAtPos(pPos) : NULL;

    while (pPos != NULL)
    {
        if (pTable != NULL && !pTable->m_bExcludeFromSearches)
        {
            pTableList = pTable->GetKeysOfType(nType);

            if (pList != NULL)
            {
                pMerged = pList->Merge(pTableList, FALSE, TRUE);

                delete pList;
                delete pTableList;

                pList = pMerged;
            }
            else
            {
                pList = pTableList;
            }
        }

        pTable = (CExoKeyTable*)m_lstKeyTables.GetNext(pPos);
    }

    return pList;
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

// Dead code: not in the PC executable
CExoStringList* CExoResMan::GetResOfType(RESTYPE nType, CRes* pRes)
{
    EXOASSERTMSG(pRes != NULL, "CExoResMan::GetResOfType : Passed in a NULL resource!!");

    CExoKeyTable* pTable = GetTable(pRes);
    CExoStringList* pList = NULL;

    if (pTable != NULL && !pTable->m_bExcludeFromSearches)
    {
        pList = pTable->GetKeysOfType(nType);
    }

    return pList;
}

// PC 0x006559C0
CRes* CExoResMan::GetResObject(const CResRef& cResRef, RESTYPE nType)
{
    CExoKeyTable* pTable;
    CKeyTableEntry* pEntry = NULL;

    if (GetKeyEntry(cResRef, nType, &pTable, &pEntry))
    {
        if (pEntry->m_pRes != NULL)
        {
            pEntry->m_pRes->m_nRefCount++;
        }
        return pEntry->m_pRes;
    }
    return NULL;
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

// PC 0x00655A10
void CExoResMan::SetResObject(const CResRef& cResRef, RESTYPE nType,
                              CRes* pRes)
{
    CExoKeyTable* pTable;
    CKeyTableEntry* pEntry = NULL;

    if (pRes != NULL && GetKeyEntry(cResRef, nType, &pTable, &pEntry))
    {
        if (pEntry->m_pRes == NULL)
        {
            pEntry->m_pRes = pRes;
            pRes->m_pKeyEntry = pEntry;
            pEntry->m_pRes->m_nRefCount = 1;
            pEntry->m_pRes->m_nResId = pEntry->m_nResId;
            return;
        }
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CRes Object already allocated! CExoResMan::SetResObject called twice without a call to CExoResMan::ReleaseResObject.");
    }
}

// Dead code: not in the PC executable
unsigned long CExoResMan::GetResID(const CResRef& cResRef, RESTYPE nType)
{
    CExoKeyTable* pTable = NULL;
    CKeyTableEntry* pEntry = NULL;

    if (GetKeyEntry(cResRef, nType, &pTable, &pEntry))
    {
        return pEntry->m_nResId;
    }

    return 0xFFFFFFFF;
}

// PC 0x00655A90
void CExoResMan::GetResRefFromFile(CResRef& cResRef,
                                   const CExoString& sFileName)
{
    int nDot = sFileName.Find(".");

    if (nDot <= 0)
    {
        cResRef = "";
    }
    else
    {
        if (nDot > RESREF_LENGTH)
        {
            nDot = RESREF_LENGTH;
        }

        cResRef = sFileName.SubString(0, nDot);
    }
}

// PC 0x00655B70
RESTYPE CExoResMan::GetResTypeFromFile(const CExoString& sFileName)
{
    CExoString sExtension;

    int nDot = sFileName.Find(".");

    if (nDot < 0)
    {
        return RESTYPE_INVALID;
    }

    sExtension = sFileName.SubString(nDot + 1, 3);

    return g_pExoBase->GetResTypeFromExtension(sExtension);
}

// PC 0x00655C70
CExoKeyTable* CExoResMan::GetTable(CRes* pRes)
{
    CExoLinkedList* pList = NULL;

    switch (pRes->m_nResId >> 30)
    {
    case RESID_SOURCE_DIRECTORY:
        pList = &m_lstDirectories;
        break;
    case RESID_SOURCE_ENCAPSULATED:
        pList = &m_lstEncapsulated;
        break;
    case RESID_SOURCE_BIF:
        pList = &m_lstKeyTables;
        break;
    case RESID_SOURCE_RESOURCE_IMAGE:
        pList = &m_lstResourceImages;
        break;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = pList->GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)pList->GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nTableID & CExoKeyTable::TABLE_ID_MASK) == ((pRes->m_nResId >> CRes::RESID_TABLE_SHIFT) & CRes::RESID_TABLE_MASK))
        {
            return pTable;
        }

        pTable = (CExoKeyTable*)pList->GetNext(pPos);
    }

    return NULL;
}

// Dead code: not in the PC executable
unsigned long CExoResMan::GetTotalPhysicalMemory()
{
    return m_nTotalPhysicalMemory;
}

// PC 0x00655D00
BOOL CExoResMan::Malloc(CRes* pRes)
{
    while (pRes->m_nSize > m_nAvailableMemory && FreeChunk())
    {
    }

    m_nAvailableMemory -= pRes->m_nSize;

    if (pRes->m_bAllocPrefix)
    {
        pRes->m_pResource = new char[pRes->m_nSize + 6] + 6;
    }
    else if (pRes->m_bAllocSuffix)
    {
        pRes->m_pResource = new char[pRes->m_nSize + RES_HEADER_DATA_SIZE];
    }
    else
    {
        pRes->m_pResource = new char[pRes->m_nSize];
    }

    if (pRes->m_pResource == NULL)
    {
        m_nAvailableMemory += pRes->m_nSize;
        return FALSE;
    }

    return TRUE;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00657DD0
int CExoResMan::ReleaseResObject(CRes* pRes)
{
    if (pRes == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        return 0;
    }

    if (pRes->m_nRefCount > 1)
    {
        pRes->m_nRefCount--;
        return pRes->m_nRefCount;
    }

    pRes->m_nRefCount = 0;
    if (pRes->m_nDemands > 0)
    {
        //
        //
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::ReleaseResObject Resource not released");
        return 0;
    }

    if (pRes->m_pKeyEntry != NULL)
    {
        pRes->m_pKeyEntry->m_pRes = NULL;
    }
    pRes->Dump(TRUE);
    if (pRes->m_nFlags & RES_STATUS_FROM_RAW)
    {
        pRes->m_nFlags |= RES_STATUS_ORPHANED;
    }
    return 0;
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

// PC 0x00657B60
int CExoResMan::Release(CRes* pRes)
{
    if (pRes == NULL)
    {
        return -1;
    }

    CExoKeyTable* pTable = NULL;

    if ((pRes->m_nResId & 0xC0000000) == 0x40000000)
    {
        pTable = GetTable(pRes);
        EXOASSERTMSG(pTable != NULL, "Trying to free a CRes that failed to demand!");
    }

    if (pRes->m_nDemands > 1)
    {
        return pRes->m_nDemands--;
    }

    if (pRes->m_nDemands <= 0)
    {
        return -1;
    }

    if ((pRes->m_nResId & 0xC0000000) == 0x40000000)
    {
        pTable->m_pExoPackedFile[0]->DeleteRefCount();
    }

    pRes->m_nDemands = 0;

    if (pRes->m_nFlags & RES_STATUS_DEMANDED_IN_OLD_TABLE)
    {
        Dump(pRes, FALSE);
        pRes->m_nFlags &= ~RES_STATUS_DEMANDED_IN_OLD_TABLE;
        if (pTable != NULL && pTable->m_bAutoRemove && pTable->m_nReferenceCount <= 0 &&
                pTable->m_pExoPackedFile[0]->m_nRefCount <= 0)
        {
            AddRimToBeRemoved(pTable->m_sName);
        }
    }
    else
    {
        m_lstToBeFreed.AddHead(pRes);
        pRes->m_nFlags |= RES_STATUS_DEMANDED_IN_OLD_TABLE;
        if (pTable != NULL && pTable->m_bAutoRemove && pTable->m_nReferenceCount <= 0 &&
                pTable->m_pExoPackedFile[0]->m_nRefCount <= 0)
        {
            AddRimToBeRemoved(pTable->m_sName);
        }
    }

    return 0;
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

// PC 0x00655D80
BOOL CExoResMan::RemoveKeyTable(const CExoString& sFileName, unsigned long nType)
{
    CExoLinkedList* pList;

    switch (nType)
    {
    case TABLE_KEY:
        pList = &m_lstKeyTables;
        break;
    case TABLE_DIRECTORY:
        pList = &m_lstDirectories;
        break;
    case TABLE_ENCAPSULATED:
        pList = &m_lstEncapsulated;
        break;
    case TABLE_RESOURCE_IMAGE:
        pList = &m_lstResourceImages;
        break;
    default:
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = pList->GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)pList->GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL && pTable->m_sName == sFileName)
        {
            pTable->DestroyTable();
            pList->Remove(pPos);
            delete pTable;

            return TRUE;
        }

        pTable = (CExoKeyTable*)pList->GetNext(pPos);
    }

    //
    //
    //
    //
    //
    //
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, (CExoString("CExoResMan::RemoveKeyTable(): Key Table Not Found ") + sFileName).CStr());

    return FALSE;
}

// PC 0x00657C70
BOOL CExoResMan::ReadRaw(CRes* pRes, int nSize, char* pBuffer)
{
    int nResult = 0;
    switch (pRes->m_nResId >> 30)
    {
    case RESID_SOURCE_DIRECTORY:
        nResult = ServiceFromDirectoryRaw(pRes, nSize, pBuffer);
        break;
    case RESID_SOURCE_ENCAPSULATED:
        nResult = ServiceFromEncapsulatedRaw(pRes, nSize, pBuffer);
        break;
    case RESID_SOURCE_RESOURCE_IMAGE:
        nResult = ServiceFromImageRaw(pRes, nSize, pBuffer);
        break;
    case RESID_SOURCE_BIF:
        nResult = ServiceFromResFileRaw(pRes, nSize, pBuffer);
        break;
    }
    return nResult;
}

// PC 0x00655F10
BOOL CExoResMan::Request(CRes* pRes)
{
    if (pRes == NULL)
    {
        return FALSE;
    }
    if (pRes->m_nFlags & CRes::FLAG_SERVICED)
    {
        return FALSE;
    }

    if (pRes->m_nRequestCount > 0)
    {
        pRes->m_nRequestCount++;
        return TRUE;
    }

    CExoKeyTable* pTable = GetTable(pRes);

    if (pTable == NULL)
    {
        return FALSE;
    }

    switch (pRes->m_nResId >> 30)
    {
    case RESID_SOURCE_BIF:
        pTable->m_pExoPackedFile[(pRes->m_nResId >> 20) & 0x3FF]->AddRefCount();
        break;
    case RESID_SOURCE_RESOURCE_IMAGE:
    case RESID_SOURCE_ENCAPSULATED:
        pTable->m_pExoPackedFile[0]->AddRefCount();
        break;
    }

    if (pRes->m_nRequestCount <= 0)
    {
        pRes->m_nRequestCount = 0;
        m_lstRequests.AddTail(pRes);
    }

    pRes->m_nRequestCount++;

    return TRUE;
}

// Dead code: not in the PC executable
void CExoResMan::ResumeServicing()
{
    m_bUpdateDisabled = FALSE;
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

// PC 0x00655FB0
BOOL CExoResMan::ServiceFromDirectory(CRes* pRes, BOOL bAsync)
{
    CExoString sFullPath;
    CExoString sResRef;

    if (pRes == NULL)
    {
        return FALSE;
    }

    if (pRes->m_nFlags & CRes::FLAG_SERVICED)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        return FALSE;
    }

    if (pRes->m_pKeyEntry == NULL)
    {
        //
        //
        //
        //
        //
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstDirectories.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)m_lstDirectories.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nTableID & CExoKeyTable::TABLE_ID_MASK) == ((pRes->m_nResId >> CRes::RESID_TABLE_SHIFT) & CRes::RESID_TABLE_MASK))
        {
            pRes->m_pKeyEntry->m_resRef.CopyToString(sResRef);
            sFullPath = pTable->m_sName + "\\" + sResRef;

            CExoFile* pFile = new CExoFile(sFullPath, pRes->m_pKeyEntry->m_nType,
                                           CExoFile::ACCESSMODE_READ, TRUE, FALSE);

            if (pFile == NULL)
            {
                return FALSE;
            }

            if (!pFile->FileOpened())
            {
                delete pFile;
                return FALSE;
            }

            unsigned long nSize = pFile->GetSize();

            pRes->m_nSize = nSize;

            if (nSize == 0)
            {
                delete pFile;
                return FALSE;
            }

            if (!Malloc(pRes))
            {
                delete pFile;
                return FALSE;
            }

            if (bAsync)
            {
                m_pCurrentAsyncFile = pFile;
                pFile->ReadAsync(pRes->m_pResource, nSize, 1);
                return TRUE;
            }

            unsigned int nRead = pFile->Read(pRes->m_pResource, nSize, 1);
            delete pFile;

            if (nRead != nSize)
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
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::ServiceFromDirectory(): Failed to read entire resource data.");
            }

            pRes->m_nFlags |= CRes::FLAG_SERVICED;

            return pRes->OnResourceServiced();
        }

        pTable = (CExoKeyTable*)m_lstDirectories.GetNext(pPos);
    }

    return FALSE;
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

// PC 0x00656320
BOOL CExoResMan::ServiceFromEncapsulated(CRes* pRes, BOOL bAsync)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    if (pRes->m_nFlags & CRes::FLAG_SERVICED)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstEncapsulated.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)m_lstEncapsulated.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nTableID & CExoKeyTable::TABLE_ID_MASK) == ((pRes->m_nResId >> CRes::RESID_TABLE_SHIFT) & CRes::RESID_TABLE_MASK))
        {
            if (bAsync)
            {
                pTable->m_pExoPackedFile[0]->AddRefCount();

                unsigned long nSize = pTable->m_pExoPackedFile[0]->GetResourceSize(
                    pRes->m_nResId & 0x3FFF);

                pRes->m_nSize = nSize;

                if (!Malloc(pRes))
                {
                    pTable->m_pExoPackedFile[0]->DeleteRefCount();
                    return FALSE;
                }

                m_pCurrentAsyncFile = pTable->m_pExoPackedFile[0]->GetFile();
                pTable->m_pExoPackedFile[0]->ReadResourceAsync(
                    pRes->m_nResId, pRes->m_pResource, nSize, 0);
                return TRUE;
            }

            pTable->m_pExoPackedFile[0]->AddRefCount();

            unsigned long nSize = pTable->m_pExoPackedFile[0]->GetResourceSize(
                pRes->m_nResId & 0x3FFF);

            pRes->m_nSize = nSize;

            if (!Malloc(pRes))
            {
                pTable->m_pExoPackedFile[0]->DeleteRefCount();
                return FALSE;
            }

            if (pTable->m_pExoPackedFile[0]->ReadResource(
                    pRes->m_nResId, pRes->m_pResource, nSize, 0) != nSize)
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
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::ServiceFromEncapsulatedFile(): Failed to read in entire resource data.");
                pTable->m_pExoPackedFile[0]->DeleteRefCount();
                return FALSE;
            }

            pTable->m_pExoPackedFile[0]->DeleteRefCount();

            pRes->m_nFlags |= CRes::FLAG_SERVICED;

            return pRes->OnResourceServiced();
        }

        pTable = (CExoKeyTable*)m_lstEncapsulated.GetNext(pPos);
    }

    return FALSE;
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

// PC 0x006564C0
BOOL CExoResMan::ServiceFromImage(CRes* pRes, BOOL bAsync)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    if (pRes->m_nFlags & CRes::FLAG_SERVICED)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstResourceImages.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)m_lstResourceImages.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nTableID & CExoKeyTable::TABLE_ID_MASK) == ((pRes->m_nResId >> CRes::RESID_TABLE_SHIFT) & CRes::RESID_TABLE_MASK))
        {
            unsigned long nIndex = pRes->m_nResId & 0x3FFF;

            pRes->m_nSize = pTable->m_pExoPackedFile[0]->GetResourceSize(nIndex);
            pRes->m_pResource =
                ((CExoResourceImageFile*)pTable->m_pExoPackedFile[0])
                    ->GetResource(nIndex);
            pRes->m_nFlags |= CRes::FLAG_SERVICED;

            return pRes->OnResourceServiced();
        }

        pTable = (CExoKeyTable*)m_lstResourceImages.GetNext(pPos);
    }

    return FALSE;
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

// PC 0x00656580
BOOL CExoResMan::ServiceFromResFile(CRes* pRes, BOOL bAsync)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    if (pRes->m_nFlags & CRes::FLAG_SERVICED)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        return FALSE;
    }

    unsigned long nFile = (pRes->m_nResId >> 20) & 0x3FF;

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstKeyTables.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)m_lstKeyTables.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nTableID & CExoKeyTable::TABLE_ID_MASK) == ((pRes->m_nResId >> CRes::RESID_TABLE_SHIFT) & CRes::RESID_TABLE_MASK))
        {
            if (bAsync)
            {
                pTable->m_pExoPackedFile[nFile]->AddRefCount();

                unsigned long nSize = pTable->m_pExoPackedFile[nFile]->GetResourceSize(
                    pRes->m_nResId & 0x3FFF);

                pRes->m_nSize = nSize;

                if (!Malloc(pRes))
                {
                    pTable->m_pExoPackedFile[nFile]->DeleteRefCount();
                    return FALSE;
                }

                m_pCurrentAsyncFile = pTable->m_pExoPackedFile[nFile]->GetFile();
                pTable->m_pExoPackedFile[nFile]->ReadResourceAsync(
                    pRes->m_nResId, pRes->m_pResource, nSize, 0);
                return TRUE;
            }

            pTable->m_pExoPackedFile[nFile]->AddRefCount();

            unsigned long nSize = pTable->m_pExoPackedFile[nFile]->GetResourceSize(
                pRes->m_nResId & 0x3FFF);

            pRes->m_nSize = nSize;

            if (!Malloc(pRes))
            {
                pTable->m_pExoPackedFile[nFile]->DeleteRefCount();
                return FALSE;
            }

            if (pTable->m_pExoPackedFile[nFile]->ReadResource(
                    pRes->m_nResId, pRes->m_pResource, nSize, 0) != nSize)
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
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                    //
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::ServiceFromResFile(): Failed to read in entire resource data.");
                pTable->m_pExoPackedFile[nFile]->DeleteRefCount();
                return FALSE;
            }

            pTable->m_pExoPackedFile[nFile]->DeleteRefCount();

            pRes->m_nFlags |= CRes::FLAG_SERVICED;

            return pRes->OnResourceServiced();
        }

        pTable = (CExoKeyTable*)m_lstKeyTables.GetNext(pPos);
    }

    return FALSE;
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

// Dead code: not in the PC executable
BOOL CExoResMan::SetTotalResourceMemory(unsigned long nMemory)
{
    if (nMemory > m_nTotalPhysicalMemory)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::SetTotalResourceMemory(): Not enough physical memory.");
        return FALSE;
    }
//
//
//

    if (m_nMemoryLimit > nMemory)
    {
        if (m_nMemoryLimit - nMemory > m_nAvailableMemory)
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::SetTotalResourceMemory(): More than the new total available memory is already in use.");
            return FALSE;
        }

        m_nAvailableMemory -= m_nMemoryLimit - nMemory;
    }
    else
    {
        m_nAvailableMemory += nMemory - m_nMemoryLimit;
    }

    m_nMemoryLimit = nMemory;

    return TRUE;
}

// Dead code: not in the PC executable
void CExoResMan::SuspendServicing()
{
    m_bUpdateDisabled = TRUE;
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

// Dead code: not in the PC executable
void CExoResMan::Update(unsigned long nTime)
{
    BOOL bStarted;

    if (m_bUpdateDisabled)
    {
        return;
    }

    if (m_lstRequests.GetHeadPos() == NULL)
    {
        return;
    }

    if (m_pCurrentAsyncRes == NULL)
    {
        m_pCurrentAsyncRes = (CRes*)m_lstRequests.GetHead();
    }

    unsigned long nResId = m_pCurrentAsyncRes->GetID();

    if (nResId == 0xFFFFFFFF)
    {
        m_lstRequests.RemoveHead();
        m_pCurrentAsyncRes = NULL;
        m_pCurrentAsyncFile = NULL;
        return;
    }

    if (m_pCurrentAsyncRes->m_nFlags & CRes::FLAG_SERVICED)
    {
        m_lstRequests.RemoveHead();
        m_pCurrentAsyncRes = NULL;
        m_pCurrentAsyncFile = NULL;
        return;
    }

    if (m_pCurrentAsyncRes->m_nFlags & RES_STATUS_PINNED)
    {
        if (m_pCurrentAsyncFile == NULL)
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::Update(): No associated file from which to obtain the resource.");
            return;
        }

        if (m_pCurrentAsyncFile->ReadAsyncComplete(FALSE))
        {
//
//
//
//
//
            if (m_pCurrentAsyncFile->ReadAsyncBytesRead() != m_pCurrentAsyncRes->m_nSize)
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::Update(): Failed to read in entire resource.");
            }
            ServiceCurrentAsyncRes();
        }
        return;
    }

    if (!(nResId & 0x80000000))
    {
        bStarted = ServiceFromResFile(m_pCurrentAsyncRes, TRUE);
    }
    else if (nResId & 0x40000000)
    {
        bStarted = ServiceFromDirectory(m_pCurrentAsyncRes, TRUE);
    }
    else
    {
        bStarted = ServiceFromEncapsulated(m_pCurrentAsyncRes, TRUE);
    }

    m_pCurrentAsyncRes->m_nFlags &= ~RES_STATUS_PINNED;
    m_pCurrentAsyncRes->m_nFlags |= CRes::FLAG_SERVICED;

    CExoKeyTable* pTable = GetTable(m_pCurrentAsyncRes);

    if (pTable == NULL)
    {
        return;
    }

    switch (m_pCurrentAsyncRes->m_nResId >> 30)
    {
    case RESID_SOURCE_DIRECTORY:
        if (m_pCurrentAsyncFile != NULL)
        {
            delete m_pCurrentAsyncFile;
        }
        break;
    case RESID_SOURCE_RESOURCE_IMAGE:
    case RESID_SOURCE_ENCAPSULATED:
        pTable->m_pExoPackedFile[0]->DeleteRefCount();
        break;
    case RESID_SOURCE_BIF:
        pTable->m_pExoPackedFile[(m_pCurrentAsyncRes->m_nResId >> 20) & 0x3FF]->DeleteRefCount();
        break;
    }
//
//
//
//
//
//
//

    if (m_pCurrentAsyncRes->m_pResource != NULL)
    {
        m_pCurrentAsyncRes->m_nDemands = m_pCurrentAsyncRes->m_nRequestCount;
        m_pCurrentAsyncRes->m_nRequestCount = 0;

        bStarted = m_pCurrentAsyncRes->OnResourceServiced();

        if (!bStarted)
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResManInternal::Update(): Failed to service resource.");
            return;
        }

        m_lstRequests.RemoveHead();

        if (m_lstRequests.GetHeadPos() == NULL)
        {
            m_pCurrentAsyncRes = NULL;
            m_pCurrentAsyncFile = NULL;
            return;
        }

        m_pCurrentAsyncRes = (CRes*)m_lstRequests.GetHead();
//
//

        if (m_pCurrentAsyncRes == NULL)
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResManInternal::Update(): Invalid res object on queue.");
            return;
        }
    }
    else
    {
//
//
//
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
    }

    switch (m_pCurrentAsyncRes->m_nResId >> 30)
    {
    case RESID_SOURCE_DIRECTORY:
        bStarted = ServiceFromDirectory(m_pCurrentAsyncRes, TRUE);
        break;
    case RESID_SOURCE_ENCAPSULATED:
        bStarted = ServiceFromEncapsulated(m_pCurrentAsyncRes, TRUE);
        break;
    case RESID_SOURCE_RESOURCE_IMAGE:
        bStarted = ServiceFromImage(m_pCurrentAsyncRes, TRUE);
        break;
    case RESID_SOURCE_BIF:
        bStarted = ServiceFromResFile(m_pCurrentAsyncRes, TRUE);
        break;
    }

//
    if (bStarted)
    {
        m_pCurrentAsyncRes->m_nFlags |= RES_STATUS_PINNED;
    }
    else
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::Update(): Resource servicing failure.");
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

// Dead code: not in the PC executable
BOOL CExoResMan::UpdateKeyTable(const CExoString& sFileName, unsigned long nType)
{
    CExoLinkedList* pList;

    switch (nType)
    {
    case TABLE_KEY:
        pList = &m_lstKeyTables;
        break;
    case TABLE_DIRECTORY:
        pList = &m_lstDirectories;
        break;
    case TABLE_ENCAPSULATED:
        pList = &m_lstEncapsulated;
        break;
    case TABLE_RESOURCE_IMAGE:
        pList = &m_lstResourceImages;
        break;
    default:
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = pList->GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)pList->GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL && sFileName.CompareNoCase(pTable->m_sName))
        {
            pTable->RebuildTable(FALSE, FALSE);
            return TRUE;
        }

        pTable = (CExoKeyTable*)pList->GetNext(pPos);
    }

    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::UpdateResourceDirectory\nKey Table Not Found!!");

    return FALSE;
}

// Dead code: not in the PC executable
BOOL CExoResMan::ServiceCurrentAsyncRes()
{
    BOOL bServiced = FALSE;

    CExoKeyTable* pTable = GetTable(m_pCurrentAsyncRes);

    if (pTable == NULL)
    {
        return FALSE;
    }

    switch (m_pCurrentAsyncRes->GetID() >> 30)
    {
    case RESID_SOURCE_DIRECTORY:
        if (m_pCurrentAsyncFile != NULL)
        {
            delete m_pCurrentAsyncFile;
            m_pCurrentAsyncFile = NULL;
        }
        break;
    case RESID_SOURCE_RESOURCE_IMAGE:
    case RESID_SOURCE_ENCAPSULATED:
        pTable->m_pExoPackedFile[0]->DeleteRefCount();
        break;
    case RESID_SOURCE_BIF:
        pTable->m_pExoPackedFile[(m_pCurrentAsyncRes->m_nResId >> 20) & 0x3FF]->DeleteRefCount();
        break;
    }

    m_pCurrentAsyncRes->m_nFlags &= ~RES_STATUS_PINNED;
    m_pCurrentAsyncRes->m_nFlags |= CRes::FLAG_SERVICED;

    if (m_pCurrentAsyncRes->m_pResource != NULL)
    {
        m_pCurrentAsyncRes->m_nRequestCount = 0;
        bServiced = m_pCurrentAsyncRes->OnResourceServiced();
        m_lstRequests.RemoveHead();
        m_pCurrentAsyncRes = NULL;
        m_pCurrentAsyncFile = NULL;
    }

    return bServiced;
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

// PC 0x00656710
BOOL CExoResMan::ServiceFromDirectoryRaw(CRes* pRes, int nSize, char* pBuffer)
{
    CExoString sFullPath;
    CExoString sResRef;

    if (pRes == NULL)
    {
        return FALSE;
    }
    if (pRes->m_pKeyEntry == NULL)
    {
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstDirectories.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)m_lstDirectories.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nTableID & CExoKeyTable::TABLE_ID_MASK) == ((pRes->m_nResId >> CRes::RESID_TABLE_SHIFT) & CRes::RESID_TABLE_MASK))
        {
            pRes->m_pKeyEntry->m_resRef.CopyToString(sResRef);
            sFullPath = pTable->m_sName + "\\" + sResRef;

            CExoFile* pFile = new CExoFile(sFullPath, pRes->m_pKeyEntry->m_nType,
                                           CExoFile::ACCESSMODE_READ, TRUE, FALSE);

            if (pFile != NULL)
            {
                if (!pFile->FileOpened())
                {
                    delete pFile;
                    return FALSE;
                }
                pRes->m_nSize = nSize;
                int nRead = pFile->Read(pBuffer, nSize, 1);
                delete pFile;
                if (nRead != nSize)
                {
                    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::ServiceFromDirectoryRaw(): Failed to read entire resource data.");
                }
                return TRUE;
            }
            return FALSE;
        }

        pTable = (CExoKeyTable*)m_lstDirectories.GetNext(pPos);
    }

    return FALSE;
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

// PC 0x00657640
BOOL CExoResMan::ServiceFromEncapsulatedRaw(CRes* pRes, int nSize, char* pBuffer)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstEncapsulated.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)m_lstEncapsulated.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nTableID & CExoKeyTable::TABLE_ID_MASK) == ((pRes->m_nResId >> CRes::RESID_TABLE_SHIFT) & CRes::RESID_TABLE_MASK))
        {
            pTable->m_pExoPackedFile[0]->AddRefCount();

            pRes->m_nSize = nSize;

            if (pTable->m_pExoPackedFile[0]->ReadResource(
                    pRes->m_nResId, pBuffer, nSize, 0) != (unsigned int)nSize)
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::ServiceFromEncapsulatedFile(): Failed to read in entire resource data.");
                return FALSE;
            }

            Free(pRes, TRUE);
            pTable->m_pExoPackedFile[0]->DeleteRefCount();

            return TRUE;
        }

        pTable = (CExoKeyTable*)m_lstEncapsulated.GetNext(pPos);
    }

    return FALSE;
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

// PC 0x006569C0
BOOL CExoResMan::ServiceFromImageRaw(CRes* pRes, int nSize, char* pBuffer)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstResourceImages.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)m_lstResourceImages.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nTableID & CExoKeyTable::TABLE_ID_MASK) == ((pRes->m_nResId >> CRes::RESID_TABLE_SHIFT) & CRes::RESID_TABLE_MASK))
        {
            pTable->m_pExoPackedFile[0]->GetResourceSize(pRes->m_nResId & 0x3FFF);

            pRes->m_nSize = nSize;

            if (!Malloc(pRes))
            {
                return FALSE;
            }

            if (pTable->m_pExoPackedFile[0]->ReadResource(
                    pRes->m_nResId, pBuffer, nSize, 0) != (unsigned int)nSize)
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResManInternal::ServiceFromEncapsulatedFile(): Failed to read in entire resource data.");
                return FALSE;
            }

            return TRUE;
        }

        pTable = (CExoKeyTable*)m_lstResourceImages.GetNext(pPos);
    }

    return FALSE;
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

// PC 0x00656AA0
BOOL CExoResMan::ServiceFromResFileRaw(CRes* pRes, int nSize, char* pBuffer)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    unsigned long nFile = (pRes->m_nResId >> 20) & 0x3FF;

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstKeyTables.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = (CExoKeyTable*)m_lstKeyTables.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nTableID & CExoKeyTable::TABLE_ID_MASK) == ((pRes->m_nResId >> CRes::RESID_TABLE_SHIFT) & CRes::RESID_TABLE_MASK))
        {
            pTable->m_pExoPackedFile[nFile]->OpenFile();

            int nResourceSize = pTable->m_pExoPackedFile[nFile]->GetResourceSize(
                pRes->m_nResId & 0x3FFF);
            int nRead = nSize;

            if (nRead > nResourceSize)
            {
                nRead = nResourceSize;
            }

            pRes->m_nSize = nRead;

            if (pTable->m_pExoPackedFile[nFile]->ReadResource(
                    pRes->m_nResId, pBuffer, nRead, 0) != (unsigned int)nRead)
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResMan::ServiceFromResFile(): Failed to read in entire resource data.");
                return FALSE;
            }

            pTable->m_pExoPackedFile[nFile]->CloseFile();

            return TRUE;
        }

        pTable = (CExoKeyTable*)m_lstKeyTables.GetNext(pPos);
    }

    return FALSE;
}

// Dead code: not in the PC executable
BOOL CExoResMan::CreateDirectory2(CExoString sPath)
{
    CExoString sFullPath;

    sFullPath = g_pExoBase->GetExoAliasList()->ResolveFileName(sPath, RESTYPE_INVALID, FALSE);

    if (sFullPath.GetLength() == 0)
    {
        return FALSE;
    }

    return CreateDirectoryA(sFullPath.CStr(), NULL);
}

// Dead code: not in the PC executable
BOOL CExoResMan::WipeDirectory(CExoString sPath, BOOL bDeleteFiles,
                               BOOL bRemoveDirectory, BOOL bRecurseClean,
                               BOOL bRecurse)
{
    CExoString sFullPath;
    BOOL bResult = TRUE;

    if (bDeleteFiles)
    {
        CExoArrayList<CExoString> lstFiles;
        CExoString sFile;

        g_pExoBase->GetDirectoryList(&lstFiles, sPath, RESTYPE_INVALID, FALSE, FALSE);

        for (int i = 0; i < lstFiles.num; i++)
        {
            sFile = lstFiles[i];

            RESTYPE nType = g_pExoResMan->GetResTypeFromFile(sFile);
            char cFirst = sFile[0];

            if (nType != RESTYPE_INVALID || cFirst == '.')
            {
                int nDot = sFile.Find(".");

                if (nDot == 0)
                {
                    nDot = sFile.GetLength();
                }

                if (nDot < 0)
                {
                    return FALSE;
                }

                if (!RemoveFile(sPath + "\\" + sFile.SubString(0, nDot), nType))
                {
                    return FALSE;
                }
            }
        }
    }

    if (bRecurse)
    {
        CExoArrayList<CExoString> lstDirectories;
        CExoString sDirectory;

        g_pExoBase->GetDirectoryList(&lstDirectories, sPath, RESTYPE_INVALID, TRUE, FALSE);

        for (int i = 0; i < lstDirectories.num; i++)
        {
            sDirectory = lstDirectories[i];

            if (!WipeDirectory(sPath + "\\" + sDirectory, bDeleteFiles, TRUE, TRUE, TRUE))
            {
                return FALSE;
            }
        }
    }
    else if (bRecurseClean)
    {
        CExoArrayList<CExoString> lstDirectories;
        CExoString sDirectory;

        g_pExoBase->GetDirectoryList(&lstDirectories, sPath, RESTYPE_INVALID, TRUE, FALSE);

        for (int i = 0; i < lstDirectories.num; i++)
        {
            sDirectory = lstDirectories[i];

            if (!WipeDirectory(sPath + "\\" + sDirectory, bDeleteFiles, FALSE, TRUE, FALSE))
            {
                return FALSE;
            }
        }
    }

    if (bRemoveDirectory)
    {
        sFullPath = g_pExoBase->GetExoAliasList()->ResolveFileName(sPath, RESTYPE_INVALID, FALSE);

        if (sFullPath.GetLength() == 0)
        {
            return FALSE;
        }

        bResult = RemoveDirectoryA(sFullPath.CStr());
    }

    return bResult;
}

// Dead code: not in the PC executable
BOOL CExoResMan::RemoveFile(CExoString sFileName, RESTYPE nType)
{
    CExoString sFullPath;
    struct stat stStatus;

    sFullPath = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, nType, FALSE);

    if (sFullPath.GetLength() == 0)
    {
        return FALSE;
    }

    if (stat(sFullPath.CStr(), &stStatus) == -1)
    {
        return FALSE;
    }

    if (stStatus.st_mode & _S_IFDIR)
    {
        return FALSE;
    }

    chmod(sFullPath.CStr(), _S_IWRITE);

    return remove(sFullPath.CStr()) != -1;
}

// Dead code: not in the PC executable
BOOL CExoResMan::CleanDirectory(CExoString sPath, BOOL bRecurse,
                                BOOL bRecurseClean)
{
    return WipeDirectory(sPath, TRUE, FALSE, bRecurseClean, bRecurse);
}

// Dead code: not in the PC executable
BOOL CExoResMan::NukeDirectory(CExoString sPath, BOOL bDeleteFiles, BOOL bRecurse)
{
    return WipeDirectory(sPath, bDeleteFiles, TRUE, FALSE, bRecurse);
}

// Dead code: not in the PC executable
int CExoResMan::DeleteRefCount(const CExoString& sName)
{
    CExoKeyTable* pTable = GetRimKeyTable(sName);

    if (pTable == NULL)
    {
        return 0;
    }

    pTable->m_nReferenceCount--;
    if (pTable->m_nReferenceCount < 0)
    {
        pTable->m_nReferenceCount = 0;
    }

    return pTable->m_nReferenceCount;
}

// Dead code: not in the PC executable
int CExoResMan::GetRefCount(const CExoString& sName)
{
    CExoKeyTable* pTable = GetRimKeyTable(sName);

    if (pTable == NULL)
    {
        return 0;
    }

    return pTable->m_nReferenceCount;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00657720
void CExoResMan::RemoveRimsToBeRemoved()
{
    for (int i = m_aRimsToBeRemoved.num - 1; i >= 0; i--)
    {
        CExoString& sRim = m_aRimsToBeRemoved[i];
        CExoKeyTable* pTable = GetRimKeyTable(sRim);
        if (pTable == NULL || pTable->m_nReferenceCount == 0)
        {
            if (RemoveResourceImageFile(m_aRimsToBeRemoved[i]) > 0 &&
                !(m_aRimsToBeRemoved[i] == "HD0:\\Data\\mmenu-a"))
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Rim Supposed to have 0 Demands!");
            }
            else
            {
                m_aRimsToBeRemoved.DelIndex(i);
            }
        }
        else
        {
            m_aRimsToBeRemoved.DelIndex(i);
        }
    }
}

BOOL CExoResMan::UpdateResourceDirectory(const CExoString& sFileName)
{
    return UpdateKeyTable(sFileName, TABLE_DIRECTORY);
}
