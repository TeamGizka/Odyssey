#ifndef FILENAMEALIASING_H
#define FILENAMEALIASING_H

#include "ECString.h"

class FileNameAliasing
{
public:
    FileNameAliasing();
    ~FileNameAliasing();

    void RemoveAllAliases();
    bool AddAlias(const ECBase::ECString& a_sAlias, const ECBase::ECString& a_sPath);
    bool RemoveAlias(const ECBase::ECString& a_sAlias);
    ECBase::ECString ResolveAlias(const ECBase::ECString& a_sFileName) const;
    const ECBase::ECString& GetAlias(const ECBase::ECString& a_sAlias) const;
    bool HasExtension(const ECBase::ECString& a_sFileName) const;
    ECBase::ECString GetResourceExtension(const unsigned int& a_nResType);

private:
    struct Alias
    {
        ECBase::ECString m_sAlias;
        ECBase::ECString m_sPath;
        Alias*           m_pNext;
    };

    Alias* m_pAliases;
};

#endif // FILENAMEALIASING_H
