#ifndef ECINDEXEDSTRING_H
#define ECINDEXEDSTRING_H

#include "ECString.h"

namespace ECBase
{

class ECIndexedStringTable;

class ECIndexedString
{
public:
    ECIndexedString(ECIndexedStringTable* a_pTable, int a_nIndex) : m_pTable(a_pTable), m_nIndex(a_nIndex) {}
    ECIndexedString(ECIndexedStringTable* a_pTable, const ECString& a_sString, int a_nMode);

    ECIndexedStringTable* m_pTable;
    int                   m_nIndex;
};

}

#endif // ECINDEXEDSTRING_H
