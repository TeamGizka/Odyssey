#include "exobase.h"

inline CExoLinkedListNode::CExoLinkedListNode()
{
    m_pData = NULL;
    m_pNext = NULL;
    m_pPrev = NULL;
}
// PC 0x00635350 GOG 0x00635240 Xbox 0x00149900
CExoLinkedListInternal::CExoLinkedListInternal()
{
    m_pTail = NULL;
    m_pHead = NULL;
    m_nCount = 0;
}
// PC 0x00635360 GOG 0x00635250 Xbox 0x00149910
CExoLinkedListInternal::~CExoLinkedListInternal()
{
    CExoLinkedListNode* pNode = m_pHead;
    while (pNode)
    {
        CExoLinkedListNode* pDelete = pNode;
        pNode = pNode->m_pNext;
        delete pDelete;
    }
}

// Dead code: not in the PC executable
CExoLinkedListNode* CExoLinkedListInternal::AddAfter(
    void* pData, CExoLinkedListNode* pPosition)
{
    if (!pPosition)
    {
        g_pExoBase->m_pcExoDebug->Warning(
            147, "exolinkedlistinternal.cpp",
            "CExoLinkedListInternal::AddAfter() Position parameter is NULL");
        return NULL;
    }
    CExoLinkedListNode* pNode = new CExoLinkedListNode();
    pNode->m_pNext = pPosition->m_pNext;
    if (pPosition->m_pNext)
        pPosition->m_pNext->m_pPrev = pNode;
    pPosition->m_pNext = pNode;
    pNode->m_pPrev = pPosition;
    pNode->m_pData = pData;
    if (m_pTail == pPosition)
        m_pTail = pNode;
    if (!m_pHead)
        m_pHead = pNode;
    m_nCount++;
    return pNode;
}
// PC 0x00635380 GOG 0x00635270 Xbox 0x00149930
CExoLinkedListNode* CExoLinkedListInternal::AddBefore(
    void* pData, CExoLinkedListNode* pPosition)
{
    if (!pPosition)
    {
        g_pExoBase->m_pcExoDebug->Warning(
            191, "exolinkedlistinternal.cpp",
            "CExoLinkedListInternal::AddBefore() Position parameter is NULL");
        return NULL;
    }
    CExoLinkedListNode* pNode = new CExoLinkedListNode();
    pNode->m_pNext = pPosition;
    pNode->m_pPrev = pPosition->m_pPrev;
    if (pPosition->m_pPrev)
        pPosition->m_pPrev->m_pNext = pNode;
    pPosition->m_pPrev = pNode;
    pNode->m_pData = pData;
    if (!m_pTail)
        m_pTail = pNode;
    if (m_pHead == pPosition)
        m_pHead = pNode;
    m_nCount++;
    return pNode;
}
// PC 0x00635410 GOG 0x00635300 Xbox 0x001499C0
void* CExoLinkedListInternal::GetAtPos(CExoLinkedListNode* pPosition) const
{
    if (!pPosition)
    {
        g_pExoBase->m_pcExoDebug->Warning(
            236, "exolinkedlistinternal.cpp",
            "CExoLinkedListInternal::GetAtPos() Position paramter is NULL");
        return NULL;
    }
    return pPosition->m_pData;
}
// PC 0x00635440 GOG 0x00635330 Xbox 0x001499F0
void* CExoLinkedListInternal::GetNext(CExoLinkedListNode*& pPosition) const
{
    if (!pPosition)
    {
        g_pExoBase->m_pcExoDebug->Warning(
            255, "exolinkedlistinternal.cpp",
            "CExoLinkedListInternal::GetNext() Position paramter is NULL");
        return NULL;
    }
    CExoLinkedListNode* pNext = pPosition->m_pNext;
    if (!pNext)
    {
        pPosition = pNext;
        return NULL;
    }
    pPosition = pNext;
    return pNext->m_pData;
}
// PC 0x00635480 GOG 0x00635370 Xbox 0x00149A30
void* CExoLinkedListInternal::GetPrev(CExoLinkedListNode*& pPosition) const
{
    if (!pPosition)
    {
        g_pExoBase->m_pcExoDebug->Warning(
            281, "exolinkedlistinternal.cpp",
            "CExoLinkedListInternal::GetPreviousg() Position paramter is NULL");
        return NULL;
    }
    CExoLinkedListNode* pPrev = pPosition->m_pPrev;
    if (!pPrev)
    {
        pPosition = pPrev;
        return NULL;
    }
    pPosition = pPrev;
    return pPrev->m_pData;
}
// PC 0x006354C0 GOG 0x006353B0 Xbox 0x00149A70
void* CExoLinkedListInternal::Remove(CExoLinkedListNode* pPosition)
{
    if (!pPosition)
    {
        g_pExoBase->m_pcExoDebug->Warning(
            307, "exolinkedlistinternal.cpp",
            "CExoLinkedListInternal::Remove() Position paramter is NULL");
        return NULL;
    }
    CExoLinkedListNode* pPrev = pPosition->m_pPrev;
    CExoLinkedListNode* pNext = pPosition->m_pNext;
    void* pData = pPosition->m_pData;
    if (pPrev)
        pPrev->m_pNext = pNext;
    if (pNext)
        pNext->m_pPrev = pPrev;
    if (m_pTail == pPosition)
        m_pTail = pPosition->m_pPrev;
    if (m_pHead == pPosition)
        m_pHead = pPosition->m_pNext;
    delete pPosition;
    m_nCount--;
    return pData;
}
// PC 0x00635530 GOG 0x00635420 Xbox 0x00149AE0
void* CExoLinkedListInternal::RemoveHead()
{
    CExoLinkedListNode* pNode = m_pHead;
    if (!pNode)
    {
        g_pExoBase->m_pcExoDebug->Warning(
            357, "exolinkedlistinternal.cpp",
            "CExoLinkedListInternal::RemoveHead() Removing from empty List");
        return NULL;
    }
    void* pData = pNode->m_pData;
    m_pHead = pNode->m_pNext;
    if (!m_pHead)
        m_pTail = m_pHead;
    else
        m_pHead->m_pPrev = 0;
    delete pNode;
    m_nCount--;
    return pData;
}
// PC 0x00635590 GOG 0x00635480 Xbox 0x00149B40
void* CExoLinkedListInternal::RemoveTail()
{
    CExoLinkedListNode* pNode = m_pTail;
    if (!pNode)
    {
        g_pExoBase->m_pcExoDebug->Warning(
            395, "exolinkedlistinternal.cpp",
            "CExoLinkedListInternal::RemoveTail() Removing from empty List");
        return NULL;
    }
    void* pData = pNode->m_pData;
    m_pTail = pNode->m_pPrev;
    if (!m_pTail)
        m_pHead = m_pTail;
    else
        m_pTail->m_pNext = 0;
    delete pNode;
    m_nCount--;
    return pData;
}
// PC 0x006355F0 GOG 0x006354E0 Xbox 0x00149BA0
BOOL CExoLinkedListInternal::Contains(void* pData) const
{
    CExoLinkedListNode* pNode = m_pHead;
    while (pNode)
    {
        if (pNode->m_pData == pData)
            return TRUE;
        pNode = pNode->m_pNext;
    }
    return FALSE;
}
// PC 0x00635620 GOG 0x00635510 Xbox 0x00149BD0
CExoLinkedListNode* CExoLinkedListInternal::AddHead(void* pData)
{
    CExoLinkedListNode* pNode = new CExoLinkedListNode();
    pNode->m_pNext = m_pHead;
    pNode->m_pPrev = NULL;
    if (m_pHead)
        m_pHead->m_pPrev = pNode;
    m_pHead = pNode;
    pNode->m_pData = pData;
    if (!m_pTail)
        m_pTail = pNode;
    m_nCount++;
    return pNode;
}
// PC 0x00635670 GOG 0x00635560 Xbox 0x00149C20
CExoLinkedListNode* CExoLinkedListInternal::AddTail(void* pData)
{
    CExoLinkedListNode* pNode = new CExoLinkedListNode();
    pNode->m_pPrev = m_pTail;
    pNode->m_pNext = NULL;
    if (m_pTail)
        m_pTail->m_pNext = pNode;
    m_pTail = pNode;
    pNode->m_pData = pData;
    if (!m_pHead)
        m_pHead = pNode;
    m_nCount++;
    return pNode;
}
