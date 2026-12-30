#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::~CExoLinkedList
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654A40
CExoLinkedList::~CExoLinkedList()
{
    CExoLinkedListNode* pNode = m_pHead;
    while (pNode)
    {
        CExoLinkedListNode* pDelete = pNode;
        pNode = pNode->m_pNext;
        delete pDelete;
    }
}

///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::AddHead
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654A60
CExoLinkedListNode* CExoLinkedList::AddHead(void* pData)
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

///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::AddTail
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654AB0
CExoLinkedListNode* CExoLinkedList::AddTail(void* pData)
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

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::AddAfter
///////////////////////////////////////////////////////////////////////////////
// Dead code: not in the PC executable
CExoLinkedListNode* CExoLinkedList::AddAfter(void* pData, CExoLinkedListNode* pPosition)
{
    if (!pPosition)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoLinkedList::AddAfter() Position parameter is NULL");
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

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::AddBefore
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654B00
CExoLinkedListNode* CExoLinkedList::AddBefore(void* pData, CExoLinkedListNode* pPosition)
{
    if (!pPosition)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoLinkedList::AddBefore() Position parameter is NULL");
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

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::GetAtPos
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654B90
void* CExoLinkedList::GetAtPos(CExoLinkedListNode* pPosition)
{
    if (!pPosition)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoLinkedList::GetAtPos() Position paramter is NULL");
        return NULL;
    }
    return pPosition->m_pData;
}

//
//
//
//

///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::GetNext
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654BC0
void* CExoLinkedList::GetNext(CExoLinkedListNode*& pPosition) const
{
    if (!pPosition)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoLinkedList::GetNext() Position paramter is NULL");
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

//
//
//
//

///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::GetPrev
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654C00
void* CExoLinkedList::GetPrev(CExoLinkedListNode*& pPosition)
{
    if (!pPosition)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoLinkedList::GetPreviousg() Position paramter is NULL");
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

//
//
//
//

///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::Remove
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654C40
void* CExoLinkedList::Remove(CExoLinkedListNode* pPosition)
{
    if (!pPosition)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoLinkedList::Remove() Position paramter is NULL");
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

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::RemoveHead
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654CB0
void* CExoLinkedList::RemoveHead()
{
    CExoLinkedListNode* pNode = m_pHead;
    if (!pNode)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoLinkedList::RemoveHead() Removing from empty List");
        return NULL;
    }
    void* pData = pNode->m_pData;
    m_pHead = pNode->m_pNext;
    if (!m_pHead)
        m_pTail = m_pHead;
    else
        m_pHead->m_pPrev = NULL;
    delete pNode;
    m_nCount--;
    return pData;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
// CExoLinkedList::RemoveTail
///////////////////////////////////////////////////////////////////////////////
// Dead code: not in the PC executable
void* CExoLinkedList::RemoveTail()
{
    CExoLinkedListNode* pNode = m_pTail;
    if (!pNode)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoLinkedList::RemoveTail() Removing from empty List");
        return NULL;
    }
    void* pData = pNode->m_pData;
    m_pTail = pNode->m_pPrev;
    if (!m_pTail)
        m_pHead = m_pTail;
    else
        m_pTail->m_pNext = NULL;
    delete pNode;
    m_nCount--;
    return pData;
}
