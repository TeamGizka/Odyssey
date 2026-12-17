#ifndef _EXOBASE_H_
#define _EXOBASE_H_

class CExoDebug
{
public:
    void Warning(int nLine, char* sFile, const char* sMessage);
};

class CExoBase
{
public:
    void* m_pReserved0;
    void* m_pReserved1;
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoLinkedListNode
{
public:
    CExoLinkedListNode()
    {
        m_pData = 0;
        m_pNext = 0;
        m_pPrev = 0;
    }

    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pData;
};

class CExoLinkedList
{
public:
    ~CExoLinkedList();
    CExoLinkedListNode* AddHead(void* pData);
    CExoLinkedListNode* AddTail(void* pData);
    CExoLinkedListNode* AddBefore(void* pData, CExoLinkedListNode* pPosition);
    void* GetAtPos(CExoLinkedListNode* pPosition);
    void* GetNext(CExoLinkedListNode*& pPosition) const;
    void* GetPrev(CExoLinkedListNode*& pPosition);
    void* Remove(CExoLinkedListNode* pPosition);
    void* RemoveHead();

    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    unsigned long m_nCount;
};

#endif
