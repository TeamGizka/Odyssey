#ifndef RESNAME_H
#define RESNAME_H

#include "../BaseClasses/ECString.h"

typedef int BOOL;

class CResRef
{
public:
    enum
    {
        RESREF_LENGTH = 32
    };

    CResRef();
    CResRef(const void* pData, unsigned char nLength);
    CResRef(const char* pName);
    CResRef(const wchar_t* pName);
    CResRef(const ECBase::ECString& sName);

    void GetString(ECBase::ECString& sValue) const;
    char* GetResRef();
    char* GetResRefStr() const;
    BOOL IsValid() const;
    unsigned char GetLength() const;

    BOOL operator!=(const char* pName) const;
    BOOL operator==(const CResRef& cResRef) const;
    BOOL operator!=(const CResRef& cResRef) const;
    CResRef operator=(const CResRef& cResRef);
    CResRef operator=(const char* pName);
    CResRef operator=(const wchar_t* pName);
    CResRef operator=(const ECBase::ECString& sName);

    mutable char m_resRefLowerCase[RESREF_LENGTH + 1];
    char m_resRef[RESREF_LENGTH];
};

#endif // RESNAME_H
