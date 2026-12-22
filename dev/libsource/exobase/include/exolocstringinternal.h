#ifndef EXOLOCSTRINGINTERNAL_H
#define EXOLOCSTRINGINTERNAL_H

#include "exobase.h"

class CExoLocString;

struct ExoLocString_st
{
    int m_nID;
    CExoString m_sString;
};

class CExoLocStringInternal
{
public:
    CExoLocStringInternal();
    ~CExoLocStringInternal();

    BOOL Assign(CExoLocStringInternal* pInternal);
    void ClearLocString();
    BOOL GetString(unsigned long nIndex, int* pnID, CExoString* psString) const;
    BOOL GetString(int nID, CExoString* psString) const;
    int GetStringLength(unsigned long nIndex) const;
    BOOL AddString(int nID, const CExoString& sString);
    void RemoveString(int nID);
    int Compare(const CExoLocString& lsString) const;
    
    mutable CExoLinkedList<ExoLocString_st> m_lstStrings;
    int m_nCount;
    BOOL m_bFetched;
};

#endif
