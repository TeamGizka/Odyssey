#ifndef __EXOBASE_H__
#define __EXOBASE_H__

#include <windows.h>
#include "exorand.h"
typedef unsigned long OBJECT_ID;
typedef unsigned short RESTYPE;
typedef unsigned long STRREF;
//

class CExoDebug;
class CExoBase;
extern CExoBase* g_pExoBase;

///////////////////////////////////////////////////////////////////////////////
//  EXOASSERT
//  Checked in the release build too: a failed test reports the line and file
//  through CExoDebug::Assert.
///////////////////////////////////////////////////////////////////////////////
#define EXOASSERT(x) if (!(x)) g_pExoBase->GetExoDebug()->Assert(__LINE__, __FILE__, NULL)
#define EXOASSERTMSG(x, msg) if (!(x)) g_pExoBase->GetExoDebug()->Assert(__LINE__, __FILE__, msg)
#define EXOWARNING(x, msg) if (!(x)) g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, msg)
///////////////////////////////////////////////////////////////////////////////
//  CExoString
///////////////////////////////////////////////////////////////////////////////
#define EXOSTRING_MAX_USED_CHARS 19660800

class CExoString
{
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nExoStringIndex;

    static int m_nDynamicFlag;
    static int m_nNextUnusedExoStringIndex;
    static int m_nNumUsedChars;
    static int m_nNumUsedExoStrings;
    static int m_nNumAllocs;
    static int m_nNumFrees;
    static int m_nNumNews;
    static int m_nNumDeletes;
    static CRITICAL_SECTION ExoStringCriticalSection;
    static char* const cm_szEmptyString;
    static void InitExoString();
    static int GetNewExoStringIndex()
    {
        if (m_nDynamicFlag == 1)
        {
            m_nDynamicFlag = 0;
            return m_nNextUnusedExoStringIndex;
        }
        return -1;
    }

    CExoString();
    CExoString(const char* szString);
    CExoString(const CExoString& sString);
    CExoString(const char* szString, int nLength);
    CExoString(int nValue);
    CExoString(float fValue, int nDecimals);
    // PC 0x005A1A50
    ~CExoString();






    CExoString& operator=(const CExoString& sString);
    CExoString& operator=(const char* szString);

    BOOL operator==(const CExoString& sString) const;
    BOOL operator==(const char* szString) const;
    BOOL operator!=(const CExoString& sString) const;
    BOOL operator!=(const char* szString) const;
    BOOL operator<(const CExoString& sString) const;
    BOOL operator<(const char* szString) const;
    BOOL operator>(const CExoString& sString) const;
    BOOL operator>(const char* szString) const;
    BOOL operator<=(const CExoString& sString) const;
    BOOL operator<=(const char* szString) const;
    BOOL operator>=(const CExoString& sString) const;
    BOOL operator>=(const char* szString) const;
    char operator[](int nIndex) const;
    CExoString operator+(const CExoString& sString) const;
    CExoString& operator+=(const CExoString& sString);

    int AsINT() const;
    float AsFLOAT() const;
    char* CStr() const;
    void Format(char* szFormat, ...);
    void DummyFormat(char* szFormat, ...);
    int GetLength() const;
    void Insert(const CExoString& sString, int nPosition);
    // PC 0x004089E0
    BOOL IsEmpty() const
    {
        if (m_sString == NULL || m_sString[0] == '\0') return TRUE;
        return FALSE;
    }
    BOOL CompareNoCase(const CExoString& sString) const;
    BOOL ComparePrefixNoCase(const CExoString& sString, int nSize) const;
    int Find(const CExoString& sString) const;
    int Find(char cChar) const;
    int FindNot(char cChar) const;
    int FindReverse(char cChar) const;
    CExoString Left(int nCount) const;
    CExoString Right(int nCount) const;
    CExoString SubString(int nStart, int nCount = -1) const;
    CExoString LowerCase() const;
    CExoString UpperCase() const;
    char* PrintInfo();
};
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
//  CExoLinkedList
///////////////////////////////////////////////////////////////////////////////
class CExoLinkedListNode
{
public:
    CExoLinkedListNode()
    {
        m_pData = NULL;
        m_pNext = NULL;
        m_pPrev = NULL;
    }

    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pData;
};

class CExoLinkedList
{
public:
    CExoLinkedList()
    {
        m_pTail = NULL;
        m_pHead = NULL;
        m_nCount = 0;
    }
    ~CExoLinkedList();
    CExoLinkedListNode* AddHead(void* pData);
    CExoLinkedListNode* AddTail(void* pData);
    CExoLinkedListNode* AddAfter(void* pData, CExoLinkedListNode* pPosition);
    CExoLinkedListNode* AddBefore(void* pData, CExoLinkedListNode* pPosition);
    void* GetAtPos(CExoLinkedListNode* pPosition);
    void* GetNext(CExoLinkedListNode*& pPosition) const;
    void* GetPrev(CExoLinkedListNode*& pPosition);
    void* Remove(CExoLinkedListNode* pPosition);
    void* RemoveHead();
    void* RemoveTail();

    void* GetHead() const
    {
        if (m_pHead == NULL)
        {
            return NULL;
        }
        return m_pHead->m_pData;
    }
    void* GetTail() const
    {
        if (m_pTail == NULL)
        {
            return NULL;
        }
        return m_pTail->m_pData;
    }
    CExoLinkedListNode* GetHeadPos() const { return m_pHead; }
    CExoLinkedListNode* GetTailPos() const { return m_pTail; }
    unsigned long Count() const { return m_nCount; }
    BOOL IsEmpty() const { return m_nCount == 0; }

    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    unsigned long m_nCount;
};

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
//  CExoStringList
///////////////////////////////////////////////////////////////////////////////
class CExoStringList
{
public:
    CExoStringList();
    CExoStringList(CExoStringList* pList);
    CExoStringList(int nSortMode, int nDuplicateMode, int nSize);
    ~CExoStringList();

    void Add(CExoString* pString);
    void AddSorted(CExoString* pString);
    void Clear();
    void Delete(CExoString* pString);
    CExoString* GetString(int nIndex);
    void Insert(CExoString* pString, int nPosition);
    void Remove(int nIndex);
    CExoStringList* Merge(CExoStringList* pList, int nSortMode,
                          int nDuplicateMode);
    CExoStringList& operator=(CExoStringList& cList);
    int GetCount() { return m_nCount; }
    CExoString* operator[](int nIndex);

private:
    void Introduce(CExoString* pString, int nPosition);

public:
    CExoString** m_pStrings;
    int m_nCount;
    int m_nDuplicateMode;
    int m_nSorted;
    int m_nSize;
};

///////////////////////////////////////////////////////////////////////////////
//  CExoCriticalSection
///////////////////////////////////////////////////////////////////////////////
class CExoCriticalSection
{
public:
    CExoCriticalSection();
    ~CExoCriticalSection();
    void EnterCriticalSection();
    void LeaveCriticalSection();

    CRITICAL_SECTION m_CriticalSection;
};

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
//  CExoFile
///////////////////////////////////////////////////////////////////////////////
struct CExoFileAsyncData;

class CExoFile
{
public:
    CExoFile(const CExoString& sFileName, RESTYPE nResourceType,
             unsigned long nAccess, BOOL bSequential = FALSE, BOOL bAsync = FALSE);
    ~CExoFile();
    BOOL FileOpened() { return m_hFile != INVALID_HANDLE_VALUE; }
    BOOL Flush();
    unsigned long GetOffset();
    int GetSize();
    int GetSizeSectorAligned();
    unsigned long Read(void* pData, unsigned long nSize, unsigned long nCount);
    unsigned long Read(CExoString& sText, unsigned long nCount);
    void ReadAsync(void* pData);
    void ReadAsync(void* pData, unsigned long nSize, unsigned long nCount);
    BOOL ReadAsyncComplete(BOOL bWait);
    unsigned long ReadAsyncBytesRead();
    BOOL CloseAsync();
    unsigned long Write(const void* pData, unsigned long nSize, unsigned long nCount);
    unsigned long Write(const char* szText);
    unsigned long Write(const CExoString& sText);
    BOOL Seek(__int64 nOffset, int nOrigin);
    BOOL SeekBeginning();
    BOOL SeekEnd();

    static const int ACCESSMODE_READ;
    static const int ACCESSMODE_WRITE;
    static const int ACCESSMODE_WRITEAPPEND;
    static const int ACCESSMODE_READWRITE;

    BOOL m_bReadOnly;
    HANDLE m_hFile;
    unsigned int m_nWriteAccess;
    CExoFileAsyncData* m_pAsyncData;
    CExoString m_sFileName;
};
#define STRREF_INVALID 0xFFFFFFFF
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
//  CExoLocString
///////////////////////////////////////////////////////////////////////////////
class CExoLocString
{
public:
    CExoLocString()
    {
        m_dwStringRef = STRREF_INVALID;
        m_nTlkFlags = 1;
    }
    ~CExoLocString() {}
    // PC 0x004238C0
    CExoLocString(const CExoLocString& lsOther)
    {
        m_dwStringRef = lsOther.m_dwStringRef;
        m_sString = lsOther.m_sString;
        m_nTlkFlags = lsOther.m_nTlkFlags;
    }

    BOOL operator==(const CExoLocString& lsOther) const;
    // PC 0x00423920
    CExoLocString& operator=(const CExoLocString& lsOther)
    {
        m_dwStringRef = lsOther.m_dwStringRef;
        m_sString = lsOther.m_sString;
        m_nTlkFlags = lsOther.m_nTlkFlags;
        return *this;
    }

    void SetString(const CExoString& sString)
    {
        m_dwStringRef = STRREF_INVALID;
        m_sString = sString;
    }
    void SetStringRef(STRREF dwStringRef)
    {
        m_dwStringRef = dwStringRef;
        m_sString = "";
    }
    STRREF GetStringRef() const { return m_dwStringRef; }
    void SetTlkFlags(int nTlkFlags) { m_nTlkFlags = nTlkFlags; }
    BOOL QuickCompare(const CExoLocString& lsString) const;
    CExoString GetString(unsigned char nGender) const;
    CExoString GetSound(unsigned char nGender) const;
    // PC 0x00423950
    BOOL IsEmpty() const { return m_dwStringRef == STRREF_INVALID && m_sString.IsEmpty(); }
    CExoString m_sString;
    STRREF m_dwStringRef;
    int m_nTlkFlags;
};

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
//  CExoIni
///////////////////////////////////////////////////////////////////////////////
class CExoIni
{
public:
    static BOOL ReadIniEntry(CExoString& sValue, const CExoString& sFile,
                     const CExoString& sSection, const CExoString& sEntry,
                     BOOL bCreate);
};

///////////////////////////////////////////////////////////////////////////////
//  CExoTimers
///////////////////////////////////////////////////////////////////////////////
class CExoTimers
{
public:
    CExoTimers();
    unsigned long GetLowResolutionTimer();
    unsigned __int64 GetHighResolutionTimer();

    BOOL m_bHighResolution;
    BOOL m_bLowFrequency;
    unsigned __int64 m_nFrequency;
    unsigned __int64 m_nFrequencyMHz;
    double m_dMicrosecondsPerTick;
};

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
//  CExoAliasList
///////////////////////////////////////////////////////////////////////////////
class CExoAlias;

class CExoAliasList
{
public:
    CExoAliasList();
    ~CExoAliasList();
    void Add(const CExoString& sAlias, const CExoString& sPath);
    void Clear();
    void Delete(const CExoString& sAlias);
    const CExoString& GetAliasPath(const CExoString& sAlias, int nLength = 0) const;
    CExoString ResolveFileName(const CExoString& sFileName,
                               RESTYPE nResType, BOOL bUseDefault = FALSE) const;

    CExoAlias* m_pAliases;
    CExoString m_sDefaultPath;
};

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
class CExoHash
{
public:
    static void Initialize();
    static unsigned int Hash(const char* szData, unsigned long nLength);

    static unsigned int m_nCRC32[256];
};

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
//  CExoArrayList
///////////////////////////////////////////////////////////////////////////////
#ifndef EXOARRAYLIST_INITIAL_ALLOCATION
#define EXOARRAYLIST_INITIAL_ALLOCATION 16
#endif

template <class T> class CExoArrayList
{
public:
    CExoArrayList(int nSize = 0);
    ~CExoArrayList();
    CExoArrayList(const CExoArrayList<T>& list);
    T& operator[](int nIndex);
    const T& operator[](int nIndex) const;
    CExoArrayList<T>& operator=(const CExoArrayList<T>& list);
    void Allocate(int nSize);
    void SetSize(int nSize);
    void Pack();
    void Add(const T& value);
    void Add();
    void AddUnique(const T& value);
    int Contains(const T& value) const;
    int IndexOf(const T& value) const;
    int Difference(CExoArrayList<T>& lOther, CExoArrayList<T>& lResult);
    void RemoveAll(BOOL bReleaseStorage = TRUE);
    void DelIndex(int nIndex);
    void Remove(const T& value);
    void Insert(const T& value, int nIndex);
    int GetSize() const;

    int num;
    int array_size;
    T* element;
};

template <class T> CExoArrayList<T>::CExoArrayList(int nSize)
{
    num = 0;
    array_size = 0;
    element = NULL;
    if (nSize != 0)
    {
        Allocate(nSize);
    }
}

template <class T> CExoArrayList<T>::~CExoArrayList()
{
    if (element != NULL)
        delete[] element;
}

template <class T> CExoArrayList<T>::CExoArrayList(const CExoArrayList<T>& list)
{
    num = 0;
    array_size = 0;
    element = NULL;
    for (int i = 0; i < list.num; i++)
    {
        Add(list[i]);
    }
}

template <class T> T& CExoArrayList<T>::operator[](int nIndex)
{
    EXOASSERT(nIndex >= 0 && nIndex < num);
    return element[nIndex];
}

template <class T> const T& CExoArrayList<T>::operator[](int nIndex) const
{
    EXOASSERT(nIndex >= 0 && nIndex < num);
    return element[nIndex];
}

template <class T> CExoArrayList<T>& CExoArrayList<T>::operator=(const CExoArrayList<T>& list)
{
    num = 0;
    for (int i = 0; i < list.num; i++)
    {
        Add(list[i]);
    }
    return *this;
}

//
template <class T> void CExoArrayList<T>::Allocate(int nSize)
{
    EXOASSERT(nSize > 0);
    T* pOld = element;

    array_size = nSize;
    element = new T[nSize];
    EXOASSERT(element != NULL);

    int nCount = (array_size < num) ? array_size : num;
    for (int i = 0; i < nCount; i++)
    {
        element[i] = pOld[i];
    }

    if (pOld != NULL)
    {
        delete[] pOld;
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
template <class T> void CExoArrayList<T>::SetSize(int nSize)
{
    EXOASSERT(nSize >= 0);
    if (nSize == 0)
    {
        if (element != NULL)
        {
            delete[] element;
            element = NULL;
            array_size = 0;
        }
    }
    else
    {
        Allocate(nSize);
    }

    num = nSize;
}

template <class T> void CExoArrayList<T>::Pack()
{
    Allocate(num);
}

//
//
//
//
template <class T> void CExoArrayList<T>::Add(const T& value)
{
    EXOASSERT(num <= array_size);
    if (num == array_size)
    {
        Allocate(array_size != 0 ? array_size * 2 : EXOARRAYLIST_INITIAL_ALLOCATION);
    }
    element[num++] = value;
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
template <class T> void CExoArrayList<T>::Add()
{
    EXOASSERT(num <= array_size);
    if (num == array_size)
    {
        Allocate(array_size > 0 ? array_size * 2 : EXOARRAYLIST_INITIAL_ALLOCATION);
    }
    num++;
}

template <class T> void CExoArrayList<T>::AddUnique(const T& value)
{
    if (!Contains(value))
    {
        Add(value);
    }
}

template <class T> int CExoArrayList<T>::Contains(const T& value) const
{
    int nCount = 0;
    for (int i = 0; i < num; i++)
    {
        if (element[i] == value)
            nCount++;
    }
    return nCount;
}

template <class T> int CExoArrayList<T>::IndexOf(const T& value) const
{
    for (int i = 0; i < num; i++)
    {
        if (element[i] == value)
        {
            return i;
        }
    }
    return -1;
}

template <class T> int CExoArrayList<T>::Difference(CExoArrayList<T>& lOther, CExoArrayList<T>& lResult)
{
    for (int i = 0; i < num; i++)
    {
        if (!lOther.Contains(element[i]))
        {
            lResult.Add(element[i]);
        }
    }
    return lResult.num > 0;
}
//

template <class T> void CExoArrayList<T>::RemoveAll(BOOL bReleaseStorage)
{
    if (bReleaseStorage && element != NULL)
    {
        delete[] element;
        element = NULL;
        array_size = 0;
    }

    num = 0;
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
template <class T> void CExoArrayList<T>::DelIndex(int nIndex)
{
    EXOASSERT(nIndex >= 0 && nIndex < num);
    num--;
    for (; nIndex < num; nIndex++)
    {
        element[nIndex] = element[nIndex + 1];
    }

    EXOASSERT(num >= 0);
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
template <class T> void CExoArrayList<T>::Remove(const T& value)
{
    int nIndex;
    for (nIndex = 0; nIndex < GetSize(); nIndex++)
    {
        if (element[nIndex] == value)
            break;
    }
    EXOASSERT(nIndex < num);
    DelIndex(nIndex);
    for (int i = 0; i < num; i++)
    {
        EXOASSERT(!(element[i] == value));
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
template <class T> void CExoArrayList<T>::Insert(const T& value, int nIndex)
{
    EXOASSERT(nIndex >= 0 && nIndex < num + 1);
    int nCount = num;
    Add(value);
    for (; nCount > nIndex; nCount--)
    {
        element[nCount] = element[nCount - 1];
    }

    EXOASSERT(nCount == nIndex);
    element[nIndex] = value;
}
template <class T> int CExoArrayList<T>::GetSize() const { return num; }
//
//
//
//

///////////////////////////////////////////////////////////////////////////////
//  CExoDebug
///////////////////////////////////////////////////////////////////////////////
class CExoDebug
{
public:
    CExoDebug();
    ~CExoDebug();

    void Assert(int nLine, char* sFile, const char* sMessage = NULL);
    void Warning(int nLine, char* sFile, const char* sMessage);
    void CloseLogFiles();
    void FlushLogFile(int nFile = CExoDebug::LOG_LOG);
    void OpenLogFiles(const CExoString& sPath, BOOL bAppend);
    void WriteToLogFile(const CExoString& sText, int nFile = CExoDebug::LOG_LOG);
    CExoString GetCurrentTimeStamp(const CExoString& sFormat);
    unsigned long GetCurrentAllocatedMemory();
    unsigned long GetCurrentMemoryAllocations();
    unsigned long GetMaxAllocatedMemory();
    unsigned long GetTotalMemoryAllocations();
#ifdef _DEBUG
    void Log(int nFile, const char* szFormat, ...);
#endif
    // [INFERRED] The release form of a debug line on one of the log files: its arguments are read and nothing is
    // emitted. Name and form: NWN 1.69 CExoDebug::NoLog, K2 exobase.h. Jade's own builds hold no caller of
    // COMBAT_LOG, DIALOG_LOG or RESOURCE_LOG, so those lines are gone from every release.
    void NoLog(...) {}

    // The log files by number (Android symbols; PC 0x0070FA14 to 0x0070FA28)
    static const int LOG_LOG;
    static const int WARNING_LOG;
    static const int RESOURCE_LOG;
    static const int COMBAT_LOG;
    static const int DIALOG_LOG;
    static const int MAX_LOG_FILES;

    CExoString m_sLogString;
    BOOL m_bFilesOpen;
    BOOL m_bEnabled;
    CExoArrayList<CExoFile*> m_aLogFiles;
};

///////////////////////////////////////////////////////////////////////////////
//  CExoBase
///////////////////////////////////////////////////////////////////////////////
class CTlkTable;
class CIniParser;
class CFileInfo;

class CExoBase
{
public:
    CExoBase(CTlkTable* pTlkTable);
    ~CExoBase();
    void AddAlias(CIniParser& iniFile, const CExoString& sAlias);
    void GetDirectoryList(CExoArrayList<CExoString>* pList,
                          const CExoString& sPath, RESTYPE nResType,
                          BOOL bDirectories, int nSortMode);
    int GetAugmentedDirectoryList(CExoArrayList<CFileInfo>* pList, const CExoString& sDir, RESTYPE nResType, BOOL bSorted);
    const CExoString& GetResourceExtension(RESTYPE nResType);
    RESTYPE GetResTypeFromExtension(const CExoString& sExtension);
    void LoadAliases(CIniParser& iniFile);
    CExoRand* GetExoRand() { return &m_cExoRand; }
    CExoDebug* GetExoDebug() { return m_pcExoDebug; }
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
    CExoAliasList* GetExoAliasList() { return m_pcExoAliasList; }
    CExoTimers* GetExoTimers() { return m_pcExoTimers; }
    CExoIni* m_pcExoIni;
    CExoTimers* m_pcExoTimers;
    CExoDebug* m_pcExoDebug;
    CExoAliasList* m_pcExoAliasList;
    CTlkTable* m_pTlkTable;
    void* m_pExoBaseInternal;
    int m_nResTypes;
    unsigned short* m_pnResTypes;
    CExoString* m_psResTypeNames;
    CExoRand m_cExoRand;

private:
    void CreateResourceExtensionTable();
};

///////////////////////////////////////////////////////////////////////////////
//  EXOLOG
//  A debug line: EXOLOG(CExoDebug::COMBAT_LOG, "format", ...). The debug build
//  formats it and writes it to the log file; the release build compiles it out.
///////////////////////////////////////////////////////////////////////////////
#ifdef _DEBUG
#define EXOLOG g_pExoBase->GetExoDebug()->Log
#else
#define EXOLOG g_pExoBase->GetExoDebug()->NoLog
#endif

#endif
