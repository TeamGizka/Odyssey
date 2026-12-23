#ifndef __EXOBASE_H__
#define __EXOBASE_H__

#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif

#include <stdlib.h>
#include <string.h>

extern char g_szEmptyString[];




#ifdef _XBOX
void ExoXboxRestart();
#define EXOXBOXASSERT(x) if (!(x)) ExoXboxRestart()
#define EXOXBOXVERIFY(x) if (!(x)) ExoXboxRestart()
#else
#define EXOXBOXASSERT(x)
#define EXOXBOXVERIFY(x) x
#endif







typedef unsigned long OBJECT_ID;
typedef unsigned short RESTYPE;
typedef unsigned long STRREF;

class CExoString
{
public:
    char* m_sString;
    unsigned long m_nBufferLength;

    CExoString();
    CExoString(const char* szString);
    CExoString(const CExoString& sString);
    CExoString(const char* szString, int nLength);
    CExoString(int nValue);
    ~CExoString();

    CExoString& operator=(const CExoString& sString);
    CExoString& operator=(const char* szString);

    BOOL operator==(const CExoString& sString) const;
    BOOL operator==(const char* szString) const;
    BOOL operator!=(const CExoString& sString) const;
    BOOL operator!=(const char* szString) const;
    BOOL operator<(const CExoString& sString) const;
    BOOL operator>(const CExoString& sString) const;
    BOOL operator<=(const CExoString& sString) const;
    BOOL operator<=(const char* szString) const;
    BOOL operator>=(const CExoString& sString) const;
    BOOL operator>=(const char* szString) const;
    char operator[](int nIndex) const;
    CExoString operator+(const CExoString& sString) const;

    char* CStr() const;
    void Format(char* szFormat, ...);
    int GetLength() const  // Xbox 0x00011950
    {
        if (m_sString != NULL)
        {
            return strlen(m_sString);
        }

        return 0;
    }
    void Insert(const CExoString& sString, int nPosition);
    BOOL IsEmpty() const  // Xbox 0x0001B370
    {
        if (m_sString == NULL || m_sString[0] == 0)
        {
            return TRUE;
        }

        return FALSE;
    }
    int AsINT() const  // Xbox 0x00011930
    {
        if (m_sString != NULL)
        {
            return atoi(m_sString);
        }

        return 0;
    }
    float AsFLOAT() const  // Xbox 0x0001B350
    {
        if (m_sString != NULL)
        {
            return atof(m_sString);
        }

        return 0.0f;
    }
    BOOL CompareNoCase(const char* szString) const;
    BOOL CompareNoCase(const CExoString& sString) const;
    BOOL ComparePrefixNoCase(const CExoString& sString, int nSize) const;
    BOOL StripNonAlphaNumeric(BOOL bLowerCase = TRUE, BOOL bAllowEmail = FALSE,
                              BOOL bAllowPunctuation = FALSE);
    int Find(const CExoString& sString, int nStart = 0) const;
    int Find(char cChar, int nStart = 0) const;
    int FindNot(char cChar, int nStart = 0) const;
    CExoString Left(int nCount) const;
    CExoString Right(int nCount) const;
    CExoString SubString(int nStart, int nCount = -1) const;
    CExoString LowerCase() const;
    CExoString UpperCase() const;
};

class CSWSObjectActionNode;
class CExoLinkedListNode
{
public:
    CExoLinkedListNode();

    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pData;
};

class CExoLinkedListInternal
{
public:
    CExoLinkedListInternal();
    ~CExoLinkedListInternal();
    CExoLinkedListNode* AddAfter(void* pData, CExoLinkedListNode* pPosition);
    CExoLinkedListNode* AddBefore(void* pData, CExoLinkedListNode* pPosition);
    void* GetAtPos(CExoLinkedListNode* pPosition) const;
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
    void* GetNext(CExoLinkedListNode*& pPosition) const;
    void* GetPrev(CExoLinkedListNode*& pPosition) const;
    void* Remove(CExoLinkedListNode* pPosition);
    void* RemoveHead();
    void* RemoveTail();
    BOOL Contains(void* pData) const;
    CExoLinkedListNode* AddHead(void* pData);
    CExoLinkedListNode* AddTail(void* pData);

    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    unsigned long m_nCount;
};





class CExoStringList
{
public:
    CExoStringList();
    CExoStringList(int nSortMode, int nDuplicateMode, int nSize);
    ~CExoStringList();

    void Add(CExoString* pString);
    void AddSorted(CExoString* pString);
    void Clear();
    void Delete(CExoString* pString);
    CExoString* GetString(int nIndex);
    void Insert(CExoString* pString, int nPosition);
    CExoStringList* Merge(CExoStringList* pList, int nSortMode,
                          int nDuplicateMode);
    void Remove(int nIndex);
    CExoStringList& operator=(CExoStringList& list);

    int GetCount();
    int GetDuplicate();
    int GetSorted();
    int GetSize();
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





template <class T> class CExoLinkedList
{
public:
    CExoLinkedList();

    ~CExoLinkedList();

    CExoLinkedListNode* AddHead(T* pData);

    CExoLinkedListNode* AddTail(T* pData);

    CExoLinkedListNode* AddAfter(T* pData, CExoLinkedListNode* pPosition);

    CExoLinkedListNode* AddBefore(T* pData, CExoLinkedListNode* pPosition);

    BOOL Contains(T* pData);

    T* GetHead();

    CExoLinkedListNode* GetHeadPos();

    T* GetTail();

    CExoLinkedListNode* GetTailPos();

    T* Remove(CExoLinkedListNode* pPosition);

    T* RemoveHead();

    T* RemoveTail();

    unsigned long Count();

    BOOL IsEmpty();

    T* GetAtPos(CExoLinkedListNode* pPosition);

    T* GetNext(CExoLinkedListNode*& pPosition);

    T* GetPrev(CExoLinkedListNode*& pPosition);

    CExoLinkedListInternal* m_pcExoLinkedListInternal;
};

template <class T> inline CExoLinkedList<T>::CExoLinkedList()  // Xbox 0x001495D0
{
    m_pcExoLinkedListInternal = new CExoLinkedListInternal;
}
// PC 0x00685200 GOG 0x004FF830
template <class T> inline CExoLinkedList<T>::~CExoLinkedList()
{
    delete m_pcExoLinkedListInternal;
}
// PC 0x00622930 GOG 0x00622900
template <class T> inline CExoLinkedListNode* CExoLinkedList<T>::AddHead(T* pData)
{
    return m_pcExoLinkedListInternal->AddHead(pData);
}

template <class T> inline CExoLinkedListNode* CExoLinkedList<T>::AddTail(T* pData)  // Xbox 0x00149700
{
    return m_pcExoLinkedListInternal->AddTail(pData);
}

template <class T> inline CExoLinkedListNode* CExoLinkedList<T>::AddAfter(T* pData, CExoLinkedListNode* pPosition)
{
    return m_pcExoLinkedListInternal->AddAfter(pData, pPosition);
}

template <class T> inline CExoLinkedListNode* CExoLinkedList<T>::AddBefore(T* pData, CExoLinkedListNode* pPosition)
{
    return m_pcExoLinkedListInternal->AddBefore(pData, pPosition);
}
// PC 0x00622940 GOG 0x00622910
template <class T> inline BOOL CExoLinkedList<T>::Contains(T* pData)
{
    return m_pcExoLinkedListInternal->Contains(pData);
}
// PC 0x00622950 GOG 0x00622920 Xbox 0x00161850
template <class T> inline T* CExoLinkedList<T>::GetHead()
{
    return (T*)m_pcExoLinkedListInternal->GetHead();
}
// PC 0x00622960 GOG 0x00622930
template <class T> inline CExoLinkedListNode* CExoLinkedList<T>::GetHeadPos()
{
    return m_pcExoLinkedListInternal->m_pHead;
}

template <class T> inline T* CExoLinkedList<T>::GetTail()
{
    return (T*)m_pcExoLinkedListInternal->GetTail();
}

template <class T> inline CExoLinkedListNode* CExoLinkedList<T>::GetTailPos()  // Xbox 0x00168B90
{
    return m_pcExoLinkedListInternal->m_pTail;
}
// PC 0x00622970 GOG 0x00622940
template <class T> inline T* CExoLinkedList<T>::Remove(CExoLinkedListNode* pPosition)
{
    return (T*)m_pcExoLinkedListInternal->Remove(pPosition);
}

template <class T> inline T* CExoLinkedList<T>::RemoveHead()
{
    return (T*)m_pcExoLinkedListInternal->RemoveHead();
}

template <class T> inline T* CExoLinkedList<T>::RemoveTail()
{
    return (T*)m_pcExoLinkedListInternal->RemoveTail();
}
// PC 0x00622980 GOG 0x00622950
template <class T> inline unsigned long CExoLinkedList<T>::Count()
{
    return m_pcExoLinkedListInternal->m_nCount;
}

template <class T> inline BOOL CExoLinkedList<T>::IsEmpty()
{
    return m_pcExoLinkedListInternal->m_pHead == NULL;
}
// PC 0x00622990 GOG 0x00622960
template <class T> inline T* CExoLinkedList<T>::GetAtPos(CExoLinkedListNode* pPosition)
{
    return (T*)m_pcExoLinkedListInternal->GetAtPos(pPosition);
}
// PC 0x006229A0 GOG 0x00622970
template <class T> inline T* CExoLinkedList<T>::GetNext(CExoLinkedListNode*& pPosition)
{
    return (T*)m_pcExoLinkedListInternal->GetNext(pPosition);
}

template <class T> inline T* CExoLinkedList<T>::GetPrev(CExoLinkedListNode*& pPosition)
{
    return (T*)m_pcExoLinkedListInternal->GetPrev(pPosition);
}





class CExoCriticalSectionInternal;

class CExoCriticalSection
{
public:
    CExoCriticalSection();
    ~CExoCriticalSection();
    void EnterCriticalSection();
    void LeaveCriticalSection();

    CExoCriticalSectionInternal* m_pcExoCriticalSectionInternal;
};





class CExoDebugInternal;

class CExoDebug
{
public:
    CExoDebug();
    ~CExoDebug();

    void SetEnabled(BOOL bEnabled) { m_bEnabled = bEnabled; }
    void FlushScriptLogFile();
    void OpenLogFiles(const CExoString& path);
    void Warning(int line, char* file, const char* message);
    void GetCurrentTimestamp(CExoString& timestamp);
    void WriteToScriptLogFile(const CExoString& text);







    void Assert(int line, char* file, const char* message = NULL);
    void CloseLogFiles();
    void FlushErrorFile();
    void FlushLogFile();
    void FlushResourcesLogFile();
    void FlushVOTestFile();
    unsigned long GetCurrentAllocatedMemory();
    unsigned long GetCurrentMemoryAllocations();
    unsigned long GetMaxAllocatedMemory();
    unsigned long GetTotalMemoryAllocations();
    void SetRotateLogFile(BOOL bRotate);
    void WriteToErrorFile(const CExoString& text);
    void WriteToLogFile(const CExoString& text);
    void WriteToResourcesLogFile(const CExoString& text);
    void WriteToSoundLogFile(const CExoString& text);
    void WriteToResourceTrackingFile(const CExoString& text);
    void WriteToVOTestFile(const CExoString& text);
    void WriteResourceToScreen(const CExoString& text, int nColumn, int nRow, float fDuration);
#ifdef _DEBUG

    void Log(const char* format, ...);
#endif





    void NoLog(...) {}

    CExoString m_sLogDirectory;
    CExoDebugInternal* m_pcExoDebugInternal;
    BOOL m_bEnabled;
};

void* EXOMALLOC(unsigned long nSize, const char* szFile, int nLine);
void EXOFREE(void* pMemory, const char* szFile, int nLine);





class CExoFileInternal;
class CExoString;

class CExoFile
{
public:
    CExoFile(const CExoString& path, RESTYPE resourceType,
             const CExoString& mode);
    ~CExoFile();
    BOOL FileOpened();
    BOOL Flush();
    unsigned long GetOffset();
    int GetSize();
    unsigned long Read(void* data, unsigned long size, unsigned long count);
    unsigned long Read(CExoString& text, unsigned long count);
    void ReadAsync(void* data, unsigned long size, unsigned long count);
    BOOL ReadAsyncComplete();
#ifdef _XBOX
    unsigned long ReadAsyncBytesRead();
#endif
    unsigned long Write(const void* data, unsigned long size,
                        unsigned long count);
    unsigned long Write(const char* text);
    unsigned long Write(const CExoString& text);
    BOOL Seek(int offset, int origin);
    BOOL SeekBeginning();
    BOOL SeekEnd();
    BOOL Eof();

    CExoFileInternal* m_pcExoFileInternal;
};





class CExoLocStringInternal;

class CExoLocString
{
public:
    CExoLocString();
    CExoLocString(const CExoLocString& lsString);
    ~CExoLocString();

    CExoLocString& operator=(const CExoLocString& lsString);
    BOOL operator==(const CExoLocString& lsString) const;
    BOOL operator!=(const CExoLocString& lsString) const;
    int Compare(const CExoLocString& lsString) const;
    void ClearLocString();
    BOOL GetString(unsigned long nIndex, int* pnID, CExoString* psString,
                   unsigned char* pnGender) const;
    BOOL GetString(int nID, CExoString* psString, unsigned char nGender) const;
    BOOL GetString(int nID, CExoString* psString, unsigned char nGender);
    unsigned long GetStringCount() const;
    int GetStringLength(unsigned long nIndex) const;
    BOOL GetStringLoc(int nID, CExoString* psString,
                      unsigned char nGender) const;
    float GetSpokenTimeEstimate(int nID, unsigned char nGender) const;
    BOOL AddString(int nID, const CExoString& sString, unsigned char nGender = 0);
    void RemoveString(int nID, unsigned char nGender);
    void RemoveString(int nID);

private:

    BOOL GetStringInternal(int nStringID, CExoString* psString) const;

public:
    CExoLocStringInternal* m_pExoLocStringInternal;
    STRREF m_dwStringRef;

    static const float TIME_PER_CHARACTER_SPOKEN;
};





class CExoString;
class CExoIniInternal;

class CExoIni
{
public:
    CExoIni();
    ~CExoIni();
    BOOL ReadIniEntry(CExoString&, const CExoString&, const CExoString&,
                      const CExoString&);
    BOOL WriteIniEntry(const CExoString&, const CExoString&, const CExoString&,
                       const CExoString&);

    CExoIniInternal* m_pcExoIniInternal;
};





class CExoRandInternal;

class CExoRand
{
public:
    CExoRand();
    ~CExoRand();
    unsigned long Rand();
    CExoString GetString(unsigned short nLength);
    void SignalEvent();
    void SignalEvent(unsigned long nEvent);

    CExoRandInternal* m_pcExoRandInternal;
};





class CExoTimersInternal;

class CExoTimers
{
public:
    CExoTimers();
    ~CExoTimers();
    unsigned long GetLowResolutionTimer();
    unsigned __int64 GetHighResolutionTimer();

    CExoTimersInternal* m_pcExoTimersInternal;
};





class CExoIni;
class CExoTimers;
class CExoDebug;
class CExoRand;
class CExoBaseInternal;
class CExoString;
class CFileInfo;

class CExoAliasListInternal;

class CExoAliasList
{
public:
    CExoAliasList();
    ~CExoAliasList();
    void Add(const CExoString& sAlias, const CExoString& sPath);
#ifdef _XBOX

    void ChangePath(const CExoString& sAlias, const CExoString& sPath);
#endif
    void Clear();
    void Delete(const CExoString& sAlias);
    const CExoString& GetAliasPath(const CExoString& sAlias, int nLength = 0) const;
    CExoString ResolveFileName(const CExoString& sAlias,
                               RESTYPE nResType) const;

    CExoAliasListInternal* m_pcExoAliasListInternal;
};



#ifndef EXOARRAYLIST_INITIAL_ALLOCATION
#define EXOARRAYLIST_INITIAL_ALLOCATION 16
#endif



inline void ExoArrayListReleased(void*)
{
}

template <class T> class CExoArrayList
{
public:


    CExoArrayList(int nSize = 0);
    ~CExoArrayList();
    void SetSize(int nSize);
    CExoArrayList(const CExoArrayList<T>& list);
    CExoArrayList<T>& operator=(const CExoArrayList<T>& list);
    T& operator[](int nIndex)  // Xbox 0x002AA9A0
    {
        return element[nIndex];
    }

    const T& operator[](int nIndex) const  // Xbox 0x002AA9A0
    {
        return element[nIndex];
    }

    void Add(T element);
    BOOL Contains(T value) const;
    void AddUnique(T element);
    int IndexOf(T element) const;
    int IndexOf(void* pValue, int (*pCompare)(void*, T)) const;
    void Insert(T element, int nIndex);
    void DelIndex(int nIndex);

    BOOL DerefContains(T value) const;

#ifndef NWSAREA_EXOARRAYLIST_REMOVE
    void Remove(T value)
    {
        int nIndex;
        for (nIndex = 0; nIndex < num; nIndex++)
        {
            if ((*this)[nIndex] == value)
                break;
        }
        if (nIndex == num)
            return;
        num--;
        for (; nIndex < num; nIndex++)
        {
            element[nIndex] = element[nIndex + 1];
        }
    }
#else
    void Remove(T value);
#endif

    void Allocate(int nSize)
    {
        T* pOld = element;

        array_size = nSize;
        element = new T[nSize];

        for (int i = 0; i < num; i++)
        {
            element[i] = pOld[i];
        }

        if (pOld != NULL)
        {
            delete[] pOld;
        }
    }

    void RemoveAll(BOOL bReleaseStorage = TRUE);


    void Pack()
    {
        Allocate(num);
    }

    T* element;
    int num;
    int array_size;
};

// PC 0x00405E10 GOG 0x00405DE0
template <class T> void CExoArrayList<T>::RemoveAll(BOOL bReleaseStorage)
{
    num = 0;
    if (bReleaseStorage)
    {
        ExoArrayListReleased(this);
        SetSize(0);
    }
}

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

template <class T> CExoArrayList<T>::~CExoArrayList()
{
    delete[] element;
    element = NULL;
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

template <class T> void CExoArrayList<T>::Add(T value)
{
    if (num == array_size)
    {
        Allocate(array_size != 0 ? array_size * 2 : EXOARRAYLIST_INITIAL_ALLOCATION);
    }
    element[num++] = value;
}

template <class T> void CExoArrayList<T>::AddUnique(T value)
{
    if (!Contains(value))
    {
        Add(value);
    }
}

template <class T> int CExoArrayList<T>::IndexOf(T value) const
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
// PC 0x00640890 GOG 0x006406F0
template <class T> int CExoArrayList<T>::IndexOf(void* pValue, int (*pCompare)(void*, T)) const
{
    if (pCompare == NULL)
        return -1;

    for (int i = 0; i < num; i++)
    {
        if (pCompare(pValue, element[i]))
            return i;
    }

    return -1;
}

template <class T> void CExoArrayList<T>::Insert(T value, int nIndex)
{
    int nCount = num;
    Add(value);
    for (; nCount > nIndex; nCount--)
    {
        element[nCount] = element[nCount - 1];
    }
    element[nIndex] = value;
}

template <class T> void CExoArrayList<T>::DelIndex(int nIndex)
{
    num--;
    for (; nIndex < num; nIndex++)
    {
        element[nIndex] = element[nIndex + 1];
    }
}

template <class T> BOOL CExoArrayList<T>::Contains(T value) const
{
    int nCount = 0;
    for (int i = 0; i < num; i++)
    {
        if (element[i] == value)
            nCount++;
    }
    return nCount;
}

// PC 0x00506110 GOG 0x004FE1F0 Xbox 0x001B5170
template <class T> BOOL CExoArrayList<T>::DerefContains(T value) const
{
    for (int i = 0; i < num; i++)
    {
        if (*element[i] == *value)
            return TRUE;
    }
    return FALSE;
}

template <class T> void CExoArrayList<T>::SetSize(int nSize)
{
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





template <class T> class CExoStaticArrayList : public CExoArrayList<T>
{
public:

    CExoStaticArrayList(BOOL bStatic = FALSE)
    {
        m_bStatic = bStatic;
    }

    BOOL m_bStatic;



    void Add(T value)
    {
        if (!m_bStatic)
        {
            CExoArrayList<T>::Add(value);
        }
    }
};

class CExoBase
{
public:
    CExoBase();
    ~CExoBase();
#ifdef _XBOX
    BOOL GetDirectoryList(CExoArrayList<CExoString>* pList,
                          const CExoString& sPath, unsigned short nResType,
                          BOOL bDirectories, int nSortMode);
#else
    void GetDirectoryList(CExoArrayList<CExoString>* pList,
                          const CExoString& sPath, unsigned short nResType,
                          BOOL bDirectories, int nSortMode);
#endif
    int GetDirectorySize(const CExoString& sPath);
    int GetAugmentedDirectoryList(CExoArrayList<CFileInfo>* pList, const CExoString& sDir, unsigned short nResType, BOOL bSorted = FALSE);
    const CExoString& GetResourceExtension(RESTYPE resourceType);
    unsigned short GetResTypeFromExtension(const CExoString& extension);
    void LoadAliases(const CExoString& sFile);
    void ShutDown();
    void SpawnExternalApplication(const CExoString& sApplication,
                                  const CExoString& sCommandLine,
                                  BOOL bQuit);
    int WcsToMbs(char* sDest, const wchar_t* sSource, unsigned long nLength);
    BOOL CheckForCD();

    CExoIni* m_pcExoIni;
    CExoTimers* m_pcExoTimers;
    CExoDebug* m_pcExoDebug;
    CExoAliasList* m_pcExoAliasList;
    CExoRand* m_pExoRand;
    CExoBaseInternal* m_pcExoBaseInternal;
};

extern CExoBase* g_pExoBase;



#ifdef _DEBUG
#define EXOLOG g_pExoBase->m_pcExoDebug->Log
#else
#define EXOLOG g_pExoBase->m_pcExoDebug->NoLog
#endif




class CExoBaseInternal
{
public:
    CExoBaseInternal();
    ~CExoBaseInternal();
    BOOL GetDirectoryList(CExoArrayList<CExoString>* pList,
                          const CExoString& sDir, unsigned short nResType,
                          BOOL bDirectories = FALSE, int nSortMode = 1);
    void AddAlias(const CExoString& sFile, const CExoString& sAlias,
                  const CExoString& sDefault, const CExoString& sXboxDefault);
    int GetDirectorySize(const CExoString& sPath);
    const CExoString& GetResourceExtension(RESTYPE resourceType);
    unsigned short GetResTypeFromExtension(const CExoString& extension);
    void LoadAliases(const CExoString& sFile);
    void ShutDown();
    void SpawnExternalApplication(const CExoString& sApplication,
                                  const CExoString& sCommandLine,
                                  BOOL bQuit);
    int WcsToMbs(char* sDest, const wchar_t* sSource, unsigned long nLength);
    BOOL CheckForCD();
    int GetAugmentedDirectoryList(CExoArrayList<CFileInfo>* pList,
                                  const CExoString& sDir,
                                  unsigned short nResType, BOOL bSorted = TRUE);

    int m_nResTypes;
    unsigned short* m_pResourceTypes;
    CExoString* m_psResTypeNames;

private:
    void CreateResourceExtensionTable();
};


class CExoCriticalSectionInternal
{
public:
    CExoCriticalSectionInternal();
    ~CExoCriticalSectionInternal();
    void EnterCriticalSection();
    void LeaveCriticalSection();

    CRITICAL_SECTION m_CriticalSection;
};

class CExoFile;
class CExoString;

class CExoDebugInternal
{
public:
    CExoDebugInternal();
    ~CExoDebugInternal();
    void CloseLogFiles();
    void FlushScriptLogFile();
    void FlushErrorFile();
    void FlushLogFile();
    void FlushResourcesLogFile();
    void FlushSoundLogFile();
    void FlushResourceTrackingFile();
    void FlushVOTestFile();
    CExoFile* OpenLogFile(const CExoString& path, CExoString name);
    void OpenLogFiles(const CExoString& path);
    void Assert(int line, char* file, const char* message = NULL);
    void InitializeWarningFile();
    void InitializeAssertFile();
    void Warning(int line, char* file, const char* message);
    void WriteToErrorFile(const CExoString& text);
    void WriteToLogFile(const CExoString& text);
    void WriteToResourcesLogFile(const CExoString& text);
    void WriteToSoundLogFile(const CExoString& text);
    void WriteToResourceTrackingFile(const CExoString& text);
    void WriteToVOTestFile(const CExoString& text);
    void WriteResourceToScreen(const CExoString& text, int nColumn, int nRow, float fDuration);
    void GetCurrentTimestamp(CExoString& timestamp);
    void WriteToScriptLogFile(const CExoString& text);

    BOOL m_bFilesOpen;
    CExoFile* m_pLogFile;
    CExoFile* m_pScriptLogFile;
    CExoFile* m_pAuxiliaryLogFileOne;
    CExoFile* m_pAuxiliaryLogFileTwo;
    CExoFile* m_pAuxiliaryLogFileThree;
    CExoFile* m_pAuxiliaryLogFileFour;
#ifndef _XBOX
    CExoFile* m_pAuxiliaryLogFileFive;
#endif
};

class CExoString;

class CExoRandInternal
{
public:
    static const unsigned short BUFFER_SIZE = 128;

    CExoRandInternal();

    ~CExoRandInternal();
    unsigned long Rand();
    void Add(unsigned char* pData, int nLength);
    void GenSeed();
    CExoString GetString(unsigned short nLength);
    void ReSeed(unsigned long nSeed0, unsigned long nSeed1,
                unsigned long nSeed2, unsigned long nSeed3);
    void SignalEvent();
    void SignalEvent(unsigned long nEvent);

    unsigned long m_anState[4];
    unsigned long m_anMask[4];
    unsigned long m_anRightShift[4];
    unsigned long m_anWidth[4];
    unsigned long m_anLeftShift[4];
    unsigned long m_anFeedbackShift[4];
    unsigned long m_nCurrentSeed;
    unsigned char* m_pBuffer;
    unsigned short m_nBufferLength;

#ifdef _XBOX



    union
    {
        struct
        {
            unsigned long nLow;
            long nHigh;
        };
        __int64 nCount;
    } m_aClockSamples[4];
#else
    struct
    {
        unsigned long nLow;
        long nHigh;
    } m_aClockSamples[4];
#endif

    unsigned long m_nTickCount;
};

class CExoTimersInternal
{
public:
    CExoTimersInternal();
    ~CExoTimersInternal();
    unsigned long GetLowResolutionTimer();
    unsigned __int64 GetHighResolutionTimer();

    BOOL m_bHighResolution;
    BOOL m_bLowFrequency;
    __int64 m_nFrequency;
    __int64 m_nFrequencyMHz;
    double m_dMicrosecondsPerTick;
};




class CExoMoviePlayerInternal;

class CExoMoviePlayer
{
public:
    CExoMoviePlayer();
    ~CExoMoviePlayer();
    void PauseMovie();
    void UnpauseMovie();
    void ClearMovies();
    int RenderFrame(int nWait);
    BOOL StartMovie(const CExoString& sMovie);
    void StopMovie();

#ifdef _XBOX
    void CancelMovie();
    BOOL IsMoviePlaying();
    int PlayMoviesAsync(const CExoArrayList<CExoString>& lstMovies, int nMode);
    void ShowFadePanel();
    void HideFadePanel(BOOL bWait);
    void SetFadeMsg(unsigned long nStrRef);
    int Initialize(void* pParam);
#else
    int CancelMovie(int nResult, BOOL bForce);
    BOOL IsMoviePlaying();
    BOOL PlayMoviesAsync(const CExoArrayList<CExoString>& lstMovies, int nMode,
                         const CExoArrayList<int>* lstSkippable);
    void ShowFadePanel();
    void HideFadePanel();
    int GetNumberOfMoviesToPlay();
    BOOL RestartMoviesAsync();
    HWND GetMovieWindow();
    void WindowsPosChanged();
    void WindowsPosChanging(long lParam);
    int Initialize(void* pParam);
#endif

    CExoMoviePlayerInternal* m_pcExoMoviePlayerInternal;
};



class CExoSoundSourceInternal;
class CExoSoundInternal;
class CResRef;

class Vector;


class CExoSoundSource
{
public:
    CExoSoundSource(const CResRef& cResRef);
    CExoSoundSource();
    virtual ~CExoSoundSource();

    BOOL IsHardwarePlayingSoundPleaseDontUseThis();
    void SetLooping(BOOL bLooping);
    void SetVolume(unsigned char nVolume);
    void Set3D(BOOL b3D);
    void SetPriorityGroup(unsigned char nGroup);
    void SetPosition(const Vector& vPosition, float fRadius = 0.0f);
    void GetDistance(float* pfMinDistance, float* pfMaxDistance);
    float GetPitchVariance();
    Vector GetPosition();
    int Play();
    void Stop();
    BOOL SetFixedVariance(float fVariance);
    void SetPitchVariance(float fVariance);
    CExoSoundSourceInternal* SetDistance(float fMinDistance,
                                         float fMaxDistance);
    void SetResRef(const CResRef& cResRef, BOOL bRequest = TRUE);
    BOOL GetLooping();
    float GetFixedVariance();
    BOOL Get3D();
    BOOL Request();
    void CancelRequest();

    CExoSoundSourceInternal* m_pcExoSoundSourceInternal;
};



#define EXOSOUND_PRIORITY_SOUND_OBJECT_2D 21
#define EXOSOUND_PRIORITY_SOUND_OBJECT_3D 22
#define EXOSOUND_PRIORITY_STREAMING_SOUND_OBJECT_2D 4
#define EXOSOUND_PRIORITY_STREAMING_SOUND_OBJECT_3D 5

class CExoSound
{
public:

    enum EAXMode { EAX_MODE_DISABLED = 0, EAX_MODE_DEFAULT = 3 };



    enum SoundType { SOUND_TYPE_GUI = 11 };



    enum PriorityGroup
    {

        PRIORITY_GROUP_GUI = 11,

        PRIORITY_GROUP_CHAT_SOUND = 10,

        PRIORITY_GROUP_VISUAL_EFFECT = 13,

        PRIORITY_GROUP_PROJECTILE = 14,

        PRIORITY_GROUP_WEAPON_SWING = 15,
        PRIORITY_GROUP_LARGE_CREATURE_FOOTSTEP = 18,
        PRIORITY_GROUP_PLAYER_FOOTSTEP = 19,
        PRIORITY_GROUP_CREATURE_FOOTSTEP = 20,

        PRIORITY_GROUP_POWERED_ITEM = 21,

        PRIORITY_GROUP_DOOR = 22,
        PRIORITY_GROUP_ACTION_ANIMATION = 22,

        PRIORITY_GROUP_PLACEABLE = 22,


        PRIORITY_GROUP_TRIGGER = 22,

        PRIORITY_GROUP_DEFAULT = 23
    };
    CExoSound(unsigned char n2DVoices, unsigned char n3DVoices, int nEAXMode,
              BOOL bA3D);
#ifdef _XBOX


    CExoSound(unsigned char n2DVoices, unsigned char n3DVoices, const CExoString& s3DProvider);

    void SetRollOffFactor(float fFactor);
    void SetSpeakerType(char nSpeakerType);
    void EnableEnvironmentEffects(BOOL bEnabled);
    void SetEnvironmentEffectLevel(float fLevel);
#endif
    ~CExoSound();
    int Play3DOneShotSound(const CResRef& cResRef, Vector vPosition,
                           float fRadius, unsigned char nGroup,
                           unsigned long nOneShotDelay, unsigned char nVolume, float fFixedVariance,
                           float fPitchVariance);
    int GetBestEAXAvailable();
    float GetEnvironmentEffectLevel();
    void SetMusicVolume(float fVolume, BOOL bFade);
    void SetDialogVolume(float fVolume);
    void EnableHardwareSound(BOOL bEnabled);
    BOOL GetHardwareSoundEnabled();
    BOOL GetStreamingEnvironmentEffectsEnabled();
    BOOL GetNonStreamingEnvironmentEffectsEnabled();
    void SetDisplayOcclusionInfo(int nDisplay);
    int GetDisplayOcclusionInfo();
    BOOL RemoveAllSounds();
    void SetEAX(int nEAXMode);
    char GetSpeakerType();


    float GetMusicVolume();
    float GetSoundEffectVolume();
    float GetDialogVolume();
    void SetSoundEffectVolume(float fVolume);
    void ReInitialize(int nEAXMode, BOOL bA3D);
    int GetEAX();
    int GetSoundMode();
    void SetSoundMode(int nMode, BOOL bMovie = FALSE);
    void ResumeAllStreamingMusicForMovie();
    void Render();
    void SetListenerOrientation(const Vector& vOrientation, const Vector& vUp);
    void SetListenerPosition(const Vector& vPosition);
    int PlayOneShotSound(const CResRef& cResRef, unsigned char nType,
                         unsigned long nOneShotDelay, unsigned char nVolume,
                         float fFixedVariance, float fPitchVariance);
    void StopAllOneShots();
    void Set2D3DBias(float fBias);
    float Get2D3DBias();
    void Test2D3DBias();
    unsigned char GetNumber2DVoices();
    unsigned char GetNumber3DVoices();
    void SetEnvironment(unsigned char nEnvironment);
    void GetListenerPosition(Vector* pPosition);
    CExoSoundInternal* EnableStreamingEnvironmentEffects(BOOL bEnabled);
    CExoSoundInternal* EnableNonStreamingEnvironmentEffects(BOOL bEnabled);
    CExoSoundInternal* SetDesiredEnvironment(int nEnvironment);
    CExoSoundInternal* SetDesiredAmbientScale(float fScale);
    void GetPriorityGroupDistance(int nPriorityGroup, float* pfMaxDistance,
                                  float* pfMinDistance);
    BOOL GetLostFocusPaused();

    CExoSoundInternal* m_pcExoSoundInternal;

    static const int CEXOSOUND_MODE_LOSTFOCUS;
    static const int CEXOSOUND_MODE_GAINFOCUS;
    static const int CEXOSOUND_MODE_GENERIC;
    static const int CEXOSOUND_MODE_NORMAL;
    static const int CEXOSOUND_MODE_PAUSED;
    static const int CEXOSOUND_MODE_FADEOUT;
    static const int CEXOSOUND_MODE_FADEIN;
    static const int CEXOSOUND_MODE_MUTE;
    static const int CEXOSOUND_MODE_PAUSE;
    static const int CEXOSOUND_MODE_PAUSE_ALL;
    static const int CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC;
    static const unsigned char CMAX_VOLUME;
};

extern CExoSound* g_pExoSound;


class CExoStreamingSoundSourceInternal;
class Vector;

class CExoStreamingSoundSource
{
public:


    enum PriorityGroup
    {
        PRIORITY_GROUP_STINGER = 1,

        PRIORITY_GROUP_MUSIC = 2,

        PRIORITY_GROUP_PLAYER_VOICE = 8,
        PRIORITY_GROUP_PARTY_VOICE = 9,
        PRIORITY_GROUP_CREATURE_VOICE = 17,
        PRIORITY_GROUP_LARGE_CREATURE_VOICE = 16,


        PRIORITY_GROUP_DIALOG_AMBIENT = 4,


        PRIORITY_GROUP_DIALOG_VOICE = 9
    };

    CExoStreamingSoundSource(BOOL bReservedStream = FALSE);
    ~CExoStreamingSoundSource();

    BOOL IsPlaying();
    BOOL IsDone();
    BOOL GetHasStartedStreaming();
    BOOL GetPlayFailed();
    BOOL GetLooping();
    BOOL Play(const CResRef& cResRef, unsigned short nResourceType, BOOL bLooping,
              BOOL b3D, BOOL bReverb);
    void Pause();
    void Resume();
    void SetLooping(BOOL bLooping);
    void SetVolume(unsigned char nVolume);
    unsigned char GetVolume();
    void Stop(BOOL bCloseStream = FALSE);
    void FadeAndStop(unsigned long nFadeTime);
    void SetStreamingMusicForMovie(BOOL bStreamingMusicForMovie);
    void SetPriorityGroup(unsigned char nGroup);
    unsigned char GetPriorityGroup();
    void SetReverbEnabled(BOOL bEnabled);
    CResRef GetFilePlaying();
#ifdef _XBOX
    BOOL GetStreamingMusicForMovie();


    void Set3D(BOOL b3D);
    void SetDistance(float fMinDistance, float fMaxDistance);
    void SetPitchVariance(float fVariance);
    void SetFixedVariance(float fVariance);
#else
    CExoStreamingSoundSourceInternal* Set3D(BOOL b3D);
#endif
    BOOL Get3D();
#ifndef _XBOX
    CExoStreamingSoundSourceInternal* SetDistance(float fMinDistance,
                                                  float fMaxDistance);
#endif
    void SetPosition(const Vector& vPosition);

    CExoStreamingSoundSourceInternal* m_pcExoStreamingSoundSourceInternal;
};

void GetGameVersionInfo();
extern bool g_bExtendedResourceTracking;
extern HWND g_hMovieWnd;

#endif
