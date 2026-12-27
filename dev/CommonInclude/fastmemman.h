#ifndef _FASTMEMMAN_H_
#define _FASTMEMMAN_H_

#include <stddef.h>

// The smallest page the manager takes from the heap.
#define FASTMEMMAN_MIN_PAGE_SIZE 1024
#define FASTMEMMAN_INITIAL_PAGES 8

struct CFastMemoryPage
{
    char* m_pData;
    int m_nUsed;
    int m_nSize;
};

// Hands out memory from large pages and frees it all at once.
class CFastMemoryManager
{
public:
    CFastMemoryManager();
    ~CFastMemoryManager();

    void* Malloc(int nSize)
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

    void Free(void* pMemory);
    void Clear();
    char* Strdup(const char* szString);
    bool AllocatePage(int nSize);
    void* Realloc(void*, int);

    CFastMemoryPage* m_pPages;
    CFastMemoryPage* m_pCurrentPage;
    int m_nAllocatedPages;
};

#endif
