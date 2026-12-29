#include "fastmemman.h"
#include <string.h>

// PC 0x00403360
CFastMemoryManager::CFastMemoryManager()
{
    m_pPages = NULL;
    m_pCurrentPage = NULL;
    m_nAllocatedPages = 0;
}

// PC 0x00665910
void CFastMemoryManager::Clear()
{
    if (m_pCurrentPage != NULL)
    {
        int nPages = m_pCurrentPage - m_pPages;

        for (int nPage = 0; nPage <= nPages; nPage++)
        {
            delete[] m_pPages[nPage].m_pData;
        }

        delete[] m_pPages;
        m_pPages = NULL;
        m_nAllocatedPages = 0;
        m_pCurrentPage = NULL;
    }
}

void* CFastMemoryManager::Malloc(int nSize)
{
    if (m_pCurrentPage == NULL || m_pCurrentPage->m_nUsed + nSize > m_pCurrentPage->m_nSize)
    {
        if (!AllocatePage(nSize))
        {
            return NULL;
        }
    }

    char* pMemory = m_pCurrentPage->m_pData + m_pCurrentPage->m_nUsed;
    m_pCurrentPage->m_nUsed += nSize;
    return pMemory;
}

// PC 0x00665970
bool CFastMemoryManager::AllocatePage(int nSize)
{
    int nPageSize = nSize;

    if (nSize <= FASTMEMMAN_MIN_PAGE_SIZE)
    {
        nPageSize = FASTMEMMAN_MIN_PAGE_SIZE;
    }

    char* pData = new char[nPageSize];

    if (pData == NULL)
    {
        return false;
    }

    int nPage;

    if (m_pPages == NULL)
    {
        nPage = -1;
    }
    else
    {
        nPage = m_pCurrentPage - m_pPages;
    }

    if (nPage + 1 >= m_nAllocatedPages)
    {
        int nAllocatedPages;

        if (m_nAllocatedPages == 0)
        {
            nAllocatedPages = FASTMEMMAN_INITIAL_PAGES;
        }
        else
        {
            nAllocatedPages = m_nAllocatedPages * 2;
        }
        CFastMemoryPage* pPages = new CFastMemoryPage[nAllocatedPages];

        if (pPages == NULL)
        {
            delete[] pData;
            return false;
        }

        memcpy(pPages, m_pPages, (nPage + 1) * sizeof(CFastMemoryPage));
        delete[] m_pPages;
        m_nAllocatedPages = nAllocatedPages;
        m_pPages = pPages;
    }

    m_pCurrentPage = &m_pPages[nPage + 1];
    m_pCurrentPage->m_pData = pData;
    m_pCurrentPage->m_nSize = nPageSize;
    m_pCurrentPage->m_nUsed = 0;

    return true;
}

// PC 0x00665A90
CFastMemoryManager::~CFastMemoryManager()
{
    Clear();
}

void* CFastMemoryManager::Realloc(void* pMemory, int nSize)
{
    void* pNewMemory = Malloc(nSize);

    if (pNewMemory != NULL)
    {
        memcpy(pNewMemory, pMemory, nSize);
    }
    return pNewMemory;
}

void CFastMemoryManager::Free(void* pMemory)
{
}

// PC 0x00665AA0
char* CFastMemoryManager::Strdup(const char* szString)
{
    unsigned int nLength = strlen(szString) + 1;
    char* pString = (char*)Malloc(nLength);

    if (pString != NULL)
    {
        memcpy(pString, szString, nLength);
    }

    return pString;
}
