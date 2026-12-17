#include "FileNameAliasing.h"

using ECBase::ECString;

// PC 0x004CA590
void FileNameAliasing::RemoveAllAliases()
{
    Alias* pAlias = m_pAliases;
    while (pAlias != NULL)
    {
        m_pAliases = pAlias->m_pNext;
        delete pAlias;
        pAlias = m_pAliases;
    }
    m_pAliases = NULL;
}

// PC 0x004CA610
FileNameAliasing::~FileNameAliasing()
{
    RemoveAllAliases();
}

// PC 0x004CA620
bool FileNameAliasing::AddAlias(const ECString& a_sAlias, const ECString& a_sPath)
{
    bool bResult = false;
    if (a_sAlias.size() > 0)
    {
        Alias* pAlias = m_pAliases;
        Alias* pPrevious = NULL;
        bool bFound = false;
        while (pAlias != NULL && !bFound)
        {
            if (pAlias->m_sAlias == a_sAlias)
            {
                bFound = true;
            }
            else if (pAlias->m_sAlias > a_sAlias)
            {
                break;
            }
            else
            {
                pPrevious = pAlias;
                pAlias = pAlias->m_pNext;
            }
        }
        if (!bFound)
        {
            Alias* pNewAlias = new Alias;
            pNewAlias->m_sAlias = a_sAlias;
            pNewAlias->m_sPath = a_sPath;
            pNewAlias->m_pNext = pAlias;
            if (pPrevious != NULL)
            {
                pPrevious->m_pNext = pNewAlias;
            }
            else
            {
                m_pAliases = pNewAlias;
            }
            bResult = true;
        }
    }
    return bResult;
}

// PC 0x004CA710
bool FileNameAliasing::RemoveAlias(const ECString& a_sAlias)
{
    bool bResult = false;
    if (a_sAlias.size() > 0)
    {
        Alias* pAlias = m_pAliases;
        Alias* pPrevious = NULL;
        while (pAlias != NULL)
        {
            if (pAlias->m_sAlias == a_sAlias)
            {
                if (pPrevious != NULL)
                {
                    pPrevious->m_pNext = pAlias->m_pNext;
                }
                else
                {
                    m_pAliases = pAlias->m_pNext;
                }
                delete pAlias;
                bResult = true;
                break;
            }
            pPrevious = pAlias;
            pAlias = pAlias->m_pNext;
        }
    }
    return bResult;
}

// PC 0x004CA780
ECString FileNameAliasing::ResolveAlias(const ECString& a_sFileName) const
{
    ECString sResult;
    if (a_sFileName.size() > 0)
    {
        int nColon = a_sFileName.Find(L':', 0);
        if (nColon >= 0)
        {
            Alias* pAlias = m_pAliases;
            ECString sAlias = a_sFileName.SubString(0, nColon);
            while (pAlias != NULL)
            {
                if (pAlias->m_sAlias == sAlias)
                {
                    break;
                }
                pAlias = pAlias->m_pNext;
            }
            if (pAlias != NULL)
            {
                sResult = pAlias->m_sPath;
            }
            else
            {
                sResult = sAlias;
                sResult += L":";
            }
            a_sFileName.SubString(nColon + 1, a_sFileName.size()).LowerCase(sAlias);
            sResult += sAlias;
        }
        else
        {
            sResult = a_sFileName;
        }
    }
    return sResult;
}

// PC 0x004CA8D0
const ECString& FileNameAliasing::GetAlias(const ECString& a_sAlias) const
{
    if (a_sAlias.size() > 0)
    {
        for (Alias* pAlias = m_pAliases; pAlias != NULL; pAlias = pAlias->m_pNext)
        {
            if (pAlias->m_sAlias == a_sAlias)
            {
                return pAlias->m_sPath;
            }
        }
    }
    return ECString::s_sEmptyString;
}

// PC 0x004CA910
bool FileNameAliasing::HasExtension(const ECString& a_sFileName) const
{
    unsigned int nSize = a_sFileName.size();
    if (nSize > 4)
    {
        unsigned int nPosition = nSize - 4;
        if (nPosition <= nSize && a_sFileName[nPosition] == L'.')
        {
            return true;
        }
    }
    return false;
}
