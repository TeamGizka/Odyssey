#ifndef TLKTABLE_H
#define TLKTABLE_H

#include <vector>
#include "BaseClasses/ECString.h"
#include "Messages/Observable.h"

class CTlkFile;

class CTlkTable : public Messages::MessageObserver
{
public:
    struct STlkFileEntry
    {
        CTlkFile*    m_pFile;
        int          m_nContentPackage;
        int          m_nPriority;
    };

    CTlkTable();
    CTlkTable(const CTlkTable& a_Other);
    virtual ~CTlkTable();

    bool Fetch(unsigned int nStrRef, ECBase::ECString& sResult, unsigned char nGender)
    {
        m_nCurGender = nGender;
        return FetchInternal(nStrRef, sResult, false);
    }
    bool FetchInternal(unsigned int nStrRef, ECBase::ECString& sResult, bool bParseTokens);

    unsigned char              m_nCurGender;
    int                        m_nLanguage;
    std::vector<STlkFileEntry> m_aFiles;
};

extern CTlkTable* g_pTlkTable;

#endif // TLKTABLE_H
