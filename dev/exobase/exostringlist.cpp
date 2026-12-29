///////////////////////////////////////////////////////////////////////////////
//  exostringlist.cpp
//
//  A list of strings that keeps itself sorted.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "exobase.h"

void CExoStringList::AddSorted(CExoString* pString)
{
    BOOL bDone = FALSE;
    int nHigh = 0;
    int nLow = 0;
    int nCompare = 0;
    int nMid;
    int nDirection;

    if (m_nCount > 0)
    {
        nCompare = strcmp(pString->CStr(), m_pStrings[0]->CStr());
        if (nCompare < 0)
        {
            Introduce(pString, 0);
            bDone = TRUE;
        }
        else if (nCompare == 0)
        {
            if (m_nDuplicateMode == 0)
            {
                Introduce(pString, 0);
            }
            else if (m_nDuplicateMode == 2)
            {
                MessageBox(NULL, "Duplicate string detected.",
                           "Error: ExoStringList", MB_OKCANCEL);
            }
            bDone = TRUE;
        }
    }
    if (!bDone && m_nCount > 0)
    {
        nHigh = m_nCount - 1;
        nCompare = strcmp(pString->CStr(), m_pStrings[m_nCount - 1]->CStr());
        if (nCompare > 0)
        {
            Introduce(pString, m_nCount);
            bDone = TRUE;
        }
        else if (nCompare == 0)
        {
            if (m_nDuplicateMode == 0)
            {
                Introduce(pString, m_nCount);
            }
            else if (m_nDuplicateMode == 2)
            {
                MessageBox(NULL, "Duplicate string detected.",
                           "Error: ExoStringList", MB_OKCANCEL);
            }
            bDone = TRUE;
        }
    }

    nDirection = m_nCount / 2;
    nMid = nDirection;
    while (!bDone && nHigh - nLow > 1)
    {
        nCompare = strcmp(pString->CStr(), m_pStrings[nMid]->CStr());
        if (nCompare < 0)
        {
            nHigh = nMid;
            nDirection = -1;
        }
        else if (nCompare > 0)
        {
            nLow = nMid;
            nDirection = 1;
        }
        else
        {
            if (m_nDuplicateMode == 0)
            {
                Introduce(pString, nMid);
            }
            else if (m_nDuplicateMode == 2)
            {
                MessageBox(NULL, "Duplicate string detected.",
                           "Error: ExoStringList", MB_OKCANCEL);
            }
            bDone = TRUE;
        }
        nDirection *= (nHigh - nLow) / 2;
        nMid += nDirection;
    }
    if (!bDone)
    {
        if (nCompare <= 0)
        {
            Introduce(pString, nMid);
        }
        else
        {
            Introduce(pString, nMid + 1);
        }
    }
}

void CExoStringList::Introduce(CExoString* pString, int nPosition)
{
    EXOASSERT(nPosition <= m_nCount);

    int nNewSize = m_nSize;
    int i;

    if (m_nCount >= nNewSize)
    {
        nNewSize += 5;
    }
    if (nNewSize > m_nSize)
    {
        CExoString** pNewStrings =
            (CExoString**)calloc(nNewSize, sizeof(CExoString*));
        for (i = 0; i < m_nSize; i++)
        {
            pNewStrings[i] = m_pStrings[i];
        }
        free(m_pStrings);
        m_pStrings = pNewStrings;
    }

    EXOASSERT(m_nCount < nNewSize);

    for (i = m_nCount; i > nPosition; i--)
    {
        m_pStrings[i] = m_pStrings[i - 1];
    }
    m_pStrings[nPosition] = pString;
    m_nSize = nNewSize;
    m_nCount++;
}

CExoStringList::CExoStringList()
{
    m_pStrings = NULL;
    m_nCount = 0;
    m_nDuplicateMode = 0;
    m_nSorted = 0;
    m_nSize = 0;
}

CExoStringList::CExoStringList(int nSortMode, int nDuplicateMode, int nSize)
{
    EXOASSERT(nSize > 0);

    m_pStrings = (CExoString**)calloc(nSize, sizeof(CExoString*));
    m_nCount = 0;
    m_nDuplicateMode = nDuplicateMode;
    m_nSorted = nSortMode;
    m_nSize = nSize;
}

CExoStringList::CExoStringList(CExoStringList* pList)
{
    if (pList != NULL)
    {
        int nCount = pList->m_nCount;
        m_nDuplicateMode = pList->m_nDuplicateMode;
        m_nSorted = pList->m_nSorted;
        m_nSize = pList->m_nSize;

        m_pStrings = (CExoString**)calloc(m_nSize, sizeof(CExoString*));
        m_nCount = nCount;
        for (int i = 0; i < nCount; i++)
        {
            CExoString* pString = new CExoString();
            *pString = *(*pList)[i];
            m_pStrings[i] = pString;
        }
    }
    else
    {
        m_nCount = 0;
        m_pStrings = NULL;
        m_nSorted = 0;
        m_nDuplicateMode = 0;
        m_nSize = 0;
    }
}

CExoString* CExoStringList::operator[](int nIndex)
{
    EXOASSERT(nIndex < m_nCount);

    return m_pStrings[nIndex];
}

CExoStringList::~CExoStringList()
{
    if (m_pStrings)
    {
        for (int i = 0; i < m_nCount; i++)
        {
            if (m_pStrings[i])
            {
                delete m_pStrings[i];
            }
        }
        free(m_pStrings);
    }
}

void CExoStringList::Add(CExoString* pString)
{
    int nCount = m_nCount;
    BOOL bAdd = TRUE;

    if (m_nSorted == 0)
    {
        AddSorted(pString);
        return;
    }

    if (m_nDuplicateMode == 1)
    {
        for (int i = 0; i < m_nCount; i++)
        {
            if (strcmp(pString->CStr(), m_pStrings[i]->CStr()) == 0)
            {
                i = m_nCount;
                bAdd = FALSE;
            }
        }
    }
    else if (m_nDuplicateMode == 2)
    {
        MessageBox(NULL, "Duplicate string found.", "Error: ExoStringList",
                   MB_OKCANCEL);
        bAdd = FALSE;
    }

    if (bAdd)
    {
        Introduce(pString, nCount);
    }
}

void CExoStringList::Clear()
{
    for (int i = 0; i < m_nSize; i++)
    {
        if (m_pStrings[i])
        {
            delete m_pStrings[i];
            m_pStrings[i] = NULL;
        }
    }
    m_nCount = 0;
}

void CExoStringList::Delete(CExoString* pString)
{
    int nCount = m_nCount;
    EXOASSERT(pString != NULL);

    CExoString** pNewStrings =
        (CExoString**)calloc(m_nSize, sizeof(CExoString*));
    int i;

    if (pNewStrings)
    {
        for (i = 0; i < m_nCount; i++)
        {
            if (m_pStrings[i])
            {
                if (strcmp(pString->CStr(), m_pStrings[i]->CStr()) == 0)
                {
                    delete m_pStrings[i];
                    m_pStrings[i] = NULL;
                    nCount--;
                }
            }
        }

        int j = 0;
        for (i = 0; i < m_nSize; i++)
        {
            if (m_pStrings[i])
            {
                pNewStrings[j] = m_pStrings[i];
                j++;
            }
        }
    }

    m_nCount = nCount;
    free(m_pStrings);
    m_pStrings = pNewStrings;
}

CExoString* CExoStringList::GetString(int nIndex)
{
    EXOASSERT(nIndex < m_nCount);

    return m_pStrings[nIndex];
}

void CExoStringList::Insert(CExoString* pString, int nPosition)
{
    if (m_nSorted == 0)
    {
        MessageBox(NULL,
                   "Cannot call Insert directly on a sorted list.  Use Add instead.",
                   "Error: ExoStringList", MB_OKCANCEL);
        return;
    }
    Introduce(pString, nPosition);
}

CExoStringList* CExoStringList::Merge(CExoStringList* pList, int nSortMode,
                                      int nDuplicateMode)
{
    CExoStringList* pNewList =
        new CExoStringList(nSortMode, nDuplicateMode, m_nSize);
    int i;

    for (i = 0; i < m_nCount; i++)
    {
        pNewList->Add(new CExoString(m_pStrings[i]->CStr()));
    }

    if (pList != NULL)
    {
        for (i = 0; i < pList->GetCount(); i++)
        {
            pNewList->Add(new CExoString((*pList)[i]->CStr()));
        }
    }

    return pNewList;
}

void CExoStringList::Remove(int nIndex)
{
    EXOASSERT(nIndex < m_nCount);

    if (m_pStrings[nIndex])
    {
        delete m_pStrings[nIndex];
    }

    for (int i = nIndex; i < m_nCount - 1; i++)
    {
        m_pStrings[i] = m_pStrings[i + 1];
    }

    m_nCount--;
}

CExoStringList& CExoStringList::operator=(CExoStringList& cList)
{
    int i;

    if (this != NULL)
    {
        for (i = 0; i < m_nCount; i++)
        {
            if (m_pStrings[i])
            {
                delete m_pStrings[i];
            }
        }
        free(m_pStrings);

        m_nCount = cList.m_nCount;
        m_nSize = cList.m_nSize;
        m_nSorted = cList.m_nSorted;
        m_nDuplicateMode = cList.m_nDuplicateMode;

        m_pStrings = (CExoString**)calloc(m_nSize, sizeof(CExoString*));
        for (i = 0; i < m_nCount; i++)
        {
            m_pStrings[i] = new CExoString(cList[i]->CStr());
        }
    }

    return *this;
}
